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
#include <Rendering/mitkNavigationDataObjectVisualizationFilter.h>
#include "../../../org.mitk.gui.qt.igttracking/src/internal/QmitkMITKIGTTrackingToolboxView.h"


class SplineVisualisationTPMeasurments;

  /**
   * \brief Class that reads NavigationData from input and transfers the information to the geometry of the associated
   * BaseData
   *
   * Derived from NavigationDataToNavigationDataFilter and NavigationDataObjectVisualizationFilter ( public mitk::NavigationDataObjectVisualizationFilter)
   *
   * \ingroup IGT //MITKIGT_EXPORT

   */
class SplineDataObjectVisualizationFilter:  public mitk::NavigationDataToNavigationDataFilter
{

public:
  /** Defines the rotation modes of this tracking device which results in different representations
   *  of quaternions.
   *
   *  - Standard: normal representation, rawdata from the device is not changed (DEFAULT)
   *
   *  - Transposed: the rotation is stored transposed, which is (by mistake!) expected by some older MITK classes due
   *                to an ambigious method naming in VNL.
   *
   *  CAUTION: The rotation mode can only be changed for backward compatibility of old WRONG code.
   *           PLEASE DO NOT CHANGE THE ROTATION MODE UNLESS YOU ARE KNOWING EXACTLY WHAT YOU ARE DOING!
   *
   *  use SetRotationMode to change the mode.
   */
 
  bool m_resetRenderer;
  mitk::DataStorage *m_threeDView; // TODO Smart pointer umstellen ::POinter
  mitk::NavigationToolStorage *m_toolStorage;
  mitk::BaseRenderer *renderer;
  mitk::StandaloneDataStorage *dataStorage;
  mitk::TrackingDeviceType m_trackingDeviceType;
  mitk::Geometry3D *m_toolIconVisualization;
  SplineVisualisationTPMeasurments *splineTPMeasurements;

  vtkNew<vtkRenderWindow> vtkrenderWindow;
  vtkRenderer *vtkrenderer;

  mitk::VirtualTrackingDevice *Emtracker;

  mitk::DataNode *SplineDataNode;
  mitk::NavigationData *EmTool0, *EmTool1, *EmTool2, *EmTool3;
  mitk::TrackingDeviceSource *Emsource;

  QTimer *m_TrackingLoggingTimer;

  mitk::NavigationDataObjectVisualizationFilter::RepresentationVectorPointerMap m_RepresentationVectorMap;

  mitk::NavigationDataObjectVisualizationFilter::RotationMode m_RotationMode; ///< defines the rotation mode Standard or Transposed, Standard is default

  mitk::DataNode::Pointer GetSplineDataNode(std::vector<mitk::NavigationData::Pointer> vecEMToolData, int selectiontype);


  mitk::DataNode::Pointer ConvertVTK2DSplineRep(
  vtkSmartPointer<vtkPoints> vtkSpPoints,
  mitk::PointSet *splinePointSet, vtkSmartPointer<vtkCellArray> vcells,
  mitk::BaseRenderer *renderer);

   mitk::DataNode::Pointer ConvertVTK3DTubeRep(vtkSmartPointer<vtkPoints> vtkSpPoints,
                                                vtkSmartPointer<vtkCellArray> vcells,
                                                mitk::BaseRenderer *renderer);

  struct point
  {
    double x;
    double y;
    double z;
  };

  struct SplineReturnValues
  {
    mitk::DataNode::Pointer splineDataNode;
    mitk::PointSet::Pointer m_SplineReferencePointSet;
  };

 SplineDataObjectVisualizationFilter::SplineReturnValues InputTrackingData(
    QmitkNavigationDataSourceSelectionWidget *navidatasourceselection,
    mitk::StandaloneDataStorage *dataStorage,
    mitk::BaseRenderer *renderer,
    int currentSensoryIndex,
    int selectiontype);

   /**
   * \brief Constructor
   **/
  SplineDataObjectVisualizationFilter(mitk::NavigationToolStorage *m_toolStorage,
                                      mitk::BaseRenderer *renderer,
                                      mitk::StandaloneDataStorage *dataStorage);
  /**
   * \brief Destructor
   **/
  ~SplineDataObjectVisualizationFilter() override;

  mitk::BaseData::Pointer GetRepresentationObject(unsigned int idx) const;

  void SetRepresentationObject(unsigned int idx, mitk::BaseData::Pointer data);

  void SetRepresentationObjects(unsigned int idx, const std::vector<mitk::BaseData::Pointer> &data);


protected:
  typedef std::map<itk::ProcessObject::DataObjectPointerArraySizeType, bool> BooleanInputMap;
  typedef std::map<unsigned int, mitk::AffineTransform3D::Pointer> OffsetPointerMap;

 
};


#endif /* MITKSPLINEDATAOBJECTVISUALIZATIONFILTER_H_HEADER_INCLUDED_ */
