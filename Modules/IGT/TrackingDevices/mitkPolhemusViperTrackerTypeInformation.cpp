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

#include "mitkPolhemusViperTrackerTypeInformation.h"

#include "mitkPolhemusViperTrackingDevice.h"

namespace mitk
{
  std::string PolhemusViperTrackerTypeInformation::GetTrackingDeviceName()
  {
    return "Polhemus Viper tracker";
  }

  TrackingDeviceData PolhemusViperTrackerTypeInformation::GetDeviceDataPolhemusViperTrackerLiberty()
  {
    TrackingDeviceData data = { PolhemusViperTrackerTypeInformation::GetTrackingDeviceName(), "Polhemus Viper Tracker", "cube", "X" };
    return data;
  }

  PolhemusViperTrackerTypeInformation::PolhemusViperTrackerTypeInformation()
  {
    m_DeviceName = PolhemusViperTrackerTypeInformation::GetTrackingDeviceName();
    m_TrackingDeviceData.push_back(GetDeviceDataPolhemusViperTrackerLiberty());
  }

  PolhemusViperTrackerTypeInformation::~PolhemusViperTrackerTypeInformation()
  {
  }

  mitk::TrackingDeviceSource::Pointer PolhemusViperTrackerTypeInformation::CreateTrackingDeviceSource(
    mitk::TrackingDevice::Pointer trackingDevice,
    mitk::NavigationToolStorage::Pointer navigationTools,
    std::string* errorMessage,
    std::vector<int>* toolCorrespondencesInToolStorage)
  {
    mitk::TrackingDeviceSource::Pointer returnValue = mitk::TrackingDeviceSource::New();
    mitk::PolhemusViperTrackingDevice::Pointer thisDevice = dynamic_cast<mitk::PolhemusViperTrackingDevice*>(trackingDevice.GetPointer());
    *toolCorrespondencesInToolStorage = std::vector<int>();
    //add the tools to the tracking device
    for (unsigned int i = 0; i < navigationTools->GetToolCount(); i++)
    {
      mitk::NavigationTool::Pointer thisNavigationTool = navigationTools->GetTool(i);
      toolCorrespondencesInToolStorage->push_back(i);
      bool toolAddSuccess = thisDevice->AddTool(thisNavigationTool->GetToolName().c_str(), std::stoi(thisNavigationTool->GetIdentifier()));
      if (!toolAddSuccess)
      {
        //todo error handling
        errorMessage->append("Can't add tool, is the toolfile valid?");
        return NULL;
      }
      thisDevice->GetTool(i)->SetToolTipPosition(thisNavigationTool->GetToolTipPosition(), thisNavigationTool->GetToolAxisOrientation());
    }
    returnValue->SetTrackingDevice(thisDevice);
    return returnValue;
  }
}
