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

// Qmitk
#include "SplineVisualisationTPMeasurments.h"
//#include <rpcnsi.h>
//#include <rpc.h>
#include <tchar.h>
#include <sys/types.h>
#include <errno.h>
#include <filesystem>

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
// #include <internal/SplineLiveInteractionEditor.h>


// inheriting class...
#include <mitkRenderingManager.h>
#include <mitkPointSetVtkMapper3D.h>
#include <vtkMitkRectangleProp.h>
#include <mitkGL.h>
#include <mitkVector.h>
#include <vector>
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
#include <sstream> //for std::stringstream
#include <algorithm>
#include <list>
// #include <ep/include/ITK-4.13/itksys/SystemTools.hxx>
#include <fstream>
#include <new.h>
#include <dirent_win32.h>

// MITK imports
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
#include <vtkOpenGLRenderWindow.h>
#include <vtkMitkRenderProp.h>
#include <mitkVtkLoggingAdapter.h>
#include <mitkLog.h>

using std::string;
using std::ifstream;
using std::cout;
using std::cerr;
using std::endl;

const std::string SplineVisualisationTPMeasurments::VIEW_ID = "org.mitk.views.splinevisualisationtpmeasurments";

std::vector<double> SplineVisualisationTPMeasurments::TimeStamp(82);
std::vector<double> SplineVisualisationTPMeasurments::Valid_Tool0(82);
std::vector<double> SplineVisualisationTPMeasurments::X_Tool0(82);
std::vector<double> SplineVisualisationTPMeasurments::Y_Tool0(82);
std::vector<double> SplineVisualisationTPMeasurments::Z_Tool0(82);
std::vector<double> SplineVisualisationTPMeasurments::QX_Tool0(82);
std::vector<double> SplineVisualisationTPMeasurments::QY_Tool0(82);
std::vector<double> SplineVisualisationTPMeasurments::QZ_Tool0(82);
std::vector<double> SplineVisualisationTPMeasurments::QR_Tool0(82);
std::vector<double> SplineVisualisationTPMeasurments::Valid_Tool1(82);
std::vector<double> SplineVisualisationTPMeasurments::X_Tool1(82);
std::vector<double> SplineVisualisationTPMeasurments::Y_Tool1(82);
std::vector<double> SplineVisualisationTPMeasurments::Z_Tool1(82);
std::vector<double> SplineVisualisationTPMeasurments::QX_Tool1(82);
std::vector<double> SplineVisualisationTPMeasurments::QY_Tool1(82);
std::vector<double> SplineVisualisationTPMeasurments::QZ_Tool1(82);
std::vector<double> SplineVisualisationTPMeasurments::QR_Tool1(82);
std::vector<double> SplineVisualisationTPMeasurments::Valid_Tool2(82);
std::vector<double> SplineVisualisationTPMeasurments::X_Tool2(82);
std::vector<double> SplineVisualisationTPMeasurments::Y_Tool2(82);
std::vector<double> SplineVisualisationTPMeasurments::Z_Tool2(82);
std::vector<double> SplineVisualisationTPMeasurments::QX_Tool2(82);
std::vector<double> SplineVisualisationTPMeasurments::QY_Tool2(82);
std::vector<double> SplineVisualisationTPMeasurments::QZ_Tool2(82);
std::vector<double> SplineVisualisationTPMeasurments::QR_Tool2(82);

long SplineVisualisationTPMeasurments::couter_coordinates = 0;

mitk::PointSet::Pointer SplineVisualisationTPMeasurments::pointset_xyz = mitk::PointSet::New();
mitk::DataNode::Pointer SplineVisualisationTPMeasurments::datanode_xyz = mitk::DataNode::New();

void SplineVisualisationTPMeasurments::SetFocus()
{
  m_Controls.ShowPointSet->setFocus();
}

SplineVisualisationTPMeasurments::SplineVisualisationTPMeasurments()
  : m_Controls() {
}

SplineVisualisationTPMeasurments::~SplineVisualisationTPMeasurments() {}

void SplineVisualisationTPMeasurments::CreateQtPartControl(QWidget *parent)
{
  // create GUI widgets from the Qt Designer's .ui file
  m_Controls.setupUi(parent);

  this->GetDataStorage()->Add(datanode_xyz);

  m_Controls.selectedPointSetWidget->SetDataStorage(GetDataStorage());
  m_Controls.selectedPointSetWidget->SetNodePredicate(mitk::NodePredicateAnd::New(
    mitk::TNodePredicateDataType<mitk::PointSet>::New(),
    mitk::NodePredicateNot::New(mitk::NodePredicateOr::New(mitk::NodePredicateProperty::New("helper object"),
                                                           mitk::NodePredicateProperty::New("hidden object")))));

  m_Controls.selectedPointSetWidget->SetSelectionIsOptional(true);
  m_Controls.selectedPointSetWidget->SetAutoSelectNewNodes(true);
  m_Controls.selectedPointSetWidget->SetEmptyInfo(QString("Please select a point set"));
  m_Controls.selectedPointSetWidget->SetPopUpTitel(QString("Select point set"));

  // for the csv data entry
  connect(m_Controls.ShowPointSet, &QPushButton::clicked, this, &SplineVisualisationTPMeasurments::StartReadPointSet);
  connect(m_Controls.StopPointSet, &QPushButton::clicked, this, &SplineVisualisationTPMeasurments::StopReadPointSet);
  // show contour lines for the spline generation
  connect(m_Controls.ShowSplinesButton, &QPushButton::clicked, this, &SplineVisualisationTPMeasurments::QmitkSplineGenerator);
  // Example Spline Generator
  connect(m_Controls.ExampleSplinesGen, &QPushButton::clicked, this, &SplineVisualisationTPMeasurments::PracticePoints);


  mitk::VtkLoggingAdapter::Initialize();
  mitk::LoggingBackend *loggingbackend;
  // vtkOutputWindow
  VtkLoggingAdapter::GetInstance()->DisplayText("Working Logging Connection");
  m_Controls.textEdit->setEnabled(true);
  m_Controls.textEdit->setHtml((QString) "Working Logging Connection");
  m_Controls.textEdit->setHtml((QString)VtkLoggingAdapter::GetInstance()->GetUseStdErrorForAllMessages());
  m_Controls.textEdit->setHtml((QString) "Working Logging Connection");
  QTextCursor cursor = m_Controls.textEdit->textCursor();
  cursor.setPosition(QTextCursor::MoveOperation::StartOfLine, QTextCursor::MoveAnchor);
  cursor.setPosition(QTextCursor::MoveOperation::EndOfLine, QTextCursor::KeepAnchor);
  m_Controls.textEdit->setTextCursor(cursor);
  if (!(loggingbackend->GetLogFile().empty()))
  {
    m_Controls.textEdit->setHtml(QString::fromStdString(loggingbackend->GetLogFile()));
    // m_Controls.textEdit->setHtml(
    //  QString::fromStdString(loggingbackend->IncrementLogFileNames(loggingbackend->GetLogFile(), 10)));
  }
  
  auto renderWindowPart = this->GetRenderWindowPart();

  if (nullptr != renderWindowPart)
    this->RenderWindowPartActivated(renderWindowPart);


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
      m_Controls.ShowPointSet->setEnabled(true);
      m_Controls.StopPointSet->setEnabled(true);
      m_Controls.ShowSplinesButton->setEnabled(true);

      return;
    }
  }
  m_Controls.labelWarning->setVisible(true);
  m_Controls.ShowPointSet->setEnabled(false);
  m_Controls.StopPointSet->setEnabled(false);
  m_Controls.ShowSplinesButton->setEnabled(false);



}

void SplineVisualisationTPMeasurments::StartReadingPoints()
{
  MITK_INFO << "Data was successfully read and loaded!" << std::endl;
  MITK_INFO << "Start QTimer..." << std::endl;

  datanode_xyz->SetName("Tool_0");
  datanode_xyz->SetBoolProperty("show contour", true);
  datanode_xyz->SetFloatProperty("pointsize", 5);

  this->timer = new QTimer(this);
  // update position (sequential player)
  connect(this->timer, &QTimer::timeout, this, &SplineVisualisationTPMeasurments::StartReadPointSet);
  connect(this->timer, SIGNAL(timeout()), SLOT(&SplineVisualisationTPMeasurments::StartReadPointSet), Qt::QueuedConnection);
  this->timer->start(1000);
}

void SplineVisualisationTPMeasurments::StopReadPointSet()
{
  this->timer->stop();
  disconnect(this->timer, SIGNAL(timeout()), this, SLOT(&SplineVisualisationTPMeasurments::StartReadPointSet));
  timer = NULL;
  this->timer;
  MITK_INFO << "QMITK Timer was stopped" << std::endl;

}

void SplineVisualisationTPMeasurments::QmitkSplineGenerator()
{
  int argc = 0;
  char *argv[] = {"a", "b", "c", "d"};
  // General code rendering the data in a renderwindow. 
  mitk::StandaloneDataStorage::Pointer dataStorage = mitk::StandaloneDataStorage::New();
  mitk::RenderWindow::Pointer renderWindow = mitk::RenderWindow::New();
  mitk::DataNode::Pointer dataNode = mitk::DataNode::New();
  // a 3D renderwindow
  renderWindow->GetRenderer()->SetMapperID(mitk::BaseRenderer::Standard3D);
  renderWindow->GetVtkRenderWindow()->SetSize(500, 500);
  renderWindow->GetRenderer()->Resize(500, 500);
  renderWindow->SetObjectName("3D Spline curve and tubus generation");
  // Connect datastorage and renderwindow
  renderWindow->GetRenderer()->SetDataStorage(dataStorage);
  // Virtual tracking device to generate random positions from csv data
  mitk::VirtualTrackingDevice::Pointer tracker = mitk::VirtualTrackingDevice::New();
  // Bounds (within the random numbers are generated) must be set before the tools are added
  double bound = 20.0;
  mitk::ScalarType bounds[] = {-bound, bound, -bound, bound, -bound, bound};
  tracker->SetBounds(bounds);
  tracker->AddTool("tool0");
  tracker->AddTool("tool1");
  tracker->AddTool("tool2");
  // Tracking device source to get the data
  mitk::TrackingDeviceSource::Pointer source = mitk::TrackingDeviceSource::New();
  source->SetTrackingDevice(tracker);
  source->Connect();
  // Volumn reader for a test run 
  vtkRenderer *ren1 = vtkRenderer::New();
  vtkRenderer *ren2 = vtkRenderer::New();
  vtkRenderWindow *renWin = vtkRenderWindow::New();
  renWin->AddRenderer(ren1);
  renWin->AddRenderer(ren2);
  // Test Utilities for render window
  char *fname = vtkTestUtilities::ExpandDataFileName(argc, argv, "Data/headsq/quarter");
  vtkRenderWindowInteractor *iren = vtkRenderWindowInteractor::New();
  iren->SetRenderWindow(renWin);
  // Volume Reader
  vtkVolume16Reader *v16 = vtkVolume16Reader::New();
  v16->SetDataDimensions(64, 64);
  v16->SetDataByteOrderToLittleEndian();
  v16->SetImageRange(1, 93);
  v16->SetDataSpacing(3.2, 3.2, 1.5);
  v16->SetFilePrefix(fname);
  v16->SetDataMask(0x7fff);
  v16->Update();

  vtkOutlineFilter *outline = vtkOutlineFilter::New();
  outline->SetInputConnection(v16->GetOutputPort());

  vtkPolyDataMapper *outlineMapper = vtkPolyDataMapper::New();
  outlineMapper->SetInputConnection(outline->GetOutputPort());

  vtkImagePlaneWidget *ipw = vtkImagePlaneWidget::New();
  ipw->DisplayTextOn();
  ipw->TextureInterpolateOff();
  ipw->UserControlledLookupTableOff();
  ipw->SetInputConnection(v16->GetOutputPort());
  ipw->KeyPressActivationOn();
  ipw->SetKeyPressActivationValue('x');
  ipw->SetResliceInterpolateToNearestNeighbour();
  ipw->SetInteractor(iren);
  ipw->SetPlaneOrientationToXAxes();
  ipw->SetSliceIndex(32);
  ipw->GetPlaneProperty()->SetColor(1, 0, 0);

  vtkRenderWindowInteractor *vtkwindowinteractor = vtkRenderWindowInteractor::New();
  vtkwindowinteractor->SetRenderWindow(renWin);

  // Spline representation for rendering 
  vtkSplineWidget *Em_tracking_spline = vtkSplineWidget::New();
  Em_tracking_spline->SetInteractor(vtkwindowinteractor);
  Em_tracking_spline->SetInputConnection(v16->GetOutputPort());
  Em_tracking_spline->SetPriority(1.0);
  Em_tracking_spline->KeyPressActivationOff();
  Em_tracking_spline->PlaceWidget();
  Em_tracking_spline->ProjectToPlaneOn();
  Em_tracking_spline->SetProjectionNormal(0);
  Em_tracking_spline->SetProjectionPosition(102.4); // initial plane position
  Em_tracking_spline->SetProjectionNormal(3);       // allow oblique orientations
  Em_tracking_spline->SetPlaneSource((vtkPlaneSource*)(ipw->GetPolyDataAlgorithm())); // static_cast<vtkPlaneSource *>
  
  dataNode->SetData(SplineVisualisationTPMeasurments::pointset_xyz);
  dataNode->SetBoolProperty("show contour", mitk::BoolProperty::New(true));
  dataNode->SetProperty("contoursize", mitk::FloatProperty::New(0.9));
  dataNode->SetProperty("pointsize", mitk::FloatProperty::New(1.15));

  // Specify the type of spline (change from default vtkCardinalSpline)
  vtkKochanekSpline *xspline = vtkKochanekSpline::New();
  vtkKochanekSpline *yspline = vtkKochanekSpline::New();
  vtkKochanekSpline *zspline = vtkKochanekSpline::New();

  vtkParametricSpline *para = vtkParametricSpline::New();
  para = Em_tracking_spline->GetParametricSpline();
  para->SetXSpline(xspline);
  para->SetYSpline(yspline);
  para->SetZSpline(zspline);
  vtkPolyData *poly = vtkPolyData::New();
  Em_tracking_spline->GetPolyData(poly);

  // Filter for rendering the spline at correct postion and orientation
  mitk::NavigationDataObjectVisualizationFilter::Pointer visualizer = mitk::NavigationDataObjectVisualizationFilter::New();
  visualizer->SetInput(0, source->GetOutput());
  //visualizer->SetRepresentationObject(0, Em_tracking_spline);

  // representation for rendering of the textoverlays
  mitk::TextAnnotation3D::Pointer textOverlay3D_1 = mitk::TextAnnotation3D::New();
  mitk::TextAnnotation3D::Pointer textOverlay3D_2 = mitk::TextAnnotation3D::New();
  mitk::TextAnnotation3D::Pointer textOverlay3D_3 = mitk::TextAnnotation3D::New();

  // save references to Annotations so that they do not get deregistered
  std::vector<mitk::TextAnnotation3D::Pointer> annotationReferences;
  textOverlay3D_1->SetText("EM Sensor Tracker 1");
  textOverlay3D_2->SetText("EM Sensor Tracker 2");
  textOverlay3D_3->SetText("EM Sensor Tracker 3");

  // mitk::ExtrudedContour::Pointer extrudedCoutour = mitk::ExtrudedContour::New();
  annotationReferences.push_back(textOverlay3D_1);
  annotationReferences.push_back(textOverlay3D_2);
  annotationReferences.push_back(textOverlay3D_3);

  mitk::ManualPlacementAnnotationRenderer::AddAnnotation(textOverlay3D_1, renderWindow->GetObjectName());
  mitk::ManualPlacementAnnotationRenderer::AddAnnotation(textOverlay3D_2, renderWindow->GetObjectName());
  mitk::ManualPlacementAnnotationRenderer::AddAnnotation(textOverlay3D_3, renderWindow->GetObjectName());

  mitk::AffineTransform3D::Pointer affineTransform3D = mitk::AffineTransform3D::New();
  mitk::Point3D spline_offset;
  spline_offset[0] = .5;
  spline_offset[1] = .5;
  spline_offset[2] = .5;

  // affineTransform3D->SetOffsetVector(spline_offset);
  mitk::NavigationData::Pointer fixedNavigationData = mitk::NavigationData::New(affineTransform3D);

  // Global reinit with the bounds of the virtual tracking device
  auto timeGeometry = dataStorage->ComputeBoundingGeometry3D(dataStorage->GetAll());

  mitk::BaseGeometry::Pointer geometry = timeGeometry->GetGeometryForTimeStep(0);
  geometry->SetBounds(bounds);
  mitk::RenderingManager::GetInstance()->InitializeViews(geometry);
  source->StartTracking();


  // Generate and render 82 time steps to move the tracked object
  for (int i = 0; i < this->TimeStamp.size(); ++i)
  {
    double coordinates[] = {this->X_Tool0[i], this->Y_Tool0[i], this->Z_Tool0[i]};

    affineTransform3D->SetOffset(coordinates);
    //coordinates->GetGeometry(i)->SetIndexToWorldTransform(fixedNavigationData->GetAffineTransform3D());
    geometry->SetIndexToWorldTransform(fixedNavigationData->GetAffineTransform3D());
    visualizer->SetRotationMode(mitk::NavigationDataObjectVisualizationFilter::RotationMode::RotationTransposed);
    // visualizer->SetInput(geometry);

    // Update the spline position
    visualizer->Update();
    // Update rendering
    renderWindow->GetVtkRenderWindow()->Render();
    mitk::RenderingManager::GetInstance()->RequestUpdateAll();

    MITK_INFO << "X Coordinate " << coordinates[0] << std::endl;
    MITK_INFO << "Y Coordinate " << coordinates[1] << std::endl;
    MITK_INFO << "Z Coordinate " << coordinates[2] << std::endl;
    MITK_INFO << "Position of Spline " << source->GetOutput()->GetPosition() << std::endl;

    // node->SetBoolProperty("show contour", true);

    // Slight delay for the random numbers
    itksys::SystemTools::Delay(100);
  }
  // Stop the tracking device and disconnect it
  // The tracking is done, now we want to move the fixed object to its correct relative position regarding the tracked
  // object.
  source->StopTracking();
  source->Disconnect();

  // Now the tracking is finished and we can use the transformation to move
  // the fixed object to its correct position relative to the new position
  // of the moving/tracked object. Therefore, we compose the navigation datas.
  fixedNavigationData->Compose(source->GetOutput(), false);

  renderWindow->GetVtkRenderWindow()->Render();

  mitk::RenderingManager::GetInstance()->RequestUpdateAll();
  // Wait a little before closing the renderwindow
  itksys::SystemTools::Delay(2000);

  return;

}

list<mitk::Vector3D> SplineVisualisationTPMeasurments::InputMitkVector3DConversion()
{
  list <mitk::Vector3D> return_vector_list;
  mitk::Vector3D EM_vector0;
  mitk::Vector3D EM_vector1;
  mitk::Vector3D EM_vector2;

  for (int i = TimeStamp.size();
       i <= X_Tool0.size();
       i++)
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
  return return_vector_list;
}

vector<SplineVisualisationTPMeasurments::point> SplineVisualisationTPMeasurments::GetCSVImportData()
{
  unsigned int i = 0;
  vector<point> csvImportall = {};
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

            csvImportall.push_back(point());
            csvImportall[i].x = *itx;
            csvImportall[i].y = *ity;
            csvImportall[i].z = *itz;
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


void SplineVisualisationTPMeasurments::PracticePoints()
{
  unsigned int i = 0;
  mitk::PointSet::Pointer splinePointSet = mitk::PointSet::New();
  vtkNew<vtkPoints> vtkSpPoints;
  vtkNew<vtkCellArray> vcells;
  vtkNew<vtkPolyData> polyData;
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

  vector<point> coor_esophagus = {{100.4, 146.2, -214},
                                           {106.6, 90.8, -214},
                                           {69.3, 60.4, -214},
                                           {69.01, 60.4, -213.4},
                                           {18.3, 44.26, -214.4},
                                           {50.09, 12.9, -214},
                                           {123.47, 16.6, -214.3},
                                           {156, -53, -213.4}};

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

  for (auto sPoint : coor_esophagus)
  {
    // MITK_INFO << "size of spoint: " << sizeof(coor_esophagus) << ";"
    //        << "\n"
    //        << std::endl;
    MITK_INFO << "Vtk Spline Pointset " << sPoint.x << " " << sPoint.y << " " << sPoint.z << " "
              << ";"
              << "\n"
              << std::endl;
    /* put(sPoint[0].x, sPoint[0].y, sPoint[0].z, value);
    //for (auto it = std::begin(sPoint); it != std::end(sPoint); it++)
    //{
    //  for (int j = 0; j < sizeof(std::end(spoint)); ++j) // TODO FIX me
      {
        collectedPoint.push_back(*it);
        if (j % 3 == 0)
        {
          vtkSpPoints->InsertNextPoint(collectedPoint);
        }
        MITK_INFO << "vtk spline Pointset " << collectedPoint[j] << ";"
                  << "\n"
                  << std::endl;
      }
      MITK_INFO << "Spline Example Pointset " << *it << ";"
                << "\n"
                << std::endl;*/
    // }
    // mitk::Point3D splinePoint((sPoint.x, sPoint.y, sPoint.z));
    // make pointset and aquire 3d Point
    vtkSpPoints->InsertNextPoint(sPoint.x, sPoint.y, sPoint.z);
    splinePointSet->InsertPoint(sPoint.x, sPoint.y, sPoint.z);
    vcells->InsertNextCell(1);
    vcells->InsertCellPoint(i);
    i++;
  }
  // ask for the name of the point set
  bool ok = false;
  QString pointset_text = QInputDialog::getText(QApplication::activeWindow(),
                                       tr("Add point set..."),
                                       tr("Enter name for the new point set"),
                                       QLineEdit::Normal,
                                       tr("Spline PointSet"),
                                       &ok);
  if (!ok || pointset_text.isEmpty())
  {
    return;
  }
  // standalone vtk window 
  vtkNew<vtkNamedColors> colors;
  // A renderer and render window
  // #1
  // vtkNew<vtkRenderer> vtkrenderer;
  vtkRenderer *vtkrenderer = vtkRenderer::New();
  vtkNew<vtkRenderWindow> seperateVtkrenderWindow;
  seperateVtkrenderWindow->AddRenderer(vtkrenderer);
  // An interactor
  vtkNew<vtkRenderWindowInteractor> renderWindowInteractor;
  renderWindowInteractor->SetRenderWindow(seperateVtkrenderWindow);
  // parametric spline class
  vtkNew<vtkParametricSpline> parametricspline;
  parametricspline->SetPoints(vtkSpPoints);
  // the spline representation widget and the parametric function
  vtkNew<vtkSplineWidget2> splineWidget;
  vtkNew<vtkSplineRepresentation> splineRepresentation;
  splineRepresentation->SetParametricSpline(parametricspline);
  splineWidget->SetRepresentation(splineRepresentation);
  splineWidget->SetInteractor(renderWindowInteractor);
  // Parametric function for spline
  vtkNew<vtkParametricFunctionSource> functionSource;
  functionSource->SetParametricFunction(parametricspline);
  functionSource->Update();
  // Setup actor and mapper
  vtkNew<vtkPolyDataMapper> mapper;
  mapper->SetInputConnection(functionSource->GetOutputPort());
  // Actor 
  vtkNew<vtkActor> actor;
  actor->SetMapper(mapper);
  actor->GetProperty()->SetColor(colors->GetColor3d("DarkSlateGrey").GetData());
  actor->GetProperty()->SetRepresentationToWireframe();
  actor->GetProperty()->SetLineWidth(3.0);
  actor->GetProperty()->SetColor(1.0, 0.0, 0.0);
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
  // get the standard 3D renderer
  mitk::BaseRenderer::Pointer renderer = mitk::BaseRenderer::GetInstance(GetRenderWindowPart()->GetQmitkRenderWindow("3d")->GetRenderWindow());
  // get the current camera settings
  //mitk::CameraRotationController::Pointer cameraController = renderer->GetCameraRotationController();
  mitk::VtkPropRenderer::Pointer proprenderer;
  proprenderer->mitk::VtkPropRenderer::GetInstance(
    GetRenderWindowPart()->GetQmitkRenderWindow("3d")->GetRenderWindow()); 
  if(proprenderer) { 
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
  // insert into 3D View Qmitk RenderWindow 
  //make DataNode and PointSet as Data insertion
  mitk::DataNode::Pointer splineDataNode = mitk::DataNode::New();
  splineDataNode->SetName("Spline Example");
  splineDataNode->SetData(splinePointSet);
  splineDataNode->SetProperty("name", mitk::StringProperty::New(pointset_text.toStdString()));
  splineDataNode->SetProperty("opacity", mitk::FloatProperty::New(1));
  splineDataNode->SetBoolProperty("show contour", mitk::BoolProperty::New(true));
  splineDataNode->SetProperty("contoursize", mitk::FloatProperty::New(0.9));
  splineDataNode->SetProperty("pointsize", mitk::FloatProperty::New(1.15));
  splineDataNode->SetColor(1.0, 1.0, 0.0);
  splineDataNode->SetVisibility(true);
  this->GetDataStorage()->Add(splineDataNode);
  // vtkActor
  vtkNew<vtkActor> pointActor;
  pointActor->SetMapper(pointMapper);
  pointActor->GetProperty()->SetColor(colors->GetColor3d("Peacock").GetData());
  // Setup render window, renderer, and interactor
  vtkNew<vtkRenderWindow> vtkrenderWindow;
  vtkrenderWindow->AddRenderer(vtkrenderer);
  vtkrenderWindow->SetWindowName("Parametric Spline");
  // proprenderer->InitRenderer(vtkrenderWindow);
  // vtkRenderWindow Interactor
  vtkNew<vtkRenderWindowInteractor> vtkrenderWindowInteractor;
  renderWindowInteractor->SetRenderWindow(vtkrenderWindow);
  vtkrenderer->AddActor(actor);
  vtkrenderer->AddActor(pointActor);
  vtkrenderer->SetBackground(colors->GetColor3d("Black").GetData());
  //vtkrenderer->GetRenderWindow()->Render();
  //DataNode add to the Datastorage 
  mitk::StandaloneDataStorage::Pointer dataStorage = mitk::StandaloneDataStorage::New(); //  = this->GetDataStorage()
  dataStorage->GetAll();
  dataStorage->Add(splineDataNode);
  // A renderer and render window
  QmitkRenderWindow *renderWindow = new QmitkRenderWindow(
    this->GetRenderWindowPart()->GetQmitkRenderWindow("3d"), "3d", proprenderer);
  // create a new instance of mitk::RenderingManager
  mitk::RenderingManager::Pointer renderingManager = mitk::RenderingManager::New();
  // #2
  // add both to the RenderingManager
  renderingManager->SetDataStorage(dataStorage);
  // renderingManager->SetGlobalInteraction(globalInteraction);
  // create new instances of DataStorage and GlobalInteraction
  mitk::DataStorageEditorInput globalInteraction = DataStorageEditorInput();
  // A interactor pipeline
  vtkSmartPointer<mitk::Dispatcher> dispatcher;
  vtkSmartPointer<mitk::DataInteractor> datainteractor;
  vtkMitkRenderProp *vtkmitkrenderprop = vtkMitkRenderProp::New();
  vtkmitkrenderprop->SetVisibility(TRUE);
  vtkmitkrenderprop->SetPropRenderer(proprenderer);
  // vtkmitkrenderprop->RenderOpaqueGeometry(proprenderer);
  // vtkmitkrenderprop->RenderTranslucentPolygonalGeometry();
  // vtkmitkrenderprop->RenderFilteredVolumetricGeometry();
  // mitk::VtkMapper *mitkMapper = dynamic_cast<mitk::VtkMapper *>(dataStorage->GetNode()->GetMapper(mitk::BaseRenderer::Standard3D));  
  //mitk::VtkMapper::Pointer mitkMapper;
  // Render the MITK object
  //mitkMapper->MitkRender(baserenderer, renderState.GetPointer());
  // now create a new QmitkRenderWindow with this renderingManager as parameter
  // retrieve a possibly existing IRenderWindowPart
  mitk::IRenderWindowPart* renderWindowPart = this->GetRenderWindowPart();
 // let the point set widget know about the render window part (crosshair updates)
  this->RenderWindowPartActivated(renderWindowPart);
  RenderWindowPartActivated(renderWindowPart);
  renderWindowPart->GetQmitkRenderWindow("3d")->GetSliceNavigationController();
  // QmitkRenderWindow* renderWindow =
  //  new QmitkRenderWindow(renderWindowPart->GetQmitkRenderWindow("3d"), "3d", proprenderer); // renderingManager
  splineWidget->SetInteractor(renderWindowInteractor);
  // vtk Render and Window interactor 
  vtkrenderWindow->SetSize(800, 800);
  vtkrenderWindow->Render();
  //proprenderer->Render(static_cast<mitk::VtkPropRenderer::RenderType>(2));
  // Create toplevel widget with vertical layout
  renderWindow = new QmitkRenderWindow(renderWindowPart->GetQmitkRenderWindow("3d"), "3d", proprenderer);
  // renderWindow->InitRenderer();
  // Create a new planar figure composite
  mitk::Geometry3D::Pointer splineGeometry = mitk::Geometry3D::New();
  // Create a spline planar figure and add it to the composite
  //mitk::PlanarFigure::Pointer splineFigure = mitk::PlanarFigure::Pointer();
  // initialize(splineFigure);
  //splineFigure->SetProperty("line width", mitk::FloatProperty::New(2.0));                     // Set the line width
  //splineFigure->SetProperty("planarfigure.drawcontrolpoints", mitk::BoolProperty::New(true)); // Show control points
  //splineFigure->SetProperty("planarfigure.drawname", mitk::BoolProperty::New(false));         // Hide the name
  //splineFigure->SetProperty("planarfigure.drawmeasurements", mitk::BoolProperty::New(false)); // Hide the measurements
  //splineFigure->SetProperty("planarfigure.closed", mitk::BoolProperty::New(false));           // Open spline
  //splineGeometry->SetImageGeometry(splineFigure);
  //actor->SetMapper(splineGeometry);
  //dataStorage->Add(actor);
  // set up the data storage for the renderer
  renderWindow->GetRenderer()->SetDataStorage(dataStorage);
  // Use it as a 3D view
  renderWindow->GetRenderer()->SetMapperID(mitk::BaseRenderer::Standard3D);
  renderWindow->GetRenderWindow()->SetSize(800, 800);
  // Reposition the camera to include all visible actors
  renderWindow->GetRenderer()->GetVtkRenderer()->ResetCamera();
  renderWindowPart->GetQmitkRenderWindow("3d")->GetRenderer()->Render(static_cast<mitk::VtkPropRenderer::RenderType>(2));
  RenderWindowPartActivated(renderWindowPart);
  // Connect datastorage and renderwindow
  renderWindow->GetVtkRenderWindow()->Render();
  splineWidget->On();
  //globalInteraction->SetRenderWindow(renderWindow);
  renderWindowInteractor->Initialize();
  renderWindowInteractor->Start();
  vtkrenderWindowInteractor->Initialize();
  vtkrenderWindowInteractor->Start();
  mitk::RenderingManager::GetInstance()->RequestUpdate(this->GetRenderWindowPart()->GetQmitkRenderWindow("3d")->GetVtkRenderWindow());
  mitk::RenderingManager::GetInstance()->RequestUpdateAll();
  // Render the scene
  mitk::RenderingManager::GetInstance()->ForceImmediateUpdateAll();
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

void SplineVisualisationTPMeasurments::SetVtkSplineGraphEdgesExampleVisual()
{
  //create a random graph 
  vtkSmartPointer<vtkRandomGraphSource> source = vtkRandomGraphSource::New();
  source->SetNumberOfVertices(100);
  source->SetNumberOfEdges(110);
  source->StartWithTreeOn();
  source->Update();

  // Create a standard radial
  // tree layout strategy
  vtkTreeLayoutStrategy *treeStrategy =  vtkTreeLayoutStrategy::New();
  treeStrategy->SetAngle(360.);
  treeStrategy->SetRadial(true);
  treeStrategy->SetLogSpacingValue(0.8);
  treeStrategy->SetLeafSpacing(0.9);
  // Layout the vertices of the tree
  // using the strategy just created
  //vtkGraphLayout *vtkGraphLayout::NewInstance();
  vtkSmartPointer<vtkGraphLayout> treeLayout = vtkGraphLayout::New();
  vtkSmartPointer<vtkImageData> imageData = vtkSmartPointer<vtkImageData>::New();
  treeLayout->SetInputData(imageData); // realTree
  treeLayout->SetLayoutStrategy(treeStrategy);

  //Use the tree to control the layout of the graph edges 
  vtkGraphHierarchicalBundleEdges *bundle = vtkGraphHierarchicalBundleEdges::New();
  bundle->SetInputConnection(1, treeLayout->GetOutputPort(0));
  bundle->SetBundlingStrength(0.9);
  bundle->SetDirectMapping(true);

  // Smooth the edges using with splines
  vtkSplineFilter *spline = vtkSplineFilter::New();
  spline->SetInputConnection(0, bundle->GetOutputPort(0));
  // Create a view and add the BFS output
  vtkGraphLayoutView *view = vtkGraphLayoutView::New();
  vtkRenderWindow *window = vtkRenderWindow::New();
  // Create a view and add the BFS output
  // Color vertices based on BFS search
  view->ColorVerticesOn();
  view->VertexLabelVisibilityOn();
  view->SetRepresentationFromInputConnection(source->GetOutputPort());
  window->GetInteractor()->Start();
  // source->Delete();
  // view->Delete();
  // window->Delete();

}

void SplineVisualisationTPMeasurments::StartReadPointSet()
{
  ReadCSVPoints();
  // create a PointSet and add the 3D Point to the Set
  mitk::PointSet::Pointer pointset_xyz = mitk::PointSet::New();

  for (int i = 0; i < this->X_Tool1.size(); i++)
  {
    MITK_INFO << this->X_Tool0[i] << " ; " << this->Y_Tool0[i] << " ; " << this->Z_Tool0[i] << "\n" << std::endl;
    double coordinates[] = {this->X_Tool1[i], this->Y_Tool1[i], this->Z_Tool1[i]};

    mitk::Point3D thisPoint(coordinates);
    pointset_xyz->InsertPoint(thisPoint);
    SplineVisualisationTPMeasurments::pointset_xyz->InsertPoint(thisPoint);
  }

  // create a DataNode and set the PointSet as Data for the entity
  mitk::DataNode::Pointer datanode_xyz = mitk::DataNode::New();

  datanode_xyz->SetName("DataNode_XYZ");
  datanode_xyz->SetData(pointset_xyz);

  // DataNode added to the DataStorage
  this->GetDataStorage()->Add(datanode_xyz);


  mitk::RenderingManager::GetInstance()->RequestUpdateAll();

  couter_coordinates = couter_coordinates + 1;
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
    if (pos_i == idx ) // && *iter == idx
    {
      return *iter;
    }
  }
  return 0;
}




std::vector<std::string> SplineVisualisationTPMeasurments::SearchForLogfiles()
{
  int n;
  // LiveInteractionEditor liveInteraction;
  std::vector<std::string> v;
  list<std::string> allFileNames;
  std::vector<std::string>::iterator it;
  string dir_path = string("../../../../mitk/Plugins/org.mitk.gui.qt.splinevisualisationplugin/resources/");
  std::ifstream ifs("../../../../mitk/Plugins/org.mitk.gui.qt.splinevisualisationplugin/resources/");
  dirent d_name;

  // for (const auto &entry : filesystem::directory_iterator(dir_path))
   //  liveInteraction.append(allFileNames, entry.path(), NULL);
  
  for (int i = 0; i < allFileNames.size(); i++)
  {
    std::string fname = GetStringElementFromList(allFileNames, i);

    // fname->*dirent::d_name;
    v.push_back(fname);

    free(&fname);
  }
  std::string fname_last = GetStringElementFromList(allFileNames, allFileNames.size());
  free(&fname_last);
  return v;
}

void SplineVisualisationTPMeasurments::ReadCSVPoints()
{
  std::ifstream file("D:\\MITK\\mitk\\Plugins\\org.mitk.gui.qt.splinevisualisationplugin\\resources\\logfile1.csv"); // ../../../../mitk/Plugins/org.mitk.gui.qt.splinevisualisationplugin/resources/logfile1.csv 
  int sum = 0; // Position in row
  int k = 0;
  size_t pos = 0; 
  std::string subString;
  list<std::string> headliner; 

  if (!file)
  {
    std::stringstream message;
    message << "Error: Could not open file!";
    MITK_INFO << message.str();
    return;
  }

  //get first line
  std::getline(file, subString);
  std::string delimiter = ";";

  while (subString.substr(0, subString.find(delimiter)).size())
  {
    std::string token = subString.substr(0, subString.find(delimiter)); 
    MITK_INFO << "Substring:" << std::endl << subString << std::endl;
    headliner.push_back(token);
  }


  while (std::getline(file, subString, ';'))
  {
    MITK_INFO << "Substring" << sum << ":" << std::endl << subString << std::endl;

       switch (sum)
        {
      case 0:
        this->TimeStamp[k] = stold(subString);
        sum++;
        break;

      case 1:
        this->Valid_Tool0[k] = stold(subString);
        sum++;
        break;

      case 2:
        this->X_Tool0[k] = stold(subString);
         sum++;
        break;

      case 3:
        this->Y_Tool0[k] = stold(subString);
        sum++;
        break;

      case 4:
        this->Z_Tool0[k] = stold(subString);
        sum++;
        break;

      case 5:
        this->QX_Tool0[k] = stold(subString);
        sum++;
        break;

      case 6:
        this->QY_Tool0[k] = stold(subString);
        sum++;
        break;

      case 7:
        this->QZ_Tool0[k] = stold(subString);
        sum++;
        break;

      case 8:
        this->QR_Tool0[k] = stold(subString);
        sum++;
        break;

      case 9:
        this->Valid_Tool1[k] = stold(subString);
        sum++;
        break;

      case 10:
        this->X_Tool1[k] = stold(subString);
        sum++;
        break;

      case 11:
        this->Y_Tool1[k] = stold(subString);
        sum++;
        break;

      case 12:
        this->Z_Tool1[k] = stold(subString);
        sum++;
        break;

      case 13:
        this->QX_Tool1[k] = stold(subString);
        sum++;
        break;

      case 14:
        this->QY_Tool1[k] = stold(subString);
        sum++;
        break;

      case 15:
        this->QZ_Tool1[k] = stold(subString);
        sum++;
        break;
      case 16:
        this->Valid_Tool2[k] = stold(subString);
        sum++;
        break;

      case 17:
        this->X_Tool2[k] = stold(subString);
        sum++;
        break;

      case 18:
        this->Y_Tool2[k] = stold(subString);
        sum++;
        break;

      case 19:
        this->Z_Tool2[k] = stold(subString);
        sum++;
        break;

      case 20:
        this->QX_Tool2[k] = stold(subString);
        sum++;
        break;

      case 21:
        this->QY_Tool2[k] = stold(subString);
        sum++;
        break;

      case 22:
        this->QZ_Tool2[k] = stold(subString);
        sum++;
        break;

      case 23:
        pos = subString.find("\n");
        this->QR_Tool2[k] = stold(subString.substr(0, pos));
        subString.erase(0, pos + 1);
        if (!subString.empty())
        {
          MITK_INFO << "Timestamp" << sum << ":" << std::endl << subString << std::endl;
          this->TimeStamp[k + 1] = stold(subString);
        }

        sum = 1;
        k++;
        break;

      default:
          MITK_INFO << "Error: Something went wrong!" << std::endl;
    }
     
    
  }
}






