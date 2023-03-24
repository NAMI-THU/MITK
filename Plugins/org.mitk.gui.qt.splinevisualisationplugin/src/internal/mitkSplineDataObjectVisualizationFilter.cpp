/*============================================================================

The Medical Imaging Interaction Toolkit (MITK)

Copyright (c) German Cancer Research Center (DKFZ)
All rights reserved.

Use of this source code is governed by a 3-clause BSD license that can be
found in the LICENSE file.

============================================================================*/
#include "mitkNavigationDataObjectVisualizationFilter.h"
#include <internal/mitkSplineDataObjectVisualizationFilter.h>
#include "mitkNavigationDataToNavigationDataFilter.h"
#include "mitkDataStorage.h"
#include <mitkNavigationData.h>
#include <vector>
#include <QTimer>
#include "mitkBaseData.h"
#include "mitkSplineDataObjectVisualizationFilter.h"
#include <internal/SplineVisualisationTPMeasurments.h>
#include <QmitkUpdateTimerWidget.h>
#include <QTimerEvent>
#include <QWidget>
#include "mitkNavigationData.h"
#include <mitkStandaloneDataStorage.h>
#include <mitkGeometry3D.h>
#include <chrono>
#include <thread>
#include <mitkVirtualTrackingDevice.h>
#include <mitkNavigationData.h>
#include <mitkTrackingDeviceSource.h>
#include <mitkNavigationDataObjectVisualizationFilter.h>
#include <mitkStandaloneDataStorage.h>
#include <mitkDataNode.h>
#include <mitkRenderWindow.h>
#include <itksys/SystemTools.hxx>


//SplineVisualisationTPMeasurments splineTPMeasurements;

SplineDataObjectVisualizationFilter::SplineDataObjectVisualizationFilter()
  : NavigationDataObjectVisualizationFilter(),
    m_RepresentationVectorMap(),
   m_TransformPosition(),
   m_RotationMode(RotationStandard)
{
  SplineVisualisationTPMeasurments *splineTPMeasurements = new SplineVisualisationTPMeasurments();
  int currentSensoryIndex = splineTPMeasurements->m_Controls.VisMethodcomboBox->currentIndex();
  // Bounds (within the random numbers are generated) must be set before the tools are added
  double bound = 5.0;
  mitk::ScalarType bounds[] = {-bound, bound, -bound, bound, -bound, bound};
  mitk::VirtualTrackingDevice::Pointer EmTracker_0 = mitk::VirtualTrackingDevice::New();
  mitk::TrackingDeviceSource::Pointer Emsource = mitk::TrackingDeviceSource::New();
  EmTracker_0->SetBounds(bounds);
  EmTracker_0->AddTool("Tool_0");
  EmTracker_0->SetRefreshRate(50);
  Emsource->SetTrackingDevice(EmTracker_0);
  EmSensor_0 = mitk::DataNode::Pointer();
  EmSensor_0->SetName("Tool_0");
  EmSensor_0->SetBoolProperty("show contour", true);
  EmSensor_0->SetFloatProperty("pointsize", 5);
  this->GetRepresentationObject(0);
  if (currentSensoryIndex == 1 || currentSensoryIndex == 2 || currentSensoryIndex == 3)
  {
    mitk::VirtualTrackingDevice::Pointer EmTracker_1 = mitk::VirtualTrackingDevice::New();
    EmTracker_1->SetBounds(bounds);
    EmTracker_1->AddTool("Tool_1");
    EmTracker_1->SetRefreshRate(50);
    Emsource->SetTrackingDevice(EmTracker_1);
    EmSensor_1 = mitk::DataNode::Pointer();
    EmSensor_1->SetName("Tool_1");
    EmSensor_1->SetBoolProperty("show contour", true);
    EmSensor_1->SetFloatProperty("pointsize", 5);
    this->GetRepresentationObject(1);

    if (currentSensoryIndex == 2 || currentSensoryIndex == 3)
    {
      mitk::VirtualTrackingDevice::Pointer EmTracker_2 = mitk::VirtualTrackingDevice::New();
      EmTracker_2->SetBounds(bounds);
      EmTracker_2->AddTool("Tool_2");
      EmTracker_2->SetRefreshRate(50);
      Emsource->SetTrackingDevice(EmTracker_2);
      EmSensor_2 = mitk::DataNode::Pointer();
      EmSensor_2->SetName("Tool_2");
      EmSensor_2->SetBoolProperty("show contour", true);
      EmSensor_2->SetFloatProperty("pointsize", 5);
      this->GetRepresentationObject(2);

      if (currentSensoryIndex == 3)
      {
        mitk::VirtualTrackingDevice::Pointer EmTracker_3 = mitk::VirtualTrackingDevice::New();
        EmTracker_3->SetBounds(bounds);
        EmTracker_3->AddTool("Tool_3");
        EmTracker_3->SetRefreshRate(50);
        Emsource->SetTrackingDevice(EmTracker_3);
        EmSensor_3 = mitk::DataNode::Pointer();
        EmSensor_3->SetName("Tool_3");
        EmSensor_3->SetBoolProperty("show contour", true);
        EmSensor_3->SetFloatProperty("pointsize", 5);
        this->GetRepresentationObject(3);

 
      }
    }
  }
  Emsource->Connect();
  this->GenerateData();
  
 
}

__declspec(dllexport) void SplineDataObjectVisualizationFilter::InputTrackingData(QWidget *parent)
{
  //this->AddInput();

  this->GetToolMetaData("Tool_0")->GetDataNode();
  this->GetToolMetaData("Tool_1")->GetDataNode();
  this->GetToolMetaData("Tool_2")->GetDataNode();
  this->GetToolMetaData("Tool_3")->GetDataNode();

  mitk::BaseRenderer *renderer = mitk::BaseRenderer::Pointer(); 
  SplineVisualisationTPMeasurments *splineTPMeasurements = new SplineVisualisationTPMeasurments();
  splineTPMeasurements->MainSplineGenerationFunction(renderer, false, false);

  using namespace std::this_thread; // sleep_for, sleep_until
  using namespace std::chrono;      // nanoseconds, system_clock, seconds
 time_point startTime = system_clock::now();
 // do the UpdateTimer for 3 minutes the stop the update mechanism 
  do 
  {
    splineTPMeasurements->UpdateTimer(false, parent);
    Sleep(1);
  } while (startTime + seconds(180) == system_clock::now());
  splineTPMeasurements->UpdateTimer(true, parent);
}

void SplineDataObjectVisualizationFilter::GetClassHierarchy() {}


SplineDataObjectVisualizationFilter::~SplineDataObjectVisualizationFilter()
{
  m_RepresentationVectorMap.clear();
  m_OffsetList.clear();
}



