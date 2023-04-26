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
#include <vtkVolume16Reader.h>
#include <vtkTestUtilities.h>
#include <vtkImagePlaneWidget.h>
#include <vtkOutlineFilter.h>
#include <vtkParametricSpline.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkOpenGLPolyDataMapper.h>
#include <vtkPolyData.h>


  /*
  \brief SplineVisualisationTPMeasurments

  \warning  This class is not yet documented. Use "git blame" and ask the author to provide basic documentation.

  \sa QmitkAbstractView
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

      struct point
  {
    double x;
    double y;
    double z;
  };

      
  /** @brief This timer updates the IGT pipline and also the logging filter if logging is activated.*/
  static const char *ID_ARRAY;
  QTimer *m_TrackingRenderTimer;
  QTimer *m_TrackingLoggingTimer;
  QTimer *m_TimeoutTimer;
  bool m_logging;          ///> bool which is true if logging is running, false if not
  bool m_ShowHideToolAxis; ///> bool, which will be true, if the tool axis is visible during tracking
  int m_loggedFrames;      ///> stores the current number of logged frames if logging is on
  bool m_reconnect;
  int m_fps = 60;                // or 30
  QString m_ToolStorageFilename; ///>stores the filename of the current tool storage
  QString m_AutoSaveFilename;    ///>a filename for auto saving tools if no m_ToolStorageFilename was given by the user
  bool m_SimpleModeEnabled = false;
  bool m_tracking; // bool which is true if tracking is running, false if not tool visualization filter second filter of
                   // the IGT pipeline) 
  float m_TubeRadius;
  int m_TubeSides;
  int m_LineWidth;
  bool m_Lighting;
  int numUpdates;
  bool m_initialise;
  unsigned int m_Toolcount;
  static const std::string VIEW_ID;

  vtkSmartPointer<vtkFloatArray> m_SplineWeights;
  vtkSmartPointer<vtkPolyData> m_SplinePolyData;
  vtkSmartPointer<vtkUnsignedCharArray> m_SplineColors;
  vtkSmartPointer<vtkDataSet> m_SplineIdDataSet;

  itk::TimeStamp m_UpdateTime2D;
  itk::TimeStamp m_UpdateTime3D;
  mitk::BaseGeometry *geometry;
  QThread *m_WorkerThread;
  SplineDataObjectVisualizationFilter *m_splineDataObjectVisualisationfilter;
  mitk::NavigationDataObjectVisualizationFilter::Pointer m_ToolVisualizationFilter; ///> holds the
  mitk::NavigationToolStorage::Pointer m_toolStorage;
  mitk::TrackingDeviceData m_TrackingDeviceData;
  mitk::DataNode::Pointer m_TrackingVolumeNode;
  mitk::DataStorage *tempDataStorage;
  QmitkNavigationDataSourceSelectionWidget *m_NaviDataSourceSelection;

  QTimer *m_PointSetTimer;
  QmitkAbstractView *qmitkabtractview;
  static mitk::VirtualTrackingDevice::Pointer tracker;
  mitk::PointSet::Pointer m_RefPoints;
  QString QtempString;

  static vtkTreeLayoutStrategy treeStrategy;
  static vtkParametricSpline para;
  vtkGraphLayout *treeLayout;
  vtkVolume16Reader *v16;
  static mitk::TrackingDeviceSource source;
  static mitk::NavigationData fixedNavigationData;
  Ui::SplineVisualisationTPMeasurmentsControls m_Controls;
  mitk::BaseRenderer *renderer;
  mitk::CameraVisualization::Pointer m_VirtualView; ///< filter to update 
  mitk::PointSet::Pointer m_SplinePointSet;
  mitk::PointSet::Pointer m_SplineReferencePointSet;
  mitk::NavigationData::Pointer m_PointSetRecordingNavigationData;
  mitk::NavigationData::Pointer m_NavigationData; ///< navigation data 
  mitk::NavigationData::Pointer m_NavigationDataLastUpdate; ///< this is the position of the tracker from the last call of update(); it is used to check the difference and decide if the visualization must be updated
  mitk::DataNode::Pointer m_SplineReferencePointsDataNode;


  SplineVisualisationTPMeasurments();
  ~SplineVisualisationTPMeasurments();

  void InitialiseTimerSlot();

  void UpdateMethod3D();


  void StoreUISettings();

  void LoadUISettings();

  virtual void CreateQtPartControl(QWidget *parent);

  virtual void SetFocus() override;

  void StopTrackingMechanism();

  mitk::PointSet::Pointer SplineVisualisationTPMeasurments::generateSplinePoints(mitk::PointSet::Pointer Anchorpoints);

  virtual void OnSelectionChanged(berry::IWorkbenchPart::Pointer source,const QList<mitk::DataNode::Pointer> &nodes)
    override;

   void OnCurrentSelectionChanged(QmitkSingleNodeSelectionWidget::NodeList /*nodes*/);


  void OnTrackingVolumeChanged(QString qstr);

  void IGTMeasurementRLEMSensor3DSpline(mitk::BaseRenderer *renderer, QWidget *parent);

  void GlobalReinit();

  /*
  * \brief CSV Loading Functions
   */
  void StartReadingCSVFile();

  void StartReadPointSet();

  void StopReadPointSet();

 /*
 * \brief for spline Generation
 */
  void RenderWindowPartActivated(mitk::IRenderWindowPart *renderWindowPart);
  void RenderWindowPartDeactivated(mitk::IRenderWindowPart *renderWindowPart);
  void DeactivateActivateSpline(bool deactivate);
  std::vector<point> GetCSVImportData();
  void CommonSplineRenderFunction(mitk::BaseRenderer *renderer, bool csvImport);

  void ParametricObjectBasedGeometricErrorMeasure(vtkPoints *vtkSpPoints,
                                        vtkParametricSpline *parametricspline,
                                        vtkPolyData *polyData);

  void StartSplineGenerationUpdate();

vtkPoints* SplineVisualisationTPMeasurments::convertMITKintoVTKPointset(mitk::PointSet::Pointer pointSet);

QString SplineVisualisationTPMeasurments::vtkQStringTextBlock(mitk::PointSet::Pointer Anchorpoints,
                                                              mitk::PointSet::Pointer ReferenceSplinepoints);

  void GenerateArrayIds();
  void LogsToOutputWindow();
  QString SearchForLogfiles();
 virtual void ReadCSVPoints();

 void StopTimer();
  void SpOnFreezeUnfreezeDisplay(QWidget *parent, mitk::StandaloneDataStorage *dataStorage);

 public slots:
    void UpdateTimerSlot();
 
  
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
