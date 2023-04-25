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



#define vtkSPtr vtkSmartPointer
#define vtkSPtrNew(Var, Type) vtkSPtr<Type> Var = vtkSPtr<Type>::New();

using std::string;
using std::ifstream;
using std::cout;
using std::cerr;
using std::endl;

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
SplineVisualisationTPMeasurments::TrackVis_header TrackVis_header;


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
  // persistence service does not directly work in plugins for now
  // -> using QSettings
  QSettings settings;
  settings.beginGroup(QString::fromStdString(SplineVisualisationTPMeasurments::VIEW_ID));
  MITK_DEBUG << "Store UI settings";
  // set the values of some widgets and attrbutes to the QSettings
  settings.setValue("ShowTrackingVolume", QVariant(m_Controls.m_SpShowTrackingVolume->isChecked()));
  settings.setValue("ShowSplineConfigurationSelectionBox", QVariant(m_Controls.m_TrackingPointerSelectionBox->currentIndex()));
  settings.setValue("toolStorageFilename", QVariant(m_ToolStorageFilename));
  settings.setValue("VolumeSelectionBox", QVariant(m_Controls.m_SpVolumeSelectionBox->currentIndex()));
  settings.setValue("SimpleModeEnabled", QVariant(m_SimpleModeEnabled));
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
  m_RefPoints = mitk::PointSet::New();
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
  m_DataStorage = mitk::StandaloneDataStorage::New();
  // Tell the renderwindow which (part of) the datastorage to render
  renderWindow.GetRenderer()->SetDataStorage(m_DataStorage);
  // Use it as a 3D view
  renderWindow.GetRenderer()->SetMapperID(mitk::BaseRenderer::Standard3D);
  // Reposition the camera to include all visible actors
  renderWindow.GetRenderer()->GetVtkRenderer()->ResetCamera();

  // Tell the multiWidget which DataStorage to render
  mitk::BaseRenderer *renderer = mitk::BaseRenderer::Pointer();//renderWindow.GetRenderer();
  multiWidget->SetDataStorage(m_DataStorage);
  // Initialize views as axial, sagittal, coronar (from top-left to bottom)
  m_TimeGeometry = m_DataStorage->ComputeBoundingGeometry3D(m_DataStorage->GetAll());

  mitk::RenderingManager *renderingManager = mitk::RenderingManager::GetInstance();
  renderingManager->InitializeViews(m_TimeGeometry);
  // Enable standard handler for levelwindow-slider
  multiWidget->GetWidgetPlane3();
  // try to deserialize the tool storage from the given tool storage file name
  if (!m_ToolStorageFilename.isEmpty())
  {
    // try-catch block for exceptions
    try
    {
      mitk::NavigationToolStorageDeserializer::Pointer m_NTSDeserializer = mitk::NavigationToolStorageDeserializer::New(this->GetDataStorage());
      m_toolStorage->UnRegisterMicroservice();
      m_toolStorage = m_NTSDeserializer->Deserialize(m_ToolStorageFilename.toStdString());
      m_toolStorage->RegisterAsMicroservice();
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

  stringsGlobalROIList.append("arbitrary coordinates");
  stringsGlobalROIList.append("arbitrary coordinates (#2)");
  stringsGlobalROIList.append("duodenum coordinates");
  stringsGlobalROIList.append("duodenum coordinates (small)");
  stringsGlobalROIList.append("duodenum coordinates (big)");
  stringsGlobalROIList.append("esophagus and stomach coordinates");
  stringsGlobalROIList.append("esophagus and stomach coordinates (small)");
  stringsGlobalROIList.append("esophagus and stomach coordinates (big)");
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
            int threeDindex = m_Controls.VisMethodcomboBox->currentIndex();
            //MITK_INFO << "!!!!Test Example treeDindex: " << threeDindex << std::endl;
            if (threeDindex == 0)
            {
              MainSplineRenderFunction(renderer, false, false);
            }
            else
            {
              MainSplineRenderFunction(renderer, false, true);
            }
            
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
            IGTMeasurementRLEMSensor3DSpline(renderer, m_Controls.m_SplineTrackingDeviceSelectionWidget);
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

void SplineVisualisationTPMeasurments::StartReadingPoints()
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

vector<mitk::Vector3D> SplineVisualisationTPMeasurments::InputMitkVector3DConversion()
{
  vector<mitk::Vector3D> return_vector;
  mitk::Vector3D EM_vector0;
  mitk::Vector3D EM_vector1;
  mitk::Vector3D EM_vector2;

  for (int i = TimeStamp_Tool0.size(); i <= X_Tool0.size(); i++)
  {
    EM_vector0[0] = X_Tool0[i];
    EM_vector0[1] = Y_Tool0[i];
    EM_vector0[2] = Z_Tool0[i];

    EM_vector1[0] = X_Tool1[i];
    EM_vector1[1] = Y_Tool1[i];
    EM_vector1[2] = Z_Tool1[i];

    EM_vector2[0] = X_Tool2[i];
    EM_vector2[1] = Y_Tool2[i];
    EM_vector2[2] = Z_Tool2[i];

  }
  return return_vector;
}

vector<SplineVisualisationTPMeasurments::point> SplineVisualisationTPMeasurments::GetCSVImportData()
{
  unsigned int i = 0;
  vector<SplineVisualisationTPMeasurments::point> csvImportall = {};
  if (X_Tool0.size() != 0 || X_Tool1.size() != 0 || X_Tool2.size() != 0)
  {
    for (auto itx = std::begin(X_Tool0); (itx != std::end(X_Tool0)); itx++)
    {
      for (auto ity = std::begin(Y_Tool0); (ity != std::end(Y_Tool0)); ity++)
      {
        for (auto itz = std::begin(Z_Tool0); (itz != std::end(Z_Tool0)); itz++)
        {
          double r_itx = *itx - *((itx + 3 == std::end(X_Tool0)) ? std::begin(X_Tool0) : itx + 3);
          double r_ity = *ity - *((ity + 3 == std::end(Y_Tool0)) ? std::begin(Y_Tool0) : ity + 3);
          double r_itz = *itz - *((itz + 3 == std::end(Z_Tool0)) ? std::begin(Z_Tool0) : itz + 3);
          csvImportall[i].x = r_itx;
          csvImportall[i].y = r_ity;
          csvImportall[i].z = r_itz;
          csvImportall.push_back(point());
          i++;
        }
      }
    }
    return csvImportall;
  }
  else
  {
    csvImportall.push_back(point());
    csvImportall[i].x = 0;
    csvImportall[i].y = 0;
    csvImportall[i].z = 0;
    return csvImportall;
  }
}



SplineVisualisationTPMeasurments::LocalStorage3D::LocalStorage3D()
{
  m_SplineActor = vtkSmartPointer<vtkActor>::New();
  m_SplineMapper = vtkSmartPointer<vtkOpenGLPolyDataMapper>::New();
  m_SplineAssembly = vtkSmartPointer<vtkPropAssembly>::New();
}

SplineVisualisationTPMeasurments::SplineBundle::SplineBundle(vtkPolyData *splinePolyData)
{
  m_TrackVisHeader.hdr_size = 0;
  m_SplineWeights = vtkSmartPointer<vtkFloatArray>::New();
  m_SplineWeights->SetName("SPLINE_WEIGHTS");

  m_SplinePolyData = vtkSmartPointer<vtkPolyData>::New();
  this->m_SplinePolyData->SetPoints(vtkSmartPointer<vtkPoints>::New());
  this->m_SplinePolyData->SetLines(vtkSmartPointer<vtkCellArray>::New());
}


void SplineVisualisationTPMeasurments::OnTrackingVolumeChanged(QString qstr)
{
  if (qstr.isNull())
    return;
  if (qstr.isEmpty())
    return;

  mitk::TrackingVolumeGenerator::Pointer volumeGenerator = mitk::TrackingVolumeGenerator::New();

  std::string str = qstr.toStdString();

  mitk::TrackingDeviceData data = m_DeviceTypeCollection->GetDeviceDataByName(str);
  m_TrackingDeviceData = data;

  volumeGenerator->SetTrackingDeviceData(data);
  volumeGenerator->Update();

  mitk::Surface::Pointer volumeSurface = volumeGenerator->GetOutput();

  m_TrackingVolumeNode->SetData(volumeSurface);

  if (!m_Controls.m_SpShowTrackingVolume->isChecked())
    m_TrackingVolumeNode->SetOpacity(0.0);
  else
    m_TrackingVolumeNode->SetOpacity(0.25);

  // this->GlobalReinit();
}

void SplineVisualisationTPMeasurments::IGTMeasurementRLEMSensor3DSpline(mitk::BaseRenderer *renderer, QWidget *parent)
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

  m_toolStorage = mitk::NavigationToolStorage::New(GetDataStorage());
  m_toolStorage->SetName("TrackingToolbox Default Storage");
  m_toolStorage->RegisterAsMicroservice();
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

  mitk::RenderingManager::GetInstance()->RequestUpdateAll();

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
  m_splineDataObjectVisualisationfilter =
    new SplineDataObjectVisualizationFilter(this->m_toolStorage, m_DataStorage);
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

void SplineVisualisationTPMeasurments::UpdateMethod3D() {
  mitk::RenderingManager::GetInstance()->RequestUpdate(this->GetRenderWindowPart()->GetQmitkRenderWindow("3d")->GetVtkRenderWindow());
  mitk::RenderingManager::GetInstance()->RequestUpdateAll();
  mitk::RenderingManager::GetInstance()->ForceImmediateUpdateAll();
}

void SplineVisualisationTPMeasurments::UpdateTimerSlot()
{
  int selectiontype = m_Controls.m_TrackingPointerSelectionBox->currentIndex();
  // update position (sequential player)
  SplineDataObjectVisualizationFilter::SplineReturnValues splineReturnValues =
    m_splineDataObjectVisualisationfilter->InputTrackingData(
      m_NaviDataSourceSelection, m_DataStorage, m_Toolcount, selectiontype);

  if (selectiontype == 0)
  {
    this->GetDataStorage()->GetNamedNode("Spline Function")->SetData(splineReturnValues.splineDataNode->GetData());
    this->GetDataStorage()->GetNamedNode("Spline Function")->Modified(); 
    UpdateMethod3D();
  }

  if (selectiontype == 1)
  {
    this->GetDataStorage()->GetNamedNode("Tube Function")->SetData(splineReturnValues.splineDataNode->GetData());
    this->GetDataStorage()->GetNamedNode("Tube Function")->Modified(); 
        UpdateMethod3D();
  }
  if (selectiontype == 2)
  { 
    this->GetDataStorage()->GetNamedNode("Contour Datanode")->SetData(splineReturnValues.splineDataNode->GetData());
    this->GetDataStorage()->GetNamedNode("Contour Datanode")->Modified(); 
        UpdateMethod3D();
  }
  if (this->GetDataStorage()->GetNamedNode("Spline Reference PointSet") == NULL)
  {
    m_SplineReferencePointsDataNode->SetData(splineReturnValues.m_SplineReferencePointSet);
    this->GetDataStorage()->Add(m_SplineReferencePointsDataNode);
    this->GetDataStorage()->GetNamedNode("Spline Reference PointSet")->Modified();
    UpdateMethod3D();
  }
  else
  {
    this->GetDataStorage()
      ->GetNamedNode("Spline Reference PointSet")
      ->SetData(splineReturnValues.m_SplineReferencePointSet);
    this->GetDataStorage()->GetNamedNode("Spline Reference PointSet")->Modified();
    UpdateMethod3D();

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

vtkPoints* SplineVisualisationTPMeasurments::convertMITKintoVTKPointset(mitk::PointSet::Pointer pointSet){
  vtkPoints *vtkpoints = vtkPoints::New();
 for (auto iter = pointSet->Begin(); iter != pointSet->End(); iter++)
  {
    vtkpoints->InsertNextPoint(iter.Value()[0], iter.Value()[1], iter.Value()[2]);
  }

  return vtkpoints;
}

SplineVisualisationTPMeasurments::EvaluateReturnValues SplineVisualisationTPMeasurments::generateSplinePoints(mitk::PointSet::Pointer Anchorpoints) 
{
  double u[3] = {0.0, 0.0, 0.0};
  double Pt[3] = {0.0, 0.0, 0.0};
  double lastPt[3] = {0.0, 0.0, 0.0};
  double Du[9] = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
  QString tempString = "";
  for (auto iter = Anchorpoints->Begin(); iter != Anchorpoints->End(); iter++)
  {
    tempString.append("Anchor Point" + QString::number(iter.Index()) +
                      " x: " + QString::number(iter.Value()[0]) +
                      " y: " + QString::number(iter.Value()[1]) + 
                      " z: " + QString::number(iter.Value()[2]) + "\n");
  }
  tempString.append("\n");
  // the spline Range with absolute values
  // parametric spline class
  vtkNew<vtkParametricSpline> parametricspline;
  parametricspline->SetPoints(convertMITKintoVTKPointset(Anchorpoints));
  vtkNew<vtkRenderWindowInteractor> renderWindowInteractor;
  mitk::PointSet::Pointer refPoints = mitk::PointSet::New();
  vtkNew<vtkSplineWidget> splinewidget;
  splinewidget->SetParametricSpline(parametricspline);

  // create a loop to evaluate the parametric coordinate u from [0,1] u[0] , u[1], u[2],
  // Using void Evaluate(double u[3], double Pt[3], double Du[9]) override
  double dt = .1;
  int i = 0;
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
            i = i + 1;
            refPoints->InsertPoint(i, iter.Value(), i + 1);
            lastPt[0] = Pt[0];
            lastPt[1] = Pt[1];
            lastPt[2] = Pt[2];
             MITK_INFO << "PT values (Ref Points) @ " << i << " : "
                      << " x: " << Pt[0] << " y: " << Pt[1]
                     << " z: " << Pt[2] << std::endl;
            tempString.append("Ref. Point " + QString::number(i) + " x: " + QString::number(Pt[0]) +
                              " y: " + QString::number(Pt[1]) + " z: " + QString::number(Pt[2]) + "\n");
          }
        }
      }
    }
  }
  SplineVisualisationTPMeasurments::EvaluateReturnValues result = {refPoints, tempString};

  return result;

}


void SplineVisualisationTPMeasurments::MainSplineRenderFunction(mitk::BaseRenderer *renderer,
                                                                    bool csvImport,
                                                                    bool threeDVis)
{
  int i = 0;
  int index = 0;
  mitk::PointSet::Pointer splinePointSet = mitk::PointSet::New();
  vtkNew<vtkPoints> vtkSpPoints;
  vtkNew<vtkCellArray> vcells;
  vtkNew<vtkPolyData> polyData;
  vector<point> selectedDataset;
  string windowName;
  vtkSPtrNew(textSource, vtkTextActor);
  //make points
  vector<point> coordinates = {
    {10.90, 10.43, 8.2},
    {12.0, 15.0, 12.0},
    {23.0, 5.0, 9.0}
  };

  vector<point> coor_abitrary = {{57.8, 98, -214},
                                  {52.6, 156.8, -214},
                                  {28.3, 185.4, -214},
                                  {-8.05, 163.9, -214.4},
                                  {-43.3, 117.26, -214.4},
                                  {-84.29, 83.79, -214},
                                  {-129.47, 103.6, -214}};

  vector<point> coor_abitrary_2  = {{6, 16, 1},
                                    { 11, 26, 6 },
                                    { 21, 21, 11 },
                                    { 15, -5, 15 },
                                    { 5.5, 10, 20 },
                                    { 12.5, 15, 25 },
                                    { 15, 0, 30 },
                                    { 5, -10, 35 },
                                    { 10, 15, 40 },
                                    { 5, 15, 30 }};

  vector<point> coor_duodenum =  {{99.7, -103.3, -214}, 
                                           {80.1, -59.1, -214},
                                           {20.13, -160.84, -214},
                                           {5.95, 12.64, -214.4},
                                           {9.45, 84.26, -214.4},
                                           {65.29, 103.79, -214},
                                           {137.47, 93.4, -214}};

  vector<point> coor_esophagus = { {100.4, 146.2, -214},
                                           {106.6, 90.8, -214},
                                           {69.3, 60.4, -214},
                                           {69.01, 60.4, -213.4},
                                           {18.3, 44.26, -214.4},
                                           {50.09, 12.9, -214},
                                           {123.47, 16.6, -214.3},
                                           {156, -53, -213.4}};


 
    vector<vector<point>> allDatasets = {coordinates, coor_abitrary, coor_abitrary_2, coor_duodenum, coor_esophagus};
    QStringList qAllDatasetsStringList;
    qAllDatasetsStringList.append("Select a CSV File...");
    qAllDatasetsStringList.append("Current selected pointset dataset (Widget)");
    qAllDatasetsStringList.append("arbitrary coordinates");
    qAllDatasetsStringList.append("arbitrary coordinates #2");
    qAllDatasetsStringList.append("arbitrary coordinates #3");
    qAllDatasetsStringList.append("colon coordinates");
    qAllDatasetsStringList.append("esophagus/stomach/duodenum coordinates");

    bool ok = false;
    QString datasetSelectionText = QInputDialog::getItem(QApplication::activeWindow(),
                                                         tr("Select a Method..."),
                                                         tr("Select the Method of the dataset retrival:"),
                                                         qAllDatasetsStringList,
                                                         0, &ok);
    MITK_INFO << datasetSelectionText.toStdString() << std::endl;

    if (datasetSelectionText.toStdString() == "Select a CSV File ..." && ok)
    {
          vector<point> csvImportsample = {{X_Tool0[1], Y_Tool0[1], Z_Tool0[1]},
                                   {X_Tool1[1], Y_Tool1[1], Z_Tool1[1]},
                                   {X_Tool2[1], Y_Tool2[1], Z_Tool2[1]},
                                   {X_Tool0[15], Y_Tool0[15], Z_Tool0[15]},
                                   {X_Tool1[15], Y_Tool1[15], Z_Tool1[15]},
                                   {X_Tool2[15], Y_Tool2[15], Z_Tool2[15]},
                                   {X_Tool0[30], Y_Tool0[30], Z_Tool0[30]},
                                   {X_Tool1[30], Y_Tool1[30], Z_Tool1[30]},
                                   {X_Tool2[30], Y_Tool2[30], Z_Tool2[30]},
                                   {X_Tool0[45], Y_Tool0[45], Z_Tool0[45]},
                                   {X_Tool1[45], Y_Tool1[45], Z_Tool1[45]},
                                   {X_Tool2[45], Y_Tool2[45], Z_Tool2[45]}};
      index = 0;
      StartReadPointSet();
      selectedDataset = csvImportsample;
      windowName = "CSV import spline ";
    }
    if (datasetSelectionText.toStdString() == "Current selected pointset dataset (Widget)" && ok)
    {
      index = 1;

      // splinePointSet = mitk::DataNode::SetData(m_Controls.selectedPointSetWidget->GetSelectedNode()->GetData());
    }
    if (datasetSelectionText.toStdString() == "arbitrary coordinates" && ok)
      index = 2;
    if (datasetSelectionText.toStdString() == "arbitrary coordinates #2" && ok)
      index = 3;
    if (datasetSelectionText.toStdString() == "arbitrary coordinates #3" && ok)
      index = 4;
    if (datasetSelectionText.toStdString() == "colon coordinates" && ok)
      index = 5;
    if (datasetSelectionText.toStdString() == "esophagus/stomach/duodenum coordinates" && ok)
      index = 6;
    
    windowName = datasetSelectionText.toStdString() + " Spline";


    if (index != 0 || index != 1)
    {
      for (auto it = allDatasets.begin(); it != allDatasets.end(); it++)
      {
        int dIndex = std::distance(allDatasets.begin(), it);
        if (dIndex == index)
        {
          selectedDataset = *it;
        }
      }
      
    }
  
    // Enter the name of the point set
    QString pointset_text = QInputDialog::getText(QApplication::activeWindow(),
                                                  tr("Add point set..."),
                                                  tr("Enter name for the point set"),
                                                  QLineEdit::Normal,
                                                  tr("Spline Anchor PointSet"),
                                                  &ok);

  for (auto sPoint : selectedDataset)
  {
    MITK_INFO << "Vtk Spline Pointset " << sPoint.x << " " << sPoint.y << " " << sPoint.z << " "
              << ";"
              << "\n"
              << std::endl;
    // make pointset and aquire 3d Point
    vtkSpPoints->InsertNextPoint(sPoint.x, sPoint.y, sPoint.z);
    splinePointSet->InsertPoint(sPoint.x, sPoint.y, sPoint.z);
    vcells->InsertNextCell(1);
    vcells->InsertCellPoint(i);
    i++;
  }
  
  if (!ok || pointset_text.isEmpty())
  {
    return;
  }

  // standalone vtk window
  vtkNew<vtkNamedColors> colors;
  for (auto iter = splinePointSet->Begin(); iter != splinePointSet->End(); iter++)
  {
    QtempString.append("Anchor Point" + QString::number(iter.Index()) + " x: " + QString::number(iter.Value()[0]) +
                      " y: " + QString::number(iter.Value()[1]) + " z: " + QString::number(iter.Value()[2]) + "\n");
  }
  QtempString.append("\n");

  // parametric spline class
  vtkNew<vtkParametricSpline> parametricspline;
  parametricspline->SetPoints(vtkSpPoints);
  // An interactor
  vtkNew<vtkRenderWindowInteractor> renderWindowInteractor;
  // A renderer and render window
  // #1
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
  SplineVisualisationTPMeasurments::EvaluateReturnValues evaluateReturnValues;

  evaluateReturnValues = generateSplinePoints(splinePointSet);
  m_RefPoints = evaluateReturnValues.structReferencePointSet;
  QtempString = evaluateReturnValues.QtempString;

  textSource->SetInput(QtempString.toLocal8Bit().data());
  textSource->GetTextProperty()->SetFontSize(18);
  textSource->GetTextProperty()->SetJustificationToLeft();
  textSource->GetTextProperty()->SetVerticalJustificationToBottom();
  textSource->GetTextProperty()->BoldOn();
  textSource->GetTextProperty()->SetColor(1, 1, 1);

  vtkNew<vtkPolyDataMapper> mapper;
  vtkNew<vtkTubeFilter> tubeFilter;
  vtkNew<vtkActor> tubeActor;
  if (threeDVis)
  {
    // Create a tube (cylinder) around the line
    tubeFilter->SetInputConnection(functionSource->GetOutputPort());
    tubeActor->GetProperty()->SetColor(colors->GetColor3d("Red").GetData());
    tubeActor->SetMapper(mapper);
    tubeFilter->SetRadius(.75); // default is .5
    tubeFilter->SetNumberOfSides(50);
    tubeFilter->Update();
    // Setup actor and mapper
    mapper->SetInputConnection(tubeFilter->GetOutputPort());
    tubeActor->GetProperty()->SetOpacity(0.75); // Make the tube have some transparency.
    tubeActor->SetMapper(mapper);
  }
  else
  {
    mapper->SetInputConnection(functionSource->GetOutputPort());
  }
  // Read the data 
  vtkDataReader *vtkDataReader = vtkDataReader::New();
  vtkDataReader->SetInputConnection(functionSource->GetOutputPort());
  // vtkDataReader->SetFileName(functionSource);
  // Actor
  vtkNew<vtkActor> actor;
  actor->SetMapper(mapper);
  actor->GetProperty()->SetColor(colors->GetColor3d("DarkSlateGrey").GetData());
  actor->GetProperty()->SetRepresentationToWireframe();
  actor->GetProperty()->SetLineWidth(3.0);
  actor->GetProperty()->SetColor(1.0, 0.0, 0.0);
  actor->GetMapper()->SetInputConnection(vtkDataReader->GetOutputPort());
  // Create a polydata to store everything in and update
  polyData->SetPoints(vtkSpPoints);
  polyData->UpdatePointGhostArrayCache();
  polyData->SetVerts(vcells);
  vtkNew<vtkPolyDataMapper> polydatamapper;
  polydatamapper->SetInputConnection(functionSource->GetOutputPort());
  polydatamapper->SetInputData(polyData);
  // Setup Anchor Point sphere
  vtkNew<vtkSphereSource> sphereAnchorPoint;
  sphereAnchorPoint->SetPhiResolution(21);
  sphereAnchorPoint->SetThetaResolution(21);
  sphereAnchorPoint->SetRadius(0.1);
  sphereAnchorPoint->GetInput();
  sphereAnchorPoint->SetInputConnection(functionSource->GetOutputPort());
  // get the standard 3D renderer
  renderer->mitk::BaseRenderer::GetInstance(GetRenderWindowPart()->GetQmitkRenderWindow("3d")->GetRenderWindow());
  // #2
  vtkMitkRenderProp *vtkmitkrenderprop = vtkMitkRenderProp::New();
  vtkmitkrenderprop->SetVisibility(TRUE);
  // #3 
  mitk::VtkPropRenderer::Pointer proprenderer;
  proprenderer->mitk::VtkPropRenderer::GetInstance(GetRenderWindowPart()->GetQmitkRenderWindow("3d")->GetRenderWindow());
  if (proprenderer)
  {
    proprenderer->GetInstance(GetRenderWindowPart()->GetQmitkRenderWindow("3d")->GetRenderWindow());
    proprenderer->GetVtkRenderer();
    proprenderer->PrepareRender(); // "proprenderer.m_Pointer" war "nullptr".
    proprenderer->MakeCurrent();
  }
  // now create a new QmitkRenderWindow with this renderingManager as parameter
  vtkNew<vtkGlyph3DMapper> pointMapper;
  pointMapper->SetInputData(polyData);
  pointMapper->SetSourceConnection(sphereAnchorPoint->GetOutputPort());
  pointMapper->SetInputConnection(functionSource->GetOutputPort());
  // vtkActor
  vtkNew<vtkActor> pointActor;
  pointActor->SetMapper(pointMapper);
  pointActor->GetProperty()->SetColor(colors->GetColor3d("Red").GetData());
  // Setup render window, renderer, and interactor
  vtkNew<vtkRenderWindow> vtkrenderWindow;
  vtkrenderWindow->AddRenderer(vtkrenderer);
  vtkrenderWindow->SetWindowName(windowName.c_str());
  // vtkRenderWindow Interactor
  renderWindowInteractor->SetRenderWindow(vtkrenderWindow);
  if (threeDVis)
  {
    vtkrenderer->AddActor(tubeActor);
    vtkrenderer->AddActor(actor);
    vtkrenderer->AddActor(pointActor);
    vtkrenderer->AddActor(textSource);
    vtkrenderer->SetBackground(colors->GetColor3d("Black").GetData());
  }
  else
  {
    vtkrenderer->AddActor(actor);
    vtkrenderer->AddActor(pointActor);
    vtkrenderer->AddActor(textSource);
    vtkrenderer->SetBackground(colors->GetColor3d("Black").GetData());
  }
  // DataNode add to the Datastorage
  m_DataStorage = mitk::StandaloneDataStorage::New(); 
  m_DataStorage->GetAll();
  // A renderer and render window
  QmitkRenderWindow *qmitkrenderWindow =
    new QmitkRenderWindow(this->GetRenderWindowPart()->GetQmitkRenderWindow("3d"), "3d", proprenderer);
  // create a new instance of mitk::RenderingManager
  mitk::RenderingManager::Pointer renderingManager = mitk::RenderingManager::New();
  // add both to the RenderingManager
  renderingManager->SetDataStorage(m_DataStorage);
  // create new instances of DataStorage and GlobalInteraction
  mitk::DataStorageEditorInput globalInteraction = mitk::DataStorageEditorInput();
  // A interactor pipeline
  vtkSmartPointer<mitk::Dispatcher> dispatcher;
  vtkSmartPointer<mitk::DataInteractor> datainteractor;
  // #3.1
  vtkmitkrenderprop->SetPropRenderer(proprenderer);
  vtkSmartPointer<vtkInteractorStyleImage> style = vtkSmartPointer<vtkInteractorStyleImage>::New();
  renderWindowInteractor->SetInteractorStyle(style);
  // Render and start interaction
  // now create a new QmitkRenderWindow with this renderingManager as parameter
  // retrieve a possibly existing IRenderWindowPart
  // #4
  mitk::VtkMapper *mitkVtkMapper = mitk::VtkMapper::Pointer();
  mitkVtkMapper->New();
  // caluclate object based geometric error 
  mitk::IRenderWindowPart *renderWindowPart = this->GetRenderWindowPart();
  // let the point set widget know about the render window part (crosshair updates)
  this->RenderWindowPartActivated(renderWindowPart);
  RenderWindowPartActivated(renderWindowPart);
  renderWindowPart->GetQmitkRenderWindow("3d")->GetSliceNavigationController();
  renderWindowPart->GetQmitkRenderWindow("3d")->setAcceptDrops(true);
  splineWidget->SetInteractor(renderWindowInteractor);
  // vtk Render and Window interactor
  vtkrenderWindow->SetSize(800, 800);
  vtkrenderWindow->AddRenderer(vtkrenderer);
  // Render the scene
  vtkrenderWindow->Render();
  renderWindowInteractor->SetRenderWindow(vtkrenderWindow);
  // Create toplevel widget with vertical layout
  // Create a new planar figure composite
  mitk::Geometry3D::Pointer splineGeometry = mitk::Geometry3D::New();
  // set up the data storage for the renderer
  qmitkrenderWindow->GetRenderer()->SetDataStorage(m_DataStorage);
  // Use it as a 3D view
  qmitkrenderWindow->GetRenderer()->SetMapperID(mitk::BaseRenderer::Standard3D);
  qmitkrenderWindow->GetRenderWindow()->SetSize(800, 800);
  // Reposition the camera to include all visible actors
  qmitkrenderWindow->GetRenderer()->GetVtkRenderer()->ResetCamera();
  renderWindowPart->GetQmitkRenderWindow("3d")->GetRenderer()->Render(static_cast<mitk::VtkPropRenderer::RenderType>(2));
  RenderWindowPartActivated(renderWindowPart);
  // Connect datastorage and renderwindow
  qmitkrenderWindow->GetVtkRenderWindow()->Render();
  splineWidget->On();
  renderWindowInteractor->Initialize();
  renderWindowInteractor->Start();
  renderingManager->AddRenderWindow(qmitkrenderWindow->GetRenderWindow());
  mitk::RenderingManager::GetInstance()->RequestUpdate(
    this->GetRenderWindowPart()->GetQmitkRenderWindow("3d")->GetVtkRenderWindow());
  mitk::RenderingManager::GetInstance()->RequestUpdateAll(); 
  mitk::RenderingManager::GetInstance()->ForceImmediateUpdateAll();
  ObjectBasedGeometricErrorMeasure(vtkSpPoints, parametricspline, polyData);

}

void SplineVisualisationTPMeasurments::ObjectBasedGeometricErrorMeasure(vtkPoints *vtkSpPoints,
                                                                  vtkParametricSpline *parametricspline,
                                                                  vtkPolyData *polyData)
{
  // Initialize the dataset / storage 
  //vtkNew<vtkGenericDataSet> genericDataset; // = vtkGenericDataSet::New();
  // genericDataset->SetDataSet(splineDataNode);
  // genericDataset->SetFieldData(splineDataNode); // vtkFieldData
   
  //vtkGenericSubdivisionErrorMetric *genericSubdivError;
  //genericSubdivError->New();
  //genericSubdivError->SetDataSet(genericDataset);
  // setting the geometric error metric threshold for the spline dataset
  vtkGeometricErrorMetric *geometricError = vtkGeometricErrorMetric::New();
  //geometricError->SetRelativeGeometricTolerance(0.01, genericDataset); // 0.001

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

    //MITK_INFO << "Generic Subdivision Error Metric @ position " << iter << " : "
    //          << genericSubdivError->GetError(leftp.Begin(), midp.Begin(), rightp.Begin(), 0.1)
    //          << std::endl;
    MITK_INFO << "Geometric Error Metric @ position " << 
        iter << " : " << geometricError->GetError(leftp.Begin(), midp.Begin(), rightp.Begin(), 0.1)
              << std::endl;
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
 
  if (m_Controls.pointSplineSetListWidget != nullptr )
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
  mitk::PointSet::Pointer Anchorpointset = mitk::PointSet::New();
  // create a DataNode and set the PointSet as Data for the entity
  mitk::DataNode::Pointer Anchorpointsdatanode = mitk::DataNode::New();

  for (int i = 0; i < this->X_Tool1.size(); i++)
  {
    // MITK_INFO << this->X_Tool0[i] << " ; " << this->Y_Tool0[i] << " ; " << this->Z_Tool0[i] << "\n" << std::endl;
    double coordinates[] = {this->X_Tool1[i], this->Y_Tool1[i], this->Z_Tool1[i]};
    mitk::Point3D Point3D(coordinates);
    Anchorpointset->InsertPoint(Point3D);
  }

  Anchorpointsdatanode->SetName("CSV Points Datanode");
  Anchorpointsdatanode->SetData(Anchorpointset);

  // DataNode added to the DataStorage
  this->GetDataStorage()->Add(Anchorpointsdatanode);
  mitk::RenderingManager::GetInstance()->RequestUpdateAll();

  couter_coordinates = couter_coordinates + 1;
  /*mitk::BaseRenderer::Pointer renderer = mitk::BaseRenderer::Pointer();
  int threeDindex = m_Controls.VisMethodcomboBox->currentIndex();
  if (threeDindex == 0)
  {
    MainSplineRenderFunction(renderer, true, false);
  }
  else
  {
    MainSplineRenderFunction(renderer, true, true);
  }*/
}


void SplineVisualisationTPMeasurments::LogsToOutputWindow() {
  m_Controls.textEdit->update();
  MITK_INFO << m_Controls.textEdit;
}




std::string SplineVisualisationTPMeasurments::GetStringElementFromList(list<std::string> ElementList, int idx)
{
  int pos_i = 0;
  list<std::string>::iterator iter;
  for (iter = ElementList.begin(); iter != ElementList.end(); ++iter)
  {
    pos_i++;
    if (pos_i == idx && std::distance(ElementList.begin(), iter) == idx)
    {
      return *iter;
    }
  }
  return 0;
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

       // if (!subString.empty())
        //{
       //   this->TimeStamp_Tool0[k + 1] = stold(subString);
       //   MITK_INFO << "TimeStamp_Tool0 " << sum << ":" << std::endl << subString << std::endl;
       //   break;
       // }

        sum = 1;
        k++;
        break;

      default:
          MITK_INFO << "Error: Something went wrong!" << std::endl;
    }
     
    
  }
}
