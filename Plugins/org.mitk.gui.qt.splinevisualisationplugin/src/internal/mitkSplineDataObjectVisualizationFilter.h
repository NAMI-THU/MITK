/*============================================================================

The Medical Imaging Interaction Toolkit (MITK)

Copyright (c) German Cancer Research Center (DKFZ)
All rights reserved.

Use of this source code is governed by a 3-clause BSD license that can be
found in the LICENSE file.

============================================================================*/


#ifndef MITKSPLINEDATAOBJECTVISUALIZATIONFILTER_H_HEADER_INCLUDED_
#define MITKSPLINEDATAOBJECTVISUALIZATIONFILTER_H_HEADER_INCLUDED_

#include "mitkNavigationDataToNavigationDataFilter.h"
#include "mitkNavigationDataObjectVisualizationFilter.h"
#include <internal/SplineVisualisationTPMeasurments.h>
#include "mitkNavigationData.h"
#include "mitkBaseData.h"
#include <mitkStandaloneDataStorage.h>
#include "mitkDataStorage.h"
#include <mitkGeometry3D.h>
#include <QTimerEvent>
#include <QTimer>
#include <QWidget>
#include <mitkVirtualTrackingDevice.h>
#include <mitkNavigationData.h>
#include <mitkTrackingDeviceSource.h>
#include <mitkNavigationDataObjectVisualizationFilter.h>
#include <mitkStandaloneDataStorage.h>
#include <mitkDataNode.h>
#include <mitkRenderWindow.h>
#include <itksys/SystemTools.hxx>


class SplineVisualisationTPMeasurments;

  /**
   * \brief Class that reads NavigationData from input and transfers the information to the geometry of the associated
   * BaseData
   *
   * Derived from NavigationDataToNavigationDataFilter
   *
   * \ingroup IGT
   */
class MITKIGT_EXPORT SplineDataObjectVisualizationFilter : public mitk::NavigationDataObjectVisualizationFilter
                                                           // public mitk::TrackingDeviceSource
//                                                             public NavigationDataToNavigationDataFilter
{
public:
  mitkClassMacro(SplineDataObjectVisualizationFilter, NavigationDataObjectVisualizationFilter);

  // itkFactorylessNewMacro(Self);

  // itkCloneMacro(Self);

  // typedef SplineVisualisationTPMeasurments::Pointer SplineVisualisationTPMeasurments;

  mitk::DataStorage *m_threeDView;
  mitk::TrackingDeviceType m_trackingDeviceType;
  mitk::Geometry3D *m_toolIconVisualization;
  SplineVisualisationTPMeasurments *splineTPMeasurements;

  mitk::VirtualTrackingDevice *EmTracker_0, *EmTracker_1, *EmTracker_2, *EmTracker_3;

  mitk::DataNode *EmSensor_0, *EmSensor_1, *EmSensor_2, *EmSensor_3;
  mitk::TrackingDeviceSource *Emsource;

  QTimer *m_TrackingLoggingTimer;

  RepresentationVectorPointerMap m_RepresentationVectorMap;
  BooleanInputMap m_TransformPosition;    ///< if set to true, the filter will use the position part of the input
                                          ///< navigation data at the given index for the calculation of the transform.
                                          ///< If no entry for the index exists, it defaults to true.
  BooleanInputMap m_TransformOrientation; ///< if set to true, the filter will use the orientation part of the input
                                          ///< navigation data at the given index for the calculation of the
                                          ///< transform. If no entry for the index exists, it defaults to true.
  //OffsetPointerMap m_OffsetList;

  RotationMode m_RotationMode; ///< defines the rotation mode Standard or Transposed, Standard is default

  // void UpdateTimer(bool stop, QWidget *parent);

  // void TimerEvent(QTimerEvent *event);

  void InputTrackingData(QWidget *parent);
  void GetClassHierarchy();

  SplineDataObjectVisualizationFilter();
  virtual ~SplineDataObjectVisualizationFilter() override;

protected:
private:
};


#endif /* MITKSPLINEDATAOBJECTVISUALIZATIONFILTER_H_HEADER_INCLUDED_ */
