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

#include "mitkPolhemusViperTrackingDevice.h"
#include "mitkPolhemusViperTool.h"
#include "mitkIGTConfig.h"
#include "mitkIGTTimeStamp.h"
#include "mitkIGTHardwareException.h"
#include <itksys/SystemTools.hxx>
#include <iostream>
#include <itkMutexLockHolder.h>
#include "mitkPolhemusViperTrackerTypeInformation.h"

typedef itk::MutexLockHolder<itk::FastMutexLock> MutexLockHolder;

mitk::PolhemusViperTrackingDevice::PolhemusViperTrackingDevice() : mitk::TrackingDevice()
{
  //set the type of this tracking device
  this->m_Data = mitk::PolhemusViperTrackerTypeInformation::GetDeviceDataPolhemusViperTrackerLiberty();

  this->m_MultiThreader = itk::MultiThreader::New();
  m_ThreadID = 0;

  m_Device = mitk::PolhemusViperInterface::New();
}

mitk::PolhemusViperTrackingDevice::~PolhemusViperTrackingDevice()
{
}

bool mitk::PolhemusViperTrackingDevice::IsDeviceInstalled()
{
  return true;
}

mitk::TrackingTool* mitk::PolhemusViperTrackingDevice::AddTool(const char* toolName, int toolPort)
{
  //Only add tool if port isn't already used.
  for (auto _tool : m_AllTools)
  {
    if (_tool->GetToolPort() == toolPort)
    {
      MITK_DEBUG << "There is already a tool connected to this port. Returning existing tool";
      return _tool;
    }
  }

  mitk::PolhemusViperTool::Pointer t = mitk::PolhemusViperTool::New();
  t->SetToolName(toolName);
  t->SetToolPort(toolPort);
  if (this->InternalAddTool(t) == false)
    return nullptr;
  return t.GetPointer();
}

bool mitk::PolhemusViperTrackingDevice::InternalAddTool(PolhemusViperTool::Pointer tool)
{
  m_AllTools.push_back(tool);
  return true;
}

bool mitk::PolhemusViperTrackingDevice::StartTracking()
{
  bool success = m_Device->StartTracking();
  if (success)
  {
    mitk::IGTTimeStamp::GetInstance()->Start(this);
    this->SetState(Tracking);
    this->m_StopTrackingMutex->Lock();
    this->m_StopTracking = false;
    this->m_StopTrackingMutex->Unlock();
    m_ThreadID = m_MultiThreader->SpawnThread(this->ThreadStartTracking, this);    // start a new thread that executes the TrackTools() method
    return true;
  }
  else
  {
    this->SetState(Ready);
    mitkThrowException(mitk::IGTHardwareException) << "Error while trying to start the device!";
  }
  return success;
}

bool mitk::PolhemusViperTrackingDevice::StopTracking()
{
  m_Device->StopTracking();
  return Superclass::StopTracking();
}

unsigned int mitk::PolhemusViperTrackingDevice::GetToolCount() const
{
  return (unsigned int)this->m_AllTools.size();
}

mitk::TrackingTool* mitk::PolhemusViperTrackingDevice::GetTool(unsigned int toolNumber) const
{
  if (toolNumber >= this->GetToolCount())
    return nullptr;
  else
    return this->m_AllTools[toolNumber];
}

bool mitk::PolhemusViperTrackingDevice::OpenConnection()
{
  //reset everything
  if (m_Device.IsNull()) { m_Device = mitk::PolhemusViperInterface::New(); }
  if (!m_Device->Connect()) //Connect the device, if it fails, throw an error.
  {
    MITK_ERROR << "Cannot connect Polhemus device!";
    CloseConnection();
    return false;
  }

  //Ready must be set here, 'cause if tools don't match we need to be able to disconnect.
  this->SetState(Ready);

  //check if connected ports of Polhemus matches the tools in the toolStorage.
  std::vector<int> toolPorts = m_Device->GetToolPorts();

  //first, check size.
  if (this->GetToolCount() != toolPorts.size())
  {
    MITK_ERROR << "Cannot connect device, number of tools in toolstorage doesn't match the number of tools connected to Polhemus device!";
    CloseConnection();
    return false;
  }

  //second, check if toolStorage identifier is included in this port.
  for (auto _tool : m_AllTools)
  {
    if (std::find(toolPorts.begin(), toolPorts.end(), _tool->GetToolPort()) == toolPorts.end())
    {
      MITK_ERROR << "Cannot connect device, tool " << _tool->GetToolPort() << " is not connected to its port.";
      CloseConnection();
      return false;
    }
    else
    {
      //erase this port to avoid that two tools want to connect to the same port.
      toolPorts.erase(std::find(toolPorts.begin(), toolPorts.end(), _tool->GetToolPort()));
    }
  }

  m_Device->SetHemisphereTrackingEnabled(m_HemisphereTrackingEnabled);

  return true;
}

bool mitk::PolhemusViperTrackingDevice::CloseConnection()
{
  bool returnValue = true;
  if (this->GetState() == Setup)
    return true;

  returnValue = m_Device->Disconnect();

  this->SetState(Setup);
  return returnValue;
}

mitk::PolhemusViperInterface* mitk::PolhemusViperTrackingDevice::GetDevice()
{
  return m_Device;
}

std::vector<mitk::PolhemusViperTool::Pointer> mitk::PolhemusViperTrackingDevice::GetAllTools()
{
  return this->m_AllTools;
}

void mitk::PolhemusViperTrackingDevice::TrackTools()
{
  try
  {
    /* lock the TrackingFinishedMutex to signal that the execution rights are now transfered to the tracking thread */
    MutexLockHolder trackingFinishedLockHolder(*m_TrackingFinishedMutex); // keep lock until end of scope

    bool localStopTracking;       // Because m_StopTracking is used by two threads, access has to be guarded by a mutex. To minimize thread locking, a local copy is used here
    this->m_StopTrackingMutex->Lock();  // update the local copy of m_StopTracking
    localStopTracking = this->m_StopTracking;
    this->m_StopTrackingMutex->Unlock();
    Sleep(100);//Wait a bit until the tracker is ready...

    while ((this->GetState() == Tracking) && (localStopTracking == false))
    {
      std::vector<mitk::PolhemusViperInterface::trackingData> lastData = this->GetDevice()->GetLastFrame();

      unsigned int totalNumberOfTools = this->GetDevice()->GetNumberOfTools();

      std::vector<mitk::PolhemusViperTool::Pointer> allTools = this->GetAllTools();
      for (size_t i = 0; i < lastData.size(); i++)
      {
        int currentToolID = lastData.at(i).id;
        mitk::PolhemusViperTool::Pointer currentTool = allTools.at(currentToolID);

        const int distortionLevel = lastData.at(i).distortionLevel;

        if (distortionLevel < 85)
        {
          currentTool->SetDataValid(true);
        }
        else
        {
          currentTool->SetDataValid(false);
        }

        currentTool->SetDistortionLevel(distortionLevel);
        currentTool->SetPosition(lastData.at(i).pos);
        currentTool->SetOrientation(lastData.at(i).rot);
        currentTool->SetIGTTimeStamp(mitk::IGTTimeStamp::GetInstance()->GetElapsed());
      }

      // TODO CHECK HOW NUMBER OF PHYSICALLY CONNECTED TOOLS CAN BE DETERMINED; lastData.size() only returns tracked tools
      //if (lastData.size() != m_AllTools.size())
      //{
      //  MITK_DEBUG << "Tool count is corrupt. Hardware gives " << lastData.size() << " tools, MITK expects " << m_AllTools.size() << " tools. Aborting!";
      //}
      //else
      //{
      //  std::vector<mitk::PolhemusViperTool::Pointer> allTools = this->GetAllTools();
      //  for (size_t i = 0; i < allTools.size(); i++)
      //  {
      //    mitk::PolhemusViperTool::Pointer currentTool = allTools.at(i);

      //    const int distortionLevel = lastData.at(i).distortionLevel;

      //    if (distortionLevel < 85)
      //    {
      //      currentTool->SetDataValid(true);
      //    }
      //    else
      //    {
      //      currentTool->SetDataValid(false);
      //    }

      //    currentTool->SetDistortionLevel(distortionLevel);
      //    currentTool->SetPosition(lastData.at(i).pos);
      //    currentTool->SetOrientation(lastData.at(i).rot);
      //    currentTool->SetIGTTimeStamp(mitk::IGTTimeStamp::GetInstance()->GetElapsed());
      //  }
      //}
      /* Update the local copy of m_StopTracking */
      this->m_StopTrackingMutex->Lock();
      localStopTracking = m_StopTracking;
      this->m_StopTrackingMutex->Unlock();
    }
  }
  catch (...)
  {
    this->StopTracking();
    mitkThrowException(mitk::IGTHardwareException) << "Error while trying to track tools. Thread stopped.";
  }
}

ITK_THREAD_RETURN_TYPE mitk::PolhemusViperTrackingDevice::ThreadStartTracking(void* pInfoStruct)
{
  /* extract this pointer from Thread Info structure */
  struct itk::MultiThreader::ThreadInfoStruct * pInfo = (struct itk::MultiThreader::ThreadInfoStruct*)pInfoStruct;
  if (pInfo == nullptr)
  {
    return ITK_THREAD_RETURN_VALUE;
  }
  if (pInfo->UserData == nullptr)
  {
    return ITK_THREAD_RETURN_VALUE;
  }
  PolhemusViperTrackingDevice *trackingDevice = (PolhemusViperTrackingDevice*)pInfo->UserData;

  if (trackingDevice != nullptr)
    trackingDevice->TrackTools();

  return ITK_THREAD_RETURN_VALUE;
}

bool mitk::PolhemusViperTrackingDevice::AutoDetectToolsAvailable()
{
  return true;
}

mitk::NavigationToolStorage::Pointer mitk::PolhemusViperTrackingDevice::AutoDetectTools()
{
  std::vector<mitk::PolhemusViperInterface::trackingData> singeFrameData = this->m_Device->AutoDetectTools();
  MITK_INFO << "Found " << singeFrameData.size() << " tools.";
  mitk::NavigationToolStorage::Pointer returnValue = mitk::NavigationToolStorage::New();
  for each (mitk::PolhemusViperInterface::trackingData t in singeFrameData)
  {
    mitk::NavigationTool::Pointer newTool = mitk::NavigationTool::New();

    std::stringstream name;
    name << "Sensor-" << ((int)t.id);
    newTool->GetDataNode()->SetName(name.str());

    //The identifier defines, which plug is used (e.g. "Sens 2" --> 2).
    std::stringstream identifier;
    identifier << ((int)t.id);
    newTool->SetIdentifier(identifier.str());

    newTool->SetTrackingDeviceType(mitk::PolhemusViperTrackerTypeInformation::GetDeviceDataPolhemusViperTrackerLiberty().Line);
    returnValue->AddTool(newTool);
  }
  return returnValue;
}

void  mitk::PolhemusViperTrackingDevice::SetHemisphereTrackingEnabled(bool _HemisphereTrackingEnabled)
{
  //We need to remember if HemisphereTracking is switch on for this reason:
  /* m_Device->SetHemi works only if the device is connected. However, GUI can also change if it is not connected.
     In this case, we remember it in the m_HemisphereTrackingEnabled variable. And when connecting, we know, which
     status is wanted from the user by GUI.
     */
  m_HemisphereTrackingEnabled = _HemisphereTrackingEnabled;
  this->m_Device->SetHemisphereTrackingEnabled(_HemisphereTrackingEnabled);
}

void  mitk::PolhemusViperTrackingDevice::ToggleHemisphere(int _tool)
{
  this->m_Device->ToggleHemisphere(_tool);
}

void mitk::PolhemusViperTrackingDevice::SetHemisphere(int _tool, mitk::Vector3D _hemisphere)
{
  //If you set a hemisphere vector which is unequal (0|0|0), this means, that there is no hemisphere tracking any more
  //disable the option, so that it can be reactivated... Also if it is just a single tool.
  if (_hemisphere.GetNorm() != 0)
    m_HemisphereTrackingEnabled = false;

  this->m_Device->SetHemisphere(_tool, _hemisphere);
}

mitk::Vector3D mitk::PolhemusViperTrackingDevice::GetHemisphere(int _tool)
{
  return this->m_Device->GetHemisphere(_tool);
}

bool mitk::PolhemusViperTrackingDevice::GetHemisphereTrackingEnabled(int _tool)
{
  return this->m_Device->GetHemisphereTrackingEnabled(_tool);
}

void mitk::PolhemusViperTrackingDevice::AdjustHemisphere(int _tool)
{
  return this->m_Device->AdjustHemisphere(_tool);
}