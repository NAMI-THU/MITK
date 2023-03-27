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
#include "mitkDataStorage.h"
#include <mitkGeometry3D.h>

#include <QTimerEvent>
#include <QTimer>
#include <QWidget>

#include <mitkVirtualTrackingDevice.h>
#include <mitkNavigationData.h>
#include <mitkTrackingDeviceSource.h>
#include <mitkNavigationDataObjectVisualizationFilter.h>
#include <mitkDataNode.h>
#include <mitkRenderWindow.h>
#include <itksys/SystemTools.hxx>
#include <mitkTrackingTool.h>

#include <mitkNavigationToolStorage.h>
#include <mitkBaseRenderer.h>
#include <mitkStandaloneDataStorage.h>


class SplineVisualisationTPMeasurments;

  /**
   * \brief Class that reads NavigationData from input and transfers the information to the geometry of the associated
   * BaseData
   *
   * Derived from NavigationDataToNavigationDataFilter
   *
   * \ingroup IGT
   */
//MITKIGT_EXPORT
class SplineDataObjectVisualizationFilter : public mitk::NavigationDataObjectVisualizationFilter
                                                           // public mitk::TrackingDeviceSource
//                                                             public NavigationDataToNavigationDataFilter
{
public:
  //mitkClassMacro(SplineDataObjectVisualizationFilter, NavigationDataObjectVisualizationFilter);

  //itkFactorylessNewMacro(Self);

  //itkCloneMacro(Self);

  // typedef SplineVisualisationTPMeasurments::Pointer SplineVisualisationTPMeasurments;
  struct point
  {
    double x;
    double y;
    double z;
  };

  mitk::DataStorage *m_threeDView;
  mitk::NavigationToolStorage *m_toolStorage;
  mitk::BaseRenderer *renderer;
  mitk::StandaloneDataStorage *dataStorage;
  mitk::TrackingDeviceType m_trackingDeviceType;
  mitk::Geometry3D *m_toolIconVisualization;
  SplineVisualisationTPMeasurments *splineTPMeasurements;

  mitk::VirtualTrackingDevice *Emtracker;

  mitk::DataNode *EmNode0, *EmNode1, *EmNode2, *EmNode3;
  mitk::TrackingTool *EmTool0, *EmTool1, *EmTool2, *EmTool3;
  mitk::TrackingDeviceSource *Emsource;

  QTimer *m_TrackingLoggingTimer;

  RepresentationVectorPointerMap m_RepresentationVectorMap;
  BooleanInputMap m_TransformPosition;    ///< if set to true, the filter will use the position part of the input
                                          ///< navigation data at the given index for the calculation of the transform.
                                          ///< If no entry for the index exists, it defaults to true.
  BooleanInputMap m_TransformOrientation; ///< if set to true, the filter will use the orientation part of the input
                                          ///< navigation data at the given index for the calculation of the
                                          ///< transform. If no entry for the index exists, it defaults to true.

  RotationMode m_RotationMode; ///< defines the rotation mode Standard or Transposed, Standard is default

  mitk::DataNode::Pointer GetSplineDataNode(std::vector<mitk::TrackingTool::Pointer> vecEMToolData);

  void InputTrackingData(QWidget *parent, mitk::StandaloneDataStorage *dataStorage, mitk::BaseRenderer *renderer);

  SplineDataObjectVisualizationFilter();
  SplineDataObjectVisualizationFilter(mitk::NavigationToolStorage *m_toolStorage,
                                      mitk::BaseRenderer *renderer,
                                      mitk::StandaloneDataStorage *dataStorage);
  ~SplineDataObjectVisualizationFilter();

protected:
private:
};


#endif /* MITKSPLINEDATAOBJECTVISUALIZATIONFILTER_H_HEADER_INCLUDED_ */
