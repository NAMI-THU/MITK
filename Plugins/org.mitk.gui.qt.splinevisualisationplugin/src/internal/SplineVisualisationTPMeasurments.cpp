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
#include <berryISelectionService.h>
#include <berryIWorkbenchWindow.h>
#include <berryISelectionListener.h>
#include <internal/berryTemporaryObjectManager.h>

// Qmitk
#include "SplineVisualisationTPMeasurments.h"
#include "org_mitk_gui_qt_splinevisualisationplugin_Activator.h"
#include <internal/mitkSplineDataObjectVisualizationFilter.h>
#include <tchar.h>
#include <sys/types.h>
#include <errno.h>
#include <filesystem>
#include <vector>

// Qt
#include <QMessageBox>
#include <QTimer>
#include <QPushButton>
#include <QSettings>
#include <QFileDialog> 
#include <QWidget.h> 
#include <qthread.h>

// mitk image
#include <mitkImage.h>
// PointSet
#include <mitkPointSet.h>
#include <mitkProperties.h>

// 3d Spline Mapper
// #include <internal/SplineLiveInteractionEditor.h>

// inheriting MITK classes...
#include <mitkRenderingManager.h>
#include <mitkPointSetVtkMapper3D.h>
#include <vtkMitkRectangleProp.h>
#include <mitkGL.h>
#include <mitkVector.h>
#include <mitkIFileReader.h>
#include <mitkContourModel.h>
#include <mitkVirtualTrackingDevice.h>
#include <mitkNavigationData.h>
#include <mitkTrackingDeviceSource.h>
#include <mitkNavigationDataObjectVisualizationFilter.h>
#include <mitkPointSet.h>
#include <QmitkRenderWindow.h>
#include <QmitkSliceWidget.h>
#include <mitkPlanarFigure.h>
#include <mitkGeometry3D.h>
#include <mitkVector.h>

// standard imports
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream> 
#include <algorithm>
#include <list>
#include <fstream>
#include <new.h>
#include <dirent_win32.h>
#include <boost/timer/progress_display.hpp>
#include <ctkServiceEvent.h>

// MITK imports
#include <mitkAnnotation.h>
#include <mitkTrackingTool.h>
#include <mitkStandaloneDataStorage.h>
#include <mitkDataNode.h>
#include <mitkRenderWindow.h>
#include <mitkVtkAnnotation3D.h>
#include <mitkTextAnnotation3D.h>
#include <mitkTrackingVolumeGenerator.h>
#include <mitkManualPlacementAnnotationRenderer.h>
#include <mitkBoundingObjectGroup.h>
#include <QmitkAbstractView.h>
#include <mitkVtkMapper.h>
#include <mitkDispatcher.h>
#include <QInputDialog>
#include <mitkBaseRenderer.h>
#include <mitkDataInteractor.h>
#include <mitkVtkPropRenderer.h>
#include <mitkIRenderWindowPart.h>
#include <QmitkSliceNavigationListener.h>
#include <QInputDialog>
#include <mitkNodePredicateAnd.h>
#include <mitkNodePredicateDataType.h>
#include <mitkNodePredicateNot.h>
#include <mitkNodePredicateOr.h>
#include <mitkNodePredicateProperty.h>
#include <mitkRenderWindowBase.h>
#include <mitkGradientBackground.h>
#include <mitkVtkLoggingAdapter.h>
#include <mitkLog.h>
#include <mitkPlaneGeometryData.h>
#include <mitkClippingProperty.h>
#include <mitkVectorProperty.h>
#include <mitkNeedleProjectionFilter.h>
#include <mitkNavigationToolStorageDeserializer.h>
#include <mitkIOUtil.h>
#include <mitkIGTException.h>
#include <mitkNavigationDataToNavigationDataFilter.h>
#include <mitkRenderWindow.h>
#include "QmitkStdMultiWidget.h"
#include <internal/QmitkMITKIGTTrackingToolboxViewWorker.h>
#include <../../../org.mitk.gui.qt.igttracking/src/internal/QmitkMITKIGTTrackingToolboxView.h>

//  VTK imports
#include <vtkParametricSpline.h>
#include <vtkTreeLayoutStrategy.h>
#include <vtkGraphLayout.h>
#include <vtkSplineFilter.h>
#include <vtkGraphAlgorithm.h>
#include <vtkInfovisCoreModule.h>
#include <vtkGraphHierarchicalBundleEdges.h>
#include <vtkRandomGraphSource.h>
#include <vtkGraphLayoutView.h>
#include <vtkSplineWidget.h>
#include <vtkKochanekSpline.h>            
#include <vtkVolume16Reader.h>
#include <vtkTestUtilities.h>
#include <vtkImagePlaneWidget.h>
#include <vtkOutlineFilter.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkSmartPointer.h>
#include <vtkSplineWidget2.h>
#include <vtkNew.h>
#include <vtkColor.h>
#include <vtkNamedColors.h>
#include <vtkRenderer.h>
#include <vtkWin32RenderWindowInteractor.h>
#include <vtkSplineRepresentation.h>
#include <vtkParametricFunctionSource.h>
#include <vtkGlyph3DMapper.h>
#include <vtkSphereSource.h>
#include <vtkMitkRenderProp.h>
#include <vtkPolyDataMapper.h>
#include <vtkPolyData.h>
#include <vtkOpenGLRenderWindow.h>
#include <vtkMitkRenderProp.h>
#include <vtkCleanPolyData.h>
#include <vtkIdFilter.h>
#include <vtkPolyLine.h>
#include <vtkDataReader.h>
#include <vtkInteractorStyleImage.h>
#include <vtkOpenGLPolyDataMapper.h>
#include <vtkPropAssembly.h>
#include <vtkPointData.h>
#include <vtkProperty.h>
#include <vtkCellArray.h>
#include <vtkDepthSortPolyData.h>
#include <vtkCamera.h>
#include <vtkTubeFilter.h>
#include <vtkRibbonFilter.h>
#include <vtkLookupTable.h>
#include <vtkOpenGLHelper.h>
#include <vtkShaderProgram.h>
#include <vtkPlane.h>
#include <vtkFloatArray.h>
#include "vtkGarbageCollector.h"
#include <vtkQuadricDecimation.h>
#include <vtkGenericSubdivisionErrorMetric.h>
#include "vtkGeometricErrorMetric.h"
#include "vtkAttributesErrorMetric.h"
#include <vtkGenericDataSet.h>
#include <vtkTextActor.h>
#include <vtkTextProperty.h>
#include <mitkVtkLayerController.h>
#include <vtkCardinalSpline.h>

#define vtkSPtr vtkSmartPointer
#define vtkSPtrNew(Var, Type) vtkSPtr<Type> Var = vtkSPtr<Type>::New();

using std::string;
using std::ifstream;
using std::cout;
using std::cerr;
using std::endl;
using std::vector;

const std::string SplineVisualisationTPMeasurments::VIEW_ID = "org.mitk.views.splinevisualisationtpmeasurments";

std::vector<double> SplineVisualisationTPMeasurments::TimeStamp_Tool0(82);
std::vector<double> SplineVisualisationTPMeasurments::Valid_Tool0(82);
std::vector<double> SplineVisualisationTPMeasurments::X_Tool0(82);
std::vector<double> SplineVisualisationTPMeasurments::Y_Tool0(82);
std::vector<double> SplineVisualisationTPMeasurments::Z_Tool0(82);
std::vector<double> SplineVisualisationTPMeasurments::QX_Tool0(82);
std::vector<double> SplineVisualisationTPMeasurments::QY_Tool0(82);
std::vector<double> SplineVisualisationTPMeasurments::QZ_Tool0(82);
std::vector<double> SplineVisualisationTPMeasurments::QR_Tool0(82);
std::vector<double> SplineVisualisationTPMeasurments::TimeStamp_Tool1(82);
std::vector<double> SplineVisualisationTPMeasurments::Valid_Tool1(82);
std::vector<double> SplineVisualisationTPMeasurments::X_Tool1(82);
std::vector<double> SplineVisualisationTPMeasurments::Y_Tool1(82);
std::vector<double> SplineVisualisationTPMeasurments::Z_Tool1(82);
std::vector<double> SplineVisualisationTPMeasurments::QX_Tool1(82);
std::vector<double> SplineVisualisationTPMeasurments::QY_Tool1(82);
std::vector<double> SplineVisualisationTPMeasurments::QZ_Tool1(82);
std::vector<double> SplineVisualisationTPMeasurments::QR_Tool1(82);
std::vector<double> SplineVisualisationTPMeasurments::TimeStamp_Tool2(82);
std::vector<double> SplineVisualisationTPMeasurments::Valid_Tool2(82);
std::vector<double> SplineVisualisationTPMeasurments::X_Tool2(82);
std::vector<double> SplineVisualisationTPMeasurments::Y_Tool2(82);
std::vector<double> SplineVisualisationTPMeasurments::Z_Tool2(82);
std::vector<double> SplineVisualisationTPMeasurments::QX_Tool2(82);
std::vector<double> SplineVisualisationTPMeasurments::QY_Tool2(82);
std::vector<double> SplineVisualisationTPMeasurments::QZ_Tool2(82);
std::vector<double> SplineVisualisationTPMeasurments::QR_Tool2(82);

long SplineVisualisationTPMeasurments::couter_coordinates = 0;


SplineVisualisationTPMeasurments::SplineVisualisationTPMeasurments()
  : QmitkAbstractView(),
    m_Controls(),
    m_DeviceTypeCollection(nullptr), 
    m_ToolProjectionNode(nullptr),
    m_Trackingdevicedata(),
    m_Worker(),
    m_DataStorage()
{

}

SplineVisualisationTPMeasurments::~SplineVisualisationTPMeasurments() {

  m_TrackingLoggingTimer->stop();
  m_TrackingRenderTimer->stop(); //Error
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

void SplineVisualisationTPMeasurments::SetFocus()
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
void SplineVisualisationTPMeasurments::StoreUISettings()
{
  // persistence service does not directly work in plugins for now -> using QSettings
  QSettings settings;
  settings.beginGroup(QString::fromStdString(SplineVisualisationTPMeasurments::VIEW_ID));
  MITK_DEBUG << "Store UI settings";
  // set the values of some widgets and attrbutes to the QSettings
  settings.setValue("ShowTrackingVolume", QVariant(m_Controls.m_SpShowTrackingVolume->isChecked()));
  settings.setValue("ShowSplineConfigurationSelectionBox", QVariant(m_Controls.m_TrackingPointerSelectionBox->currentIndex()));
  settings.setValue("toolStorageFilename", QVariant(m_ToolStorageFilename));
  settings.setValue("VolumeSelectionBox", QVariant(m_Controls.m_SpVolumeSelectionBox->currentIndex()));
  settings.endGroup();
}
//! [StoreUISettings]
void SplineVisualisationTPMeasurments::LoadUISettings()
{
  // persistence service does not directly work in plugins for now
  // -> using QSettings
  QSettings settings;
  settings.beginGroup(QString::fromStdString(SplineVisualisationTPMeasurments::VIEW_ID));
  // set some widgets and attributes by the values from the QSettings
  m_Controls.m_SpShowTrackingVolume->setChecked(settings.value("ShowTrackingVolume", true).toBool());
  m_Controls.m_SpVolumeSelectionBox->setCurrentIndex(settings.value("VolumeSelectionBox", 0).toInt());
  m_ToolStorageFilename = settings.value("toolStorageFilename", QVariant("")).toString();
  settings.endGroup();
}

  void SplineVisualisationTPMeasurments::CreateQtPartControl(QWidget *parent)
{
  m_Controls.setupUi(parent);
  // initialize timer
  m_WorkerThread = new QThread();
  m_TrackingLoggingTimer = new QTimer();
  m_TimeoutTimer = new QTimer();
  m_reconnect = true;
  numUpdates = 0;
  m_initialise = true;
  QtempString = "";
  m_SplineReferencePointSet = mitk::PointSet::New();
  m_SplinePointSet = mitk::PointSet::New();
  m_DataStorage = mitk::StandaloneDataStorage::New();
  this->m_PointSetTimer = new QTimer(this);
  this->m_TrackingRenderTimer = new QTimer(this);
  // Update Timer @ timeout event
  QTimerEvent *timeEvent = new QTimerEvent(20);
  this->m_TrackingRenderTimer->setInterval(10 / m_fps); // 10/60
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
  if (mitk::IRenderWindowPart *renderWindowPart = GetRenderWindowPart())
  {
    // let the point set widget know about the render window part (crosshair updates)
    RenderWindowPartActivated(renderWindowPart);
  }
  QmitkStdMultiWidget *multiWidget = new QmitkStdMultiWidget(viewParent);
  vlayout->addWidget(multiWidget, 1, 0);
  hlayout->addWidget(multiWidget);
  mitk::VtkPropRenderer *vtkproprenderer = mitk::VtkPropRenderer::Pointer();

  QmitkRenderWindow renderWindow = QmitkRenderWindow(parent, "3D renderwindow", vtkproprenderer);
  // Tell the renderwindow which (part of) the datastorage to render
  renderWindow.GetRenderer()->SetDataStorage(m_DataStorage);
  // Use it as a 3D view
  renderWindow.GetRenderer()->SetMapperID(mitk::BaseRenderer::Standard3D);
  // Reposition the camera to include all visible actors
  renderWindow.GetRenderer()->GetVtkRenderer()->ResetCamera();

  // Tell the multiWidget which DataStorage to render
  mitk::BaseRenderer::Pointer renderer = renderWindow.GetRenderer(); 
  multiWidget->SetDataStorage(m_DataStorage);
  // Initialize views as axial, sagittal, coronar (from top-left to bottom)
  m_TimeGeometry = m_DataStorage->ComputeBoundingGeometry3D(m_DataStorage->GetAll());
  mitk::RenderingManager::GetInstance()->InitializeViews(m_TimeGeometry);
  // Enable standard handler for levelwindow-slider
  multiWidget->GetWidgetPlane3();
  // try to deserialize the tool storage from the given tool storage file name
  if (!m_ToolStorageFilename.isEmpty())
  {
    // try-catch block for exceptions
    try
    {
      mitk::NavigationToolStorageDeserializer::Pointer m_NTSDeserializer = mitk::NavigationToolStorageDeserializer::New(this->GetDataStorage());
      m_ToolStorage->UnRegisterMicroservice();
      m_ToolStorage = m_NTSDeserializer->Deserialize(m_ToolStorageFilename.toStdString());
      m_ToolStorage->RegisterAsMicroservice();
    }
    catch (const mitk::IGTException& e)
    {
      MITK_WARN("QmitkMITKIGTTrackingToolBoxView") << "Error during restoring tools. Problems with file (" << m_ToolStorageFilename.toStdString() << "), please check the file?";
      // qmitkMITKIGTTrackingToolboxView->OnResetTools(); // qmitkMITKIGTTrackingToolboxView
                                                         // // if there where errors
                                                         // reset
                                                       // the tool storage to avoid problems
                                                       // later on
    }
  }
 /* Create the ComboBox elements list (here we use QString) */
  QList<QString> stringsMethodList;
  QList<QString> stringsEMSensorList;
  QList<QString> stringsGlobalROIList;
  stringsMethodList.append("Parametric Spline");
  stringsMethodList.append("3D Tube");
  stringsMethodList.append("Contour");
  stringsMethodList.append("Kochanek Spline");
  stringsMethodList.append("Cardinal Spline");
  // stringsList.append("3d Tube + Third Eye Extention");

  stringsGlobalROIList.append("duodenum coordinates");
  stringsGlobalROIList.append("duodenum coordinates (#2)");
  stringsGlobalROIList.append("duodenum coordinates (#3)");
  stringsGlobalROIList.append("esophagus and stomach coordinates");
  stringsGlobalROIList.append("esophagus and stomach coordinates (#2)");
  stringsGlobalROIList.append("esophagus and stomach coordinates (#3)");
  stringsEMSensorList.append("1");
  stringsEMSensorList.append("2");
  stringsEMSensorList.append("3");
  stringsEMSensorList.append("4");
  stringsEMSensorList.append("5");
  stringsEMSensorList.append("6");
  stringsEMSensorList.append("7");
  stringsEMSensorList.append("8");
  /* Populate the comboBoxes */
  m_Controls.m_TrackingPointerSelectionBox->addItems(stringsMethodList);
  m_Controls.m_TrackingPointerSelectionBox->setCurrentIndex(0);
  m_Controls.VisMethodcomboBox->addItems(stringsMethodList);
  m_Controls.VisMethodcomboBox->setCurrentIndex(0);
  m_Controls.NumEMTrackSensorCombobox->addItems(stringsEMSensorList);
  m_Controls.NumEMTrackSensorCombobox->setCurrentIndex(2);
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
  connect(m_Controls.ToogleSplinesButton,
          &QPushButton::clicked,
          this,
          [this]() { 
          if (m_Controls.ToogleSplinesButton->text() == "Deactivate Spline")
            {
            m_Controls.m_TrackingControlLabel->setText("Status: connected");

            m_Controls.ToogleSplinesButton->setText("Activate Spline");
              SLOT(&SplineVisualisationTPMeasurments::RenderWindowPartDeactivated("THREE_D"));
          }
            else
            {
              m_Controls.m_TrackingControlLabel->setText("Status: disconnected");

              m_Controls.ToogleSplinesButton->setText("Deactivate Spline");
              SLOT(&SplineVisualisationTPMeasurments::RenderWindowPartActivated("THREE_D"));
            }
          });
  // Example Spline Generator
  connect(m_Controls.EvaluatePointsSplinesGen,
          &QPushButton::clicked,
          this,
          [this, renderer]()
          {
            CommonSplineRenderFunction(renderer);
          });

   connect(m_Controls.m_SpFreezeUnfreezeTrackingButton,
          &QPushButton::clicked,
          this,
          [this, parent]()
          { 
           SpOnFreezeUnfreezeDisplay(parent, m_DataStorage);
       }
    );

  connect(m_Controls.ToogleSplinesButtonIGTRTT,
          &QPushButton::clicked,
          this,
          [this, renderer]()
          {
            PrepareRTEMSensorTracking(renderer, m_Controls.m_SplineTrackingDeviceSelectionWidget);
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

  mitk::VtkLoggingAdapter::Initialize();
  mitk::LoggingBackend *loggingbackend;
  // vtkOutputWindow
  mitk::VtkLoggingAdapter::GetInstance()->DisplayText("Working Logging Connection");
  m_Controls.textEdit->setEnabled(true);
  m_Controls.textEdit->setHtml((QString) "Working Logging Connection");
  m_Controls.textEdit->setHtml((QString) mitk::VtkLoggingAdapter::GetInstance()->GetUseStdErrorForAllMessages());
  QTextCursor cursor = m_Controls.textEdit->textCursor();
  cursor.setPosition(QTextCursor::MoveOperation::StartOfLine, QTextCursor::MoveAnchor);
  cursor.setPosition(QTextCursor::MoveOperation::EndOfLine, QTextCursor::KeepAnchor);
  m_Controls.textEdit->setTextCursor(cursor);
  if (!(loggingbackend->GetLogFile().empty()))
  {
    m_Controls.textEdit->setHtml(QString::fromStdString(loggingbackend->GetLogFile()));
  }
  
  auto renderWindowPart = this->GetRenderWindowPart();

  if (nullptr != renderWindowPart)
    this->RenderWindowPartActivated(renderWindowPart);

   connect(m_Controls.selectedPointSetWidget,
          &QmitkSingleNodeSelectionWidget::CurrentSelectionChanged,
          this,
          &SplineVisualisationTPMeasurments::OnCurrentSelectionChanged);

  this->OnCurrentSelectionChanged(m_Controls.selectedPointSetWidget->GetSelectedNodes());
}

void SplineVisualisationTPMeasurments::OnCurrentSelectionChanged(QmitkSingleNodeSelectionWidget::NodeList /*nodes*/)
{
  m_Controls.pointSplineSetListWidget->SetPointSetNode(m_Controls.selectedPointSetWidget->GetSelectedNode());
}

void SplineVisualisationTPMeasurments::SpOnFreezeUnfreezeDisplay(QWidget *parent,
                                                                  mitk::StandaloneDataStorage *m_DataStorage)
{
  m_Worker = new QmitkMITKIGTTrackingToolboxViewWorker;

  if (m_Controls.m_SpFreezeUnfreezeTrackingButton->text() == "Freeze Display")
    {
      m_Worker->GetTrackingDeviceSource()->Freeze();
      StopTimer();
      m_Controls.m_SpFreezeUnfreezeTrackingButton->setText("Unfreeze Display");
      m_Controls.m_SpTrackingFrozenLabel->setVisible(true);
      m_Controls.m_SpTrackingFrozenLabel->show();
    }
  else if (m_Controls.m_SpFreezeUnfreezeTrackingButton->text() == "Unfreeze Display")
    {
      m_Worker->GetTrackingDeviceSource()->UnFreeze();
      this->m_TrackingRenderTimer->start(1000); 
      m_Controls.m_SpFreezeUnfreezeTrackingButton->setText("Freeze Display");
      m_Controls.m_SpTrackingFrozenLabel->setVisible(false);
      m_Controls.m_SpTrackingFrozenLabel->hide();
    }
}


void SplineVisualisationTPMeasurments::OnSelectionChanged(berry::IWorkbenchPart::Pointer source,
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

void SplineVisualisationTPMeasurments::StartReadingCSVFile()
{
  MITK_INFO << "Start QTimer..." << std::endl;
  // update position (sequential player)
  connect(this->m_PointSetTimer,
          SIGNAL(timeout()),
          SLOT(&SplineVisualisationTPMeasurments::StartReadPointSet),
          Qt::QueuedConnection);
  this->m_PointSetTimer->start(1000);
}

void SplineVisualisationTPMeasurments::StopReadPointSet()
{
  this->m_PointSetTimer->stop();
  disconnect(
    this->m_PointSetTimer, SIGNAL(timeout()), this, SLOT(&SplineVisualisationTPMeasurments::StartReadPointSet));
  m_PointSetTimer = NULL;
  this->m_PointSetTimer;
  MITK_INFO << "QMITK Timer was stopped" << std::endl;

}

void SplineVisualisationTPMeasurments::PrepareRTEMSensorTracking(mitk::BaseRenderer *renderer, QWidget *parent)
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
  QmitkMITKIGTTrackingToolboxViewWorker qmitkMITKIGTtrackingtoolboxViewWorker =
    QmitkMITKIGTTrackingToolboxViewWorker();

  QmitkStdMultiWidget *multiWidget = new QmitkStdMultiWidget(parent);
  // Tell the multiWidget which DataStorage to render
  multiWidget->SetDataStorage(m_DataStorage);
  // Initialize views as axial, sagittal, coronar (from top-left to bottom)
  mitk::TimeGeometry::ConstPointer geo = m_DataStorage->ComputeBoundingGeometry3D(m_DataStorage->GetAll());
  mitk::RenderingManager::GetInstance()->InitializeViews(geo);
  multiWidget->setEnabled(true);

  m_ToolStorage = mitk::NavigationToolStorage::New(GetDataStorage());
  m_ToolStorage->SetName("TrackingToolbox Default Storage");
  m_ToolStorage->RegisterAsMicroservice();
  m_DataStorage = mitk::StandaloneDataStorage::New();
  m_Trackingdevicedata = new mitk::TrackingDeviceData();
  // initialize worker thread
  m_ToolVisualizationFilter = mitk::NavigationDataObjectVisualizationFilter::New();  
  m_ToolVisualizationFilter->Update();

  MITK_INFO << "Number of outputs ToolVisualizationFilter: " << m_ToolVisualizationFilter->GetNumberOfIndexedOutputs() << std::endl;
   MITK_INFO << "Number of inputs ToolVisualizationFilter: " << m_ToolVisualizationFilter->GetNumberOfIndexedInputs() << std::endl;

    MITK_INFO
      << "Number of Navigation Data Source Outputs : "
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
  //this->GlobalReinit();

 // mitk::Renderwindow update 
 UpdateRenderingManagerInstance(false);
}
void SplineVisualisationTPMeasurments::StopTrackingMechanism() {
  // stop tracking
  m_TrackingRenderTimer->stop();
  m_TrackingLoggingTimer->stop();

  // m_Worker->SetWorkerMethod(m_Controls.m_IGTViewWorker->eStopTracking);
  m_WorkerThread->start();
  m_Controls.IGTMeasurementRT->setEnabled(false);
}


void SplineVisualisationTPMeasurments::GlobalReinit()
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

void SplineVisualisationTPMeasurments::InitialiseTimerSlot() {
  m_SplineReferencePointsDataNode = mitk::DataNode::New();
  mitk::PointSet::Pointer m_SplineReferencePointSet = mitk::PointSet::New();
  m_SplineReferencePointsDataNode->SetData(m_SplineReferencePointSet);
  m_SplineReferencePointsDataNode->SetName("Spline Reference PointSet");
  this->GetDataStorage()->Add(m_SplineReferencePointsDataNode);
  m_SplineDataObjectVisualisationfilter = new SplineDataObjectVisualizationFilter(this->m_ToolStorage, m_DataStorage);
  int selectiontype = m_Controls.m_TrackingPointerSelectionBox->currentIndex();

  m_Toolcount = m_Controls.m_SplineTrackingDeviceSelectionWidget->GetSelectedNavigationDataSource()->GetNumberOfOutputs();
  m_NaviDataSourceSelection = m_Controls.m_SplineTrackingDeviceSelectionWidget;

  if ( selectiontype == 0)
  {
    mitk::DataNode::Pointer splineDataNode = mitk::DataNode::New();
    mitk::PointSet::Pointer splinePS = mitk::PointSet::New();
    mitk::SplineVtkMapper3D::Pointer splineVtkMapper = mitk::SplineVtkMapper3D::New();
    splineDataNode->SetName("Spline Function");
    splineDataNode->SetData(splinePS);
    splineDataNode->SetVisibility(true);
    this->GetDataStorage()->Add(splineDataNode);
    this->GetDataStorage()->GetNamedNode("Spline Function")->SetProperty("pointsize", mitk::FloatProperty::New(3));
    this->GetDataStorage()->GetNamedNode("Spline Function")->SetProperty("line width", mitk::IntProperty::New(3));
    this->GetDataStorage()->GetNamedNode("Spline Function")->SetVisibility(true);
    splineVtkMapper->SetSplineResolution(3);
    this->GetDataStorage()
      ->GetNamedNode("Spline Function")
      ->SetMapper(mitk::BaseRenderer::StandardMapperSlot::Standard3D, splineVtkMapper);
  }
  if (selectiontype == 1)
  {
    mitk::DataNode::Pointer tubeDataNode = mitk::DataNode::New();
    mitk::PointSet::Pointer tubePS = mitk::PointSet::New();
    tubeDataNode->SetName("Tube Function");
    tubeDataNode->SetData(tubePS);
    tubeDataNode->SetVisibility(true);
    this->GetDataStorage()->Add(tubeDataNode);
    this->GetDataStorage()->GetNamedNode("Tube Function")->SetProperty("pointsize", mitk::FloatProperty::New(3));
    this->GetDataStorage()->GetNamedNode("Tube Function")->SetProperty("line width", mitk::IntProperty::New(3));
    this->GetDataStorage()->GetNamedNode("Tube Function")->SetVisibility(true);
  }
  if (selectiontype == 2)
  {
      mitk::DataNode::Pointer contourDataNode = mitk::DataNode::New();
      mitk::PointSet::Pointer contourPS = mitk::PointSet::New();
      contourDataNode->SetName("Contour Datanode");
      contourDataNode->SetData(contourPS);
      contourDataNode->SetProperty("name", mitk::StringProperty::New("Contour Datanode"));
      contourDataNode->SetProperty("opacity", mitk::FloatProperty::New(1));
      contourDataNode->SetProperty("pointsize", mitk::FloatProperty::New(4.5));
      contourDataNode->SetColor(0.0, 1.0, 1.0);
      contourDataNode->SetVisibility(true);
      this->GetDataStorage()->Add(contourDataNode);
      this->GetDataStorage()
        ->GetNamedNode("Contour Datanode")
        ->SetBoolProperty("show contour", mitk::BoolProperty::New(true));
      this->GetDataStorage()
        ->GetNamedNode("Contour Datanode")
        ->SetProperty("contoursize", mitk::FloatProperty::New(2.0));
      this->GetDataStorage()->GetNamedNode("Contour Datanode")->SetVisibility(true);
      
  }
  
  MITK_INFO << "Initialise..." << std::endl;
}

void SplineVisualisationTPMeasurments::UpdateRenderingManagerInstance( bool threeDbool) {
  if (threeDbool)
  {
    // mitk::RenderingManager::GetInstance()->RequestUpdate(this->GetRenderWindowPart()->GetQmitkRenderWindow("THREE_D")->GetVtkRenderWindow());
  }
  mitk::RenderingManager::GetInstance()->RequestUpdateAll();
  mitk::RenderingManager::GetInstance()->ForceImmediateUpdateAll();
}

void SplineVisualisationTPMeasurments::UpdateTimerSlot()
{
  int selectiontype = m_Controls.m_TrackingPointerSelectionBox->currentIndex();
  // update position (sequential player)
  SplineDataObjectVisualizationFilter::SplineReturnValues splineReturnValues =
    m_SplineDataObjectVisualisationfilter->InputTrackingData(
      m_NaviDataSourceSelection, m_DataStorage, m_Toolcount, selectiontype);

  if (selectiontype == 0)
  {
    this->GetDataStorage()->GetNamedNode("Spline Function")->SetData(splineReturnValues.splineDataNode->GetData());
    this->GetDataStorage()->GetNamedNode("Spline Function")->Modified(); 

    UpdateRenderingManagerInstance(true);
  }

  if (selectiontype == 1)
  {
    this->GetDataStorage()->GetNamedNode("Tube Function")->SetData(splineReturnValues.splineDataNode->GetData());
    this->GetDataStorage()->GetNamedNode("Tube Function")->Modified(); 
    UpdateRenderingManagerInstance(true);
  }
  if (selectiontype == 2)
  { 
    this->GetDataStorage()->GetNamedNode("Contour Datanode")->SetData(splineReturnValues.splineDataNode->GetData());
    this->GetDataStorage()->GetNamedNode("Contour Datanode")->Modified(); 
    UpdateRenderingManagerInstance(true);
  }
  if (this->GetDataStorage()->GetNamedNode("Spline Reference PointSet") == NULL)
  {
    m_SplineReferencePointsDataNode->SetData(splineReturnValues.m_SplineReferencePointSet);
    this->GetDataStorage()->Add(m_SplineReferencePointsDataNode);
    this->GetDataStorage()->GetNamedNode("Spline Reference PointSet")->Modified();
    UpdateRenderingManagerInstance(true);
  }
  else
  {
    this->GetDataStorage()
      ->GetNamedNode("Spline Reference PointSet")
      ->SetData(splineReturnValues.m_SplineReferencePointSet);
    this->GetDataStorage()->GetNamedNode("Spline Reference PointSet")->Modified();
    UpdateRenderingManagerInstance(true);

  }
  qDebug() << "Update ... " << numUpdates << "";
  numUpdates++;
}

void SplineVisualisationTPMeasurments::StopTimer()
{
    this->m_TrackingRenderTimer->stop();
    this->disconnect(m_TrackingRenderTimer, SIGNAL(timeout()),
                     this,
                     SLOT(UpdateTimerSlot()));
    m_TrackingRenderTimer = new QTimer();
    this->m_TrackingRenderTimer->setInterval(10 / m_fps); // 100/60
    this->m_TrackingRenderTimer->stop();
    MITK_INFO << "QMITK Timer was stopped" << std::endl;
}

vtkPoints* SplineVisualisationTPMeasurments::ConvertMITKIntoVTKPointset(mitk::PointSet::Pointer pointSet){
  vtkPoints *vtkpoints = vtkPoints::New();
 for (auto iter = pointSet->Begin(); iter != pointSet->End(); iter++)
  {
    vtkpoints->InsertNextPoint(iter.Value()[0], iter.Value()[1], iter.Value()[2]);
  }

  return vtkpoints;
}

void SplineVisualisationTPMeasurments::CombinedSpline3dMapperUpdate(mitk::BaseRenderer::Pointer renderer,
                                                                    mitk::DataNode::Pointer Anchorpointsdatanode)
{
  // execute combined Update for Spline Mapper
  mitk::SplineVtkMapper3D::Pointer splinevtkmapper = mitk::SplineVtkMapper3D::New();
  // convert Datanode
  mitk::DataNode::Pointer Referencepointsdatanode3D = mitk::DataNode::New();
  Referencepointsdatanode3D->SetName("Reference (3D) Points");
  Referencepointsdatanode3D->SetData(m_SplineReferencePointSet);
  Referencepointsdatanode3D->SetProperty("color", mitk::ColorProperty::New(0.0f, 0.0f, 1.0f)); // set to blue
  Referencepointsdatanode3D->SetProperty("line width", mitk::IntProperty::New(2));
  splinevtkmapper->SetDataNode(Referencepointsdatanode3D);
  splinevtkmapper->SetSplineResolution(1000);
  Referencepointsdatanode3D->SetMapper(mitk::BaseRenderer::StandardMapperSlot::Standard3D, splinevtkmapper);
  splinevtkmapper->UpdateSpline();
  this->m_DataStorage->Add(splinevtkmapper->GetDataNode());
  this->m_DataStorage->Add(Anchorpointsdatanode);
  this->m_DataStorage->Add(Referencepointsdatanode3D);
  this->m_DataStorage->Add(this->GetDataStorage()->GetNamedNode("CSV Points Datanode"));
  auto geo = m_DataStorage->ComputeBoundingGeometry3D(m_DataStorage->GetAll());
  mitk::RenderingManager::GetInstance()->InitializeViews(geo);
  // let the q widget know about the render window part (crosshair updates)
  QWidget *viewParent = new QWidget();
  QmitkStdMultiWidget *mw = new QmitkStdMultiWidget(viewParent);
  mw->ResetCrosshair();
  // adjust the ViewDirection of the mitk::BaseRenderer to show the cross-hair again
  mw->SetCrosshairVisibility(true);
  mw->SetDataStorage(this->m_DataStorage);
  mw->setObjectName("mw");
  this->m_DataStorage->Add(
    mw->GetDataStorage()->GetNamedNode("mw")); // TODO maybe add datasstorage before setting the new
  // mw node copy everything into mw node
  renderer->SetDataStorage(this->m_DataStorage);
  // intitalise Views to add to the RenderingManager instance
  mitk::RenderingManager::GetInstance()->InitializeViews(
    this->m_DataStorage->ComputeBoundingGeometry3D(m_DataStorage->GetAll()));
  renderer->SetMapperID(mitk::BaseRenderer::StandardMapperSlot::Standard3D);
  mitk::RenderingManager::GetInstance()->InitializeViews(
    this->GetDataStorage()->ComputeBoundingGeometry3D(this->GetDataStorage()->GetAll()));
  mitk::RenderingManager::GetInstance()->InitializeViewsByBoundingObjects(this->m_DataStorage);
  mitk::RenderingManager::GetInstance()->InitializeViews(m_DataStorage->ComputeVisibleBoundingGeometry3D());
  // add standalone datstorage to the RenderingManager
  mitk::RenderingManager::GetInstance()->SetDataStorage(m_DataStorage);

}

QString SplineVisualisationTPMeasurments::vtkQStringTextBlock(mitk::PointSet::Pointer Anchorpoints,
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


mitk::PointSet::Pointer SplineVisualisationTPMeasurments::GenerateSplinePoints(
  vtkParametricSpline *parametricspline,
  vtkCardinalSpline *cardinalspline,
    vtkKochanekSpline *kochanekspline,
    mitk::PointSet::Pointer Anchorpoints)
{
  double u[3] = {0.0, 0.0, 0.0};
  double Pt[3] = {0.0, 0.0, 0.0};
  double lastPt[3] = {0.0, 0.0, 0.0};
  double Du[9] = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
  
  // the spline Range with absolute values
  if (parametricspline != NULL)
  {
    parametricspline->SetPoints(ConvertMITKIntoVTKPointset(Anchorpoints));
  }
  // create a loop to evaluate the parametric coordinate u from [0,1] u[0] , u[1], u[2],
  // Using void Evaluate(double u[3], double Pt[3], double Du[9]) override
  double dt = .1;
  int i = 0;
  int j = 0;
  for (double u0 = 0; u0 <= 1.0; u0 = u0 + .05)
  {
    for (double u1 = 0; u1 <= 1.0; u1 = u1 + .05)
    {
      for (double u2 = 0; u2 <= 1.0; u2 = u2 + .05)
      {
        u[0] = (double)u0;
        u[1] = (double)u1;
        u[2] = (double)u2;
        // Evaluate the spline at the parameter t
        if (parametricspline != NULL)
        {
          parametricspline->Evaluate(u, Pt, Du);
        }
        if (kochanekspline != NULL)
        {
          Pt[0] = kochanekspline->Evaluate(u[0]);
          Pt[1] = kochanekspline->Evaluate(u[1]);
          Pt[2] = kochanekspline->Evaluate(u[2]);
        }
        if (cardinalspline != NULL)
        {
          Pt[0] = cardinalspline->Evaluate(u[0]);
          Pt[1] = cardinalspline->Evaluate(u[1]);
          Pt[2] = cardinalspline->Evaluate(u[2]);
        }
        m_SplinePointSet->InsertPoint(j, Pt, 0);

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
            i = i + 1;
            lastPt[0] = Pt[0];
            lastPt[1] = Pt[1];
            lastPt[2] = Pt[2];
             MITK_INFO << "PT values (Ref Points) @ " << i << " : " << " x: " << Pt[0] << " y: " << Pt[1] << " z: " << Pt[2] << std::endl;
            m_SplineReferencePointSet->InsertPoint(i, Pt, 0);

          }
        }
        j = j + 1;
      }
    }
  }

  return m_SplineReferencePointSet;

}


void SplineVisualisationTPMeasurments::CommonSplineRenderFunction(mitk::BaseRenderer *renderer)
{
  int i = 0;
  bool ok{}, ok_method{};

  mitk::PointSet::Pointer splinePointSet = mitk::PointSet::New();
  vector<mitk::Point3D> selectedDataset;
  string windowName;
  vtkSPtrNew(textPointInfo, vtkTextActor);
    QStringList qAllDatasetsStringList;
    qAllDatasetsStringList.append("Select a CSV File...");
    qAllDatasetsStringList.append("Current selected pointset dataset (Widget)");

    QString datasetSelectionText = QInputDialog::getItem(QApplication::activeWindow(),
                                                                     tr("Select a Method..."),
                                                                     tr("Select the Method of the dataset retrival:"),
                                                                     qAllDatasetsStringList,
                                                                     0,
                                                                     &ok_method);

    if (datasetSelectionText.toStdString() == "Select a CSV File...")
    {
      StartReadPointSet();
      mitk::Point3D p0,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10,p11,p12 ;
      mitk::FillVector3D(p0, X_Tool0[1], Y_Tool0[1], Z_Tool0[1]);
      mitk::FillVector3D(p1 , X_Tool1[1], Y_Tool1[1], Z_Tool1[1]);
      mitk::FillVector3D(p2 , X_Tool2[1], Y_Tool2[1], Z_Tool2[1]);
      mitk::FillVector3D(p3, X_Tool0[15], Y_Tool0[15], Z_Tool0[15]);
      mitk::FillVector3D(p4, X_Tool1[15], Y_Tool1[15], Z_Tool1[15]);
      mitk::FillVector3D(p5, X_Tool2[15], Y_Tool2[15], Z_Tool2[15]);
      mitk::FillVector3D(p6, X_Tool0[30], Y_Tool0[30], Z_Tool0[30]);
      mitk::FillVector3D(p7, X_Tool1[30], Y_Tool1[30], Z_Tool1[30]);
      mitk::FillVector3D( p8, X_Tool2[30], Y_Tool2[30], Z_Tool2[30]);
      mitk::FillVector3D( p9, X_Tool0[45], Y_Tool0[45], Z_Tool0[45]);
      mitk::FillVector3D( p10, X_Tool1[45], Y_Tool1[45], Z_Tool1[45]);
      mitk::FillVector3D( p11, X_Tool2[45], Y_Tool2[45], Z_Tool2[45]);
      mitk::FillVector3D( p12, X_Tool0[50], Y_Tool0[50], Z_Tool0[50]);
      vector<mitk::Point3D> csvImportsample = {p0, p1, p2, p3, p4, p5, p6, p7, p7, p9, p10, p11, p12};
      for (auto sPoint : csvImportsample)
      {
        MITK_INFO << "Vtk Spline Pointset " << sPoint[0] << " " << sPoint[1] << " " << sPoint[2] << " "
                  << ";"
                  << "\n"
                  << std::endl;
        // aquire the mitk 3d Point
        splinePointSet->InsertPoint(i, sPoint, 0);
        i++;
      }
      windowName = "CSV import spline";
    }
    else if (datasetSelectionText.toStdString() == "Current selected pointset dataset (Widget)" )
    {
      if (m_Controls.pointSplineSetListWidget->GetPointSet() == nullptr ||
          m_Controls.selectedPointSetWidget->GetSelectedNode()->GetData() == nullptr)
      {
        QMessageBox msgError;
        msgError.setText("Error Message: \n No currently selected pointset datanode available! \n Select a Dataset or restart application.");
        msgError.setIcon(QMessageBox::Critical);
        msgError.setWindowTitle("Error");
        msgError.exec();
      }
      mitk::DataNode::Pointer tempSelectedDN = mitk::DataNode::New();
      tempSelectedDN->SetData(m_Controls.selectedPointSetWidget->GetSelectedNode()->GetData());
      splinePointSet = m_Controls.pointSplineSetListWidget->GetPointSet();
      windowName = "Current selected pointset dataset (Widget) Spline";

    }
    else if (!ok_method)
    {
      return;
    }

    // Enter the name of the point set
    QString pointset_text = QInputDialog::getText(QApplication::activeWindow(),
                                                  tr("Add point set..."),
                                                  tr("Enter name for the point set"),
                                                  QLineEdit::Normal,
                                                  tr("Spline Anchor PointSet"),
                                                  &ok);
  if (!ok || pointset_text.isEmpty())
  {
    QMessageBox msgWarning;
    msgWarning.setText("Warning message:\n Point set name was empty. Stopping operation.");
    msgWarning.setIcon(QMessageBox::Warning);
    msgWarning.setWindowTitle("Warning: no point set name ");
    msgWarning.exec();
    return;
  }

  // standalone vtk window
  vtkNew<vtkNamedColors> colors;
  // DataNode added to the DataStorage
  mitk::DataNode::Pointer Anchorpointsdatanode = mitk::DataNode::New();
  Anchorpointsdatanode->SetName(pointset_text.toStdString());
  Anchorpointsdatanode->SetData(splinePointSet);
  Anchorpointsdatanode->SetColor(1.0f, 1.0f, 0.0f); // red
  Anchorpointsdatanode->SetProperty("pointsize", mitk::FloatProperty::New(5.0));
  Anchorpointsdatanode->SetProperty("contoursize", mitk::FloatProperty::New(2.0));
  Anchorpointsdatanode->SetProperty("show contour", mitk::BoolProperty::New(true));
  this->GetDataStorage()->Add(Anchorpointsdatanode);
  // parametric spline class
  vtkNew<vtkParametricSpline> parametricspline;
  parametricspline->SetPoints(ConvertMITKIntoVTKPointset(splinePointSet));
  // An interactor
  vtkNew<vtkRenderWindowInteractor> renderWindowInteractor;
  // Setup a renderer and render window
  vtkRenderer *vtkrenderer = vtkRenderer::New();
  vtkNew<vtkSplineWidget2> splineWidget;
  vtkNew<vtkSplineRepresentation> splineRepresentation;
  splineRepresentation->SetParametricSpline(parametricspline);
  splineWidget->SetRepresentation(splineRepresentation);
  splineWidget->SetInteractor(renderWindowInteractor);
  // Parametric function for spline
  vtkNew<vtkParametricFunctionSource> functionSource;
  functionSource->SetParametricFunction(parametricspline);
  functionSource->Update();

  // get anchor and reference Points from the spline 
  m_SplineReferencePointSet = GenerateSplinePoints(parametricspline, NULL, NULL, splinePointSet);
  QtempString = vtkQStringTextBlock(splinePointSet, m_SplineReferencePointSet);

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
  // Create a polydata to store everything in and update
  vtkNew<vtkPolyData> polyData;
  polyData->SetPoints(ConvertMITKIntoVTKPointset(splinePointSet));
  polyData->UpdatePointGhostArrayCache();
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
  // get the standard baserenderer the 3D partof the QmitkRenderWindow
  renderer->mitk::BaseRenderer::GetInstance(GetRenderWindowPart()->GetQmitkRenderWindow("3d")->GetRenderWindow());
  // now create a new QmitkRenderWindow with this renderingManager as parameter
  vtkNew<vtkGlyph3DMapper> pointMapper;
  pointMapper->SetInputData(polyData);
  // pointMapper->SetSourceConnection(sphereAnchorPoint->GetOutputPort());
  pointMapper->SetInputConnection(functionSource->GetOutputPort());
  // vtkActor
  vtkNew<vtkActor> pointActor;
  pointActor->SetMapper(pointMapper);
  pointActor->GetProperty()->SetColor(colors->GetColor3d("White").GetData());

  // Setup render window, renderer, and interactor
  vtkNew<vtkRenderWindow> vtkrenderWindow;
  vtkrenderWindow->AddRenderer(vtkrenderer);
  vtkrenderWindow->SetWindowName(windowName.c_str());
  // vtkRenderWindow Interactor
  renderWindowInteractor->SetRenderWindow(vtkrenderWindow);
  vtkrenderer->AddActor(splineActor);
  vtkrenderer->AddActor(pointActor);
  vtkrenderer->AddActor(textPointInfo);
  vtkrenderer->SetBackground(colors->GetColor3d("Black").GetData());
  mitk::DataNode::Pointer AllSplinePointsDatanode = mitk::DataNode::New();
  AllSplinePointsDatanode->SetData(m_SplinePointSet);
  AllSplinePointsDatanode->SetProperty("pointsize", mitk::IntProperty::New(5));
  // changes to the name so that the datastorage can copy the datanode
  AllSplinePointsDatanode->SetName("Measured Points");

  // DataNode add to the Datastorage
  this->m_DataStorage = mitk::StandaloneDataStorage::New();

  for (int i = 0; i < this->GetDataStorage()->GetAll()->Size(); i++)
  { 
    this->m_DataStorage->Add(this->GetDataStorage()->GetAll()->GetElement(i).GetPointer());
  }
  // execute combined Update for Spline Mappser
  mitk::SplineVtkMapper3D::Pointer splinevtkmapper = mitk::SplineVtkMapper3D::New();
 
  // convert Datanode
  mitk::DataNode::Pointer Referencepointsdatanode = mitk::DataNode::New();
  Referencepointsdatanode->SetData(m_SplineReferencePointSet);
  Referencepointsdatanode->SetProperty("color", mitk::ColorProperty::New(0.0f, 0.0f, 1.0f)); // set to blue 
  Referencepointsdatanode->SetProperty("line width", mitk::IntProperty::New(2));
  splinevtkmapper->SetDataNode(Referencepointsdatanode);
  splinevtkmapper->SetSplineResolution(1000);
  Referencepointsdatanode->SetMapper(mitk::BaseRenderer::StandardMapperSlot::Standard3D, splinevtkmapper);
  splinevtkmapper->UpdateSpline();
  this->m_DataStorage->Add(splinevtkmapper->GetDataNode());
  if (datasetSelectionText.toStdString() == "Select a CSV File...")
  {
    this->m_DataStorage->Add(this->GetDataStorage()->GetNamedNode("CSV Points Datanode"));
  }

  renderer->SetDataStorage(this->m_DataStorage);
  // intitalise Views to add to the RenderingManager instance
  mitk::RenderingManager::GetInstance()->InitializeViews(this->m_DataStorage->ComputeBoundingGeometry3D(m_DataStorage->GetAll()));
  renderer->SetMapperID(mitk::BaseRenderer::StandardMapperSlot::Standard3D);
  mitk::RenderingManager::GetInstance()->InitializeViews(this->GetDataStorage()->ComputeBoundingGeometry3D(this->GetDataStorage()->GetAll()));
  mitk::RenderingManager::GetInstance()->InitializeViewsByBoundingObjects(this->m_DataStorage);
  mitk::RenderingManager::GetInstance()->InitializeViews(m_DataStorage->ComputeVisibleBoundingGeometry3D());
  // add standalone datstorage to the RenderingManager
  mitk::RenderingManager::GetInstance()->SetDataStorage(m_DataStorage);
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
  UpdateRenderingManagerInstance(true);
  // Error Caluculation: caluclate object based geometric error
  // ParametricObjectBasedGeometricErrorMeasure(convertMITKintoVTKPointset(splinePointSet), parametricspline, polyData);


}

void SplineVisualisationTPMeasurments::ParametricObjectBasedGeometricErrorMeasure(vtkPoints *vtkSpPoints,
                                                                  vtkParametricSpline *parametricspline,
                                                                  vtkPolyData *polyData)
{
  // Initialize the iterator with the dataset / storage ;
  vtkPointSet *pointSet = dynamic_cast<vtkPointSet *>(vtkSpPoints);
  // setting the geometric error metric threshold for the spline dataset
  vtkGeometricErrorMetric *geometricError = vtkGeometricErrorMetric::New();
  // geometricError->SetRelativeGeometricTolerance(0.01, pointSet->SafeDownCast(dynamic_cast<vtkGenericDataSet *>(pointSet))); // 0.001

  // for the attribute error metric
  vtkAttributesErrorMetric *attributesError = vtkAttributesErrorMetric::New();
  attributesError->SetAttributeTolerance(0.01);
  
  vtkNew<vtkQuadricDecimation> decimate;
  decimate->SetInputData(polyData);
  decimate->AttributeErrorMetricOn();
  decimate->SetTargetReduction(.9);
  decimate->VolumePreservationOn();
  decimate->Update();

  vtkNew<vtkPolyData> decimated;
  decimated->ShallowCopy(decimate->GetOutput());

    for (int iter =0; iter+2 < vtkSpPoints->GetNumberOfPoints(); iter++)
    {
    mitk::Point3D leftp = vtkSpPoints->GetPoint(iter);
    mitk::Point3D midp = vtkSpPoints->GetPoint(iter);
    mitk::Point3D rightp = vtkSpPoints->GetPoint(iter);

    //MITK_INFO << "Geometric Error Metric @ position " << 
    //    iter << " : " << geometricError->GetError(leftp.Begin(), midp.Begin(), rightp.Begin(), 0.1)
    //          << std::endl;
    MITK_INFO << "Attributes Error Metric @ position " << iter
              << " : " <<
              attributesError->GetError(leftp.Begin(), midp.Begin(), rightp.Begin(), 0.1) << std::endl;
    }

    MITK_INFO << "After decimation" << std::endl << "------------" << std::endl;
    MITK_INFO << "There are " << decimated->GetNumberOfPoints() << " points." << std::endl;
    MITK_INFO << "There are " << decimated->GetNumberOfPolys() << " polygons." << std::endl;
    MITK_INFO << "Reduction: "
              << static_cast<double>((polyData->GetNumberOfPolys() - decimated->GetNumberOfPolys())) /
                   static_cast<double>(polyData->GetNumberOfPolys())
              << std::endl;


}



/*
* @brief taken form @QmitkPointSetInteractionView Plug-in
* 
* @ param IRenderwindow Part controlls for interaction with the indiviual views and adds them to the Navigation Controller
* 
*/
void SplineVisualisationTPMeasurments::RenderWindowPartActivated(mitk::IRenderWindowPart *renderWindowPart)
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
void SplineVisualisationTPMeasurments::RenderWindowPartDeactivated(mitk::IRenderWindowPart *renderWindowPart)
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


void SplineVisualisationTPMeasurments::StartReadPointSet()
{
  //StartReadingPoints();
  ReadCSVPoints();
  // create a PointSet and add the 3D Point to the Set
  mitk::PointSet::Pointer AllCSVpointset = mitk::PointSet::New();
  // create a DataNode and set the PointSet as Data for the entity
  mitk::DataNode::Pointer AllCSVpointsdatanode = mitk::DataNode::New();

  for (int i = 0; i < this->X_Tool1.size(); i++)
  {
    MITK_INFO << this->X_Tool0[i] << " ; " << this->Y_Tool0[i] << " ; " << this->Z_Tool0[i] << "\n" << std::endl;
    double coordinates[] = {this->X_Tool1[i], this->Y_Tool1[i], this->Z_Tool1[i]};
    mitk::Point3D Point3D(coordinates);
    AllCSVpointset->InsertPoint(Point3D);
  }

  AllCSVpointsdatanode->SetName("CSV Points Datanode");
  AllCSVpointsdatanode->SetData(AllCSVpointset);

  // DataNode added to the DataStorage
  this->GetDataStorage()->Add(AllCSVpointsdatanode);
  mitk::RenderingManager::GetInstance()->RequestUpdateAll();

  couter_coordinates = couter_coordinates + 1;
}


QString SplineVisualisationTPMeasurments::SearchForLogfiles()
{
  const QString dir_path = "../../../../mitk/Plugins/org.mitk.gui.qt.splinevisualisationplugin/resources/";
  std::ifstream ifs("../../../../mitk/Plugins/org.mitk.gui.qt.splinevisualisationplugin/resources/");
  QString logfilePath = QFileDialog::getOpenFileName(m_Controls.AllQTabsWidget, tr("Open File"), dir_path, tr("Text Files (*.csv *.xml *.txt)"));
  MITK_INFO << logfilePath << "\n" << std::endl;
  return logfilePath;
}

void SplineVisualisationTPMeasurments::ReadCSVPoints()
{
  std::ifstream file(SplineVisualisationTPMeasurments::SearchForLogfiles().toStdString());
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

  //get first line and remove it from reading process
  std::getline(file, subString);
  std::string delimiter = ";";

  // iterate through the entire file and selct each tool value
  while (std::getline(file, subString, ';'))
  {
    if (k == TimeStamp_Tool0.size())
    {
      break;
    }
      switch (sum)
        {
      case 0:
        this->TimeStamp_Tool0[k] = stold(subString);
        MITK_INFO << "TimeStamp_Tool0 " << sum << ":" << std::endl << subString << std::endl;
        sum++;
        break;

      case 1:
        this->Valid_Tool0[k] = stold(subString);
        MITK_INFO << "Valid_Tool0 " << sum << ":" << std::endl << subString << std::endl;
        sum++;
        break;

      case 2:
        this->X_Tool0[k] = stold(subString);
        MITK_INFO << "X_Tool0 " << sum << ":" << std::endl << subString << std::endl;
         sum++;
        break;

      case 3:
        this->Y_Tool0[k] = stold(subString);
        MITK_INFO << "Y_Tool0 " << sum << ":" << std::endl << subString << std::endl;
        sum++;
        break;

      case 4:
        this->Z_Tool0[k] = stold(subString);
        MITK_INFO << "Z_Tool0 " << sum << ":" << std::endl << subString << std::endl;
        sum++;
        break;

      case 5:
        this->QX_Tool0[k] = stold(subString);
        MITK_INFO << "QX_Tool0 " << sum << ":" << std::endl << subString << std::endl;
        sum++;
        break;

      case 6:
        this->QY_Tool0[k] = stold(subString);
        MITK_INFO << "QY_Tool0 " << sum << ":" << std::endl << subString << std::endl;
        sum++;
        break;

      case 7:
        this->QZ_Tool0[k] = stold(subString);
        MITK_INFO << "QZ_Tool0 " << sum << ":" << std::endl << subString << std::endl;
        sum++;
        break;

      case 8:
        this->QR_Tool0[k] = stold(subString);
        MITK_INFO << "QR_Tool0 " << sum << ":" << std::endl << subString << std::endl;
        sum++;
        break;
      case 9:
        this->TimeStamp_Tool1[k] = stold(subString);
        MITK_INFO << "TimeStamp_Tool1 " << sum << ":" << std::endl << subString << std::endl;
        sum++;
        break;

      case 10:
        this->TimeStamp_Tool1[k] = stold(subString);
        MITK_INFO << "TimeStamp_Tool1 " << sum << ":" << std::endl << subString << std::endl;
        sum++;
        break;

      case 11:
        this->Valid_Tool1[k] = stold(subString);
        MITK_INFO << "Valid_Tool1 " << sum << ":" << std::endl << subString << std::endl;
        sum++;
        break;
      case 12:
        this->X_Tool1[k] = stold(subString);
        MITK_INFO << "X_Tool1 " << sum << ":" << std::endl << subString << std::endl;
        sum++;
        break;

      case 13:
        this->Y_Tool1[k] = stold(subString);
        MITK_INFO << "Y_Tool1 " << sum << ":" << std::endl << subString << std::endl;
        sum++;
        break;

      case 14:
        this->Z_Tool1[k] = stold(subString);
        MITK_INFO << "Z_Tool1 " << sum << ":" << std::endl << subString << std::endl;
        sum++;
        break;

      case 15:
        this->QX_Tool1[k] = stold(subString);
        MITK_INFO << "QX_Tool1 " << sum << ":" << std::endl << subString << std::endl;
        sum++;
        break;

      case 16:
        this->QY_Tool1[k] = stold(subString);
        MITK_INFO << "QY_Tool1 " << sum << ":" << std::endl << subString << std::endl;
        sum++;
        break;

      case 17:
        this->QZ_Tool1[k] = stold(subString);
        MITK_INFO << "QZ_Tool1 " << sum << ":" << std::endl << subString << std::endl;
        sum++;
        break;
      case 18:
        this->QR_Tool1[k] = stold(subString);
        MITK_INFO << "QR_Tool1 " << sum << ":" << std::endl << subString << std::endl;
        sum++;
        break;

      case 19:
        this->TimeStamp_Tool2[k] = stold(subString);
        MITK_INFO << "TimeStamp_Tool2 " << sum << ":" << std::endl << subString << std::endl;
        sum++;
        break;

      case 20:
        this->Valid_Tool2[k] = stold(subString);
        MITK_INFO << "Valid_Tool2 " << sum << ":" << std::endl << subString << std::endl;
        sum++;
        break;
      case 21:
        this->X_Tool2[k] = stold(subString);
        MITK_INFO << "X_Tool2 " << sum << ":" << std::endl << subString << std::endl;
        sum++;
        break;
      case 22:
        this->Y_Tool2[k] = stold(subString);
        MITK_INFO << "Y_Tool2 " << sum << ":" << std::endl << subString << std::endl;
        sum++;
        break;
      case 23:
        this->Z_Tool2[k] = stold(subString);
        MITK_INFO << "Z_Tool2 " << sum << ":" << std::endl << subString << std::endl;
        sum++;
        break;

      case 24:
        this->QX_Tool2[k] = stold(subString);
        MITK_INFO << "QX_Tool2 " << sum << ":" << std::endl << subString << std::endl;
        sum++;
        break;

      case 25:
        this->QY_Tool2[k] = stold(subString);
        MITK_INFO << "QY_Tool2 " << sum << ":" << std::endl << subString << std::endl;
        sum++;
        break;

      case 26:
        this->QZ_Tool2[k] = stold(subString);
        MITK_INFO << "QZ_Tool2 " << sum << ":" << std::endl << subString << std::endl;
        sum++;
        break;

      case 27:
        pos = subString.find("\n");
        this->QR_Tool2[k] = stold(subString); 
        MITK_INFO << "QR_Tool2 " << sum << ":" << std::endl << subString << std::endl; 


        sum = 1;
        k++;
        break;

      default:
          MITK_INFO << "Error: Something went wrong!" << std::endl;
    }
     
    
  }
}
