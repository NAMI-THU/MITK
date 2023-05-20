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
#include <ui_SplineVisualisationTPMeasurmentsControls.h>

// Blueberry
#include <berryISelectionService.h>
#include <berryIWorkbenchWindow.h>
#include <berryISelectionListener.h>

// Qt
#include <QMessageBox>
#include <QTimer>
#include <QPushButton>
// #include<Qt3DAnimation/>

// standard imports
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream> 
#include <algorithm>
#include <list>
#include <vector>
#include <ep/include/ITK-5.2/itksys/SystemTools.hxx>
#include <fstream>
#include <new.h>
#include <ctkServiceEvent.h>
#include <ctkServiceReference.h>

// MITK imports
// mitk image
#include <mitkImage.h>
// PointSet
#include <mitkCommon.h>
#include <mitkPointSet.h>
#include <mitkProperties.h>
// inheriting class...
#include <mitkRenderingManager.h>
#include <mitkPointSetVtkMapper3D.h>
#include <vtkMitkRectangleProp.h>
#include <mitkVtkPropRenderer.h>
#include "mitkGL.h"
#include <mitkVector.h>
#include <mitkIFileReader.h>
#include <mitkCone.h>
#include <mitkContourModel.h>
#include <mitkVirtualTrackingDevice.h>
#include <mitkNavigationData.h>
#include <mitkTrackingDeviceSource.h>
#include <mitkNavigationDataObjectVisualizationFilter.h>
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
#include <mitkNavigationToolStorage.h>
#include <mitkNavigationDataObjectVisualizationFilter.h>
#include <mitkNavigationDataRecorder.h>
#include <mitkNavigationDataToIGTLMessageFilter.h>
#include <mitkIGTLServer.h>
#include <mitkIGTLMessageProvider.h>
#include <mitkVtkPropRenderer.h>
#include <mitkNeedleProjectionFilter.h>
#include <mitkCameraVisualization.h>
#include <internal/QmitkMITKIGTTrackingToolboxViewWorker.h>
#include <internal/mitkSplineDataObjectVisualizationFilter.h>
#include <DataManagement/mitkTrackingDeviceTypeCollection.h>
#include <mitkPlanarFigure.h>
#include <mitkIRenderWindowPartListener.h>
#include <mitkPlaneGeometryData.h>
#include <mitkSplineVtkMapper3D.h>

// VTK imports 
#include <vtkTreeLayoutStrategy.h>
#include <vtkGraphLayout.h>
#include <vtkSplineFilter.h>
#include "vtkGraphAlgorithm.h" 
#include "vtkInfovisCoreModule.h"
#include <vtkGraphHierarchicalBundleEdges.h>
#include <vtkRandomGraphSource.h>
#include <vtkGraphLayoutView.h>
#include <vtkSplineWidget.h>
#include <vtkKochanekSpline.h>
#include <vtkCardinalSpline.h>
#include <vtkVolume16Reader.h>
#include <vtkTestUtilities.h>
#include <vtkImagePlaneWidget.h>
#include <vtkOutlineFilter.h>
#include <vtkParametricSpline.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkOpenGLPolyDataMapper.h>
#include <vtkPolyData.h>


  /*
  \brief SplineVisualisationTPMeasurments - The Spline Visualisation plug-in The Spline Visualisation Plugin is both a static and dynamic tracking mechanism of (EM) Sensors, to deliver a coherent continuous representation of vtk inherited spline methods 
  for path visualisation of possible endoscopic equipment while traveling through a patients abdomen. Several diffrent predefined options for targeting the correct region of interest, sensor count and visualisation method (2D and 3D) exist. 


  \sa QmitkAbstractView
  \sa itk::IRenderWindowPartListener
  \ingroup ${plugin_target}_internal
*/
class SplineDataObjectVisualizationFilter;

  class SplineVisualisationTPMeasurments
  : public QmitkAbstractView,
    public mitk::IRenderWindowPartListener
  {
  // this is needed for all Qt objects that should have a Qt meta-object
  // (everything that derives from QObject and wants to have signal/slots)
  Q_OBJECT

public:
      
  struct ReturnValues
  {
    mitk::DataNode::Pointer m_OutputDataNode;
    mitk::PointSet::Pointer m_ReferencePointSet;
  };

  /** @brief This timer updates the IGT pipline and also the logging filter if logging is activated.*/
  static const char *ID_ARRAY; // Signature unique identifier
  QTimer *m_TrackingRenderTimer; 
  QTimer *m_TrackingLoggingTimer;
  QTimer *m_TimeoutTimer;
  QTimer *m_PointSetTimer;
  bool m_logging;          ///> bool which is true if logging is running, false if not
  bool m_ShowHideToolAxis; ///> bool, which will be true, if the tool axis is visible during tracking
  int m_loggedFrames;      ///> stores the current number of logged frames if logging is on
  int m_Selectiontype;
  bool m_reconnect; 
  bool m_reExecute; // check if already executed otherwise 
  int m_fps = 60;                // or 30
  QString m_ToolStorageFilename; ///>stores the filename of the current tool storage
  QString m_AutoSaveFilename;    ///>a filename for auto saving tools if no m_ToolStorageFilename was given by the user
  QString QtempString;
  bool m_SimpleModeEnabled = false;
  bool m_tracking; // bool which is true if tracking is running, false if not tool visualization filter second filter of
                   // the IGT pipeline) 
  float m_TubeRadius; // 3D Tube radius for the 3d tube splatting
  int m_TubeSides; // 3d Tube Sides 
  int m_LineWidth; // Line Width of the Spline Visualisation
  bool m_Lighting; // boolean Lighting of the 3d ViewVisualisation
  int numUpdates;
  int m_splineresolution; // sets the resolution for cardinal and kochanek splines 
  bool m_initialise;
  unsigned int m_Toolcount;
  static const std::string VIEW_ID;
  QmitkAbstractView::Pointer qmitkabtractview;
  static mitk::VirtualTrackingDevice::Pointer tracker;
  Ui::SplineVisualisationTPMeasurmentsControls m_Controls; // Plug-In UI Controls 

  vtkSmartPointer<vtkFloatArray> m_SplineWeights;
  vtkSmartPointer<vtkPolyData> m_SplinePolyData;
  vtkSmartPointer<vtkUnsignedCharArray> m_SplineColors;
  vtkSmartPointer<vtkDataSet> m_SplineIdDataSet;

  QThread *m_WorkerThread;
  SplineDataObjectVisualizationFilter *m_SplineDataObjectVisualisationfilter;
  mitk::NavigationDataObjectVisualizationFilter::Pointer m_ToolVisualizationFilter; //> holds the IGT Tracker Tool data 

  mitk::NavigationToolStorage::Pointer m_ToolStorage;
  mitk::TrackingDeviceData m_TrackingDeviceData;
  mitk::DataNode::Pointer m_TrackingVolumeNode;
  mitk::BaseRenderer::Pointer renderer;
  mitk::IRenderWindowPart *iRenderWindowPart;
  QmitkNavigationDataSourceSelectionWidget *m_NaviDataSourceSelection;

  static vtkParametricSpline parametricSpline;
  static mitk::TrackingDeviceSource Source;
  static mitk::NavigationData fixedNavigationData;
  mitk::CameraVisualization::Pointer m_VirtualView; ///< filter to update 
  mitk::PointSet::Pointer m_SplineReferencePointSet; // all selected evaluated reference Points on the calculated spline
  mitk::NavigationData::Pointer m_PointSetRecordingNavigationData;
  mitk::NavigationData::Pointer m_NavigationData; ///< navigation data 
  mitk::NavigationData::Pointer m_NavigationDataLastUpdate; ///< this is the position of the tracker from the last call of update(); it is used to check the difference and decide if the visualization must be updated
  mitk::DataNode::Pointer m_SplineReferencePointsDataNode;
  mitk::SplineVtkMapper3D::Pointer m_SplineVtkMapper;


  /*
   *  \brief Constructor 
   */
  SplineVisualisationTPMeasurments();
  /*
  *   \brief Deconstructor
  */
  ~SplineVisualisationTPMeasurments();

  void InitialiseTimerSlot();


  void StoreUISettings();

  void LoadUISettings();

  virtual void CreateQtPartControl(QWidget *parent);

  virtual void SetFocus() override;

  void StopTrackingMechanism();

  void CombinedSplineMapperUpdate(mitk::DataNode::Pointer Referencepointsdatanode, bool spline);


  mitk::PointSet::Pointer GenerateSplinePoints(vtkParametricSpline *parametricspline, mitk::PointSet::Pointer Anchorpoints);

  void Combined3DTubeMapperUpdate(mitk::DataNode::Pointer datanode);

  virtual void OnSelectionChanged(berry::IWorkbenchPart::Pointer source,const QList<mitk::DataNode::Pointer> &nodes)
    override;

   void OnCurrentSelectionChanged(QmitkSingleNodeSelectionWidget::NodeList nodes);


  void OnTrackingVolumeChanged(QString qstr);

  void PrepareRTEMSensorTracking(mitk::BaseRenderer *renderer, QWidget *parent);

  void GlobalReinit();

  /*
  * \brief CSV Loading Functions
   */
  void StartReadingCSVFile();

  mitk::PointSet::Pointer StartReadPointSet();

  void StopReadPointSet();

  void WriteToCSVFile(mitk::PointSet::Pointer input);

 /*
 * \brief for spline Generation
 */
  void RenderWindowPartActivated(mitk::IRenderWindowPart *renderWindowPart);
  void RenderWindowPartDeactivated(mitk::IRenderWindowPart *renderWindowPart);
  void DeactivateActivateSpline(bool deactivate);

  void CommonSplineRenderFunction(mitk::BaseRenderer *renderer);

  void CommonTubeRenderFunction(mitk::BaseRenderer *renderer, vtkParametricSpline *spline);
  
  void CalculateParametricErrorMeasure(mitk::PointSet::Pointer groundtruth, mitk::PointSet::Pointer measuredvalues);

   vtkPoints *SplineVisualisationTPMeasurments::ConvertMITKIntoVTKPointset(mitk::PointSet::Pointer pointSet);

   QString SplineVisualisationTPMeasurments::VtkQStringTextBlock(mitk::PointSet::Pointer Anchorpoints,
                                                              mitk::PointSet::Pointer ReferenceSplinepoints);

  QString SearchForLogfiles();
  QString setPointSetText();
  virtual void ReadCSVPoints();

  void StopTimer();
  void SpOnFreezeUnfreezeDisplay(QWidget *parent, mitk::StandaloneDataStorage *dataStorage);

  mitk::PointSet::Pointer GenerateAdditionalAnchorpoints(mitk::PointSet::Pointer Anchorpoints);
  double getconvertedPixelSizeInMM(mitk::BaseRenderer *renderer, const mitk::Point3D &pos);

  double SplineVisualisationTPMeasurments::calculateEuclideanDistance(mitk::PointSet::Pointer groundtruth,
                                                                      mitk::PointSet::Pointer measuredvalues);
  mitk::Point3D SplineVisualisationTPMeasurments::calculateMSE(mitk::PointSet::Pointer groundtruth,
                                                               mitk::PointSet::Pointer measuredvalues);
  mitk::Point3D calculateRMSE(mitk::Point3D AVGMSE);

  double calculateJitter(mitk::PointSet::Pointer groundtruth, mitk::PointSet::Pointer measuredvalues);

  mitk::PointSet::Pointer kdTreeLocator(mitk::PointSet::Pointer groundtruth,
                                                                   mitk::PointSet::Pointer measuredvalues);
  double roundUp(double value);

  public slots:
    void UpdateTimerSlot();
    void setAnchorPointSelection(bool checked);
    void setReferencePointSetDistance(bool checked);
  
 
 protected:
  // PointSet
  static std::vector<double> TimeStamp_Tool0;
  static std::vector<double> Valid_Tool0;
  static std::vector<double> X_Tool0;
  static std::vector<double> Y_Tool0;
  static std::vector<double> Z_Tool0;
  static std::vector<double> QX_Tool0;
  static std::vector<double> QY_Tool0;
  static std::vector<double> QZ_Tool0;
  static std::vector<double> QR_Tool0;
  static std::vector<double> TimeStamp_Tool1;
  static std::vector<double> Valid_Tool1;
  static std::vector<double> X_Tool1;
  static std::vector<double> Y_Tool1;
  static std::vector<double> Z_Tool1;
  static std::vector<double> QX_Tool1;
  static std::vector<double> QY_Tool1;
  static std::vector<double> QZ_Tool1;
  static std::vector<double> QR_Tool1;
  static std::vector<double> TimeStamp_Tool2;
  static std::vector<double> Valid_Tool2;
  static std::vector<double> X_Tool2;
  static std::vector<double> Y_Tool2;
  static std::vector<double> Z_Tool2;
  static std::vector<double> QX_Tool2;
  static std::vector<double> QY_Tool2;
  static std::vector<double> QZ_Tool2;
  static std::vector<double> QR_Tool2;
  static std::vector<double> TimeStamp_Tool3;
  static std::vector<double> Valid_Tool3;
  static std::vector<double> X_Tool3;
  static std::vector<double> Y_Tool3;
  static std::vector<double> Z_Tool3;
  static std::vector<double> QX_Tool3;
  static std::vector<double> QY_Tool3;
  static std::vector<double> QZ_Tool3;
  static std::vector<double> QR_Tool3;
  static long couter_coordinates;
  mitk::TrackingDeviceData *m_Trackingdevicedata;
  mitk::StandaloneDataStorage::Pointer m_DataStorage;

  mitk::TimeGeometry::ConstPointer m_TimeGeometry; // This comes from which ever image is dropped, so not visible outside this class.
  QmitkMITKIGTTrackingToolboxViewWorker *m_Worker;
  

 private:
  ctkServiceReference m_DeviceTypeServiceReference;
  mitk::TrackingDeviceTypeCollection *m_DeviceTypeCollection;
  mitk::DataNode::Pointer m_ToolProjectionNode;
  };

#endif //  SplineVisualisationTPMeasurments_h
