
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

// Blueberry
#include <berryISelectionListener.h>
#include <berryISelectionService.h>
#include <berryIWorkbenchWindow.h>
#include <internal/berryTemporaryObjectManager.h>

// Qmitk
#include "SplineVisualisationPlugin.h"
#include "org_mitk_gui_qt_splinevisualisationplugin_Activator.h"
#include <errno.h>
#include <filesystem>
#include <internal/mitkSplineDataObjectVisualizationFilter.h>
#include "ui_SplineVisualisationPluginControls.h"
#include <map>
#include <sys/types.h>
#include <tchar.h>
#include <vector>

// Qt
#include <QFileDialog>
#include <QMessageBox>
#include <QPushButton>
#include <QSettings>
#include <QTimer>
#include <QWidget.h>
#include <qthread.h>

// mitk image
#include <mitkImage.h>
// PointSet
#include <mitkPointSet.h>
#include <mitkProperties.h>

// inheriting MITK classes...
#include <QmitkRenderWindow.h>
#include <QmitkSliceWidget.h>
#include <mitkContourModel.h>
#include <mitkGL.h>
#include <mitkGeometry3D.h>
#include <mitkIFileReader.h>
#include <mitkNavigationData.h>
#include <mitkNavigationDataObjectVisualizationFilter.h>
#include <mitkPlanarFigure.h>
#include <mitkPointSet.h>
#include <mitkPointSetVtkMapper3D.h>
#include <mitkRenderingManager.h>
#include <mitkTrackingDeviceSource.h>
#include <mitkVector.h>
#include <mitkVirtualTrackingDevice.h>
#include <vtkMitkRectangleProp.h>

// standard imports
#include <algorithm>
#include <boost/timer/progress_display.hpp>
#include <chrono>
#include <ctkServiceEvent.h>
#include <dirent_win32.h>
#include <fstream>
#include <iostream>
#include <list>
#include <new.h>
#include <sstream>
#include <string>
#include <vector>

// MITK imports
#include "QmitkStdMultiWidget.h"
#include "mitkCircularProfileTubeElement.h"
#include "mitkTubeGraph.h"
#include "mitkVtkMapper3D.h"
#include <../../../org.mitk.gui.qt.igttracking/src/internal/QmitkMITKIGTTrackingToolboxView.h>
#include <MitkTubeGraphExports.h>
#include <QInputDialog>
#include <QmitkAbstractView.h>
#include <QmitkSliceNavigationListener.h>
#include <internal/QmitkMITKIGTTrackingToolboxViewWorker.h>
#include <mitkAnnotation.h>
#include <mitkBaseRenderer.h>
#include <mitkBoundingObjectGroup.h>
#include <mitkClippingProperty.h>
#include <mitkDataInteractor.h>
#include <mitkDataNode.h>
#include <mitkDispatcher.h>
#include <mitkGradientBackground.h>
#include <mitkIGTException.h>
#include <mitkIOUtil.h>
#include <mitkIRenderWindowPart.h>
#include <mitkLocalStorageHandler.h>
#include <mitkLog.h>
#include <mitkManualPlacementAnnotationRenderer.h>
#include <mitkNavigationDataToNavigationDataFilter.h>
#include <mitkNavigationToolStorageDeserializer.h>
#include <mitkNeedleProjectionFilter.h>
#include <mitkNodePredicateAnd.h>
#include <mitkNodePredicateDataType.h>
#include <mitkNodePredicateNot.h>
#include <mitkNodePredicateOr.h>
#include <mitkNodePredicateProperty.h>
#include <mitkPlaneGeometryData.h>
#include <mitkRenderWindow.h>
#include <mitkRenderWindowBase.h>
#include <mitkStandaloneDataStorage.h>
#include <mitkTextAnnotation3D.h>
#include <mitkTrackingTool.h>
#include <mitkTrackingVolumeGenerator.h>
#include <mitkTubeGraphVtkMapper3D.h>
#include <mitkVectorProperty.h>
#include <mitkVtkAnnotation3D.h>
#include <mitkVtkLoggingAdapter.h>
#include <mitkVtkMapper.h>
#include <mitkVtkPropRenderer.h>
#include <mitkTubeGraphDataInteractor.h>

//  VTK imports
#include "vtkAttributesErrorMetric.h"
#include "vtkGarbageCollector.h"
#include "vtkGeometricErrorMetric.h"
#include <mitkCameraVisualization.h>
#include <mitkRotationOperation.h>
#include <mitkSurfaceVtkMapper3D.h>
#include <mitkVtkLayerController.h>
#include <vtkCamera.h>
#include <vtkCardinalSpline.h>
#include <vtkCellArray.h>
#include <vtkCleanPolyData.h>
#include <vtkColor.h>
#include <vtkContourFilter.h>
#include <vtkDataReader.h>
#include <vtkDepthSortPolyData.h>
#include <vtkDoubleArray.h>
#include <vtkFloatArray.h>
#include <vtkGenericDataSet.h>
#include <vtkGenericSubdivisionErrorMetric.h>
#include <vtkGlyph3DMapper.h>
#include <vtkGraphAlgorithm.h>
#include <vtkGraphHierarchicalBundleEdges.h>
#include <vtkGraphLayout.h>
#include <vtkGraphLayoutView.h>
#include <vtkIdFilter.h>
#include <vtkImagePlaneWidget.h>
#include <vtkInfovisCoreModule.h>
#include <vtkInteractorStyleImage.h>
#include <vtkKdTreePointLocator.h>
#include <vtkKochanekSpline.h>
#include <vtkLookupTable.h>
#include <vtkMath.h>
#include <vtkMitkRenderProp.h>
#include <vtkNamedColors.h>
#include <vtkNew.h>
#include <vtkOpenGLHelper.h>
#include <vtkOpenGLPolyDataMapper.h>
#include <vtkOpenGLRenderWindow.h>
#include <vtkOutlineFilter.h>
#include <vtkParametricFunctionSource.h>
#include <vtkParametricSpline.h>
#include <vtkPlane.h>
#include <vtkPointData.h>
#include <vtkPolyData.h>
#include <vtkPolyDataMapper.h>
#include <vtkPolyLine.h>
#include <vtkPropAssembly.h>
#include <vtkProperty.h>
#include <vtkQuadricDecimation.h>
#include <vtkRandomGraphSource.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkRenderer.h>
#include <vtkRibbonFilter.h>
#include <vtkShaderProgram.h>
#include <vtkSmartPointer.h>
#include <vtkSphereSource.h>
#include <vtkSplineFilter.h>
#include <vtkSplineRepresentation.h>
#include <vtkSplineWidget.h>
#include <vtkSplineWidget2.h>
#include <vtkTestUtilities.h>
#include <vtkTextActor.h>
#include <vtkTextProperty.h>
#include <vtkTreeLayoutStrategy.h>
#include <vtkTubeFilter.h>
#include <vtkTupleInterpolator.h>
#include <vtkVolume16Reader.h>
#include <vtkWin32RenderWindowInteractor.h>
#include <vtkImageBSplineCoefficients.h>
#include <vtkSCurveSpline.h>


#define vtkSPtr vtkSmartPointer
#define vtkSPtrNew(Var, Type) vtkSPtr<Type> Var = vtkSPtr<Type>::New();

using std::cerr;
using std::cout;
using std::endl;
using std::ifstream;
using std::string;
using std::vector;
using std::chrono::duration;
using std::chrono::duration_cast;
using std::chrono::high_resolution_clock;
using std::chrono::milliseconds;

const std::string SplineVisualisationPlugin::VIEW_ID = "org.mitk.views.splinevisualisationplugin";

// Specifc Spline Parametric Range Values
double u[3];
double Pt[3];
double lastPt[3];
double Du[9];
// generate Spline member variables
mitk::PointSet::Pointer tempReferencePoints;
int referencePointCounter;
bool m_debug;
// double step = .025; // changes the paramteric coordinate step for the evaluation distance between points
// .005 = 200  |  .05 = 20 | .025 = 40
std::pair<double, int> step0{.05, 20};
std::pair<double, int> step1{.025, 40};
std::pair<double, int> step2{.005, 200};
std::pair<double, int> step3{.0025, 400};

std::vector<double> SplineVisualisationPlugin::TimeStamp_Tool0(82);
std::vector<double> SplineVisualisationPlugin::Valid_Tool0(82);
std::vector<double> SplineVisualisationPlugin::X_Tool0(82);
std::vector<double> SplineVisualisationPlugin::Y_Tool0(82);
std::vector<double> SplineVisualisationPlugin::Z_Tool0(82);
std::vector<double> SplineVisualisationPlugin::QX_Tool0(82);
std::vector<double> SplineVisualisationPlugin::QY_Tool0(82);
std::vector<double> SplineVisualisationPlugin::QZ_Tool0(82);
std::vector<double> SplineVisualisationPlugin::QR_Tool0(82);
std::vector<double> SplineVisualisationPlugin::TimeStamp_Tool1(82);
std::vector<double> SplineVisualisationPlugin::Valid_Tool1(82);
std::vector<double> SplineVisualisationPlugin::X_Tool1(82);
std::vector<double> SplineVisualisationPlugin::Y_Tool1(82);
std::vector<double> SplineVisualisationPlugin::Z_Tool1(82);
std::vector<double> SplineVisualisationPlugin::QX_Tool1(82);
std::vector<double> SplineVisualisationPlugin::QY_Tool1(82);
std::vector<double> SplineVisualisationPlugin::QZ_Tool1(82);
std::vector<double> SplineVisualisationPlugin::QR_Tool1(82);
std::vector<double> SplineVisualisationPlugin::TimeStamp_Tool2(82);
std::vector<double> SplineVisualisationPlugin::Valid_Tool2(82);
std::vector<double> SplineVisualisationPlugin::X_Tool2(82);
std::vector<double> SplineVisualisationPlugin::Y_Tool2(82);
std::vector<double> SplineVisualisationPlugin::Z_Tool2(82);
std::vector<double> SplineVisualisationPlugin::QX_Tool2(82);
std::vector<double> SplineVisualisationPlugin::QY_Tool2(82);
std::vector<double> SplineVisualisationPlugin::QZ_Tool2(82);
std::vector<double> SplineVisualisationPlugin::QR_Tool2(82);
long SplineVisualisationPlugin::couter_coordinates = 0;

// See for Reference: https://examples.vtk.org/site/Cxx/Math/LeastSquares/
namespace
{
  /* allocate memory for an nrow x ncol matrix */
  template <class TReal>
  TReal **create_matrix(long nrow, long ncol)
  {
    typedef TReal *TRealPointer;
    TReal **m = new TRealPointer[nrow];

    TReal *block = (TReal *)calloc(nrow * ncol, sizeof(TReal));
    m[0] = block;
    for (int row = 1; row < nrow; ++row)
    {
      m[row] = &block[row * ncol];
    }
    return m;
  }

  /* free a TReal matrix allocated with matrix() */
  template <class TReal>
  void dealocate_matrix(TReal **m)
  {
    free(m[0]);
    delete[] m;
  }
} // namespace



SplineVisualisationPlugin::SplineVisualisationPlugin()
  : QmitkAbstractView(),
    m_Controls(),
    m_DeviceTypeCollection(nullptr),
    m_ToolProjectionNode(nullptr),
    m_Trackingdevicedata(),
    m_Worker(),
    m_DataStorage(),
    m_SplineVtkMapper(),
    multiWidget()
{
  m_WorkerThread = new QThread();
  m_TrackingLoggingTimer = new QTimer();
  m_TimeoutTimer = new QTimer();
  m_reconnect = true;
  numUpdates = 0;
  referencePointCounter = 0;
  m_initialise = true;
  m_reExecute = false;
  QtempString = "";
  m_SplineReferencePointSet = mitk::PointSet::New();
  m_DataStorage = mitk::StandaloneDataStorage::New();
  tempReferencePoints = mitk::PointSet::New();
  m_splineresolution = 1000;
  this->m_PointSetTimer = new QTimer(this);
  this->m_TrackingRenderTimer = new QTimer(this);
}

SplineVisualisationPlugin::~SplineVisualisationPlugin()
{
  m_TrackingLoggingTimer->stop();
  m_TrackingRenderTimer->stop(); // Error
  m_TimeoutTimer->stop();
  delete m_TrackingRenderTimer;
  delete m_TimeoutTimer;
  delete m_DeviceTypeCollection;
  // wait for thread to finish
  m_WorkerThread->terminate();
  m_WorkerThread->wait();
  // clean up worker thread
  if (m_WorkerThread)
  {
    delete m_WorkerThread;
  }
  if (m_Worker)
  {
    delete m_Worker;
  }
}

std::pair<double, int> SplineVisualisationPlugin::getStep(int num)
{
  if (num == 0)
  {
    return step0;
  }
  else if (num == 1)
  {
    return step1;
  }
  else if (num == 2)
  {
    return step2;
  }
  else
  {
    return step0;
  }
}

void SplineVisualisationPlugin::SetFocus()
{
  m_Controls.IGTMeasurementRT->setFocus();
}

/*
 *
 * @brief StoreUISettings in MITK (mostly taken from QmitkMITKIGTTrackingToolboxView.cpp)
 *
 *
 * * @return  void
 */
//! [StoreUISettings]
void SplineVisualisationPlugin::StoreUISettings()
{
  // persistence service does not directly work in plugins for now -> using QSettings
  QSettings settings;
  settings.beginGroup(QString::fromStdString(SplineVisualisationPlugin::VIEW_ID));
  MITK_DEBUG << "Store UI settings";
  // set the values of some widgets and attrbutes to the QSettings
  settings.setValue("ShowTrackingVolume", QVariant(m_Controls.m_SpShowTrackingVolume->isChecked()));
  settings.setValue("ShowSplineConfigurationSelectionBox",
                    QVariant(m_Controls.m_TrackingPointerSelectionBox->currentIndex()));
  settings.setValue("toolStorageFilename", QVariant(m_ToolStorageFilename));
  settings.setValue("VolumeSelectionBox", QVariant(m_Controls.m_SpVolumeSelectionBox->currentIndex()));
  settings.endGroup();
}
//! [StoreUISettings]
void SplineVisualisationPlugin::LoadUISettings()
{
  // persistence service does not directly work in plugins for now
  // -> using QSettings
  QSettings settings;
  settings.beginGroup(QString::fromStdString(SplineVisualisationPlugin::VIEW_ID));
  // set some widgets and attributes by the values from the QSettings
  m_Controls.m_SpShowTrackingVolume->setChecked(settings.value("ShowTrackingVolume", true).toBool());
  m_Controls.m_SpVolumeSelectionBox->setCurrentIndex(settings.value("VolumeSelectionBox", 0).toInt());
  m_ToolStorageFilename = settings.value("toolStorageFilename", QVariant("")).toString();
  settings.endGroup();
}

void SplineVisualisationPlugin::CreateQtPartControl(QWidget *parent)
{
  m_Controls.setupUi(parent);
  // initialize time
  // Update Timer @ timeout event
  QTimerEvent *timeEvent = new QTimerEvent(20);
  this->m_TrackingRenderTimer->setInterval(10 / m_fps);
  QWidget *viewParent = new QWidget();
  // Create toplevel widget with vertical layout
  QVBoxLayout *vlayout = new QVBoxLayout(viewParent);
  vlayout->setMargin(0);
  vlayout->setSpacing(2);
  // Create viewParent widget with horizontal layout
  vlayout->addWidget(viewParent);
  QHBoxLayout *hlayout = new QHBoxLayout(viewParent);
  hlayout->setMargin(0);

  // retrieve a possibly existing IRenderWindowPart
  if (iRenderWindowPart = GetRenderWindowPart())
  {
    // let the point set widget know about the render window part (crosshair updates)
    RenderWindowPartActivated(iRenderWindowPart);
  }
  multiWidget = new QmitkStdMultiWidget(viewParent);
  multiWidget->setEnabled(true);
  vlayout->addWidget(multiWidget, 1, 0);
  hlayout->addWidget(multiWidget);
  mitk::VtkPropRenderer *vtkproprenderer = mitk::VtkPropRenderer::Pointer();
  QmitkRenderWindow qmitkrenderWindow = QmitkRenderWindow(parent, "3D renderwindow", vtkproprenderer);
  // Tell the renderwindow which (part of) the datastorage to render
  qmitkrenderWindow.GetRenderer()->SetDataStorage(m_DataStorage);
  // Use it as a 3D view
  qmitkrenderWindow.GetRenderer()->SetMapperID(mitk::BaseRenderer::Standard3D);
  // Reposition the camera to include all visible actors
  qmitkrenderWindow.GetRenderer()->GetVtkRenderer()->ResetCamera();
  // Tell the multiWidget which DataStorage to render
  this->renderer = qmitkrenderWindow.GetRenderer();
  multiWidget->SetDataStorage(m_DataStorage);
  // Initialize views as axial, sagittal, coronar (from top-left to bottom)
  m_TimeGeometry = m_DataStorage->ComputeBoundingGeometry3D(m_DataStorage->GetAll());
  mitk::RenderingManager::GetInstance()->InitializeViews(m_TimeGeometry);
  // Enable standard handler for, levelwindow-slider
  // Initialize bottom-right view as 3D view
  //multiWidget->GetRenderWindow4()->GetRenderer()->SetMapperID(mitk::BaseRenderer::Standard3D);
  // Enable standard handler for levelwindow-slider
  // multiWidget->GetRenderWindow4()->isEnabled();
  // Add the displayed views to the DataStorage to see their positions in 2D and 3D
  multiWidget->AddPlanesToDataStorage();
  multiWidget->SetWidgetPlanesVisibility(true);
  // set optional parameters for Anchorpoint selection and Reference Point distance
  m_Controls.checkBoxEnableAnchorselection->setEnabled(true);
  m_Controls.checkBoxEnableAnchorselection->setCheckable(true);
  m_Controls.checkBoxEnableAnchorselection->setChecked(false);
  m_Controls.PointsetReaderLabel_5->setEnabled(false);
  m_Controls.totalAnchorpointsSpinBox->setEnabled(false);
  // AnchorPoint Point Selection static
  connect(m_Controls.checkBoxEnableAnchorselection, SIGNAL(clicked(bool)), this, SLOT(setAnchorPointSelection(bool)));

  m_Controls.checkBoxEnableReferencePointDistance->setEnabled(true);
  m_Controls.checkBoxEnableReferencePointDistance->setCheckable(true);
  m_Controls.checkBoxEnableReferencePointDistance->setChecked(false);
  m_Controls.ReferencePointDistancestatic->setEnabled(false);
  m_Controls.m_PSReferenceSplineSpinBoxStatic->setEnabled(false);
  // Reference Point Distance static
  connect(m_Controls.checkBoxEnableReferencePointDistance,
          SIGNAL(clicked(bool)),
          this,
          SLOT(setReferencePointSetDistance(bool)));

  m_Controls.checkBoxEnableTipEMTracking->setEnabled(true);
  m_Controls.checkBoxEnableTipEMTracking->setCheckable(true);
  m_Controls.checkBoxEnableTipEMTracking->setChecked(false);
  m_Controls.EmtrackingSensorLayout->setEnabled(false);
  m_Controls.NumEMTrackSensorCombobox->setEnabled(false);
  // Reference Point Distance static
  connect(
    m_Controls.checkBoxEnableTipEMTracking, SIGNAL(clicked(bool)), this, SLOT(setEMTrackingSensorDisplaying(bool)));

  // try to deserialize the tool storage from the given tool storage file name
  if (!m_ToolStorageFilename.isEmpty())
  {
    // try-catch block for exceptions
    try
    {
      mitk::NavigationToolStorageDeserializer::Pointer m_NTSDeserializer =
        mitk::NavigationToolStorageDeserializer::New(this->GetDataStorage());
      m_ToolStorage->UnRegisterMicroservice();
      m_ToolStorage = m_NTSDeserializer->Deserialize(m_ToolStorageFilename.toStdString());
      m_ToolStorage->RegisterAsMicroservice();
    }
    catch (const mitk::IGTException &e)
    {
      MITK_WARN("QmitkMITKIGTTrackingToolBoxView")
        << "Error during restoring tools. Problems with file (" << m_ToolStorageFilename.toStdString()
        << "), please check the file?";
      // if there where errors reset  the tool storage to avoid problems later on
     //  qmitkMITKIGTTrackingToolboxView->OnResetTools(); 

    }
  }
  /* Create the ComboBox elements list (here we use QString) */
  QList<QString> stringsMethodList;
  QList<QString> stringsEMSensorList;
  QList<QString> stringsGlobalROIList;
  stringsMethodList.append("Parametric Spline");       // 0
  stringsMethodList.append("3D Tube");                 // 1
  stringsMethodList.append("S Curve Spline");          // 2
  stringsMethodList.append("Kochanek Spline");         // 3
  stringsMethodList.append("Cardinal Spline");         // 4
  stringsMethodList.append("B Spline Transformation"); // 5
  // stringsList.append("3d Tube + Third Eye Extention");
  stringsGlobalROIList.append("duodenum coordinates");
  stringsGlobalROIList.append("duodenum coordinates (#2)");
  stringsGlobalROIList.append("duodenum coordinates (#3)");
  stringsGlobalROIList.append("esophagus and stomach coordinates");
  stringsGlobalROIList.append("esophagus and stomach coordinates (#2)");
  stringsGlobalROIList.append("esophagus and stomach coordinates (#3)");
  stringsEMSensorList.append("3");
  stringsEMSensorList.append("4");
  stringsEMSensorList.append("5");
  stringsEMSensorList.append("6");
  stringsEMSensorList.append("7");
  stringsEMSensorList.append("8");
  stringsEMSensorList.append("9");
  stringsEMSensorList.append("10");
  stringsEMSensorList.append("11");
  stringsEMSensorList.append("12");
  /* Populate the comboBoxes */
  m_Controls.m_TrackingPointerSelectionBox->addItems(stringsMethodList);
  m_Controls.m_TrackingPointerSelectionBox->setCurrentIndex(0);
  m_Controls.VisMethodcomboBox->addItems(stringsMethodList);
  m_Controls.VisMethodcomboBox->setCurrentIndex(0);
  m_Controls.NumEMTrackSensorCombobox->addItems(stringsEMSensorList);
  m_Controls.NumEMTrackSensorCombobox->setCurrentIndex(0);
  m_Controls.m_globalROISelectionBox->addItems(stringsGlobalROIList);
  m_Controls.m_globalROISelectionBox->setCurrentIndex(0);

  us::ModuleContext *context = us::GetModuleContext();
  m_Controls.selectedPointSetWidget->SetDataStorage(this->GetDataStorage());
  m_Controls.selectedPointSetWidget->SetNodePredicate(mitk::NodePredicateAnd::New(
    mitk::TNodePredicateDataType<mitk::PointSet>::New(),
    mitk::NodePredicateNot::New(mitk::NodePredicateOr::New(mitk::NodePredicateProperty::New("helper object"),
                                                           mitk::NodePredicateProperty::New("hidden object")))));
  m_Controls.selectedPointSetWidget->SetSelectionIsOptional(true);
  m_Controls.selectedPointSetWidget->SetAutoSelectNewNodes(true);
  m_Controls.selectedPointSetWidget->SetEmptyInfo(QString("Please select a point set"));
  m_Controls.selectedPointSetWidget->SetPopUpTitel(QString("Select point set"));


   // show contour lines for the spline generation
  connect(m_Controls.m_DebuggingCheckBox,
          &QPushButton::clicked,
          this,
          [this]()
          {
            if (m_Controls.m_DebuggingCheckBox->isEnabled() && 
                m_Controls.m_DebuggingCheckBox->isChecked())
            {
              m_debug = true;
            }
            else
            {
              m_debug = false;
            }
      });
  // check if checkbox for Reference Point Distance is enabled 
  connect(m_Controls.checkBoxEnableReferencePointDistance,
      &QPushButton::clicked,
      this, 
      [this]() 
      {
            if (m_Controls.m_PSReferenceSplineSpinBoxStatic->isEnabled() &&
                m_Controls.m_PSReferenceSplineSpinBoxStatic->isVisible())
            {
              int setReferenceDistance = m_Controls.m_PSReferenceSplineSpinBoxStatic->value();
              //TODO make adjustment to evaluate method
          }

      }
  );

  // show contour lines for the spline generation
  connect(m_Controls.ToogleSplinesButton,
          &QPushButton::clicked,
          this,
          [this]()
          {
            if (m_Controls.ToogleSplinesButton->text() == "Deactivate Spline")
            {
              m_Controls.m_TrackingControlLabel->setText("Status: connected");

              m_Controls.ToogleSplinesButton->setText("Activate Spline");
              SLOT(&SplineVisualisationPlugin::RenderWindowPartDeactivated("THREE_D"));
            }
            else
            {
              m_Controls.m_TrackingControlLabel->setText("Status: disconnected");

              m_Controls.ToogleSplinesButton->setText("Deactivate Spline");
              SLOT(&SplineVisualisationPlugin::RenderWindowPartActivated("THREE_D"));
            }
          });
  // Example Spline Generator
  connect(m_Controls.EvaluatePointsSplinesGen,
          &QPushButton::clicked,
          this,
          [this]() { CommonSplineRenderFunction(this->renderer); });

  connect(m_Controls.m_SpFreezeUnfreezeTrackingButton,
          &QPushButton::clicked,
          this,
          [this, parent]() { SpOnFreezeUnfreezeDisplay(parent, m_DataStorage); });

  connect(m_Controls.SavePointsetasCSV,
          &QPushButton::clicked,
          this,
          [this]()
          {
            mitk::PointSet::Pointer selectedPointSet = m_Controls.pointSplineSetListWidget->GetPointSet();
            WriteToCSVFile(selectedPointSet);
          });

  connect(m_Controls.ToogleSplinesButtonIGTRTT,
          &QPushButton::clicked,
          this,
          [this]()
          {
            PrepareRTEMSensorTracking(this->renderer, m_Controls.m_SplineTrackingDeviceSelectionWidget);
            if (m_initialise)
            {
              InitialiseTimerSlot();
              m_initialise = false;
            }
            if (m_reconnect)
            {
              this->connect(m_TrackingRenderTimer, SIGNAL(timeout()), this, SLOT(UpdateTimerSlot()));
              this->m_TrackingRenderTimer->start(1000);
              m_reconnect = false;
            }
          });

  auto renderWindowPart = this->GetRenderWindowPart();

  if (nullptr != renderWindowPart)
    this->RenderWindowPartActivated(renderWindowPart);

  connect(m_Controls.selectedPointSetWidget,
          &QmitkSingleNodeSelectionWidget::CurrentSelectionChanged,
          this,
          &SplineVisualisationPlugin::OnCurrentSelectionChanged);

  this->OnCurrentSelectionChanged(m_Controls.selectedPointSetWidget->GetSelectedNodes());
}

void SplineVisualisationPlugin::setAnchorPointSelection(bool checked)
{
  if (m_Controls.checkBoxEnableAnchorselection->isChecked())
  {
    m_Controls.AnchorpointSelectionLayout->setEnabled(true);
    m_Controls.PointsetReaderLabel_5->setEnabled(true);
    m_Controls.totalAnchorpointsSpinBox->setEnabled(true);
  }
  else
  {
    m_Controls.AnchorpointSelectionLayout->setEnabled(false);
    m_Controls.PointsetReaderLabel_5->setEnabled(false);
    m_Controls.totalAnchorpointsSpinBox->setEnabled(false);
  }
}

void SplineVisualisationPlugin::setReferencePointSetDistance(bool checked)
{
  if (m_Controls.checkBoxEnableReferencePointDistance->isChecked())
  {
    m_Controls.ReferencePointLayout->setEnabled(true);
    m_Controls.ReferencePointDistancestatic->setEnabled(true);
    m_Controls.m_PSReferenceSplineSpinBoxStatic->setEnabled(true);
  }
  else
  {
    m_Controls.ReferencePointLayout->setEnabled(false);
    m_Controls.ReferencePointDistancestatic->setEnabled(false);
    m_Controls.m_PSReferenceSplineSpinBoxStatic->setEnabled(false);
  }
}

void SplineVisualisationPlugin::setEMTrackingSensorDisplaying(bool checked)
{
  if (m_Controls.checkBoxEnableTipEMTracking->isChecked())
  {
    m_Controls.EmtrackingSensorLayout->setEnabled(true);
    m_Controls.EMTrackinDisplaySelectionLayout->setEnabled(true);
    m_Controls.NumEMTrackSensorCombobox->setEnabled(true);
  }
  else
  {
    m_Controls.EmtrackingSensorLayout->setEnabled(false);
    m_Controls.EMTrackinDisplaySelectionLayout->setEnabled(false);
    m_Controls.NumEMTrackSensorCombobox->setEnabled(false);
  }
}

void SplineVisualisationPlugin::OnCurrentSelectionChanged(QmitkSingleNodeSelectionWidget::NodeList /*nodes*/)
{
  m_Controls.pointSplineSetListWidget->SetPointSetNode(m_Controls.selectedPointSetWidget->GetSelectedNode());
}

void SplineVisualisationPlugin::SpOnFreezeUnfreezeDisplay(QWidget *parent,
                                                                 mitk::StandaloneDataStorage *m_DataStorage)
{
  m_SplineDataObjectVisualisationfilter = new SplineDataObjectVisualizationFilter(this->m_ToolStorage, m_DataStorage);

  if (m_Controls.m_SpFreezeUnfreezeTrackingButton->text() == "Freeze Standard View")
  {
    StopTimer();
    m_SplineDataObjectVisualisationfilter->FreezeUnFreezeStandartView(true, m_Toolcount);
    m_Controls.m_SpFreezeUnfreezeTrackingButton->setText("Unfreeze Standard View");
    m_Controls.m_SpTrackingFrozenLabel->setVisible(true);
    m_Controls.m_SpTrackingFrozenLabel->show();
  }
  else if (m_Controls.m_SpFreezeUnfreezeTrackingButton->text() == "Unfreeze Standard View")
  {
    m_SplineDataObjectVisualisationfilter->FreezeUnFreezeStandartView(false, m_Toolcount);
    m_Controls.m_SpFreezeUnfreezeTrackingButton->setText("Freeze Standard View");
    m_Controls.m_SpTrackingFrozenLabel->setVisible(false);
    m_Controls.m_SpTrackingFrozenLabel->hide();
    this->m_TrackingRenderTimer->start(1000);
  }
}

void SplineVisualisationPlugin::OnSelectionChanged(berry::IWorkbenchPart::Pointer source,
                                                          const QList<mitk::DataNode::Pointer> &nodes)
{
  // iterate all selected objects, adjust warning visibility
  foreach (mitk::DataNode::Pointer node, nodes)
  {
    if (node.IsNotNull() && dynamic_cast<mitk::Image *>(node->GetData()))
    {
      m_Controls.labelWarning->setVisible(false);
      m_Controls.ToogleSplinesButton->setEnabled(true);

      return;
    }
  }
}

void SplineVisualisationPlugin::StartReadingCSVFile()
{
  MITK_INFO << "Start QTimer..." << std::endl;
  // update position (sequential player)
  connect(this->m_PointSetTimer,
          SIGNAL(timeout()),
          SLOT(&SplineVisualisationPlugin::StartReadPointSet),
          Qt::QueuedConnection);
  this->m_PointSetTimer->start(1000);
}

void SplineVisualisationPlugin::StopReadPointSet()
{
  this->m_PointSetTimer->stop();
  disconnect(
    this->m_PointSetTimer, SIGNAL(timeout()), this, SLOT(&SplineVisualisationPlugin::StartReadPointSet));
  m_PointSetTimer = NULL;
  this->m_PointSetTimer;
  MITK_INFO << "QMITK Timer was stopped" << std::endl;
}

void SplineVisualisationPlugin::WriteToCSVFile(mitk::PointSet::Pointer input)
{
  std::ofstream outputfile;
  bool ok;
  // Enter the name of the point set
  std::string outputname;
  if (input->GetObjectName() == "")
  {
    outputname = "CSV Reference Points";
  }
  else
  {
    outputname = input->GetObjectName();
  }

  QString csvPointsText = QInputDialog::getText(QApplication::activeWindow(),
                                                tr("Add point set..."),
                                                tr("Enter name for the CSV save file"),
                                                QLineEdit::Normal,
                                                outputname.c_str(),
                                                &ok);
  if (!ok || csvPointsText.isEmpty())
  {
    QMessageBox msgWarning;
    msgWarning.setText("Warning message:\n Point set name was empty. Stopping operation.");
    msgWarning.setIcon(QMessageBox::Warning);
    msgWarning.setWindowTitle("Warning: no point set name ");
    msgWarning.exec();
    return;
  }

  string dir_path = "../../../../mitk/Plugins/org.mitk.gui.qt.splinevisualisationplugin/resources/" +
                    csvPointsText.toStdString() + ".csv";
  outputfile.open(dir_path);
  for (auto iter = input.GetPointer()->Begin(); iter != input.GetPointer()->End(); iter++)
  {
    string val0 = std::to_string(iter.Value()[0]);
    string val1 = std::to_string(iter.Value()[1]);
    string val2 = std::to_string(iter.Value()[2]);
    std::replace(val0.begin(), val0.end(), '.', ',');
    std::replace(val1.begin(), val1.end(), '.', ',');
    std::replace(val2.begin(), val2.end(), '.', ',');
    outputfile << val0 << ";" << val1 << ";" << val2;
    outputfile << "\n";
  }
  outputfile.close();
  MITK_INFO << "Done writing to CSV File" << std::endl;
}

void SplineVisualisationPlugin::PrepareRTEMSensorTracking(mitk::BaseRenderer *renderer, QWidget *parent)
{
  if (m_Controls.ToogleSplinesButtonIGTRTT->text() == "Activate Visualisation")
  {
    m_Controls.m_TrackingControlLabel->setText("Status: connected");
    m_Controls.m_SpTrackingFrozenLabel->hide();
    m_Controls.ToogleSplinesButtonIGTRTT->setText("Deactivate Visualisation");
    m_reconnect = true;
  }
  else
  {
    m_Controls.m_TrackingControlLabel->setText("Status: disconnected");
    m_Controls.ToogleSplinesButtonIGTRTT->setText("Activate Visualisation");
    StopTimer();
    m_reconnect = false;
    return;
  }
  if (m_Controls.m_SplineTrackingDeviceSelectionWidget->GetSelectedNavigationDataSource()->GetNumberOfOutputs() == NULL)
  {
    MITK_INFO << "A Problem occured: no selected data source detected" << std::endl;
    return;
  }

  // get TrackingToolboxAutoSave.IGTToolStorage
  SplineDataObjectVisualizationFilter *splineDataObjectVisFilter;
  QmitkMITKIGTTrackingToolboxView::Pointer qmitkMITKIGTtrackingtoolboxView = QmitkMITKIGTTrackingToolboxView::Pointer();
  QmitkMITKIGTTrackingToolboxViewWorker qmitkMITKIGTtrackingtoolboxViewWorker = QmitkMITKIGTTrackingToolboxViewWorker();

  // Initialize views as axial, sagittal, coronar (from top-left to bottom)
  m_TimeGeometry = m_DataStorage->ComputeBoundingGeometry3D(m_DataStorage->GetAll());
  mitk::RenderingManager::GetInstance()->InitializeViews(m_TimeGeometry);

  m_ToolStorage = mitk::NavigationToolStorage::New(GetDataStorage());
  m_ToolStorage->SetName("TrackingToolbox Default Storage");
  m_ToolStorage->RegisterAsMicroservice();
  m_Trackingdevicedata = new mitk::TrackingDeviceData();
  // initialize worker thread
  m_ToolVisualizationFilter = mitk::NavigationDataObjectVisualizationFilter::New();
  m_ToolVisualizationFilter->Update();

  MITK_INFO << "Number of outputs ToolVisualizationFilter: " << m_ToolVisualizationFilter->GetNumberOfIndexedOutputs()
            << std::endl;
  MITK_INFO << "Number of inputs ToolVisualizationFilter: " << m_ToolVisualizationFilter->GetNumberOfIndexedInputs()
            << std::endl;

  MITK_INFO << "Number of Navigation Data Source Outputs : "
            << m_Controls.m_SplineTrackingDeviceSelectionWidget->GetSelectedNavigationDataSource()->GetNumberOfOutputs()
            << std::endl;
  MITK_INFO << "selected (internal) tool name : "
            << m_Controls.m_SplineTrackingDeviceSelectionWidget->GetSelectedNavigationDataSource()
                 ->GetOutputNames()
                 .begin()
                 ->c_str()
            << std::endl;
  if (m_Controls.m_SplineTrackingDeviceSelectionWidget->GetSelectedNavigationDataSource()->GetNumberOfOutputs() >= 1)
    MITK_INFO
      << " #0 tool name : "
      << m_Controls.m_SplineTrackingDeviceSelectionWidget->GetSelectedNavigationDataSource()->GetOutput(0)->GetName()
      << std::endl;
  if (m_Controls.m_SplineTrackingDeviceSelectionWidget->GetSelectedNavigationDataSource()->GetNumberOfOutputs() >= 2)
    MITK_INFO
      << " #1 tool name : "
      << m_Controls.m_SplineTrackingDeviceSelectionWidget->GetSelectedNavigationDataSource()->GetOutput(1)->GetName()
      << std::endl;
  if (m_Controls.m_SplineTrackingDeviceSelectionWidget->GetSelectedNavigationDataSource()->GetNumberOfOutputs() >= 3)
    MITK_INFO
      << " #2 tool name : "
      << m_Controls.m_SplineTrackingDeviceSelectionWidget->GetSelectedNavigationDataSource()->GetOutput(2)->GetName()
      << std::endl;
  if (m_Controls.m_SplineTrackingDeviceSelectionWidget->GetSelectedNavigationDataSource()->GetNumberOfOutputs() >= 4)
  {
    MITK_INFO
      << " #3 tool name : "
      << m_Controls.m_SplineTrackingDeviceSelectionWidget->GetSelectedNavigationDataSource()->GetOutput(3)->GetName()
      << std::endl;
  }
  if (m_Controls.m_SplineTrackingDeviceSelectionWidget->GetSelectedNavigationDataSource()->GetNumberOfOutputs() >= 5)
  {
    MITK_INFO
      << " #4 tool name : "
      << m_Controls.m_SplineTrackingDeviceSelectionWidget->GetSelectedNavigationDataSource()->GetOutput(4)->GetName()
      << std::endl;
  }
  MITK_INFO << " tool outputs : "
            << m_Controls.m_SplineTrackingDeviceSelectionWidget->GetSelectedNavigationDataSource()
                 ->GetOutputs()
                 .begin()
                 ->GetPointer()
            << std::endl;

  m_Controls.m_SpTrackingFrozenLabel->setVisible(false);
  m_Controls.m_TrackingControlLabel->setText("Status: connected");
  qDebug() << "Start Update QTimer...";

  // refresh view and status widget
  this->GlobalReinit();
}
void SplineVisualisationPlugin::StopTrackingMechanism()
{
  // stop tracking
  m_TrackingRenderTimer->stop();
  m_TrackingLoggingTimer->stop();

  m_Worker->StopTrackingFinished(true, "Worker has stopped!");
  m_WorkerThread->start();
  m_Controls.IGTMeasurementRT->setEnabled(false);
}

void SplineVisualisationPlugin::GlobalReinit()
{
  // get all nodes that have not set "includeInBoundingBox" to false
  mitk::NodePredicateNot::Pointer pred = mitk::NodePredicateNot::New(
    mitk::NodePredicateProperty::New("includeInBoundingBox", mitk::BoolProperty::New(false)));

  mitk::DataStorage::SetOfObjects::ConstPointer rs = this->GetDataStorage()->GetSubset(pred);
  // calculate bounding geometry of these nodes
  auto bounds = this->GetDataStorage()->ComputeBoundingGeometry3D(rs, "visible");

  // initialize the views to the bounding geometry
  mitk::RenderingManager::GetInstance()->InitializeViews(bounds);
}

void SplineVisualisationPlugin::InitialiseTimerSlot()
{
  renderer->SetKeepDisplayedRegion(true);
  m_SplineDataObjectVisualisationfilter = new SplineDataObjectVisualizationFilter(this->m_ToolStorage, m_DataStorage);
  m_Toolcount = m_Controls.m_SplineTrackingDeviceSelectionWidget->GetSelectedNavigationDataSource()->GetNumberOfOutputs();
  m_NaviDataSourceSelection = m_Controls.m_SplineTrackingDeviceSelectionWidget;
  m_Selectiontype = m_Controls.m_TrackingPointerSelectionBox->currentIndex();
  mitk::PointSet::Pointer realtimePointset = mitk::PointSet::New();
  splineReturnDataNote = mitk::DataNode::New();
  m_SplineVtkMapper = mitk::SplineVtkMapper3D::New();
  m_SplineVtkMapper->SetSplineResolution(m_splineresolution);
  if (m_Selectiontype == 0)
  {
    mitk::DataNode::Pointer splineDataNode = mitk::DataNode::New();
    splineDataNode->SetName("Spline Datanode");
    splineDataNode->SetData(realtimePointset);
    splineDataNode->SetProperty("color", mitk::ColorProperty::New(0.0f, 0.0f, 1.0f)); // set to blue
    splineDataNode->SetProperty("pointsize", mitk::FloatProperty::New(3));
    splineDataNode->SetProperty("line width", mitk::IntProperty::New(3));
    splineDataNode->SetVisibility(true, this->renderer, "visable");
    this->m_DataStorage->Add(splineDataNode);
  }
  if (m_Selectiontype == 1)
  {
    mitk::DataNode::Pointer tubeDataNode = mitk::DataNode::New();
    tubeDataNode->SetName("3D Tube Datanode");
    tubeDataNode->SetData(realtimePointset);
    tubeDataNode->SetProperty("pointsize", mitk::FloatProperty::New(3));
    tubeDataNode->SetProperty("line width", mitk::IntProperty::New(3));
    tubeDataNode->SetVisibility(true);
    this->m_DataStorage->Add(tubeDataNode);
  }
  if (m_Selectiontype == 2)
  {
    mitk::DataNode::Pointer sCurveDataNode = mitk::DataNode::New();
    sCurveDataNode->SetName("sCurve Datanode");
    sCurveDataNode->SetData(realtimePointset);
    sCurveDataNode->SetProperty("opacity", mitk::FloatProperty::New(1));
    sCurveDataNode->SetProperty("pointsize", mitk::FloatProperty::New(4.5));
    sCurveDataNode->SetBoolProperty("show contour", mitk::BoolProperty::New(true));
    sCurveDataNode->SetProperty("contoursize", mitk::FloatProperty::New(2.0));
    sCurveDataNode->SetColor(0.0, 1.0, 1.0);
    sCurveDataNode->SetVisibility(true, this->renderer, "visable");
    this->m_DataStorage->Add(sCurveDataNode);
  }
  if (m_Selectiontype == 3)
  {
    mitk::DataNode::Pointer kochanekDataNode = mitk::DataNode::New();
    kochanekDataNode->SetName("Kochanek Datanode");
    kochanekDataNode->SetData(realtimePointset);
    kochanekDataNode->SetProperty("pointsize", mitk::FloatProperty::New(3));
    kochanekDataNode->SetProperty("line width", mitk::IntProperty::New(3));
    kochanekDataNode->SetVisibility(true, this->renderer, "visable");
    this->m_DataStorage->Add(kochanekDataNode);
  }
  if (m_Selectiontype == 4)
  {
    mitk::DataNode::Pointer cardinalDataNode = mitk::DataNode::New();
    cardinalDataNode->SetName("Cardinal Datanode");
    cardinalDataNode->SetData(realtimePointset);
    cardinalDataNode->SetProperty("color", mitk::ColorProperty::New(0.0f, 0.0f, 1.0f)); // set to blue
    cardinalDataNode->SetProperty("pointsize", mitk::FloatProperty::New(3));
    cardinalDataNode->SetProperty("line width", mitk::IntProperty::New(3));
    cardinalDataNode->SetVisibility(true, this->renderer, "visable");
    this->m_DataStorage->Add(cardinalDataNode);
  }
  if (m_Selectiontype == 5)
  {
    mitk::DataNode::Pointer bSplineDataNode = mitk::DataNode::New();
    bSplineDataNode->SetName("BSpline Datanode");
    bSplineDataNode->SetData(realtimePointset);
    bSplineDataNode->SetProperty("opacity", mitk::FloatProperty::New(1));
    bSplineDataNode->SetProperty("pointsize", mitk::FloatProperty::New(4.5));
    bSplineDataNode->SetBoolProperty("show contour", mitk::BoolProperty::New(true));
    bSplineDataNode->SetProperty("contoursize", mitk::FloatProperty::New(2.0));
    bSplineDataNode->SetColor(0.0, 1.0, 1.0);
    bSplineDataNode->SetVisibility(true, this->renderer, "visable");
    this->m_DataStorage->Add(bSplineDataNode);
  }

  MITK_INFO << "Initialise..." << std::endl;
}

void SplineVisualisationPlugin::UpdateTimerSlot()
{
  // update position (sequential player)
  splineReturnDataNote = m_SplineDataObjectVisualisationfilter->InputTrackingData(
    m_NaviDataSourceSelection, m_DataStorage, m_Toolcount, m_Selectiontype, m_Controls.checkBoxVTKVisRT->isChecked());

  if (m_Selectiontype == 0)
  {
    this->m_DataStorage->GetNamedNode("Spline Datanode")->SetData(splineReturnDataNote->GetData());
    CombinedSplineMapperUpdate(this->m_DataStorage->GetNamedNode("Spline Datanode"), true);
  }
  if (m_Selectiontype == 1)
  {
    this->m_DataStorage->GetNamedNode("3D Tube Datanode")->SetData(splineReturnDataNote->GetData());
    Combined3DTubeMapperUpdate(this->m_DataStorage->GetNamedNode("3D Tube Datanode"));
  }
  if (m_Selectiontype == 2)
  {
    this->m_DataStorage->GetNamedNode("sCurve Datanode")->SetData(splineReturnDataNote->GetData());
    CombinedSplineMapperUpdate(this->m_DataStorage->GetNamedNode("sCurve Datanode"), false);
  }
  if (m_Selectiontype == 3)
  {
    this->m_DataStorage->GetNamedNode("Kochanek Datanode")->SetData(splineReturnDataNote->GetData());
    CombinedSplineMapperUpdate(this->m_DataStorage->GetNamedNode("Kochanek Datanode"), true);
  }
  if (m_Selectiontype == 4)
  {
    this->m_DataStorage->GetNamedNode("Cardinal Datanode")->SetData(splineReturnDataNote->GetData());
    CombinedSplineMapperUpdate(this->m_DataStorage->GetNamedNode("Cardinal Datanode"), true);
  }
  if (m_Selectiontype == 5)
  {
    this->m_DataStorage->GetNamedNode("BSpline Datanode")->SetData(splineReturnDataNote->GetData());
    CombinedSplineMapperUpdate(this->m_DataStorage->GetNamedNode("BSpline Datanode"), false);
  }
  m_reExecute = true;
  qDebug() << "Update ... " << numUpdates << "";
  numUpdates++;
}

void SplineVisualisationPlugin::StopTimer()
{
  this->m_TrackingRenderTimer->stop();
  this->disconnect(m_TrackingRenderTimer, SIGNAL(timeout()), this, SLOT(UpdateTimerSlot()));
  m_TrackingRenderTimer = new QTimer();
  this->m_TrackingRenderTimer->setInterval(10 / m_fps); // 100/60
  this->m_TrackingRenderTimer->stop();
  MITK_INFO << "QMITK Timer was stopped" << std::endl;
}

void SplineVisualisationPlugin::Combined3DTubeMapperUpdate(mitk::DataNode::Pointer datanode)
{
  // TODO change up for tube collection and túbe maping
  // // Add thickness to the resulting line.
    // vtkTubeFilter* profileTubes = vtkTubeFilter::New();
    // profileTubes->SetNumberOfSides(8);
    // profileTubes->SetInput(profileData);
    // profileTubes->SetRadius(.005);
  // DataNode added to the DataStorage
  this->GetDataStorage()->Add(datanode);
  // changes to the name so that the datastorage can copy the datanode
  mitk::DataNode::Pointer Referencepointsdatanode = mitk::DataNode::New();
  Referencepointsdatanode->SetData(m_SplineReferencePointSet);
  Referencepointsdatanode->SetProperty("color", mitk::ColorProperty::New(0.0f, 0.0f, 1.0f)); // set to blue
  Referencepointsdatanode->SetProperty("line width", mitk::IntProperty::New(2));
  Referencepointsdatanode->SetProperty("pointsize", mitk::IntProperty::New(5));
  Referencepointsdatanode->SetName("Selected Measured Points");
  // execute combined Update for Spline Mapper
  mitk::SplineVtkMapper3D::Pointer splinevtkmapper = mitk::SplineVtkMapper3D::New();
  // convert Datanode
  splinevtkmapper->SetDataNode(Referencepointsdatanode);
  splinevtkmapper->SetSplineResolution(m_splineresolution);
  Referencepointsdatanode->SetMapper(mitk::BaseRenderer::StandardMapperSlot::Standard3D, splinevtkmapper);
  splinevtkmapper->UpdateSpline();
  this->GetDataStorage()->Add(splinevtkmapper->GetDataNode());

  // add all dataNodes to the standalone datastorage
  for (int i = 0; i < this->GetDataStorage()->GetAll()->Size(); i++)
  {
    this->m_DataStorage->Add(this->GetDataStorage()->GetAll()->GetElement(i).GetPointer());
  }
  renderer->SetDataStorage(this->m_DataStorage);
  // intitalise Views to add to the RenderingManager instance
  mitk::RenderingManager::GetInstance()->InitializeViews(
    this->m_DataStorage->ComputeBoundingGeometry3D(this->m_DataStorage->GetAll()));
  renderer->SetMapperID(mitk::BaseRenderer::StandardMapperSlot::Standard3D);
  mitk::RenderingManager::GetInstance()->InitializeViews(
    this->GetDataStorage()->ComputeBoundingGeometry3D(this->GetDataStorage()->GetAll()));
  mitk::RenderingManager::GetInstance()->InitializeViewsByBoundingObjects(this->m_DataStorage);
  mitk::RenderingManager::GetInstance()->InitializeViews(this->m_DataStorage->ComputeVisibleBoundingGeometry3D());
  // add standalone datstorage to the RenderingManager
  mitk::RenderingManager::GetInstance()->SetDataStorage(this->m_DataStorage);
}

vtkPoints *SplineVisualisationPlugin::ConvertMITKIntoVTKPointset(mitk::PointSet::Pointer pointSet)
{
  vtkPoints *vtkpoints = vtkPoints::New();
  for (auto iter = pointSet->Begin(); iter != pointSet->End(); iter++)
  {
    vtkpoints->InsertNextPoint(iter.Value()[0], iter.Value()[1], iter.Value()[2]);
  }

  return vtkpoints;
}

void SplineVisualisationPlugin::CombinedSplineMapperUpdate(mitk::DataNode::Pointer Referencepointsdatanode,
                                                                  bool spline)
{
  // get the standard baserenderer the 3D partof the QmitkRenderWindow
  renderer->mitk::BaseRenderer::GetInstance(GetRenderWindowPart()->GetQmitkRenderWindow("3d")->GetRenderWindow());
  renderer->SetKeepDisplayedRegion(true);
  if (spline)
  {
    // execute combined Update for Spline Mapper
    m_SplineVtkMapper->SetDataNode(Referencepointsdatanode);
    Referencepointsdatanode->SetMapper(mitk::BaseRenderer::StandardMapperSlot::Standard3D, m_SplineVtkMapper);
    m_SplineVtkMapper->UpdateSpline();
    // add all dataNodes to the standalone datastorage

    if (!(m_reExecute))
    {
      for (int i = 0; i < this->GetDataStorage()->GetAll()->Size(); i++)
      {
        this->m_DataStorage->Add(this->GetDataStorage()->GetAll()->GetElement(i).GetPointer());
      }
      this->GetDataStorage()->Add(m_SplineVtkMapper->GetDataNode());
    }
    else
    {
      this->GetDataStorage()->Remove(this->GetDataStorage()->GetNamedNode(m_SplineVtkMapper->GetDataNode()->GetName()));
      this->GetDataStorage()->Add(m_SplineVtkMapper->GetDataNode());
    }
  }
  else
  {
    if (!(m_reExecute))
    {
      this->GetDataStorage()->Add(Referencepointsdatanode);

      for (int i = 0; i < this->GetDataStorage()->GetAll()->Size(); i++)
      {
        this->m_DataStorage->Add(this->GetDataStorage()->GetAll()->GetElement(i).GetPointer());
      }
    }
    else
    {
      this->GetDataStorage()->Remove(this->GetDataStorage()->GetNamedNode(Referencepointsdatanode->GetName()));
      this->GetDataStorage()->Add(Referencepointsdatanode);
    }
  }
  renderer->SetDataStorage(this->m_DataStorage);
  renderer->SetMapperID(mitk::BaseRenderer::StandardMapperSlot::Standard3D);
  // add standalone datastorage to the RenderingManager
  mitk::RenderingManager::GetInstance()->SetDataStorage(this->m_DataStorage);
}

QString SplineVisualisationPlugin::VtkQStringTextBlock(mitk::PointSet::Pointer Anchorpoints,
                                                              mitk::PointSet::Pointer ReferenceSplinepoints)
{
  QString tempQString = "";
  // append the anchor points
  for (auto iter = Anchorpoints->Begin(); iter != Anchorpoints->End(); iter++)
  {
    tempQString.append("Anchor Point" + QString::number(iter.Index()) + " x: " + QString::number(iter.Value()[0]) +
                       " y: " + QString::number(iter.Value()[1]) + " z: " + QString::number(iter.Value()[2]) + "\n");
  }
  tempQString.append("\n");

  // append the reference points
  for (auto iter = ReferenceSplinepoints->Begin(); iter != ReferenceSplinepoints->End(); iter++)
  {
    tempQString.append("Ref. Point " + QString::number(iter.Index()) + " x: " + QString::number(iter.Value()[0]) +
                       " y: " + QString::number(iter.Value()[1]) + " z: " + QString::number(iter.Value()[2]) + "\n");
  }

  return tempQString;
}

mitk::PointSet::Pointer SplineVisualisationPlugin::GenerateAdditionalAnchorpoints(
  mitk::PointSet::Pointer Anchorpoints)
{
  int i = 1;
  mitk::PointSet::Pointer tempAnchorPoints = mitk::PointSet::New();
  mitk::BaseGeometry::Pointer baseGeometry = Anchorpoints->GetGeometry();
  mitk::Vector3D vectorSpacing = baseGeometry->GetSpacing();
  mitk::Point3D lastPoint;
  do
  {
    for (auto iter = Anchorpoints->Begin(); iter != Anchorpoints->End(); iter++)
    {
      if (i != m_Controls.totalAnchorpointsSpinBox->value())
      {
        if (i % 2 == 0)
        {
          lastPoint = iter.Value();
          MITK_INFO << "Anchor Point (selected) values @ " << i << " : "
                    << " x: " << iter.Value()[0] << " y: " << iter.Value()[1] << " z: " << iter.Value()[2] << std::endl;
          tempAnchorPoints->InsertPoint(i, iter.Value(), 0);
          i++;
        }
        else
        {
          FillVector3D(vectorSpacing, iter.Value()[0], iter.Value()[1], iter.Value()[2]);
          mitk::Point3D tempPointSpacing = vectorSpacing.GetDataPointer();
          double x = tempPointSpacing[0];
          double y = tempPointSpacing[1];
          double z = tempPointSpacing[2];
          lastPoint[0] = lastPoint[0] + tempPointSpacing[0];
          lastPoint[1] = lastPoint[1] + tempPointSpacing[1];
          lastPoint[2] = lastPoint[2] + tempPointSpacing[2];
          MITK_INFO << "Anchor Point (generated) values @ " << i << " : "
                    << " x: " << x << " y: " << y << " z: " << z << std::endl;
          tempAnchorPoints->InsertPoint(i, lastPoint, 0);
          tempAnchorPoints->InsertPoint(i + 1, (x, y, z), 0);
          i++;
        }
      }
    }
  } while (i < m_Controls.totalAnchorpointsSpinBox->value());
  return tempAnchorPoints;
}

mitk::PointSet::Pointer SplineVisualisationPlugin::GenerateSplinePoints(vtkParametricSpline *parametricspline,
                                                                        mitk::PointSet::Pointer Anchorpoints,
                                                                        double iteration_range)
{
  auto timestamp1 = high_resolution_clock::now();
  referencePointCounter = 0;
  std::fill_n(u, 3, 0.0);
  std::fill_n(Pt, 3, 0.0);
  std::fill_n(lastPt, 3, 0.0);
  std::fill_n(Du, 9, 0.0);
  // the spline Range with absolute values
  tempReferencePoints = mitk::PointSet::New();
  // create a loop to evaluate the parametric coordinate u from [0,1] u[0] , u[1], u[2],
  // Using void Evaluate(double u[3], double Pt[3], double Du[9]) override
  // 1 loop does the same kind of points evaluation results see test results
  for (double u0 = 0; u0 <= 1.0; u0 = u0 + iteration_range)
  {
    u[0] = (double)u0;
    u[1] = u[0];
    u[2] = u[1];
    // Evaluate the spline at the parameter t
   
    parametricspline->Evaluate(u, Pt, Du);
   
    // check for anchor points and remove them from the reference points
    for (auto iter = Anchorpoints->Begin(); iter != Anchorpoints->End(); iter++)
    {
      if (((round(iter.Value()[0] * 100.0) / 100.0) != (round(Pt[0] * 100.0) / 100.0) ||
           (round(iter.Value()[1] * 100.0) / 100.0) != (round(Pt[1] * 100.0) / 100.0) ||
           (round(iter.Value()[2] * 100.0) / 100.0) != (round(Pt[2] * 100.0) / 100.0)) &&
          ((round(lastPt[0] * 100.0) / 100.0) != (round(Pt[0] * 100.0) / 100.0) ||
           (round(lastPt[1] * 100.0) / 100.0) != (round(Pt[1] * 100.0) / 100.0) ||
           (round(lastPt[2] * 100.0) / 100.0) != (round(Pt[2] * 100.0) / 100.0)))
      {
        referencePointCounter = referencePointCounter + 1;
        lastPt[0] = Pt[0];
        lastPt[1] = Pt[1];
        lastPt[2] = Pt[2];
        if (m_debug)
        {
          MITK_INFO << "PT values (Ref Points) @ " << referencePointCounter << " : "
                    << " x: " << Pt[0] << " y: " << Pt[1] << " z: " << Pt[2] << std::endl;
        }
        tempReferencePoints->InsertPoint(referencePointCounter, Pt, 0);
      }
    }
  }

  auto timestamp2 = high_resolution_clock::now();
  auto ms_int = std::chrono::duration_cast<milliseconds>(timestamp2 - timestamp1);
  if (m_debug)
  {
    /* Getting number of milliseconds as a double. */
    duration<double, std::milli> ms_double = timestamp2 - timestamp1;
    double sec_double = ms_double.count() / 1000;
    double min_int = sec_double / 60;
    MITK_INFO << "Evaluate Performance Measurment: " << std::endl;
    MITK_INFO << "ms-Double: " << ms_double.count() << " ms" << std::endl;
    MITK_INFO << "ms-Integer: " << ms_int.count() << "ms" << std::endl;
    MITK_INFO << "sec-Double: " << sec_double << " sec" << std::endl;
    MITK_INFO << "sec-Integer: " << int(sec_double) << " sec" << std::endl;
    MITK_INFO << "minutes-Integer: " << min_int << " min" << std::endl;
  }

  return tempReferencePoints;
}

mitk::PointSet::Pointer SplineVisualisationPlugin::getKochanekOptimisations(
  vtkSmartPointer<vtkParametricSpline> parametricspline, mitk::PointSet::Pointer splinePointSet)
{
  // first initialisation
  double selected_bais, selected_continuity, selected_tension;
  std::map<double, double> baisAvgEucli, continuityAvgEucli, tensionAvgEucli;
  double AVGEuclidian;
  vtkSmartPointer<vtkKochanekSpline> xSpline = vtkSmartPointer<vtkKochanekSpline>::New();
  vtkSmartPointer<vtkKochanekSpline> ySpline = vtkSmartPointer<vtkKochanekSpline>::New();
  vtkSmartPointer<vtkKochanekSpline> zSpline = vtkSmartPointer<vtkKochanekSpline>::New();

  parametricspline->SetXSpline(xSpline);
  parametricspline->SetYSpline(ySpline);
  parametricspline->SetZSpline(zSpline);
  parametricspline->SetPoints(ConvertMITKIntoVTKPointset(splinePointSet));
  m_SplineReferencePointSet = GenerateSplinePoints(parametricspline, splinePointSet, step1.first);
  
  mitk::PointSet::Pointer groundtruth;
  std::vector<vtkSmartPointer<vtkKochanekSpline>> kochVec;
  kochVec.push_back(xSpline);
  kochVec.push_back(ySpline);
  kochVec.push_back(zSpline);

  m_Controls.pointSplineSetListWidget->SetPointSetNode(this->GetDataStorage()->GetNamedNode("GroundTruthPoints"));
  m_Controls.selectedPointSetWidget->SetCurrentSelectedNode(this->GetDataStorage()->GetNamedNode("GroundTruthPoints"));
  // best in class bais, continuity, tension calc
  auto iter = kochVec.begin();
    for (double i = 0.0; i <= 1.0; i = i + 0.1)
    {
      for (double j = 0.0; j <= 1.0; j = j + 0.1)
      {
      for (double k = 0.0; k <= 1.0; k = k + 0.1)
      {
        iter->GetPointer()->SetDefaultBias(i);
        iter->GetPointer()->SetDefaultContinuity(j);
        iter->GetPointer()->SetDefaultTension(k);
        parametricspline->SetXSpline(iter->GetPointer());
        auto nxt = std::next(iter,1);
        parametricspline->SetYSpline(nxt->GetPointer());
        auto nxtnxt = std::next(nxt, 1);
        parametricspline->SetZSpline(nxtnxt->GetPointer()); 
        parametricspline->SetPoints(ConvertMITKIntoVTKPointset(splinePointSet));
        m_SplineReferencePointSet = GenerateSplinePoints(parametricspline, splinePointSet, step1.first);
        groundtruth = kdTreeLocator(m_Controls.pointSplineSetListWidget->GetPointSet(), m_SplineReferencePointSet, false);
        AVGEuclidian = calculateEuclideanDistance(groundtruth, m_SplineReferencePointSet);
        baisAvgEucli.insert({i, AVGEuclidian});
        continuityAvgEucli.insert({j, AVGEuclidian});
        tensionAvgEucli.insert({k, AVGEuclidian});
        qDebug() << "----------------------------------------------------------" << "\n";
        qDebug() << "Ccrrent kochanek spline: " << iter->GetPointer()->GetClassName() << "\n";
        qDebug() << "Current Bais : " << i << "\n";
        qDebug() << "Current Continuity : " << j << "\n";
        qDebug() << "Current Tension : " << k << "\n";
      }
      }
    }
  
 
  selected_bais = getMinimumOfMap(baisAvgEucli);
  selected_continuity = getMinimumOfMap(continuityAvgEucli);
  selected_tension = getMinimumOfMap(tensionAvgEucli);
  MITK_INFO << "Best-in-Class Bais Value for current Kochanek Spline: " << selected_bais << std::endl;
  MITK_INFO << "Best-in-Class Tension Value for current Kochanek Spline: " << selected_tension << std::endl;
  MITK_INFO << "Best-in-Class Continuity Value for current Kochanek Spline: " << selected_continuity << std::endl;

  xSpline->SetDefaultBias(selected_bais);
  xSpline->SetDefaultContinuity(selected_continuity);
  xSpline->SetDefaultTension(selected_tension);
  parametricspline->SetXSpline(xSpline);
  ySpline->SetDefaultBias(selected_bais);
  ySpline->SetDefaultContinuity(selected_continuity);
  ySpline->SetDefaultTension(selected_tension);
  parametricspline->SetYSpline(ySpline);
  zSpline->SetDefaultBias(selected_bais);
  zSpline->SetDefaultContinuity(selected_continuity);
  zSpline->SetDefaultTension(selected_tension);
  parametricspline->SetZSpline(zSpline);
  parametricspline->SetPoints(ConvertMITKIntoVTKPointset(splinePointSet));
  m_SplineReferencePointSet = GenerateSplinePoints(parametricspline, splinePointSet, step1.first);

  return m_SplineReferencePointSet;
}

mitk::SplineVtkMapper3D::Pointer SplineVisualisationPlugin::clearAllRenderwindowProps(mitk::BaseRenderer *renderer, mitk::SplineVtkMapper3D::Pointer splineVtkMapper)
{
    // Update Mapper with null Pointer 
    mitk::Point3D zp, zp1, zp2;
    zp[0] = zp[1] = zp[2] = 0;
    zp2 = zp1 = zp;
    mitk::PointSet::Pointer emptyPointset = mitk::PointSet::New();
    emptyPointset.GetPointer()->SetPoint(0, zp, 0);
    emptyPointset.GetPointer()->SetPoint(1, zp1, 0);
    emptyPointset.GetPointer()->SetPoint(2, zp2, 0);
    mitk::DataNode::Pointer emptyDatanode = mitk::DataNode::New();
    emptyDatanode->SetData(emptyPointset);
    emptyDatanode->SetName("EmptyDN");
    emptyDatanode->SetProperty("show contour", mitk::BoolProperty::New(false));
    splineVtkMapper->SetDataNode(emptyDatanode);
    emptyDatanode->SetMapper(mitk::BaseRenderer::StandardMapperSlot::Standard3D, splineVtkMapper);
    splineVtkMapper->UpdateSpline(); 
    this->m_DataStorage->Remove(this->GetDataStorage()->GetNamedNode(splineVtkMapper->GetDataNode()->GetName()));
    this->m_DataStorage->Add(splineVtkMapper->GetDataNode());
    renderer->GetVtkRenderer()->RemoveAllViewProps();
    renderer->ForceImmediateUpdate();
    mitk::RenderingManager::GetInstance()->AbortRendering();
    mitk::RenderingManager::GetInstance()->RequestUpdateAll();
    return splineVtkMapper;
}

double SplineVisualisationPlugin::getMinimumOfMap(std::map<double, double> inputMap)
{
    auto minIter = std::min_element(
    std::begin(inputMap), std::end(inputMap), [](const auto &l, const auto &r) { return l.second < r.second; });
    return minIter == inputMap.end() ? -1 : minIter->first;
}

// see for Reference @ https://www.mail-archive.com/mitk-users@lists.sourceforge.net/msg06119.html
double SplineVisualisationPlugin::getconvertedPixelSizeInMM(mitk::BaseRenderer *renderer,
                                                                   const mitk::Point3D &pos)
{
  renderer->GetVtkRenderer()->SetWorldPoint(pos[0], pos[1], pos[2], 1.0);
  renderer->GetVtkRenderer()->WorldToDisplay();
  double displayp[3];
  renderer->GetVtkRenderer()->GetDisplayPoint(displayp);
  displayp[0] += 1;
  renderer->GetVtkRenderer()->SetDisplayPoint(displayp);
  renderer->GetVtkRenderer()->DisplayToWorld();
  mitk::Point3D pos2;
  mitk::vtk2itk(renderer->GetVtkRenderer()->GetWorldPoint(), pos2);

  return pos.EuclideanDistanceTo(pos2);
}

void SplineVisualisationPlugin::CommonTubeRenderFunction(mitk::BaseRenderer *renderer,
                                                                vtkParametricSpline *spline,
                                                         mitk::PointSet::Pointer splinePointset)
{
  vtkSPtrNew(textPointInfo, vtkTextActor);
  vtkNew<vtkParametricFunctionSource> functionSource;
  functionSource->SetParametricFunction(spline);
  functionSource->SetUResolution(10 * m_SplineReferencePointSet->GetSize());
  functionSource->Update();
  // Add thickness to the resulting line.
  // vtkTubeFilter* profileTubes = vtkTubeFilter::New();
  // profileTubes->SetNumberOfSides(8);
  // profileTubes->SetInput(profileData);
  // profileTubes->SetRadius(.005);
  
  // Interpolate the scalars
  double rad;
  vtkNew<vtkTupleInterpolator> interpolatedRadius;
  interpolatedRadius->SetInterpolationTypeToLinear();
  interpolatedRadius->SetNumberOfComponents(6);
  rad = .2;
  interpolatedRadius->AddTuple(0, &rad);
  interpolatedRadius->AddTuple(1, &rad);
  interpolatedRadius->AddTuple(2, &rad);
  rad = .1;
  interpolatedRadius->AddTuple(3, &rad);
  interpolatedRadius->AddTuple(4, &rad);
  interpolatedRadius->AddTuple(5, &rad);

  // Generate the radius scalars
  vtkNew<vtkDoubleArray> tubeRadius;
  unsigned int n = functionSource->GetOutput()->GetNumberOfPoints();
  tubeRadius->SetNumberOfTuples(n);
  tubeRadius->SetName("TubeRadius");
  auto tMin = interpolatedRadius->GetMinimumT();
  auto tMax = interpolatedRadius->GetMaximumT();
  double r;
  for (unsigned int i = 0; i < n; ++i)
  {
    auto t = (tMax - tMin) / (n - 1) * i + tMin;
    interpolatedRadius->InterpolateTuple(t, &r);
    tubeRadius->SetTuple1(i, r);
  }

  // Add the scalars to the polydata
  auto tubePolyData = functionSource->GetOutput();
  tubePolyData->GetPointData()->AddArray(tubeRadius);
  tubePolyData->GetPointData()->SetActiveScalars("TubeRadius");
  // Create the tubes
  vtkNew<vtkTubeFilter> tuber;
  tuber->SetInputData(tubePolyData);
  tuber->SetNumberOfSides(m_SplineReferencePointSet->GetSize());
  tuber->SetVaryRadiusToVaryRadiusByAbsoluteScalar();
  tuber->SetProgressText("Test Spline Tube");
  tuber->UpdateDataObject();
  // Setup actors and mappers
  vtkNew<vtkPolyDataMapper> lineMapper;
  lineMapper->SetInputData(tubePolyData);
  lineMapper->SetScalarRange(tubePolyData->GetScalarRange());

  vtkNew<vtkPolyDataMapper> tubeMapper;
  tubeMapper->SetInputConnection(tuber->GetOutputPort());
  tubeMapper->SetScalarRange(tubePolyData->GetScalarRange());

  // Actor for the Line
  vtkNew<vtkActor> lineActor;
  lineActor->SetMapper(lineMapper);
  lineActor->GetProperty()->SetLineWidth(5);
  // Actor for the Tube
  vtkNew<vtkActor> tubeActor;
  vtkNew<vtkProperty> vtkproper;
  vtkproper->SetLineWidth(0.5f);
  tubeActor->SetMapper(tubeMapper);
  tubeActor->GetProperty()->SetOpacity(0.6);
  tubeActor->SetProperty(vtkproper);

  // get the standard baserenderer, specifically the 3D part of the QmitkRenderWindow
  renderer->mitk::BaseRenderer::GetInstance(GetRenderWindowPart()->GetQmitkRenderWindow("3d")->GetRenderWindow());

   // Reference Points Q string
  QtempString = VtkQStringTextBlock(splinePointset, m_SplineReferencePointSet);
  textPointInfo->SetInput(QtempString.toLocal8Bit().data());
  textPointInfo->GetTextProperty()->SetFontSize(18);
  textPointInfo->GetTextProperty()->SetJustificationToLeft();
  textPointInfo->GetTextProperty()->SetVerticalJustificationToBottom();
  textPointInfo->GetTextProperty()->BoldOn();
  textPointInfo->GetTextProperty()->SetColor(1, 1, 1);

  // changes to the name so that the datastorage can copy the datanode
  mitk::DataNode::Pointer Referencepointsdatanode = mitk::DataNode::New();
  Referencepointsdatanode->SetData(m_SplineReferencePointSet);
  Referencepointsdatanode->SetProperty("line width", mitk::IntProperty::New(2));
  Referencepointsdatanode->SetProperty("pointsize", mitk::IntProperty::New(5));
  Referencepointsdatanode->SetName("Selected Measured Points (Tube)");

  vtkSmartPointer<vtkFloatArray> textureCoordinates = vtkSmartPointer<vtkFloatArray>::New();
  textureCoordinates->SetNumberOfComponents(2);
  textureCoordinates->SetName("TextureCoordinates");

  // Generate MITK surface
  mitk::Surface::Pointer surfaceToPutTextureOn = mitk::Surface::New();
  surfaceToPutTextureOn->SetVtkPolyData(static_cast<vtkPolyData *>(tuber->GetOutput()));

  // execute combined Update for Tube Mapper
  mitk::TubeGraph::Pointer tubeGraph = mitk::TubeGraph::New(); 
  tubeGraph->SetProperty("Tube Graph.Visualization Information", mitk::StringProperty::New("Spline Tube"));
  tubeGraph->Clone();
  tubeGraph->SetReleaseDataFlag(true);
  Referencepointsdatanode->SetProperty("Tube Graph.Visualization Information",
                                       tubeGraph.GetPointer()->GetProperty("Tube Graph.Visualization Information"));
  mitk::TubeGraphVtkMapper3D::Pointer tubegraphVTKmapper = mitk::TubeGraphVtkMapper3D::New();
  // execute combined Update for Spline Mapper
  mitk::SplineVtkMapper3D::Pointer splineVTKmapper = mitk::SplineVtkMapper3D::New();
  // execute combined Update for Spline Tip Mapper 
  mitk::SplineVtkMapper3D::Pointer TipSplineVtkMapper = mitk::SplineVtkMapper3D::New();

  // generate coordinates assuming that the tube and texture can be mapped 1 to 1
  /* int dims = splineVTKmapper->GetData()->GetTimeSteps();
  for (unsigned int j = 0; j < dims; ++j)
  {
    for (unsigned int i = 0; i < dims; ++i)
    {
      int pixelID = i + j * dims;
      float xNorm = (((float)i) / dims);
      float yNorm = ((float)j) / dims;
      textureCoordinates->InsertTuple2(pixelID, xNorm, yNorm);

    }
  }*/
  // convert Datanode
  splineVTKmapper->SetDataNode(Referencepointsdatanode);
  splineVTKmapper->SetSplineResolution(m_splineresolution);
  splineVTKmapper->UpdateSpline();
  //tubegraphdataInteractor->SetDataNode(splineVTKmapper->GetDataNode());
  //tubegraphdataInteractor->SetActionMode(mitk::TubeGraphDataInteractor::ActionMode::AttributationMode);
  //tubegraphdataInteractor->SetActivationMode(mitk::TubeGraphDataInteractor::ActivationMode::Points);
  tubegraphVTKmapper->SetDataNode(Referencepointsdatanode); // splineVTKmapper->GetDataNode()
  tubegraphVTKmapper->ApplyProperties(tubeActor, renderer);
  tubegraphVTKmapper->ApplyShaderProperties(renderer);
  //tubegraphVTKmapper->SetObjectName("3d Tube Visualisation");
  //tubegraphVTKmapper->SetDefaultProperties(splineVTKmapper->GetDataNode(), renderer);
  //tubegraphVTKmapper->ApplyProperties(lineActor, renderer);

  auto tubegraph = tubegraphVTKmapper->GetInput();
  auto vtkprop = tubegraphVTKmapper->GetVtkProp(renderer);
  Referencepointsdatanode->SetMapper(mitk::BaseRenderer::StandardMapperSlot::Standard3D, tubegraphVTKmapper);


  // add all datanodes to the standalone datastorage
  if (!(m_reExecute))
  {
    this->GetDataStorage()->Add(tubegraphVTKmapper->GetDataNode());
    if (m_Controls.NumEMTrackSensorCombobox->isEnabled() &&
        m_Controls.checkBoxEnableTipEMTracking->isChecked()) // checkBoxEnableTipEMTracking
    {
      this->GetDataStorage()->Add(TipSplineVtkMapper->GetDataNode());
    }
    for (int i = 0; i < this->GetDataStorage()->GetAll()->Size(); i++)
    {
      this->m_DataStorage->Add(this->GetDataStorage()->GetAll()->GetElement(i).GetPointer());
    }
  }
  else
  {
    this->GetDataStorage()->Remove(this->GetDataStorage()->GetNamedNode(tubegraphVTKmapper->GetDataNode()->GetName()));
    this->GetDataStorage()->Add(tubegraphVTKmapper->GetDataNode());

    if (m_Controls.NumEMTrackSensorCombobox->isEnabled() &&
        m_Controls.checkBoxEnableTipEMTracking->isChecked()) // checkBoxEnableTipEMTracking
    {
      this->GetDataStorage()->Remove(this->GetDataStorage()->GetNamedNode(TipSplineVtkMapper->GetDataNode()->GetName()));
      this->GetDataStorage()->Add(TipSplineVtkMapper->GetDataNode());
    }
  }

  renderer->SetDataStorage(this->m_DataStorage);
  renderer->SetMapperID(mitk::BaseRenderer::StandardMapperSlot::Standard3D);
  // add standalone datastorage to the RenderingManager
  mitk::RenderingManager::GetInstance()->SetDataStorage(this->m_DataStorage);

  this->m_reExecute = true;
 
  if (m_Controls.checkBoxVTKVisualisation->isChecked())
  {
    // Setup render window, renderer, and interactor
    vtkNew<vtkNamedColors> colors;
    vtkNew<vtkRenderer> vtkrenderer;
    vtkrenderer->UseHiddenLineRemovalOn();
    vtkNew<vtkRenderWindow> renderWindow;
    renderWindow->AddRenderer(vtkrenderer);
    renderWindow->SetSize(1000, 900);
    renderWindow->SetWindowName("TubesFromSplines");

    vtkNew<vtkRenderWindowInteractor> renderWindowInteractor;
    renderWindowInteractor->SetRenderWindow(renderWindow);
    vtkrenderer->AddActor(lineActor);
    vtkrenderer->AddActor(tubeActor);
    vtkrenderer->SetBackground(colors->GetColor3d("SlateGray").GetData());
    // Correct the vtkwindow positioning of the textPointInfo
    int *winSize = renderWindow->GetSize();
    double size[2] = {0};
    textPointInfo->GetSize(vtkrenderer, size);
    textPointInfo->SetPosition(winSize[0] - size[0] - 30, winSize[1] - size[1] - 10);
    // Render the scene
    renderWindowInteractor->Initialize();
    renderWindow->Render();
    renderWindowInteractor->Start();
    
  }
}

QString SplineVisualisationPlugin::setPointSetText()
{
  bool ok;
  // Enter the name of the point set
  QString pointsetText = QInputDialog::getText(QApplication::activeWindow(),
                                               tr("Add point set..."),
                                               tr("Enter name for the point set"),
                                               QLineEdit::Normal,
                                               tr("Spline Anchor PointSet"),
                                               &ok);
  if (!ok || pointsetText.isEmpty())
  {
    QMessageBox msgWarning;
    msgWarning.setText("Warning message:\n Point set name was empty. Stopping operation.");
    msgWarning.setIcon(QMessageBox::Warning);
    msgWarning.setWindowTitle("Warning: no point set name ");
    msgWarning.exec();
    return NULL;
  }

  return pointsetText;
}

void SplineVisualisationPlugin::CommonSplineRenderFunction(mitk::BaseRenderer *renderer)
{
  if (m_reExecute)
  {
    this->GetDataStorage()->Remove(this->GetDataStorage()->GetNamedNode("Spline Anchor PointSet")); // Referencepointsdatanode3D
    this->GetDataStorage()->Remove(this->GetDataStorage()->GetNamedNode("Selected Measured Points"));
    this->GetDataStorage()->Remove(this->GetDataStorage()->GetNamedNode("CSV Points Datanode"));
    renderer->InitRenderer(renderer->GetVtkRenderer()->GetRenderWindow());
  }
  int i = 0;
  bool ok_method;
  string windowName = "";
  mitk::PointSet::Pointer splinePointSet = mitk::PointSet::New();
  mitk::PointSet::Pointer tipPointSet = mitk::PointSet::New();
  vector<mitk::Point3D> selectedDataset;
  vtkSPtrNew(textPointInfo, vtkTextActor);
  QString pointsetText;
  QStringList qAllDatasetsStringList;
  qAllDatasetsStringList.append("Select a CSV File...");
  qAllDatasetsStringList.append("Current selected pointset dataset (Widget)");

  QString datasetSelectionText = QInputDialog::getItem(QApplication::activeWindow(),
                                                       tr("Select a Method..."),
                                                       tr("Select the Method of the dataset retrival:"),
                                                       qAllDatasetsStringList,
                                                       1,
                                                       false,
                                                       &ok_method);

  if (!ok_method)
  {
    return;
  }
  if (datasetSelectionText.toStdString() == "Select a CSV File..." && ok_method)
  {
    mitk::PointSet::Pointer tempPointSet = StartReadPointSet();

    for (auto iter = tempPointSet->Begin(); iter != tempPointSet->End(); iter++)
    {
      // aquire the mitk 3d Point
      if (iter.Index() % 5 == 0)
      {
        MITK_INFO << "Selected Subset CSV Pointset " << iter.Value()[0] << " " << iter.Value()[1] << " "
                  << iter.Value()[2] << std::endl;
        splinePointSet->InsertPoint(i, iter.Value(), 0);
        i++;
      }
    }
    pointsetText = setPointSetText();
    windowName = "CSV import spline";
  }
  if (datasetSelectionText.toStdString() == "Current selected pointset dataset (Widget)" && ok_method)
  {
    if (m_Controls.pointSplineSetListWidget->GetPointSet() == nullptr ||
        m_Controls.selectedPointSetWidget->GetSelectedNode()->GetData() == nullptr)
    {
      QMessageBox msgError;
      msgError.setText("Error Message: \n No currently selected pointset datanode available! \n Select a Dataset "
                       "or restart application.");
      msgError.setIcon(QMessageBox::Critical);
      msgError.setWindowTitle("Error");
      msgError.exec();
      return;
    }
    mitk::DataNode::Pointer tempSelectedDN = mitk::DataNode::New();
    tempSelectedDN->SetData(m_Controls.selectedPointSetWidget->GetSelectedNode()->GetData());
    splinePointSet = m_Controls.pointSplineSetListWidget->GetPointSet();
    pointsetText = setPointSetText();
    windowName = "Current selected pointset dataset (Widget) Spline";
  }
  if (pointsetText == NULL)
  {
    return;
  }
  

  // standalone vtk window
  vtkNew<vtkNamedColors> colors;
  vtkRenderer *vtkrenderer = vtkRenderer::New();
  // Create a polydata to store everything in and update
  vtkNew<vtkPolyData> polyData;
  polyData->SetPoints(ConvertMITKIntoVTKPointset(splinePointSet));
  polyData->UpdatePointGhostArrayCache();
  // adjust anchorpoint set size if needed
  if (m_Controls.totalAnchorpointsSpinBox->isEnabled() && m_Controls.checkBoxEnableAnchorselection->isChecked())
  {
    splinePointSet = GenerateAdditionalAnchorpoints(splinePointSet);
  }

  // DataNode added to the DataStorage
  mitk::DataNode::Pointer Anchorpointsdatanode = mitk::DataNode::New();
  Anchorpointsdatanode->SetName(pointsetText.toStdString());
  Anchorpointsdatanode->SetColor(1.0f, 1.0f, 0.0f); // red
  Anchorpointsdatanode->SetProperty("pointsize", mitk::FloatProperty::New(5.0));
  Anchorpointsdatanode->SetProperty("contoursize", mitk::FloatProperty::New(2.0));
  Anchorpointsdatanode->SetProperty("show contour", mitk::BoolProperty::New(true));
  if (m_Controls.NumEMTrackSensorCombobox->isEnabled() &&
      m_Controls.checkBoxEnableTipEMTracking->isChecked()) // checkBoxEnableTipEMTracking
  {
    // Get the Pointset for the tip of the endoscope only
    double iterCounter = (m_Controls.NumEMTrackSensorCombobox->currentIndex() + 3);
    auto iterSp = splinePointSet.GetPointer()->End();
    while (iterSp != splinePointSet.GetPointer()->Begin())
    {
      --iterSp;
      if (iterCounter != 0)
      {
        iterCounter--;
        mitk::Point3D temppoint;
        FillVector3D(temppoint, iterSp.Value()[0], iterSp.Value()[1], iterSp.Value()[2]);
        MITK_INFO << "index: " << iterSp.Index() << " temppoint: " << temppoint[0] << " " << temppoint[1] << " "
                  << temppoint[2] << std::endl;
        tipPointSet.GetPointer()->InsertPoint(iterSp.Index(), temppoint);
      }
    }
    bool flag = true;
    for (auto iter = tipPointSet.GetPointer()->Begin(); iter != tipPointSet.GetPointer()->End(); iter++)
    {
      if (flag)
      {
        iter++;
        flag = false;
      }
      splinePointSet.GetPointer()->RemovePointIfExists(iter.Index(), 0);
    }
  }
  else
  {
    Anchorpointsdatanode->SetData(splinePointSet);
  }
  this->GetDataStorage()->Add(Anchorpointsdatanode);

  vtkNew<vtkSplineWidget2> splineWidget;
  vtkNew<vtkSplineRepresentation> splineRepresentation;
  vtkNew<vtkRenderWindowInteractor> renderWindowInteractor;
  vtkNew<vtkParametricFunctionSource> functionSource;
  vtkNew<vtkParametricSpline> parametricspline;
  if (m_Controls.VisMethodcomboBox->currentIndex() == 2)
  {
    vtkNew<vtkSCurveSpline> xSpline;
    vtkNew<vtkSCurveSpline> ySpline;
    vtkNew<vtkSCurveSpline> zSpline;

    parametricspline->SetXSpline(xSpline);
    parametricspline->SetYSpline(ySpline);
    parametricspline->SetZSpline(zSpline);
    parametricspline->SetPoints(ConvertMITKIntoVTKPointset(splinePointSet));
    m_SplineReferencePointSet = GenerateSplinePoints(parametricspline, splinePointSet, step1.first);

  }
  if (m_Controls.VisMethodcomboBox->currentIndex() == 3)
  {
    QMessageBox infoBox;
    infoBox.setText("Info Message: \n Kochanek Bais, Tention, Confidence values are not optimal. Should the optimisation procedure be applied to the current Kochanek Spline?");
    infoBox.setIcon(QMessageBox::Information);
    infoBox.setWindowTitle("Kochanek Optimisation");
    infoBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
    infoBox.setDefaultButton(QMessageBox::Yes);
    auto returnValue = infoBox.exec();

    if (returnValue == QMessageBox::Yes)
    {
      m_SplineReferencePointSet = getKochanekOptimisations(parametricspline, splinePointSet);
    }
    else {
    // first initialisation
    vtkSmartPointer<vtkKochanekSpline> xSpline = vtkSmartPointer<vtkKochanekSpline>::New();
    vtkSmartPointer<vtkKochanekSpline> ySpline = vtkSmartPointer<vtkKochanekSpline>::New();
    vtkSmartPointer<vtkKochanekSpline> zSpline = vtkSmartPointer<vtkKochanekSpline>::New();

    parametricspline->SetXSpline(xSpline);
    parametricspline->SetYSpline(ySpline);
    parametricspline->SetZSpline(zSpline);
    parametricspline->SetPoints(ConvertMITKIntoVTKPointset(splinePointSet));
    m_SplineReferencePointSet = GenerateSplinePoints(parametricspline, splinePointSet, step1.first);
    }

  }
  else if (m_Controls.VisMethodcomboBox->currentIndex() == 4)
  {
    // the spline class Range with absolute values
    vtkNew<vtkCardinalSpline> xSpline;
    vtkNew<vtkCardinalSpline> ySpline;
    vtkNew<vtkCardinalSpline> zSpline;
   
    parametricspline->SetXSpline(xSpline);
    parametricspline->SetYSpline(ySpline);
    parametricspline->SetZSpline(zSpline);
    parametricspline->SetPoints(ConvertMITKIntoVTKPointset(splinePointSet));
    m_SplineReferencePointSet = GenerateSplinePoints(parametricspline, splinePointSet, step1.first);
  }
  else
  { // parametric spline class
    parametricspline->SetPoints(ConvertMITKIntoVTKPointset(splinePointSet));
    // An interactor
    splineRepresentation->SetParametricSpline(parametricspline);
    splineWidget->SetRepresentation(splineRepresentation);
    splineWidget->SetInteractor(renderWindowInteractor);
    // get anchor and reference Points from the spline
    m_SplineReferencePointSet = GenerateSplinePoints(parametricspline, splinePointSet, step1.first);
    // Parametric function for spline
    functionSource->SetParametricFunction(parametricspline);
    functionSource->Update();

    if (m_Controls.VisMethodcomboBox->currentIndex() == 1)
    {
      CommonTubeRenderFunction(this->renderer, parametricspline, splinePointSet);
      return;
    }
  }

  splineWidget->SetRepresentation(splineRepresentation);
  splineWidget->SetInteractor(renderWindowInteractor);
  splineWidget->SetPriority(1.0);
  splineWidget->KeyPressActivationOff();

  functionSource->SetParametricFunction(parametricspline);
  functionSource->SetUResolution(500);
  functionSource->SetVResolution(500);
  functionSource->SetWResolution(500);
  functionSource->Update();

  // Reference Points Q string
  QtempString = VtkQStringTextBlock(splinePointSet, m_SplineReferencePointSet);
  textPointInfo->SetInput(QtempString.toLocal8Bit().data());
  textPointInfo->GetTextProperty()->SetFontSize(18);
  textPointInfo->GetTextProperty()->SetJustificationToLeft();
  textPointInfo->GetTextProperty()->SetVerticalJustificationToBottom();
  textPointInfo->GetTextProperty()->BoldOn();
  textPointInfo->GetTextProperty()->SetColor(1, 1, 1);

  // Poly data Mapper
  vtkNew<vtkPolyDataMapper> mapper;
  mapper->SetInputConnection(functionSource->GetOutputPort());
  // Actor
  vtkNew<vtkActor> splineActor;
  splineActor->SetMapper(mapper);
  splineActor->GetProperty()->SetColor(colors->GetColor3d("Yellow").GetData());
  splineActor->GetProperty()->SetRepresentationToWireframe();
  splineActor->GetProperty()->SetLineWidth(3.0);
  splineActor->GetProperty()->SetColor(1.0, 0.0, 0.0);
  splineActor->GetMapper()->SetInputConnection(functionSource->GetOutputPort());
  vtkNew<vtkPolyDataMapper> polydatamapper;
  polydatamapper->SetInputConnection(functionSource->GetOutputPort());
  polydatamapper->SetInputData(polyData);
  // Setup Anchor Point sphere
  vtkNew<vtkSphereSource> sphereAnchorPoint;
  sphereAnchorPoint->SetPhiResolution(21);
  sphereAnchorPoint->SetThetaResolution(21);
  sphereAnchorPoint->SetRadius(2.0);
  sphereAnchorPoint->GetInput();
  sphereAnchorPoint->SetInputConnection(functionSource->GetOutputPort());
  vtkNew<vtkGlyph3DMapper> pointMapper;
  pointMapper->SetInputData(polyData);
  pointMapper->SetInputConnection(functionSource->GetOutputPort());
  // vtkActor
  vtkNew<vtkActor> pointActor;
  pointActor->SetMapper(pointMapper);
  pointActor->GetProperty()->SetColor(colors->GetColor3d("White").GetData());
  vtkrenderer->AddActor(splineActor);
  vtkrenderer->AddActor(pointActor);

  // Setup render window, renderer, and interactor
  vtkNew<vtkRenderWindow> vtkrenderWindow;
  vtkrenderWindow->AddRenderer(vtkrenderer);
  vtkrenderWindow->SetWindowName(windowName.c_str());
  // vtkRenderWindow Interactor
  renderWindowInteractor->SetRenderWindow(vtkrenderWindow);
  vtkrenderer->AddActor(textPointInfo);
  vtkrenderer->SetBackground(colors->GetColor3d("Black").GetData());
  // get the standard baserenderer the 3D partof the QmitkRenderWindow
  renderer->mitk::BaseRenderer::GetInstance(GetRenderWindowPart()->GetQmitkRenderWindow("3d")->GetRenderWindow());
  mitk::DataNode::Pointer EndTipPointsdatanode = mitk::DataNode::New();
  if (m_Controls.NumEMTrackSensorCombobox->isEnabled() &&
      m_Controls.checkBoxEnableTipEMTracking->isChecked()) // checkBoxEnableTipEMTracking
  {
    // changes to the name so that the datastorage can copy the datanode
    EndTipPointsdatanode->SetData(tipPointSet);
    EndTipPointsdatanode->SetProperty("color", mitk::ColorProperty::New(0.0f, 0.5f, 0.0f)); // set to green
    EndTipPointsdatanode->SetProperty("line width", mitk::IntProperty::New(2));
    EndTipPointsdatanode->SetProperty("pointsize", mitk::IntProperty::New(5));
    EndTipPointsdatanode->SetProperty("show contour", mitk::BoolProperty::New(true));
    EndTipPointsdatanode->SetName("Tip Points");
  }
  // changes to the name so that the datastorage can copy the datanode
  mitk::DataNode::Pointer Referencepointsdatanode = mitk::DataNode::New();
  Referencepointsdatanode->SetData(m_SplineReferencePointSet);
  Referencepointsdatanode->SetProperty("color", mitk::ColorProperty::New(0.0f, 0.0f, 1.0f)); // set to blue
  Referencepointsdatanode->SetProperty("line width", mitk::IntProperty::New(2));
  Referencepointsdatanode->SetProperty("pointsize", mitk::IntProperty::New(5));
  Referencepointsdatanode->SetName("Selected Measured Points");

  // execute combined Update for Spline Mapper
  mitk::SplineVtkMapper3D::Pointer splineVtkMapper = mitk::SplineVtkMapper3D::New();
  mitk::SplineVtkMapper3D::Pointer TipSplineVtkMapper = mitk::SplineVtkMapper3D::New();

  // convert Reference Datanode
  splineVtkMapper->SetDataNode(Referencepointsdatanode);
  splineVtkMapper->SetSplineResolution(m_splineresolution);
  Referencepointsdatanode->SetMapper(mitk::BaseRenderer::StandardMapperSlot::Standard3D, splineVtkMapper);
  splineVtkMapper->UpdateSpline();

  if (m_Controls.NumEMTrackSensorCombobox->isEnabled() && m_Controls.checkBoxEnableTipEMTracking->isChecked()) // checkBoxEnableTipEMTracking
  {
    // convert Reference Datanode
    TipSplineVtkMapper->SetDataNode(EndTipPointsdatanode);
    TipSplineVtkMapper->SetSplineResolution(m_splineresolution);
    EndTipPointsdatanode->SetMapper(mitk::BaseRenderer::StandardMapperSlot::Standard3D, TipSplineVtkMapper);
    TipSplineVtkMapper->UpdateSpline();
  }
  // add all datanodes to the standalone datastorage
  if (!(m_reExecute))
  {
    this->GetDataStorage()->Add(splineVtkMapper->GetDataNode());
    m_SplineVtkMapper = splineVtkMapper;
    if (m_Controls.NumEMTrackSensorCombobox->isEnabled() && m_Controls.checkBoxEnableTipEMTracking->isChecked()) 
    {
      this->GetDataStorage()->Add(TipSplineVtkMapper->GetDataNode());
    }
    for (int i = 0; i < this->GetDataStorage()->GetAll()->Size(); i++)
    {
      this->m_DataStorage->Add(this->GetDataStorage()->GetAll()->GetElement(i).GetPointer());
    }
    this->m_reExecute = true;
  }
  else
  {
    // TODO Test like this
    // first remove old datanode from general datastorage
    this->GetDataStorage()->Remove(this->GetDataStorage()->GetNamedNode(m_SplineVtkMapper->GetDataNode()->GetName()));
    // second adjust spline vtk mapper with new empty datanode
    m_SplineVtkMapper = clearAllRenderwindowProps(renderer, m_SplineVtkMapper);
    // third, add converted datanode to standalone datastorage 
    // fourth, add new daatanode to standalone datastorage 
    // this->GetDataStorage()->Remove(this->GetDataStorage()->GetNamedNode(splineVtkMapper->GetDataNode()->GetName()));
    if (splineVtkMapper->GetDataNode() != m_SplineVtkMapper->GetDataNode())
    {
      this->m_DataStorage->Add(splineVtkMapper->GetDataNode());
    }
    
    if (m_Controls.NumEMTrackSensorCombobox->isEnabled() && m_Controls.checkBoxEnableTipEMTracking->isChecked()) // checkBoxEnableTipEMTracking
    {
      this->GetDataStorage()->Remove(this->GetDataStorage()->GetNamedNode(TipSplineVtkMapper->GetDataNode()->GetName()));
      this->GetDataStorage()->Add(TipSplineVtkMapper->GetDataNode());
    }
    this->m_reExecute = false;
  }

  renderer->SetDataStorage(this->m_DataStorage);
  renderer->SetMapperID(mitk::BaseRenderer::StandardMapperSlot::Standard3D);
  // add standalone datastorage to the RenderingManager
  mitk::RenderingManager::GetInstance()->SetDataStorage(this->m_DataStorage);

  if (m_Controls.checkBoxVTKVisualisation->isChecked())
  {
    // A interactor pipeline
    splineWidget->SetInteractor(renderWindowInteractor);
    // vtk Render and Window interactor
    vtkrenderer->ResetCamera();
    vtkrenderWindow->SetSize(1000, 900);
    vtkrenderWindow->AddRenderer(vtkrenderer);
    // Render the scene
    renderWindowInteractor->SetRenderWindow(vtkrenderWindow);
    // Correct the vtkwindow positioning of the textPointInfo
    int *winSize = vtkrenderWindow->GetSize();
    double size[2] = {0};
    textPointInfo->GetSize(vtkrenderer, size);
    textPointInfo->SetPosition(winSize[0] - size[0] - 30, winSize[1] - size[1] - 10);
    // Render the scene
    vtkrenderWindow->Render();
    splineWidget->On();
    renderWindowInteractor->Initialize();
    renderWindowInteractor->Start();
  }
  // Error Calculation: RMSE, MSE, Euclidian Distance, Jitter
  if (this->GetDataStorage()->GetNamedNode("GroundTruthPoints") != nullptr)
  {
    m_Controls.pointSplineSetListWidget->SetPointSetNode(this->GetDataStorage()->GetNamedNode("GroundTruthPoints"));
    m_Controls.selectedPointSetWidget->SetCurrentSelectedNode(
      this->GetDataStorage()->GetNamedNode("GroundTruthPoints"));
    CalculateParametricErrorMeasure(m_Controls.pointSplineSetListWidget->GetPointSet(), m_SplineReferencePointSet);
  }
  else
  {
    QMessageBox msgError;
    msgError.setText("Error Message: \n No Ground Truth Points datanode available! \n Open the Dataset "
                     "or restart application.");
    msgError.setIcon(QMessageBox::Critical);
    msgError.setWindowTitle("Error");
    msgError.exec();
  }
  mitk::RenderingManager::GetInstance()->RequestUpdateAll();
}

double SplineVisualisationPlugin::calculateJitter(mitk::PointSet::Pointer groundtruth,
                                                         mitk::PointSet::Pointer measuredvalues)
{
  std::list<double> stdDeviation;
  double sum = 0.0, mean, variance = 0.0, AVGstdDeviation;
  int i;
  for (auto iterGT = groundtruth.GetPointer()->Begin(); iterGT != groundtruth.GetPointer()->End(); iterGT++)
  {
    for (auto iterMV = measuredvalues.GetPointer()->Begin(); iterMV != measuredvalues.GetPointer()->End(); iterMV++)
    {
      double val[6] = {iterGT.Value()[0],
                       iterGT.Value()[1],
                       iterGT.Value()[2],
                       iterMV.Value()[0],
                       iterMV.Value()[1],
                       iterMV.Value()[2]};

      int size_of_array = sizeof(val) / sizeof(val[0]);

      for (i = 0; i < size_of_array; ++i)
      {
        sum += val[i];
      }
      mean = sum / size_of_array;

      for (i = 0; i < size_of_array; ++i)
      {
        variance += pow(val[i] - mean, 2);
      }

      variance = variance / size_of_array;

      stdDeviation.push_back(sqrt(variance));
    }
  }

  return (std::accumulate(std::begin(stdDeviation), std::end(stdDeviation), 0.0)) / stdDeviation.size();
}

double SplineVisualisationPlugin::calculateEuclideanDistance(mitk::PointSet::Pointer groundtruth,
                                                                    mitk::PointSet::Pointer measuredvalues)
{
  std::list<double> allEuclidanDistances;
  int numberofValues = groundtruth.GetPointer()->GetSize();
  // Calculating the euclidian distance between two points
  // d(P1, P2) = (x2-x1)^2 + (y2-y1)^2 + (z2-z1)^2.
  for (auto iterGT = groundtruth.GetPointer()->Begin(); iterGT != groundtruth.GetPointer()->End(); iterGT++)
  {
    for (auto iterMV = measuredvalues.GetPointer()->Begin(); iterMV != measuredvalues.GetPointer()->End(); iterMV++)
    {
      allEuclidanDistances.push_back(pow(iterGT.Value()[0] - iterMV.Value()[0], 2) +
                                     pow(iterGT.Value()[1] - iterMV.Value()[1], 2) +
                                     pow(iterGT.Value()[2] - iterMV.Value()[2], 2));
    }
  }
  return ((std::accumulate(std::begin(allEuclidanDistances), std::end(allEuclidanDistances), 0.0)) / numberofValues);
}

// \brief Calculate the AVG Mean of the diffrence (Error)
mitk::Point3D SplineVisualisationPlugin::calculateMSE(mitk::PointSet::Pointer groundtruth,
                                                             mitk::PointSet::Pointer measuredvalues)
{
  int numberOfEntries = groundtruth->GetSize();
  std::list<double> xSquareDiffrence;
  std::list<double> ySquareDiffrence;
  std::list<double> zSquareDiffrence;
  mitk::Point3D outputAVG;

  for (auto iterGT = groundtruth.GetPointer()->Begin(); iterGT != groundtruth.GetPointer()->End(); iterGT++)
  {
    for (auto iterMV = measuredvalues.GetPointer()->Begin(); iterMV != measuredvalues.GetPointer()->End(); iterMV++)
    {
      xSquareDiffrence.push_back(pow(iterGT.Value()[0] - iterMV.Value()[0], 2));
      ySquareDiffrence.push_back(pow(iterGT.Value()[1] - iterMV.Value()[1], 2));
      zSquareDiffrence.push_back(pow(iterGT.Value()[2] - iterMV.Value()[2], 2));
    }
  }
  if (m_debug)
  {
    MITK_INFO << "Test x: " << std::accumulate(std::begin(xSquareDiffrence), std::end(xSquareDiffrence), 0.0) << std::endl;
    MITK_INFO << "Test y: " << std::accumulate(std::begin(ySquareDiffrence), std::end(ySquareDiffrence), 0.0) << std::endl;
    MITK_INFO << "Test z: " << std::accumulate(std::begin(zSquareDiffrence), std::end(zSquareDiffrence), 0.0) << std::endl;
  }
  outputAVG[0] = (std::accumulate(std::begin(xSquareDiffrence), std::end(xSquareDiffrence), 0.0)) / numberOfEntries;
  outputAVG[1] = (std::accumulate(std::begin(ySquareDiffrence), std::end(ySquareDiffrence), 0.0)) / numberOfEntries;
  outputAVG[2] = (std::accumulate(std::begin(zSquareDiffrence), std::end(zSquareDiffrence), 0.0)) / numberOfEntries;

  return outputAVG;
}

mitk::Point3D SplineVisualisationPlugin::calculateRMSE(mitk::Point3D AVGMSE)
{
  mitk::Point3D outputPoint;
  FillVector3D(outputPoint, sqrt(AVGMSE[0]), sqrt(AVGMSE[1]), sqrt(AVGMSE[2]));
  return outputPoint;
}

mitk::PointSet::Pointer SplineVisualisationPlugin::kdTreeLocator(mitk::PointSet::Pointer groundtruth,
                                                                 mitk::PointSet::Pointer measuredvalues,
                                                                 bool writeToFile)
{
  mitk::PointSet::Pointer outputPointSet = mitk::PointSet::New();

  vtkNew<vtkPolyData> polyGTData;
  polyGTData->SetPoints(ConvertMITKIntoVTKPointset(groundtruth));

  vtkNew<vtkKdTreePointLocator> locatorGT;
  locatorGT->SetDataSet(polyGTData);

  double x[3];
  for (auto iterMV = measuredvalues.GetPointer()->Begin(); iterMV != measuredvalues.GetPointer()->End(); iterMV++)
  {
    x[0] = iterMV.Value()[0];
    x[1] = iterMV.Value()[1];
    x[2] = iterMV.Value()[2];
    auto cPlocator = locatorGT->FindClosestPoint(x); // mitk::PointLocator::IdType
    mitk::Point3D tempPoint(polyGTData->GetPoint(cPlocator));
    outputPointSet->InsertPoint(tempPoint, 0);
    if (m_debug)
    {
      MITK_INFO << "New Closest Points values @ " << iterMV.Index() << " : "
                << " x: " << tempPoint[0] << " y: " << tempPoint[1] << " z: " << tempPoint[2] << std::endl;
    }
    
  }
  outputPointSet->SetObjectName("Closest GT Point values");
  if (writeToFile)
  {
    WriteToCSVFile(outputPointSet);
  }

  return outputPointSet;
}

double SplineVisualisationPlugin::roundUp(double value)
{
  const double multiplier = std::pow(10.0, 2);
  return std::round(value * multiplier) / multiplier;
}

void SplineVisualisationPlugin::CalculateParametricErrorMeasure(mitk::PointSet::Pointer groundtruth,
                                                                       mitk::PointSet::Pointer measuredvalues)
{ // calculate euclidian distance between ground truth and measured spline then make countour between each point
  // take only the points that are nearest to each other
  MITK_INFO << "-----------------------------------(AVG MSE & Euclidean Distance)-----------------------------------"
            << std::endl;
  MITK_INFO << "Size of Groundtruth Values: " << groundtruth->GetSize() << " ; "
            << " Size of Measured Values : " << measuredvalues->GetSize() << std::endl;
  // if unequal nearest neighbour searches was a k - d - tree.
  if (groundtruth->GetSize() != measuredvalues->GetSize())
  {
    groundtruth = kdTreeLocator(groundtruth, measuredvalues, true);
  }
  MITK_INFO << "New Size of Groundtruth Values : " << groundtruth->GetSize() << std::endl;
  mitk::Point3D mse = calculateMSE(groundtruth, measuredvalues);
  MITK_INFO << "AVG Mean Square Error : " << roundUp(mse[0]) << " ; " << roundUp(mse[1]) << " ; " << roundUp(mse[2])
            << std::endl;
  MITK_INFO << "AVG Euclidean distance for all Elements: " << calculateEuclideanDistance(groundtruth, measuredvalues)
            << std::endl;

  MITK_INFO << "--------------------------------------------(AVG RMSE)----------------------------------------------" << std::endl;
  mitk::Point3D rmse = calculateRMSE(calculateMSE(groundtruth, measuredvalues));
  MITK_INFO << "AVG Root Mean Square Error: " << roundUp(rmse[0]) << " ; " << roundUp(rmse[1]) << " ; " << roundUp(rmse[2]) << std::endl;

  MITK_INFO << "---------------------------------------------(Jitter)----------------------------------------------" << std::endl;
  double jitter_error = calculateJitter(groundtruth, measuredvalues);
  MITK_INFO << "The AVG standard deviation (Jitter) of the groundtruth/measured Pointsets is: " << roundUp(jitter_error)
            << std::endl;
}

/*
 * @brief taken form @QmitkPointSetInteractionView Plug-in
 *
 * @ param IRenderwindow Part controls for interaction with the indiviual views and adds them to the Navigation
 * Controller
 *
 */
void SplineVisualisationPlugin::RenderWindowPartActivated(mitk::IRenderWindowPart *renderWindowPart)
{
  if (nullptr != m_Controls.pointSplineSetListWidget)
  {
    m_Controls.pointSplineSetListWidget->AddSliceNavigationController(
      renderWindowPart->GetQmitkRenderWindow("axial")->GetSliceNavigationController());
    m_Controls.pointSplineSetListWidget->AddSliceNavigationController(
      renderWindowPart->GetQmitkRenderWindow("sagittal")->GetSliceNavigationController());
    m_Controls.pointSplineSetListWidget->AddSliceNavigationController(
      renderWindowPart->GetQmitkRenderWindow("coronal")->GetSliceNavigationController());
    m_Controls.pointSplineSetListWidget->AddSliceNavigationController(
      renderWindowPart->GetQmitkRenderWindow("3d")->GetSliceNavigationController());
  }
}

/*
 * @brief taken form @QmitkPointSetInteractionView Plug-in
 *
 * @ param IRenderwindow Part controlls for interaction with the indiviual views and removes them to the Navigation
 * Controller
 *
 */
void SplineVisualisationPlugin::RenderWindowPartDeactivated(mitk::IRenderWindowPart *renderWindowPart)
{
  if (m_Controls.pointSplineSetListWidget != nullptr)
  {
    m_Controls.pointSplineSetListWidget->RemoveSliceNavigationController(
      renderWindowPart->GetQmitkRenderWindow("axial")->GetSliceNavigationController());
    m_Controls.pointSplineSetListWidget->RemoveSliceNavigationController(
      renderWindowPart->GetQmitkRenderWindow("sagittal")->GetSliceNavigationController());
    m_Controls.pointSplineSetListWidget->RemoveSliceNavigationController(
      renderWindowPart->GetQmitkRenderWindow("coronal")->GetSliceNavigationController());
    m_Controls.pointSplineSetListWidget->RemoveSliceNavigationController(
      renderWindowPart->GetQmitkRenderWindow("3d")->GetSliceNavigationController());
  }
}

mitk::PointSet::Pointer SplineVisualisationPlugin::StartReadPointSet()
{
  // StartReadingPoints();
  ReadCSVPoints();
  // create a PointSet and add the 3D Point to the Set
  mitk::PointSet::Pointer AllCSVpointset = mitk::PointSet::New();
  // create a DataNode and set the PointSet as Data for the entity
  mitk::DataNode::Pointer AllCSVpointsdatanode = mitk::DataNode::New();

  for (int i = 0; i < this->TimeStamp_Tool0.size(); i++)
  {
    MITK_INFO << " CSV point Tool0 " << i << " : " << this->X_Tool0[i] << " ; " << this->Y_Tool0[i] << " ; "
              << this->Z_Tool0[i] << std::endl;
    double coordinates0[] = {this->X_Tool0[i], this->Y_Tool0[i], this->Z_Tool0[i]};
    mitk::Point3D firstPoint3D(coordinates0);
    AllCSVpointset->InsertPoint(firstPoint3D);

    if (X_Tool1[i] <= 800.0 && X_Tool1[i] > 0.1 || Y_Tool1[i] >= 800.0 && Y_Tool1[i] > 0.1 ||
        Z_Tool1[i] >= 800.0 && Z_Tool1[i] > 0.1)
    {
      MITK_INFO << " CSV point Tool1 " << i << " : " << this->X_Tool1[i] << " ; " << this->Y_Tool1[i] << " ; "
                << this->Z_Tool1[i] << std::endl;
      double coordinates1[] = {this->X_Tool1[i], this->Y_Tool1[i], this->Z_Tool1[i]};
      mitk::Point3D secPoint3D(coordinates1);
      AllCSVpointset->InsertPoint(secPoint3D);
    }
    if (X_Tool2[i] <= 800.0 && X_Tool2[i] > 0.1 || Y_Tool2[i] >= 800.0 && Y_Tool2[i] > 0.1 ||
        Z_Tool2[i] >= 800.0 && Z_Tool2[i] > 0.1)
    {
      MITK_INFO << " CSV point Tool2 " << i << " : " << this->X_Tool2[i] << " ; " << this->Y_Tool2[i] << " ; "
                << this->Z_Tool2[i] << std::endl;
      double coordinates2[] = {this->X_Tool2[i], this->Y_Tool2[i], this->Z_Tool2[i]};
      mitk::Point3D thirdPoint3D(coordinates2);
      AllCSVpointset->InsertPoint(thirdPoint3D);
    }
  }
  //
  AllCSVpointsdatanode->SetName("CSV Points Datanode");
  AllCSVpointsdatanode->SetData(AllCSVpointset);
  // DataNode added to the DataStorage
  this->GetDataStorage()->Add(AllCSVpointsdatanode);
  mitk::RenderingManager::GetInstance()->RequestUpdateAll();
  couter_coordinates = couter_coordinates + 1;
  return AllCSVpointset;
}

QString SplineVisualisationPlugin::SearchForLogfiles()
{
  const QString dir_path = "../../../../mitk/Plugins/org.mitk.gui.qt.splinevisualisationplugin/resources/";
  std::ifstream ifs("../../../../mitk/Plugins/org.mitk.gui.qt.splinevisualisationplugin/resources/");
  QString logfilePath = QFileDialog::getOpenFileName(
    m_Controls.AllQTabsWidget, tr("Open File"), dir_path, tr("Text Files (*.csv *.xml *.txt)"));
  MITK_INFO << logfilePath << "\n" << std::endl;
  return logfilePath;
}

void SplineVisualisationPlugin::ReadCSVPoints()
{
  std::ifstream file(SplineVisualisationPlugin::SearchForLogfiles().toStdString());
  int sum = 0; // Position in row
  int k = 0;
  size_t pos = 0;
  std::string subString;
  vector<std::string> headliner;

  if (!file)
  {
    std::stringstream message;
    message << "Error: Could not open file!";
    MITK_INFO << message.str();
    return;
  }

  // get first line and remove it from reading process
  std::getline(file, subString);
  const char *delimiter = ";";
  int countOfEntries = std::count(subString.begin(), subString.end(), *delimiter);
  MITK_INFO << "Test:"
            << " k : " << k << " Line : " << subString << " count of entries : " << countOfEntries << std::endl;
  // iterate through the entire file and select each tool value
  while (std::getline(file, subString, *delimiter))
  {
    MITK_INFO << "Test:"
              << " k : " << k << " sum: " << sum << " Line: " << subString << std::endl;
    if (k == TimeStamp_Tool0.size())
    {
      break;
    }
    switch (sum)
    {
      case 0:
        this->TimeStamp_Tool0[k] = stold(subString);
        MITK_INFO << "TimeStamp_Tool0 " << sum << ": " << subString << std::endl;
        sum++;
        break;

      case 1:
        this->Valid_Tool0[k] = stold(subString);
        MITK_INFO << "Valid_Tool0 " << sum << ": " << subString << std::endl;
        sum++;
        break;

      case 2:
        this->X_Tool0[k] = stold(subString);
        MITK_INFO << "X_Tool0 " << sum << ": " << subString << std::endl;
        sum++;
        break;

      case 3:
        this->Y_Tool0[k] = stold(subString);
        MITK_INFO << "Y_Tool0 " << sum << ":" << subString << std::endl;
        sum++;
        break;

      case 4:
        this->Z_Tool0[k] = stold(subString);
        MITK_INFO << "Z_Tool0 " << sum << ":" << subString << std::endl;
        sum++;
        break;

      case 5:
        this->QX_Tool0[k] = stold(subString);
        MITK_INFO << "QX_Tool0 " << sum << ":" << subString << std::endl;
        sum++;
        break;

      case 6:
        this->QY_Tool0[k] = stold(subString);
        MITK_INFO << "QY_Tool0 " << sum << ":" << subString << std::endl;
        sum++;
        break;

      case 7:
        this->QZ_Tool0[k] = stold(subString);
        MITK_INFO << "QZ_Tool0 " << sum << ":" << subString << std::endl;
        sum++;
        break;

      case 8:
        this->QR_Tool0[k] = stold(subString);
        MITK_INFO << "QR_Tool0 " << sum << ":" << subString << std::endl;
        if (countOfEntries == 9)
        {
          sum = 0;
          k++;
        }
        else
        {
          sum++;
        }
        break;
      case 9:
        this->TimeStamp_Tool1[k] = stold(subString);
        MITK_INFO << "TimeStamp_Tool1 " << sum << ":" << subString << std::endl;
        sum++;
        break;

      case 10:
        this->Valid_Tool1[k] = stold(subString);
        MITK_INFO << "Valid_Tool1 " << sum << ":" << subString << std::endl;
        sum++;
        break;
      case 11:
        this->X_Tool1[k] = stold(subString);
        MITK_INFO << "X_Tool1 " << sum << ":" << subString << std::endl;
        sum++;
        break;

      case 12:
        this->Y_Tool1[k] = stold(subString);
        MITK_INFO << "Y_Tool1 " << sum << ":" << subString << std::endl;
        sum++;
        break;

      case 13:
        this->Z_Tool1[k] = stold(subString);
        MITK_INFO << "Z_Tool1 " << sum << ":" << subString << std::endl;
        sum++;
        break;

      case 14:
        this->QX_Tool1[k] = stold(subString);
        MITK_INFO << "QX_Tool1 " << sum << ":" << subString << std::endl;
        sum++;
        break;

      case 15:
        this->QY_Tool1[k] = stold(subString);
        MITK_INFO << "QY_Tool1 " << sum << ":" << subString << std::endl;
        sum++;
        break;

      case 16:
        this->QZ_Tool1[k] = stold(subString);
        MITK_INFO << "QZ_Tool1 " << sum << ":" << subString << std::endl;
        sum++;
        break;
      case 17:
        this->QR_Tool1[k] = stold(subString);
        MITK_INFO << "QR_Tool1 " << sum << ":" << subString << std::endl;
        if (countOfEntries == 18)
        {
          sum = 0;
          k++;
        }
        else
        {
          sum++;
        }
        break;

      case 18:
        this->TimeStamp_Tool2[k] = stold(subString);
        MITK_INFO << "TimeStamp_Tool2 " << sum << ":" << subString << std::endl;
        sum++;
        break;

      case 19:
        this->Valid_Tool2[k] = stold(subString);
        MITK_INFO << "Valid_Tool2 " << sum << ":" << subString << std::endl;
        sum++;
        break;
      case 20:
        this->X_Tool2[k] = stold(subString);
        MITK_INFO << "X_Tool2 " << sum << ":" << subString << std::endl;
        sum++;
        break;
      case 21:
        this->Y_Tool2[k] = stold(subString);
        MITK_INFO << "Y_Tool2 " << sum << ":" << subString << std::endl;
        sum++;
        break;
      case 22:
        this->Z_Tool2[k] = stold(subString);
        MITK_INFO << "Z_Tool2 " << sum << ":" << subString << std::endl;
        sum++;
        break;
      case 23:
        this->QX_Tool2[k] = stold(subString);
        MITK_INFO << "QX_Tool2 " << sum << ":" << subString << std::endl;
        sum++;
        break;
      case 24:
        this->QY_Tool2[k] = stold(subString);
        MITK_INFO << "QY_Tool2 " << sum << ":" << subString << std::endl;
        sum++;
        break;
      case 25:
        this->QZ_Tool2[k] = stold(subString);
        MITK_INFO << "QZ_Tool2 " << sum << ":" << subString << std::endl;
        sum++;
        break;
      case 26:
        pos = subString.find("\n");
        this->QR_Tool2[k] = stold(subString);
        MITK_INFO << "QR_Tool2 " << sum << ":" << subString << std::endl;
        sum = 0; // sum=1;
        k++;
        break;

      default:
        MITK_INFO << "Error: Something went wrong!" << std::endl;
    }
  }
}
