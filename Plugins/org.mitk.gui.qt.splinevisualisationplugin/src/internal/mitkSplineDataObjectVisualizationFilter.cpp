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
#include "mitkNavigationData.h"
#include <mitkStandaloneDataStorage.h>
#include <mitkGeometry3D.h>


using namespace mitk;

SplineVisualisationTPMeasurments splineTPMeasurements;

SplineDataObjectVisualizationFilter::SplineDataObjectVisualizationFilter() :
    NavigationDataObjectVisualizationFilter(),
    m_RepresentationVectorMap(),
    m_TransformPosition(),
    m_TransformOrientation(),
   m_RotationMode(RotationStandard)
{
  splineTPMeasurements = new SplineVisualisationTPMeasurments();
  int currentSensoryIndex = splineTPMeasurements->m_Controls.VisMethodcomboBox->currentIndex();

  EmSensor_0 = mitk::DataNode::Pointer();
  EmSensor_0->SetName("Tool_0");
  EmSensor_0->SetBoolProperty("show contour", true);
  EmSensor_0->SetFloatProperty("pointsize", 5);
  this->GetRepresentationObject(0);
  if (currentSensoryIndex == 1 || currentSensoryIndex == 2 || currentSensoryIndex == 3)
  {
    EmSensor_1 = mitk::DataNode::Pointer();
    EmSensor_1->SetName("Tool_1");
    EmSensor_1->SetBoolProperty("show contour", true);
    EmSensor_1->SetFloatProperty("pointsize", 5);
    this->GetRepresentationObject(1);

    if (currentSensoryIndex == 2 || currentSensoryIndex == 3)
    {
      EmSensor_2 = mitk::DataNode::Pointer();
      EmSensor_2->SetName("Tool_2");
      EmSensor_2->SetBoolProperty("show contour", true);
      EmSensor_2->SetFloatProperty("pointsize", 5);
      this->GetRepresentationObject(2);

      if (currentSensoryIndex == 3)
      {
        EmSensor_3 = mitk::DataNode::Pointer();
        EmSensor_3->SetName("Tool_3");
        EmSensor_3->SetBoolProperty("show contour", true);
        EmSensor_3->SetFloatProperty("pointsize", 5);
        this->GetRepresentationObject(3);

 
      }
    }
  }
  this->GenerateData();
  
 
}


void mitk::SplineDataObjectVisualizationFilter::InputTrackingData() {
  this->GetToolMetaData("Tool_0")->GetDataNode();
  this->GetToolMetaData("Tool_1")->GetDataNode();
  this->GetToolMetaData("Tool_2")->GetDataNode();
  this->GetToolMetaData("Tool_3")->GetDataNode();
}


void mitk::SplineDataObjectVisualizationFilter::TimerEvent(QTimerEvent *event)
{
  qDebug() << "Update...";

}

void mitk::SplineDataObjectVisualizationFilter::UpdateTimer(bool stop) {
    MITK_INFO << "Start Update QTimer..." << std::endl;
    splineTPMeasurements = new SplineVisualisationTPMeasurments();
    this->m_TrackingRenderTimer = new QTimer();
    QTimerEvent *timeEvent = new QTimerEvent(20);
    int fps = 60; // or 30
    // update position (sequential player)
    splineTPMeasurements->connect(
      this->m_TrackingRenderTimer,
      &QTimer::timeout,
      this, [this]() { this->InputTrackingData();
                                    splineTPMeasurements->Qt::QueuedConnection();
                                              });
    this->m_TrackingRenderTimer->start(1000);
    this->m_TrackingRenderTimer->setInterval(1000 / fps); // ms
    splineTPMeasurements->connect(this->m_TrackingRenderTimer,
                                              SIGNAL(timeout()),
                                              this, SLOT(&splineTPMeasurements->updateStandart3dView())); 
    this->TimerEvent(timeEvent);
    if (stop)
    {
      this->m_TrackingRenderTimer->stop();
      splineTPMeasurements->disconnect(
        this->m_TrackingRenderTimer, SIGNAL(timeout()), this, SLOT(&splineTPMeasurements->InputTrackingData));
      m_TrackingRenderTimer = NULL;
      this->m_TrackingRenderTimer;
      MITK_INFO << "QMITK Timer was stopped" << std::endl;
    }

  }




SplineDataObjectVisualizationFilter::~SplineDataObjectVisualizationFilter()
{
  m_RepresentationVectorMap.clear();
  m_OffsetList.clear();
}

void InputTrackingData() {

}


