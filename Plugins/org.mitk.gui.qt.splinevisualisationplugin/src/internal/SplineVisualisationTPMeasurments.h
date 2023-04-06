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
#include <mitkCommon.h>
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
#include <sstream> 
#include <algorithm>
#include <list>
#include <ep/include/ITK-5.2/itksys/SystemTools.hxx>
#include <fstream>
#include <new.h>
#include <ctkServiceEvent.h>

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
#include <mitkNavigationToolStorage.h>
#include <mitkNavigationDataObjectVisualizationFilter.h>
#include <mitkNavigationDataRecorder.h>
#include <mitkNavigationDataToIGTLMessageFilter.h>
#include <mitkIGTLServer.h>
#include <mitkIGTLMessageProvider.h>
#include <mitkVtkPropRenderer.h>
#include <mitkNeedleProjectionFilter.h>
#include <mitkCameraVisualization.h>

#include <vtkTreeLayoutStrategy.h>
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
#include <ctkServiceReference.h>
#include <mitkPlaneGeometryData.h>
#include <vtkOpenGLPolyDataMapper.h>
#include <mitkPlanarFigure.h>
#include <vtkPolyData.h>
#include <internal/QmitkMITKIGTTrackingToolboxViewWorker.h>
#include <internal/mitkSplineDataObjectVisualizationFilter.h>
#include <DataManagement/mitkTrackingDeviceTypeCollection.h>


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

  // typedef SplineVisualisationTPMeasurments::Pointer splineTPMeasurements;

  static const std::string VIEW_ID;
  QTimer *m_PointSetTimer;
  QmitkAbstractView *qmitkabtractview;
  static mitk::VirtualTrackingDevice::Pointer tracker;
  static vtkKochanekSpline *xspline;
  static vtkKochanekSpline *yspline;
  static vtkKochanekSpline *zspline;
  static vtkTreeLayoutStrategy treeStrategy;
  static vtkParametricSpline para;
  vtkGraphLayout *treeLayout;
  vtkVolume16Reader *v16;
  static mitk::TrackingDeviceSource source;
  static mitk::NavigationData fixedNavigationData;
  Ui::SplineVisualisationTPMeasurmentsControls m_Controls;
  mitk::BaseRenderer *renderer;
  // RL IGT Measurement Attributes  
  bool m_SplineVis;
  mitk::CameraVisualization::Pointer m_VirtualView; ///< filter to update 
  mitk::PointSet::Pointer m_SplinePointSet;
  mitk::PointSet::Pointer m_SplineReferencePointSet;
  mitk::NavigationData::Pointer m_PointSetRecordingNavigationData;
  mitk::NavigationData::Pointer m_NavigationData; ///< navigation data 
  mitk::NavigationData::Pointer m_NavigationDataLastUpdate; ///< this is the position of the tracker from the last call of update(); it is used to check the difference and decide if the visualization must be updated
  mitk::DataNode::Pointer m_SplineReferencePointsDataNode;
  unsigned int m_Toolcount;
  SplineVisualisationTPMeasurments();
  ~SplineVisualisationTPMeasurments();


  struct point
  {
    double x;
    double y;
    double z;
  };


  // Structure to hold metadata of a TrackVis file
  struct TrackVis_header
  {
    char id_string[6];
    short int dim[3];
    float voxel_size[3];
    float origin[3];
    short int n_scalars;
    char scalar_name[10][20];
    short int n_properties;
    char property_name[10][20];
    float vox_to_ras[4][4];
    char reserved[444];
    char voxel_order[4];
    char pad2[4];
    float image_orientation_patient[6];
    char pad1[2];
    unsigned char invert_x;
    unsigned char invert_y;
    unsigned char invert_z;
    unsigned char swap_xy;
    unsigned char swap_yz;
    unsigned char swap_zx;
    int n_count;
    int version;
    int hdr_size;
  };


  /** @brief This timer updates the IGT pipline and also the logging filter if logging is activated.*/
  static const char *ID_ARRAY;
  QTimer *m_TrackingRenderTimer;
  QTimer *m_TrackingLoggingTimer;
  QTimer *m_TimeoutTimer;
  bool threeDVis;
  bool m_connected;                                     ///> bool that is true when a tracking device is connected
  bool m_logging;                                       ///> bool which is true if logging is running, false if not
  bool m_ShowHideToolAxis;       ///> bool, which will be true, if the tool axis is visible during tracking
  int m_loggedFrames;            ///> stores the current number of logged frames if logging is on
  QString m_ToolStorageFilename; ///>stores the filename of the current tool storage
  QString m_AutoSaveFilename;    ///>a filename for auto saving tools if no m_ToolStorageFilename was given by the user
  bool m_SimpleModeEnabled = false;
  float m_TubeRadius;
  int m_TubeSides;
  int m_LineWidth;
  bool m_Lighting;
  int numUpdates;
  vtkSmartPointer<vtkFloatArray> m_SplineWeights;
  vtkSmartPointer<vtkPolyData> m_SplinePolyData;
  vtkSmartPointer<vtkUnsignedCharArray> m_SplineColors;
  vtkSmartPointer<vtkDataSet> m_SplineIdDataSet;
  TrackVis_header m_TrackVisHeader;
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

   class LocalStorage3D : public mitk::Mapper::BaseLocalStorage
  {
  public:
    vtkSmartPointer<vtkActor> m_SplineActor;
    vtkSmartPointer<vtkOpenGLPolyDataMapper> m_SplineMapper;
    vtkSmartPointer<vtkPropAssembly> m_SplineAssembly;
    itk::TimeStamp m_LastUpdateTime;
    LocalStorage3D();
    ~LocalStorage3D() override {}
  };

   class SplineBundle : public mitk::BaseData
  {
  public:
    TrackVis_header m_TrackVisHeader;
    vtkSmartPointer<vtkFloatArray> m_SplineWeights;
    vtkSmartPointer<vtkPolyData> m_SplinePolyData;
    SplineBundle(vtkPolyData *splinePolyData);
  };

  mitk::LocalStorageHandler<LocalStorage3D> m_LocalStorageHandler;
  LocalStorage3D *localStorage;
  bool m_tracking; ///> bool which is true if tracking is running, false if not tool visualization filtersecond filter of the IGT pipeline) 

  void StoreUISettings();

  void LoadUISettings();

  virtual void CreateQtPartControl(QWidget *parent);

  virtual void SetFocus() override;

  /// \brief called by QmitkFunctionality when DataManager's selection has changed
  virtual void OnSelectionChanged(berry::IWorkbenchPart::Pointer source, const QList<mitk::DataNode::Pointer> &nodes) override;
  void OnTrackingVolumeChanged(QString qstr);
  void IGTMeasurementRLEMSensor3DSpline(mitk::BaseRenderer *renderer, QWidget *parent);
  void GlobalReinit();
  /// \brief Called when the user clicks the GUI button
  void StartReadingPoints();
  void StartReadPointSet();
  void StopReadPointSet();
  // for spline Generation
  void RenderWindowPartActivated(mitk::IRenderWindowPart *renderWindowPart);
  void RenderWindowPartDeactivated(mitk::IRenderWindowPart *renderWindowPart);
  void DeactivateActivateSpline(bool deactivate);
  vector<mitk::Vector3D> InputMitkVector3DConversion();
  std::vector<point> GetCSVImportData();
  void MainSplineGenerationFunction(mitk::BaseRenderer *renderer, bool csvImport, bool threeDVis);

  void ObjectBasedGeometricErrorMeasure(vtkPoints *vtkSpPoints,
                                        vtkParametricSpline *parametricspline,
                                        vtkPolyData *polyData);

  void StopTrackingMechanism();
  void SetSplinePolyData(vtkSmartPointer<vtkPolyData> fiberPD, bool updateGeometry);
  void SetSplineWeights(float newWeight);
  void GenerateArrayIds();
  void LogsToOutputWindow();
  std::string GetStringElementFromList(list<std::string> ElementList, int idx);
  QString SearchForLogfiles();
  virtual void ReadCSVPoints();

 void UpdateTimer(bool stop,
                   QWidget *parent,
                   mitk::BaseRenderer *renderer,
                   mitk::StandaloneDataStorage *dataStorage,
                   mitk::NavigationToolStorage::Pointer m_toolstorage);
  void SpOnFreezeUnfreezeTracking(QWidget *parent, mitk::StandaloneDataStorage *dataStorage);

 public slots:
    void TimerSlot();
 
 
  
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
