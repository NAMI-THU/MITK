/*===================================================================

The Medical Imaging Interaction Toolkit (MITK)

Copyright (c) German Cancer Research Center,
Division of Medical and Biological Informatics.
All rights reserved.

This software is distributed WITHOUT ANY WARRANTY; without
even the implied warranty of MERCHANTABILITY or FITNESS FOR
A PARTICULAR PURPOSE.

See LICENSE.txt or http://www.mitk.org for details.

===================================================================*/

#include <mitkPolhemusViperInterface.h>
#include <PDI.h>
#include <VPCmdIF.h>

vpcmd_context ViperContext; ///< Viper API context handle. Context can contain multiple devices.
vpdev_hnd ViperDeviceHandle; ///< Viper device handle. One handle per device connection

typedef struct _MYPNO {
  SEUPNO seupno;
  SENFRAMEDATA sarr[SENSORS_PER_SEU];
}MYPNOTYPE;

typedef union
{
  uint32_t uinfo;
  HPINFO bfinfo;
}u_hpinfo;

mitk::PolhemusViperInterface::PolhemusViperInterface() :
  m_TraceLevel(VPCMD_TRACE_7_VERBOSE),
  m_TraceModeOn(true),
  m_FIFOOn(true),
  m_Connected(false),
  m_numberOfTools(0),
  m_continousTracking(false)
{
}

mitk::PolhemusViperInterface::~PolhemusViperInterface()
{
  if (m_Connected)
  {
    this->Disconnect();
  }
}

bool mitk::PolhemusViperInterface::InitializeDevice()
{
  vpcmdif_trace(m_TraceModeOn ? m_TraceLevel : 0);
  m_continousTracking = false;
  return true;
}

bool mitk::PolhemusViperInterface::SetupDevice()
{
  if (!m_Connected)
  {
    return false;
  }

  bool returnValue = false;

  CUnitsCfg units;
  units.Init();
  units.Fill(POS_CM,ORI_QUATERNION);
  int r = 0;
  if (r = vpcmd_dev_units(ViperContext, ViperDeviceHandle, CMD_ACTION_SET, &units))
  {
    MITK_INFO << vpcmdif_errorStr(r);
    returnValue = false;
  }
  else
  {
    returnValue = true;
    MITK_INFO << vpcmdif_errorStr(r);
  }

  return returnValue;
}

bool mitk::PolhemusViperInterface::StartTracking()
{
  m_continousTracking = true;
  bool returnValue = false;
  int r = 0;
  if (r = vpcmd_dev_contpno(ViperContext, ViperDeviceHandle, CMD_ACTION_SET))
  {
    MITK_INFO << vpcmdif_errorStr(r);
  }
  else
  {
    returnValue = true;
    MITK_INFO << vpcmdif_errorStr(r);
  }
  return returnValue;
}

bool mitk::PolhemusViperInterface::StopTracking()
{
  m_continousTracking = false;
  bool returnValue = false;
  int r = 0;
  if (r = vpcmd_dev_contpno(ViperContext, ViperDeviceHandle, CMD_ACTION_RESET))
  {
    MITK_INFO << vpcmdif_errorStr(r);
  }
  else
  {
    returnValue = true;
    MITK_INFO << vpcmdif_errorStr(r);
  }
  return returnValue;
}

bool mitk::PolhemusViperInterface::OpenConnection()
{
  int  r = 0;

  if (r = vpcmdif_init(ViperContext))
  {
    //error initializing vpcmdif lib
    MITK_INFO << vpcmdif_errorStr(r);
  }
  else if (r = vpctx_connectusb(ViperContext, ViperDeviceHandle))
  {
    MITK_INFO << vpcmdif_errorStr(r);
  }
  else
  {
    m_Connected = true;
    MITK_INFO << vpcmdif_errorStr(r);

    //Setup device
    if (!SetupDevice())
    {
      m_Connected = false;
    }
  }

  return m_Connected;
}

bool mitk::PolhemusViperInterface::Connect()
{
  bool returnValue = OpenConnection();

  if (!returnValue)
  {
    return returnValue;
  }

  m_numberOfTools = this->GetNumberOfTools();

  //Get the tracking data to find out which tools are available.
  std::vector<mitk::PolhemusViperInterface::trackingData> _trackingData = GetFrame();

  //if we have more/less tools than before, reset all data.
  //check with toolStorage changes is nto enough, 'cause a sensor could just have been unplugged.
  if (m_ToolPorts.size() != _trackingData.size())
  {
    m_ToolPorts.clear();
    m_Hemispheres.clear();
    m_HemisphereTracking.clear();
  }

  //if we have the same number of tools as before, check if they are still the same.
  if (m_ToolPorts.size() == _trackingData.size())
  {
    for (size_t i = 0; i < _trackingData.size(); ++i)
    {
      //if they are not the same, clear hemispheres and toolNames and break.
      if (m_ToolPorts[i] != _trackingData.at(i).id)
      {
        m_ToolPorts.clear();
        m_Hemispheres.clear();
        m_HemisphereTracking.clear();
        break;
      }
    }
  }

  //if we don't have old tool names or if the old ones don't match any more, assign them again.
  if (m_ToolPorts.size() == 0)
  {
    for (size_t i = 0; i < _trackingData.size(); ++i)
    {
      m_ToolPorts.push_back(_trackingData.at(i).id);
    }
    //and reset the hemisphere parameters
    m_Hemispheres.clear();
    m_HemisphereTracking.clear();
    mitk::Vector3D temp;
    mitk::FillVector3D(temp, 1, 0, 0);
    m_Hemispheres.assign(m_numberOfTools, temp);
    m_HemisphereTracking.assign(m_numberOfTools, false);
  }

  return returnValue;
}

bool mitk::PolhemusViperInterface::Disconnect()
{
  bool returnValue = false;
  //If Tracking is running, stop tracking first
  if (m_continousTracking)
  {
    this->StopTracking();
  }

  int r = 0;
  if (r = vpcmdif_release(ViperContext))
  {
    MITK_INFO << vpcmdif_errorStr(r);
  }
  else
  {
    returnValue = true;
    m_Connected = false;
    MITK_INFO << vpcmdif_errorStr(r);
  }
  return returnValue;
}

std::vector<mitk::PolhemusViperInterface::trackingData> mitk::PolhemusViperInterface::AutoDetectTools()
{
  OpenConnection();
  std::vector<mitk::PolhemusViperInterface::trackingData> frame = GetSingleFrame();
  Disconnect();
  return frame;
}

unsigned int mitk::PolhemusViperInterface::GetNumberOfTools()
{
  std::vector<mitk::PolhemusViperInterface::trackingData> _trackingData = GetFrame();
  return _trackingData.size();
}

std::vector<mitk::PolhemusViperInterface::trackingData> mitk::PolhemusViperInterface::GetFrame()
{
  if (m_continousTracking)
    return this->GetLastFrame();
  else
    return this->GetSingleFrame();
}

std::vector<mitk::PolhemusViperInterface::trackingData> mitk::PolhemusViperInterface::GetLastFrame()
{
  vpFrameInfo f;
  int r = vpctx_dev_lastpnof(ViperContext, ViperDeviceHandle, f);
  if (r != E_CTXERR_NO_MORE_DATA)
  {
    MITK_DEBUG << vpcmdif_errorStr(r);
  }
  std::vector<mitk::PolhemusViperInterface::trackingData> returnValue = ParsePolhemusRawData(f.pF, &f.ts);

  if (returnValue.empty())
  {
    MITK_DEBUG << "Cannot parse data / no tools present";
  }

  return returnValue;
}

std::vector<mitk::PolhemusViperInterface::trackingData> mitk::PolhemusViperInterface::GetSingleFrame()
{
  if (m_continousTracking)
  {
    MITK_WARN << "Cannot get a single frame when continuous tracking is on!";
    return std::vector<mitk::PolhemusViperInterface::trackingData>();
  }

  vpFrameInfo f;
  int r = vpcmd_dev_singlepno(ViperContext, ViperDeviceHandle, f);
  if (r != 0)
  {
    MITK_DEBUG << vpcmdif_errorStr(r);
  }
  std::vector<mitk::PolhemusViperInterface::trackingData> returnValue = ParsePolhemusRawData(f.pF, &f.ts);

  if (returnValue.empty())
  {
    MITK_DEBUG << "Cannot parse data / no tools present";
  }

  return returnValue;
}

std::vector<mitk::PolhemusViperInterface::trackingData> mitk::PolhemusViperInterface::ParsePolhemusRawData(uint8_t* pBuf, uint64_t* pts)
{
  std::vector<mitk::PolhemusViperInterface::trackingData> returnValue;

  MYPNOTYPE* pv = (MYPNOTYPE *)pBuf;

  int32_t i = 0;

  if (pv)
  {
    uint32_t	nSCount = pv->seupno.sensorCount;

    i += sizeof(SEUPNO_HDR);

    for (uint32_t j = 0; j < nSCount; j++)
    {
      SENFRAMEDATA *  pSD = (SENFRAMEDATA*)&(pv->sarr[j]);

      mitk::PolhemusViperInterface::trackingData currentTrackingData;

      currentTrackingData.id = pSD->SFinfo.bfSnum;

      currentTrackingData.pos[0] = pSD->pno.pos[0] * 10; //from cm to mm
      currentTrackingData.pos[1] = pSD->pno.pos[1] * 10;
      currentTrackingData.pos[2] = pSD->pno.pos[2] * 10;

      vnl_quaternion<double> orientation(pSD->pno.ori[1], pSD->pno.ori[2], pSD->pno.ori[3], pSD->pno.ori[0]);
      currentTrackingData.rot = orientation;
      currentTrackingData.distortionLevel = pSD->SFinfo.bfDistortion;//  *pDistLevel;

      returnValue.push_back(currentTrackingData);

      i += sizeof(SENFRAMEDATA);
    }
  }

  return returnValue;
}

void mitk::PolhemusViperInterface::SetHemisphereTrackingEnabled(bool _HemisphereTrackingEnabled, int _tool)
{
  // only if connection is established!
  if (!m_Connected)
    return;

  CHemisphereCfg hemisphereConfig;
  hemisphereConfig.Init();
  hemisphereConfig.SetTrackEn(_HemisphereTrackingEnabled);
  int r = 0;

  if (m_Hemispheres.empty())
  {
    MITK_ERROR << "No Hemispheres. This should never happen when connected. Check your code!";
  }

  //HemisphereTracking is switched on by SetSHemiTrack(-1). "-1" means for all sensors.
  //To switch hemisphere tracking off, you need to set a hemisphere vector e.g. by calling SetSHemisphere(-1, { (float)1,0,0 })
  if (_HemisphereTrackingEnabled)
  {
    if (r = vpcmd_sns_hemisphere(ViperContext, ViperDeviceHandle, _tool, CMD_ACTION_SET, hemisphereConfig))
    {
      MITK_INFO << vpcmdif_errorStr(r);
    }
    if (_tool != -1)
    {
      m_HemisphereTracking.at(GetToolIndex(_tool)) = true;
    }
    else
    {
      m_HemisphereTracking.assign(m_numberOfTools, true);
    }
  }

  //switch HemiTracking OFF
  else
  {
    //Get Tool Position. ToDo, this should not be the tool tip but the sensor position. Any chance, to get that from Polhemus interface?!
    std::vector<mitk::PolhemusViperInterface::trackingData> _position = GetFrame();

    for (int index : GetToolIterator(_tool))
    {
      //Scalar product between mitk::point and mitk::vector
      double _scalarProduct = _position.at(index).pos.GetVectorFromOrigin() * m_Hemispheres.at(index);
      //if scalar product is negative, then the tool is in the opposite sphere then when we started to track.
      //Hence, we have to set the inverted hemisphere.
      //For default (1|0|0) this means, if x is negative, we have to set (-1|0|0). But we want to keep it generic if user sets different hemisphere...
      if (_scalarProduct < 0)
      {
        m_Hemispheres.at(index) = -1. * m_Hemispheres.at(index);
      }
      else if (_scalarProduct == 0)
        MITK_ERROR << "Something went wrong. Hemisphere or Position should not be zero.";

      SetHemisphere(m_ToolPorts[index], m_Hemispheres.at(index));
    }
  }
}

void mitk::PolhemusViperInterface::ToggleHemisphere(int _tool)
{
  ////only if connection is ready!
  if (!m_Connected)
    return;

  //toggle.
  for (int index : GetToolIterator(_tool))
  {
    if (m_HemisphereTracking.at(index))
    {
      SetHemisphereTrackingEnabled(false, m_ToolPorts[index]);
      this->SetHemisphere(m_ToolPorts[index], -1.*m_Hemispheres.at(index));
      SetHemisphereTrackingEnabled(true, m_ToolPorts[index]);
    }
    else
    {
      this->SetHemisphere(m_ToolPorts[index], -1.*m_Hemispheres.at(index));
    }
  }
}

void mitk::PolhemusViperInterface::AdjustHemisphere(int _tool)
{
  //only if connection is ready!
  if (!m_Connected)
    return;

  mitk::Vector3D _hemisphere;
  mitk::FillVector3D(_hemisphere, 1, 0, 0);

  for (int index : GetToolIterator(_tool))
  {
    if (m_HemisphereTracking.at(index))
    {
      SetHemisphereTrackingEnabled(false, m_ToolPorts[index]);
      this->SetHemisphere(m_ToolPorts[index], _hemisphere);
      SetHemisphereTrackingEnabled(true, m_ToolPorts[index]);
    }
    else
    {
      this->SetHemisphere(m_ToolPorts[index], _hemisphere);
    }
  }
}

void mitk::PolhemusViperInterface::SetHemisphere(int _tool, mitk::Vector3D _hemisphere)
{

  //only if connection is ready!
  if (!m_Connected)
    return;

  CHemisphereCfg hemisphereConfig;
  hemisphereConfig.Init();
  hemisphereConfig.Fill(_hemisphere[0], _hemisphere[1], _hemisphere[2]);
  int r = 0;
  if (r = vpcmd_sns_hemisphere(ViperContext, ViperDeviceHandle, _tool, CMD_ACTION_SET, hemisphereConfig))
  {
    MITK_INFO << vpcmdif_errorStr(r);
  }

  //m_pdiDev->SetSHemisphere(_tool, { (float)_hemisphere[0], (float)_hemisphere[1], (float)_hemisphere[2] });

  for (int index : GetToolIterator(_tool))
  {
    if (_hemisphere.GetNorm() != 0)
    {
      m_HemisphereTracking.at(index) = false;
      m_Hemispheres.at(index) = _hemisphere;
    }
    else
    {
      m_HemisphereTracking.at(index) = true;
      //don't set the Hemisphere to (0|0|0), as we want to remember the old one.
    }
  }
}

mitk::Vector3D mitk::PolhemusViperInterface::GetHemisphere(int _tool)
{
  if (_tool == -1)
  {
    MITK_WARN << "Can't return hemisphere for all tools. Returning Hemisphere of first tool " << m_ToolPorts[0];
    return m_Hemispheres.at(0);
  }
  return m_Hemispheres.at(GetToolIndex(_tool));
}

bool mitk::PolhemusViperInterface::GetHemisphereTrackingEnabled(int _tool)
{
  //if tool is -1, this means "All Tools". We return true if HemiTracking is enabled for all tools, and false if it is off for at least one tool.
  if (_tool == -1)
  {
    bool _returnValue = true;
    for (bool currentValue : m_HemisphereTracking)
      _returnValue = _returnValue && currentValue;
    return _returnValue;
  }
  else
    return m_HemisphereTracking.at(GetToolIndex(_tool));
}

std::vector<int> mitk::PolhemusViperInterface::GetToolPorts()
{
  return m_ToolPorts;
}

int  mitk::PolhemusViperInterface::GetToolIndex(int _tool)
{
  if (_tool == -1)
    return -1;
  else
    return std::find(m_ToolPorts.begin(), m_ToolPorts.end(), _tool) - m_ToolPorts.begin();
}

std::vector<int> mitk::PolhemusViperInterface::GetToolIterator(int _tool)
{
  std::vector<int> _iterator;
  if (_tool == -1)
  {
    for (int i = 0; i < static_cast<int>(m_numberOfTools); ++i)
      _iterator.push_back(i);
  }
  else
  {
    _iterator.push_back(GetToolIndex(_tool));
  }
  return _iterator;
}

void mitk::PolhemusViperInterface::PrintStatus()
{
  if (m_Connected)
  {
    MITK_INFO << "Polhemus status: Connected";
  }
  else
  {
    MITK_INFO << "Polhemus status: Disconnected";
  }
}