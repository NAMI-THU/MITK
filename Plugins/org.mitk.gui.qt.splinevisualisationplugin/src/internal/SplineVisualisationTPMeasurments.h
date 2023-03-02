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
#ifndef SplineVisualisationTPMeasurments_h
#define SplineVisualisationTPMeasurments_h


#include <QmitkAbstractView.h>
#include "SplineOptimisationCalc.h"

// Blueberry
#include <berryISelectionService.h>
#include <berryIWorkbenchWindow.h>
#include <berryISelectionListener.h>

// Qmitk
#include "SplineVisualisationTPMeasurments.h"

// Qt
#include <QMessageBox>
#include <QTimer>
#include <QPushButton>
// #include<Qt3DAnimation/>
// mitk image
#include <mitkImage.h>
// PointSet
#include <mitkPointSet.h>
#include <mitkProperties.h>

// 3d Spline Mapper

// see https://docs.mitk.org/2016.11/LegacyGLModule.html
//#include <vtkMitkOpenGLVolumeTextureMapper3D.h>
//#include "mitkSplineVtkMapper3D.h"
//#include <mitkContourMapper2D.h>
// #include <mitkContourVtkMapper3D.h>
// #include <mitkBSplineRegistration.h>
//#include <mitkContourTool.h>

// (as of 2015_05) ExtrudedContour is deprecated. It will be removed in the next release.
// #include <mitkExtrudedContour.h>


// inheriting class...
#include <mitkRenderingManager.h>
#include <mitkPointSetVtkMapper3D.h>
#include <vtkMitkRectangleProp.h>
#include <mitkVtkPropRenderer.h>
#include "mitkGL.h"
#include <mitkVector.h>
#include <vector>
#include <mitkIFileReader.h>
#include <mitkCone.h>
#include <mitkContourModel.h>
#include <mitkVirtualTrackingDevice.h>
#include <mitkNavigationData.h>
#include <mitkTrackingDeviceSource.h>
#include <mitkNavigationDataObjectVisualizationFilter.h>

// standard imports
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream> //for std::stringstream
#include <algorithm>
#include <list>
#include <ep/include/ITK-5.2/itksys/SystemTools.hxx>
#include <fstream>
#include <new.h>
// MITK and VTK imports

#include <mitkAnnotation.h>
#include <mitkTrackingTool.h>
#include <mitkStandaloneDataStorage.h>
#include <mitkDataNode.h>
#include <mitkRenderWindow.h>
#include <mitkVtkAnnotation3D.h>
#include <mitkTextAnnotation3D.h>
#include <mitkManualPlacementAnnotationRenderer.h>
#include <mitkBoundingObjectGroup.h>
#include <QmitkAbstractView.h>

#include <mitkVtkPropRenderer.h>

#include <vtkTreeLayoutStrategy.h> //"vtkTreeLayoutStrategy.h"
#include <vtkGraphLayout.h>
#include <vtkSplineFilter.h>
#include "vtkGraphAlgorithm.h" // vtkGraphAlgorithm.h" // ../ep/src/VTK/Common/ExecutionModel/vtkGraphAlgorithm.h
#include "vtkInfovisCoreModule.h"
#include <vtkGraphHierarchicalBundleEdges.h>
#include <vtkRandomGraphSource.h>
#include <vtkGraphLayoutView.h>
#include <vtkSplineWidget.h>
#include <vtkKochanekSpline.h>
#include <vtkVolume16Reader.h>
#include <vtkTestUtilities.h>
#include <vtkImagePlaneWidget.h>
#include <vtkOutlineFilter.h>
#include <vtkParametricSpline.h>
#include <vtkRenderWindowInteractor.h>
#include <ui_SplineVisualisationTPMeasurmentsControls.h>
#include <mitkIRenderWindowPartListener.h>

/**
  \brief SplineVisualisationTPMeasurments

  \warning  This class is not yet documented. Use "git blame" and ask the author to provide basic documentation.

  \sa QmitkAbstractView
  \ingroup ${plugin_target}_internal
*/
class vtkTreeLayoutStrategy;


class SplineVisualisationTPMeasurments : public QmitkAbstractView, public mitk::IRenderWindowPartListener
  {
  // this is needed for all Qt objects that should have a Qt meta-object
  // (everything that derives from QObject and wants to have signal/slots)
  Q_OBJECT

public:
  static const std::string VIEW_ID;
  QTimer *timer;
  QmitkAbstractView *qmitkabtractview;
  static mitk::PointSet::Pointer pointset_xyz;
  static mitk::DataNode::Pointer datanode_xyz;
  static mitk::StandaloneDataStorage::Pointer dataStorage;
  static mitk::VirtualTrackingDevice::Pointer tracker;
  static mitk::NavigationDataObjectVisualizationFilter::Pointer visualizer;
  static vtkKochanekSpline *xspline;
  static vtkKochanekSpline *yspline;
  static vtkKochanekSpline *zspline;
  static vtkTreeLayoutStrategy treeStrategy;
  static vtkParametricSpline para;
  vtkGraphLayout *treeLayout;
  vtkVolume16Reader *v16;

  struct point
  {
    double x;
    double y;
    double z;
  };

  static mitk::TrackingDeviceSource source;
  static mitk::NavigationData fixedNavigationData;

  Ui::SplineVisualisationTPMeasurmentsControls m_Controls; 

  virtual void CreateQtPartControl(QWidget *parent) override;

  virtual void SetFocus() override;

  SplineVisualisationTPMeasurments();
  virtual ~SplineVisualisationTPMeasurments();

  /// \brief called by QmitkFunctionality when DataManager's selection has changed
  virtual void OnSelectionChanged(berry::IWorkbenchPart::Pointer source,
                                  const QList<mitk::DataNode::Pointer> &nodes) override;

  /// \brief Called when the user clicks the GUI button
  void StartReadingPoints();
  void StopReadPointSet();
  // for spline Generation
  void RenderWindowPartDeactivated(mitk::IRenderWindowPart *renderWindowPart);
  void SetVtkSplineGraphEdgesExampleVisual();
  void QmitkSplineGenerator();
  list<mitk::Vector3D> InputMitkVector3DConversion();
  std::vector<point> GetCSVImportData();

  void PracticePoints();
  void RenderWindowPartActivated(mitk::IRenderWindowPart *renderWindowPart);
  void StartReadPointSet();
  void LogsToOutputWindow();
  std::string GetStringElementFromList(list<std::string> ElementList, int idx);
  // mitk::Vector3D GetVectorFromList(list<mitk::Vector3D> vectorlist, int idx);
  std::vector<std::string> SearchForLogfiles();
  virtual void ReadCSVPoints();

protected:
  // PointSet
  static std::vector<double> TimeStamp;
  static std::vector<double> Valid_Tool0;
  static std::vector<double> X_Tool0;
  static std::vector<double> Y_Tool0;
  static std::vector<double> Z_Tool0;
  static std::vector<double> QX_Tool0;
  static std::vector<double> QY_Tool0;
  static std::vector<double> QZ_Tool0;
  static std::vector<double> QR_Tool0;
  static std::vector<double> Valid_Tool1;
  static std::vector<double> X_Tool1;
  static std::vector<double> Y_Tool1;
  static std::vector<double> Z_Tool1;
  static std::vector<double> QX_Tool1;
  static std::vector<double> QY_Tool1;
  static std::vector<double> QZ_Tool1;
  static std::vector<double> QR_Tool1;
  static std::vector<double> Valid_Tool2;
  static std::vector<double> X_Tool2;
  static std::vector<double> Y_Tool2;
  static std::vector<double> Z_Tool2;
  static std::vector<double> QX_Tool2;
  static std::vector<double> QY_Tool2;
  static std::vector<double> QZ_Tool2;
  static std::vector<double> QR_Tool2;
  static long couter_coordinates;
};


#endif  SplineVisualisationTPMeasurments_h
