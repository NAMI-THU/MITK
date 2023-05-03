/*============================================================================

The Medical Imaging Interaction Toolkit (MITK)

Copyright (c) German Cancer Research Center (DKFZ)
All rights reserved.

Use of this source code is governed by a 3-clause BSD license that can be
found in the LICENSE file.

============================================================================*/
#include <mitkNavigationDataObjectVisualizationFilter.h>
#include <internal/mitkSplineDataObjectVisualizationFilter.h>
#include <internal/SplineLiveInteractionEditor.h>
#include <internal/SplineVisualisationTPMeasurments.h>
#include <mitkNavigationDataToNavigationDataFilter.h>
#include <mitkNavigationData.h>
#include <stdio.h>
#include <vector>
#include <iostream>
#include <cstdlib>
#include <QTimer>
#include <chrono>
#include <thread>
#include <mitkBaseData.h>
#include <QmitkUpdateTimerWidget.h>
#include <QTimerEvent>
#include <QWidget>
#include <mitkNavigationData.h>
#include <mitkStandaloneDataStorage.h>
#include <mitkGeometry3D.h>
#include <mitkVirtualTrackingDevice.h>
#include <mitkNavigationData.h>
#include <mitkTrackingDeviceSource.h>
#include <mitkNavigationDataObjectVisualizationFilter.h>
#include <mitkStandaloneDataStorage.h>
#include <mitkDataNode.h>
#include <mitkRenderWindow.h>
#include <itksys/SystemTools.hxx>
#include <mitkDataInteractor.h>
#include <mitkNavigationDataDisplacementFilter.h>
#include <mitkBaseData.h>
#include <mitkTrackingTool.h>
#include <mitkDataStorage.h>
#include <mitkNavigationToolStorage.h>
#include <mitkBaseRenderer.h>
#include <mitkStandaloneDataStorage.h>
#include <mitkClippingProperty.h>
#include "../../../org.mitk.gui.qt.igttracking/src/internal/QmitkMITKIGTTrackingToolboxView.h"
#include <mitkSplineVtkMapper3D.h>
#include <mitkPointSetVtkMapper3D.h>
#include <mitkVtkMapper.h>
#include <mitkMapper.h>
#include <mitkRenderWindow.h>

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
#include <vtkPropPicker.h>
#include "vtkCellPicker.h"
#include <vtkMitkRenderProp.h>
#include <vtkPolyDataMapper.h>
#include <vtkPolyData.h>
#include <vtkOpenGLRenderWindow.h>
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
#include <vtkRibbonFilter.h>
#include <vtkLookupTable.h>
#include <vtkOpenGLHelper.h>
#include <vtkShaderProgram.h>
#include <vtkPlane.h>
#include <vtkFloatArray.h>
#include "vtkGarbageCollector.h"
#include <vtkTubeFilter.h>
#include <vtkQuadricDecimation.h>
#include <vtkGenericDataSet.h>
#include <vtkActor.h>
#include <vtkViewport.h>
#include <mitkIOUtil.h>
#include <vtkCornerAnnotation.h>
#include <vtkTextActor.h>
#include <vtkTextProperty.h>
#include <vtkProp3D.h>
#include "vtkCallbackCommand.h"
#include <vtkCardinalSpline.h>


// Create text
#define vtkSPtr vtkSmartPointer
#define vtkSPtrNew(Var, Type) vtkSPtr<Type> Var = vtkSPtr<Type>::New();

SplineDataObjectVisualizationFilter::SplineDataObjectVisualizationFilter(mitk::NavigationToolStorage::Pointer m_toolStorage,
                                                                         mitk::StandaloneDataStorage::Pointer dataStorage)
  : NavigationDataToNavigationDataFilter(),
    m_RepresentationVectorMap(),
    m_TrackingLoggingTimer(),
    m_RotationMode(mitk::NavigationDataObjectVisualizationFilter::RotationStandard)
{
  this->m_RepresentationVectorMap;
  this->m_toolStorage;
  this->dataStorage;
  vtkrenderer = vtkRenderer::New();
  vtkrenderWindow = vtkRenderWindow::New();
  m_resetRenderer = false;
  dataInteractor = mitk::DataInteractor::New();
  m_SplineReferencePointSet = mitk::PointSet::New();
  splineVtkMapper = mitk::SplineVtkMapper3D::New();
}

SplineDataObjectVisualizationFilter::~SplineDataObjectVisualizationFilter()
{
  m_RepresentationVectorMap.clear();
  vtkrenderer->Delete();
  vtkrenderWindow->Delete();
  dataInteractor->Delete();
  m_SplineReferencePointSet->Delete();
  splineVtkMapper->Delete();
}


SplineDataObjectVisualizationFilter::SplineReturnValues SplineDataObjectVisualizationFilter::InputTrackingData(
  QmitkNavigationDataSourceSelectionWidget *navidatasourceselection,
  mitk::StandaloneDataStorage::Pointer dataStorage,
  int currentSensoryIndex,
  int selectiontype)
{
  double bound = 5.0;
  dataInteractor->EnableInteraction(true);
  vector<mitk::NavigationData::Pointer> vecEMBaseData = vector<mitk::NavigationData::Pointer>();
  mitk::PointSet::Pointer m_SplineReferencePointSet = mitk::PointSet::New();
  // Bounds (within the random numbers are generated) must be set before the tools are added
  mitk::ScalarType bounds[] = {-bound, bound, -bound, bound, -bound, bound};
  Emtracker = mitk::VirtualTrackingDevice::New();
  Emsource = mitk::TrackingDeviceSource::New();
  Emtracker->SetBounds(bounds);
  Emtracker->GetToolByName(navidatasourceselection->GetSelectedNavigationDataSource()->GetOutput(0)->GetName());
  Emtracker->SetRefreshRate(50);
  Emsource->SetTrackingDevice(Emtracker);
  EmTool0 = navidatasourceselection->GetSelectedNavigationDataSource()->GetOutput(0);
  EmTool0->SetName(navidatasourceselection->GetSelectedNavigationDataSource()->GetOutput(0)->GetName());
  MITK_INFO << "Position EMtool 0" << EmTool0->GetPosition();
  vecEMBaseData.push_back(EmTool0);

  if (currentSensoryIndex == 2 || currentSensoryIndex == 3 || currentSensoryIndex == 4)
  {
    Emtracker->SetBounds(bounds);
    Emtracker->GetToolByName(navidatasourceselection->GetSelectedNavigationDataSource()->GetOutput(1)->GetName());
    Emtracker->SetRefreshRate(50);
    Emsource->SetTrackingDevice(Emtracker);
    EmTool1 = navidatasourceselection->GetSelectedNavigationDataSource()->GetOutput(1);
    EmTool1->SetName(navidatasourceselection->GetSelectedNavigationDataSource()->GetOutput(1)->GetName());
    MITK_INFO << "Position EMtool 1" << EmTool1->GetPosition();
    vecEMBaseData.push_back(EmTool1);

    if (currentSensoryIndex == 3 || currentSensoryIndex == 4)
    {
      Emtracker->SetBounds(bounds);
      Emtracker->GetToolByName(navidatasourceselection->GetSelectedNavigationDataSource()->GetOutput(2)->GetName());
      Emtracker->SetRefreshRate(50);
      Emsource->SetTrackingDevice(Emtracker);
      EmTool2 = navidatasourceselection->GetSelectedNavigationDataSource()->GetOutput(2);
      EmTool2->SetName(navidatasourceselection->GetSelectedNavigationDataSource()->GetOutput(2)->GetName());
      MITK_INFO << "Position EMtool 2" << EmTool2->GetPosition();
      vecEMBaseData.push_back(EmTool2);

      if (currentSensoryIndex == 4)
      {
        Emtracker->SetBounds(bounds);
        Emtracker->AddTool(navidatasourceselection->GetSelectedNavigationDataSource()
          ->GetOutput(3)
          ->GetName());
        Emtracker->SetRefreshRate(50);
        Emsource->SetTrackingDevice(Emtracker);
        EmTool3 = navidatasourceselection->GetSelectedNavigationDataSource()->GetOutput(3);
        EmTool3->SetName(navidatasourceselection->GetSelectedNavigationDataSource()->GetOutput(3)->GetName());
        MITK_INFO << "Position EMtool 3" << EmTool3->GetPosition();
        vecEMBaseData.push_back(EmTool3);
      }
    }
  }

  // get datanode for datastorage
  result = GetSplineDataNode(vecEMBaseData, selectiontype);

  // Filter for rendering the spline at correct postion and orientation
  this->SetInput(0, Emsource->GetOutput());
  this->SetRepresentationObject(0, result.splineDataNode->GetData());

  Emsource->Connect();
  this->mitk::NavigationDataToNavigationDataFilter::GenerateData();
  //! [Tracking]
  // Update the spline position
  this->Update();
  // Update rendering
  mitk::RenderingManager::GetInstance()->RequestUpdateAll();
 // Update all render windows
 mitk::RenderingManager::GetInstance()->ForceImmediateUpdateAll();

 return result;
}



SplineDataObjectVisualizationFilter::SplineReturnValues SplineDataObjectVisualizationFilter::GetSplineDataNode(
  std::vector<mitk::NavigationData::Pointer> vecEMToolData, int selectiontype)
{
  unsigned int i = 0;
  bool overwrite = false;
  mitk::DataNode::Pointer outputDataNode = mitk::DataNode::New();
  mitk::PointSet::Pointer splinePointSet = mitk::PointSet::New();
  SplineDataObjectVisualizationFilter::SplineReturnValues result; 

  for (mitk::NavigationData::Pointer sToolData : vecEMToolData)
  {
    MITK_INFO << "Vtk Spline Pointset :"
              << "IGT Timestap = " << sToolData->GetIGTTimeStamp() << std::endl
              << "Position = " <<sToolData->GetPosition() 
              << std::endl;

    // make pointset and aquire 3d Point
    int timestep = sToolData->GetTimeStamp();
    mitk::Point3D sPoint = sToolData->GetPosition();
    splinePointSet->InsertPoint(sPoint);
    i++;
  }

  if (selectiontype == 0)
  {
    result = SplineDataObjectVisualizationFilter::ConvertParametricSplineRepresentation(splinePointSet);
  }
  if (selectiontype == 1)
  {
    result = SplineDataObjectVisualizationFilter::Convert3DTubeRepresentation(splinePointSet);
  }
  if (selectiontype==2)
  {
    outputDataNode->SetName("Contour Datanode");
    outputDataNode->SetData(splinePointSet);
    SplineDataObjectVisualizationFilter::SplineReturnValues result = {outputDataNode, m_SplineReferencePointSet};
  }  
  if (selectiontype == 3)
  {
    result = SplineDataObjectVisualizationFilter::ConvertKochanekSplineRepresentation(splinePointSet);
  }

  return result;
}

void SplineDataObjectVisualizationFilter::PickerInteractionCallback(vtkObject *vtkNotUsed(object),
                               unsigned long event,
                               void *clientdata,
                               void *vtkNotUsed(calldata),
                               vtkRenderWindowInteractor *vtkrenderwindowinteractor,
                               vtkRenderer *vtkrenderer, 
                               vtkRenderWindow *vtkrenderwindow)
{
  vtkInteractorStyleTrackballCamera *style = (vtkInteractorStyleTrackballCamera *)clientdata;
  vtkNew<vtkPicker> picker;
  // int m_MouseMotion;
  switch (event)
  {
    case vtkCommand::LeftButtonPressEvent:
      m_MouseMotion = 0;
      style->OnLeftButtonDown();
      OnLeftButtonDownEvent( vtkrenderwindowinteractor, vtkrenderer, vtkrenderWindow);
      break;

    case vtkCommand::LeftButtonReleaseEvent:
      if (m_MouseMotion == 0)
      {

        int *pick = vtkrenderwindowinteractor->GetEventPosition();
        picker->Pick((double)pick[0], (double)pick[1], 0.0, vtkrenderer);
      }
      style->OnLeftButtonUp();
      break;
    case vtkCommand::MouseMoveEvent:
      m_MouseMotion = 1;
      style->OnMouseMove();
      break;
  }
}

 void SplineDataObjectVisualizationFilter::OnLeftButtonDownEvent(vtkRenderWindowInteractor *vtkrenderinteractor,
                                                           vtkRenderer *vtkrenderer,
                                                           vtkRenderWindow *vtkrenderwindow)
{
  vtkNew<vtkNamedColors> colors;
  int *clickPos = vtkrenderinteractor->GetEventPosition();
  // get the position in the renderwindow.
  int *clickPosition = vtkrenderWindow->GetInteractor()->GetEventPosition();
  const int x = clickPosition[0];
  const int y = clickPosition[1];
  const int z = clickPosition[2];

  // Transform screen coordinates to "world coordinates" i.e. into real coordinates.
  vtkSmartPointer<vtkCoordinate> coordinate = vtkSmartPointer<vtkCoordinate>::New();
  coordinate->SetCoordinateSystemToDisplay();
  coordinate->SetValue(x, y, z);
  double *worldCoordinates = coordinate->GetComputedWorldValue(vtkrenderer);
  double worldX(worldCoordinates[0]), worldY(worldCoordinates[1]), worldZ(worldCoordinates[2]);

  MITK_INFO << "selected point: x:" << (worldCoordinates[0]) << " y: " << (worldCoordinates[1])
            << " z: " << (worldCoordinates[2]) << std::endl;

  tempString.append("Selected Point:  x: " + QString::number(worldCoordinates[0], 'G', 5) +
                    " y: " + QString::number(worldCoordinates[1], 'G', 5) +
                    " z: " + QString::number(worldCoordinates[2], 'G', 5) + "\n");

  // Pick from this location.
  vtkNew<vtkPropPicker> picker;
  //vtkPoint selectedPoints = picker->GetPickPosition();
  //picker->Pick3DPoint(clickPos, vtkrenderer);

  double *pos = picker->GetPickPosition();
  MITK_INFO << "Pick position (world coordinates) are: " << pos[0] << " " << pos[1] << " " << pos[2] << std::endl;

  auto pickedActor = picker->GetActor();
  if (pickedActor == nullptr)
  {
    MITK_INFO << "No actor picked." << std::endl;
  }
  else
  {
    std::cout << "Picked actor: " << picker->GetActor() << std::endl;
    // Create a sphere
    vtkNew<vtkSphereSource> sphereSource;
    sphereSource->SetCenter(pos[0], pos[1], pos[2]);
    sphereSource->SetRadius(0.1);

    // Create a mapper and actor
    vtkNew<vtkPolyDataMapper> mapper;
    mapper->SetInputConnection(sphereSource->GetOutputPort());

    vtkNew<vtkActor> actor;
    actor->SetMapper(mapper);
    actor->GetProperty()->SetColor(colors->GetColor3d("MistyRose").GetData());

    vtkrenderer->AddActor(actor);
    // Forward events
    SplineDataObjectVisualizationFilter::OnLeftButtonDownEvent(vtkrenderinteractor, vtkrenderer, vtkrenderwindow);
  }
}


 double SplineDataObjectVisualizationFilter::randomSplineValue(double startoffset, double splineRangeval)
{
   // Providing a seed value
   srand((unsigned)time(NULL));

    // Retrieve a random number between 100 and 200
   double random = abs(startoffset) + (rand() % (int) abs(round(splineRangeval)));

   return random;
 }


 SplineDataObjectVisualizationFilter::SplineReturnValues
   SplineDataObjectVisualizationFilter::ConvertParametricSplineRepresentation(mitk::PointSet::Pointer AnchorPointSet)
 {
   vtkNew<vtkNamedColors> colors;
   vtkSPtrNew(textSource, vtkTextActor);
   tempString = "";
   // the spline Range with absolute values
   // parametric spline class
   vtkNew<vtkParametricSpline> parametricspline;
   parametricspline->SetPoints(splineTPMeasurements->ConvertMITKIntoVTKPointset(AnchorPointSet));
   mitk::PointSet::Pointer refPoints = mitk::PointSet::New();
   vtkNew<vtkSplineWidget> splinewidget;
   splinewidget->SetParametricSpline(parametricspline);
   // create a loop to evaluate the parametric coordinate u from [0,1] u[0] , u[1], u[2],
   // Using void Evaluate(double u[3], double Pt[3], double Du[9]) override
   refPoints = splineTPMeasurements->GenerateSplinePoints(parametricspline, NULL, NULL, AnchorPointSet);
  tempString = splineTPMeasurements->vtkQStringTextBlock(AnchorPointSet, refPoints);
  textSource->SetInput(tempString.toLocal8Bit().data());
  textSource->GetTextProperty()->SetFontSize(18);
  textSource->GetTextProperty()->SetJustificationToLeft();
  textSource->GetTextProperty()->SetVerticalJustificationToBottom();
  textSource->GetTextProperty()->BoldOn();
  textSource->GetTextProperty()->SetColor(1, 1, 1);
 
  // Parametric function for spline
  vtkNew<vtkParametricFunctionSource> functionSource;
  functionSource->SetParametricFunction(parametricspline);
  functionSource->Update();
  // Setup Anchor Point sphere
  vtkNew<vtkSphereSource> sphereAnchorPoint;
  sphereAnchorPoint->SetPhiResolution(19);
  sphereAnchorPoint->SetThetaResolution(19);
  sphereAnchorPoint->SetRadius(3);
  vtkNew<vtkPolyDataMapper> polyDataMapper;
  polyDataMapper->SetInputConnection(functionSource->GetOutputPort());
  // Actor
  vtkNew<vtkActor> splineFuncActor;
  splineFuncActor->SetMapper(polyDataMapper);
  splineFuncActor->GetProperty()->SetColor(colors->GetColor3d("Yellow").GetData());
  splineFuncActor->GetProperty()->SetRepresentationToWireframe();
  splineFuncActor->GetProperty()->SetLineWidth(3.0);
  splineFuncActor->GetProperty()->SetColor(1.0, 0.0, 0.0);
  splineFuncActor->GetMapper()->SetInputConnection(functionSource->GetOutputPort());

  vtkNew<vtkPolyLine> polyLine;
  polyLine->GetPointIds()->SetNumberOfIds(AnchorPointSet.GetPointer()->GetSize());
  for (unsigned int i = 0; i < AnchorPointSet.GetPointer()->GetSize(); i++)
  {
    polyLine->GetPointIds()->SetId(i, i);
  }

  // Create a cell array to store the lines in and add the lines to it
  vtkNew<vtkCellArray> cells;
  cells->InsertNextCell(polyLine);
  // Create a polydata to store everything in and update
  vtkNew<vtkPolyData> polyData;
  polyData->SetPoints(splineTPMeasurements->ConvertMITKIntoVTKPointset(AnchorPointSet));
  polyData->SetLines(cells);
  polyData->UpdatePointGhostArrayCache();
  vtkNew<vtkGlyph3DMapper> pointMapper;
  pointMapper->SetInputData(polyData);
  pointMapper->SetSourceConnection(sphereAnchorPoint->GetOutputPort());

  vtkNew<vtkActor> sphereAnchorPointActor;
  sphereAnchorPointActor->SetMapper(pointMapper);
  sphereAnchorPointActor->GetProperty()->SetColor(colors->GetColor3d("Yellow").GetData());
  sphereAnchorPointActor->GetProperty()->SetColor(1.0, 1.0, 0.0);

  vtkNew<vtkActor> polydataActor;
  polydataActor->SetMapper(polyDataMapper);
  polydataActor->GetProperty()->SetColor(colors->GetColor3d("Red").GetData());
  polydataActor->GetProperty()->SetRepresentationToWireframe();
  polydataActor->GetProperty()->SetLineWidth(5.0);
  polydataActor->GetProperty()->SetColor(1.0, 0.0, 0.0);

  // make DataNode and PointSet as Data insertion
  mitk::DataNode::Pointer convertedDataNode = mitk::DataNode::New();
  convertedDataNode->SetName("Spline Function");
  convertedDataNode->SetData(AnchorPointSet);
  convertedDataNode->SetProperty("name", mitk::StringProperty::New("Spline Function"));
  convertedDataNode->SetProperty("pointsize", mitk::FloatProperty::New(4.5));
  convertedDataNode->SetProperty("line width", mitk::IntProperty::New(3));
  convertedDataNode->SetColor(1.0, 1.0, 0.0);
  convertedDataNode->SetVisibility(true);

  // convert Datanode
  splineVtkMapper->SetSplineResolution(3);
  convertedDataNode->SetMapper(mitk::BaseRenderer::StandardMapperSlot::Standard3D, splineVtkMapper);

  // reset window 
  if (m_resetRenderer)
  {
  vtkrenderWindow->RemoveRenderer(vtkrenderer);
  vtkrenderer->New();
  vtkrenderer->SetBackground(colors->GetColor3d("Black").GetData());
  vtkrenderer->RemoveAllViewProps();
  vtkrenderer->ResetCamera();
  vtkrenderWindow->AddRenderer(vtkrenderer);
  vtkrenderWindow->Render();
  }
  // initialise window renderer
  vtkrenderer->New();
  vtkrenderWindow->SetDesiredUpdateRate(60.0);
  vtkrenderWindow->SetWindowName("Spline Visualisation");
  vtkrenderer->AddActor(polydataActor);
  vtkrenderer->AddActor(splineFuncActor);
  vtkrenderer->AddActor(sphereAnchorPointActor);
  vtkrenderer->AddActor(textSource);
  vtkrenderer->SetBackground(colors->GetColor3d("Black").GetData());
  vtkrenderWindow->SetSize(1000, 1000);
  vtkrenderWindow->AddRenderer(vtkrenderer);
  // vtkRenderWindow Interactor
  // Render the scene
  int *winSize = vtkrenderWindow->GetSize();
  double size[2] = {0};
  textSource->GetSize(vtkrenderer, size);
  textSource->SetPosition(winSize[0] - size[0] - 30, winSize[1] - size[1] - 10);
  vtkNew<vtkPropPicker> picker;
  vtkCallbackCommand *pickerCommand = vtkCallbackCommand::New();
  pickerCommand->SetClientData(picker);
  picker->AddObserver(vtkCommand::LeftButtonPressEvent, pickerCommand);
  picker->AddObserver(vtkCommand::MouseMoveEvent, pickerCommand);
  picker->AddObserver(vtkCommand::LeftButtonReleaseEvent, pickerCommand);
  picker->AddObserver(vtkCommand::EndPickEvent, pickerCommand);

  vtkrenderWindow->Render();
  m_resetRenderer = true;
  m_SplineReferencePointSet = refPoints;

  result = {convertedDataNode, m_SplineReferencePointSet};

  return result;
}
 SplineDataObjectVisualizationFilter::SplineReturnValues
  SplineDataObjectVisualizationFilter::ConvertCardinalSplineRepresentation(mitk::PointSet::Pointer AnchorPointSet)
{
   vtkNew<vtkNamedColors> colors;
   vtkSPtrNew(textSource, vtkTextActor);
   tempString = "";
   
   // the spline class Range with absolute values
   vtkNew<vtkCardinalSpline> cardinalspline;
   cardinalspline->ClosedOff();
   vtkPoints *tempPoints = splineTPMeasurements->ConvertMITKIntoVTKPointset(AnchorPointSet);
   cardinalspline->SetLeftConstraint(tempPoints->GetNumberOfPoints());
   cardinalspline->SetLeftValue(0);
   cardinalspline->SetRightConstraint(tempPoints->GetNumberOfPoints());
   cardinalspline->SetRightValue(0);

   vtkNew<vtkCellArray> lines;
   auto polyData = vtkSmartPointer<vtkPolyData>::New();
   lines->InsertNextCell(tempPoints->GetNumberOfPoints());
   for (unsigned int i = 0; i < tempPoints->GetNumberOfPoints(); ++i)
   {
     lines->InsertCellPoint(i);
   }
   polyData->SetPoints(tempPoints);
   polyData->SetLines(lines);
   polyData->UpdatePointGhostArrayCache();
   mitk::PointSet::Pointer refPoints = mitk::PointSet::New();
   // create a loop to evaluate the parametric coordinate u from [0,1] @ u[0], u[1], u[2],
   // Using void Evaluate(double u[3], double Pt[3], double Du[9]) override
   refPoints = splineTPMeasurements->GenerateSplinePoints(NULL, cardinalspline, NULL, AnchorPointSet);
   tempString = splineTPMeasurements->vtkQStringTextBlock(AnchorPointSet, refPoints);
   textSource->SetInput(tempString.toLocal8Bit().data());
   textSource->GetTextProperty()->SetFontSize(18);
   textSource->GetTextProperty()->SetJustificationToLeft();
   textSource->GetTextProperty()->SetVerticalJustificationToBottom();
   textSource->GetTextProperty()->BoldOn();
   textSource->GetTextProperty()->SetColor(1, 1, 1);

   // Parametric function for spline
   vtkNew<vtkSplineFilter> splineFilter;
   splineFilter->SetInputData(polyData);
   splineFilter->SetNumberOfSubdivisions(polyData->GetNumberOfPoints() * 10);
   splineFilter->SetSpline(cardinalspline);
   // Setup Anchor Point sphere
   vtkNew<vtkSphereSource> sphereAnchorPoint;
   sphereAnchorPoint->SetPhiResolution(19);
   sphereAnchorPoint->SetThetaResolution(19);
   sphereAnchorPoint->SetRadius(3);
   vtkNew<vtkPolyDataMapper> polyDataMapper;
   polyDataMapper->SetInputConnection(splineFilter->GetOutputPort());
   // Actor
   vtkNew<vtkActor> splineFuncActor;
   splineFuncActor->SetMapper(polyDataMapper);
   splineFuncActor->GetProperty()->SetColor(colors->GetColor3d("Yellow").GetData());
   splineFuncActor->GetProperty()->SetRepresentationToWireframe();
   splineFuncActor->GetProperty()->SetLineWidth(3.0);
   splineFuncActor->GetProperty()->SetColor(1.0, 0.0, 0.0);
   splineFuncActor->GetMapper()->SetInputConnection(splineFilter->GetOutputPort());

   vtkNew<vtkPolyLine> polyLine;
   polyLine->GetPointIds()->SetNumberOfIds(AnchorPointSet.GetPointer()->GetSize());
   for (unsigned int i = 0; i < AnchorPointSet.GetPointer()->GetSize(); i++)
   {
     polyLine->GetPointIds()->SetId(i, i);
   }
   // Create a cell array to store the lines in and add the lines to it
   vtkNew<vtkCellArray> cells;
   cells->InsertNextCell(polyLine);
   // Create a point Glyph3DMapper
   vtkNew<vtkGlyph3DMapper> pointMapper;
   pointMapper->SetInputData(polyData);
   pointMapper->SetSourceConnection(sphereAnchorPoint->GetOutputPort());

   vtkNew<vtkActor> sphereAnchorPointActor;
   sphereAnchorPointActor->SetMapper(pointMapper);
   sphereAnchorPointActor->GetProperty()->SetColor(colors->GetColor3d("Yellow").GetData());
   sphereAnchorPointActor->GetProperty()->SetColor(1.0, 1.0, 0.0);

   vtkNew<vtkActor> polydataActor;
   polydataActor->SetMapper(polyDataMapper);
   polydataActor->GetProperty()->SetColor(colors->GetColor3d("Red").GetData());
   polydataActor->GetProperty()->SetRepresentationToWireframe();
   polydataActor->GetProperty()->SetLineWidth(5.0);
   polydataActor->GetProperty()->SetColor(1.0, 0.0, 0.0);
   // make DataNode and PointSet as Data insertion
   mitk::DataNode::Pointer convertedDataNode = mitk::DataNode::New();
   convertedDataNode->SetName("Spline Function");
   convertedDataNode->SetData(AnchorPointSet);
   convertedDataNode->SetProperty("name", mitk::StringProperty::New("Spline Function"));
   convertedDataNode->SetProperty("pointsize", mitk::FloatProperty::New(4.5));
   convertedDataNode->SetProperty("line width", mitk::IntProperty::New(3));
   convertedDataNode->SetColor(1.0, 1.0, 0.0);
   convertedDataNode->SetVisibility(true);
   // convert Datanode
   splineVtkMapper->SetSplineResolution(3);
   convertedDataNode->SetMapper(mitk::BaseRenderer::StandardMapperSlot::Standard3D, splineVtkMapper);
   // reset window
   if (m_resetRenderer)
   {
     vtkrenderWindow->RemoveRenderer(vtkrenderer);
     vtkrenderer->New();
     vtkrenderer->SetBackground(colors->GetColor3d("Black").GetData());
     vtkrenderer->RemoveAllViewProps();
     vtkrenderer->ResetCamera();
     vtkrenderWindow->AddRenderer(vtkrenderer);
     vtkrenderWindow->Render();
   }
   // initialise window renderer
   vtkrenderer->New();
   vtkrenderWindow->SetDesiredUpdateRate(60.0);
   vtkrenderWindow->SetWindowName("Spline Visualisation");
   vtkrenderer->AddActor(polydataActor);
   vtkrenderer->AddActor(splineFuncActor);
   vtkrenderer->AddActor(sphereAnchorPointActor);
   vtkrenderer->AddActor(textSource);
   vtkrenderer->SetBackground(colors->GetColor3d("Black").GetData());
   vtkrenderWindow->SetSize(1000, 1000);
   vtkrenderWindow->AddRenderer(vtkrenderer);
   // vtkRenderWindow Interactor
   // Render the scene
   int *winSize = vtkrenderWindow->GetSize();
   double size[2] = {0};
   textSource->GetSize(vtkrenderer, size);
   textSource->SetPosition(winSize[0] - size[0] - 30, winSize[1] - size[1] - 10);
   vtkNew<vtkPropPicker> picker;
   vtkCallbackCommand *pickerCommand = vtkCallbackCommand::New();
   pickerCommand->SetClientData(picker);
   picker->AddObserver(vtkCommand::LeftButtonPressEvent, pickerCommand);
   picker->AddObserver(vtkCommand::MouseMoveEvent, pickerCommand);
   picker->AddObserver(vtkCommand::LeftButtonReleaseEvent, pickerCommand);
   picker->AddObserver(vtkCommand::EndPickEvent, pickerCommand);

   vtkrenderWindow->Render();
   m_resetRenderer = true;
   m_SplineReferencePointSet = refPoints;

   result = {convertedDataNode, m_SplineReferencePointSet};

   return result;
 }


  SplineDataObjectVisualizationFilter::SplineReturnValues SplineDataObjectVisualizationFilter::ConvertKochanekSplineRepresentation(mitk::PointSet::Pointer AnchorPointSet)
{

  vtkNew<vtkNamedColors> colors;
  double u[3] = {0.0, 0.0, 0.0};
  double Pt[3] = {0.0, 0.0, 0.0};
  double lastPt[3] = {0.0, 0.0, 0.0};
  double Du[9] = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
  vtkSPtrNew(textSource, vtkTextActor);
  tempString = "";
  for (auto iter = AnchorPointSet->Begin(); iter != AnchorPointSet->End(); iter++)
  {
    tempString.append("Anchor Point" + QString::number(iter.Index()) + " x: " + QString::number(iter.Value()[0]) +
                      " y: " + QString::number(iter.Value()[1]) + " z: " + QString::number(iter.Value()[2]) + "\n");
  }
  tempString.append("\n");
  // parametric spline class
  vtkNew<vtkKochanekSpline> kochanekspline;
  kochanekspline->SetDefaultTension(.5);
  int t = 0;
  for (auto iter = AnchorPointSet->Begin(); iter != AnchorPointSet->End(); iter++)
  {
    t++;
    kochanekspline->AddPoint(t, iter.Value()[0]);
  }

  vtkNew<vtkRenderWindowInteractor> renderWindowInteractor;
  vtkNew<vtkPoints> refPoints;
  vtkNew<vtkSplineWidget2> splineWidget;
  vtkNew<vtkSplineRepresentation> splinerepresent;
  splineWidget->SetRepresentation(splinerepresent);
  splineWidget->SetInteractor(renderWindowInteractor);
  splineWidget->SetPriority(1.0);
  splineWidget->KeyPressActivationOff();

  // create a  loop to evaluate the kochanek coordinate u from [0,1] u[0] , u[1], u[2],
  // Using void Evaluate(double t) override;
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
        MITK_INFO << "U values : "
                  << "x: " << u[0] << " y: " << u[1] << " z: " << u[2] << std::endl;
       

        double t_x = (u[0] < 0.0 ? 0.0 : (u[0] > 1.0 ? 1.0 : u[0]));
        double t_y = (u[1] < 0.0 ? 0.0 : (u[1] > 1.0 ? 1.0 : u[1]));
        double t_z = (u[2] < 0.0 ? 0.0 : (u[2] > 1.0 ? 1.0 : u[2]));

        // Evaluate the spline at the parameter t
        // kochanekspline->Evaluate(u[0]); // set double t 
        Pt[0] = kochanekspline->Evaluate(t_x);
        Pt[1] = kochanekspline->Evaluate(t_y);
        Pt[2] = kochanekspline->Evaluate(t_z);

        // check for anchor points and remove them from the reference points
        for (auto iter = AnchorPointSet->Begin(); iter != AnchorPointSet->End(); iter++)
        {
          if (((round(iter.Value()[0] * 100.0) / 100.0) != (round(Pt[0] * 100.0) / 100.0) ||
               (round(iter.Value()[1] * 100.0) / 100.0) != (round(Pt[1] * 100.0) / 100.0) ||
               (round(iter.Value()[2] * 100.0) / 100.0) != (round(Pt[2] * 100.0) / 100.0)) &&
              ((round(lastPt[0] * 100.0) / 100.0) != (round(Pt[0] * 100.0) / 100.0) ||
               (round(lastPt[1] * 100.0) / 100.0) != (round(Pt[1] * 100.0) / 100.0) ||
               (round(lastPt[2] * 100.0) / 100.0) != (round(Pt[2] * 100.0) / 100.0)))
          {
            i = i + 1;
            refPoints->InsertNextPoint(Pt);
            lastPt[0] = Pt[0];
            lastPt[1] = Pt[1];
            lastPt[2] = Pt[2];
            MITK_INFO << "PT values (Ref Points) @ " << i << " : "
                      << " x: " << Pt[0] << " @t_x: " << t_x << " y: " << Pt[1] << " @t_y: " << t_y << " z: " << Pt[2]
                      << " @t_z: " << t_z << std::endl;
            tempString.append("Ref. Point " + QString::number(i) + " x: " + QString::number(Pt[0]) +
                              " y: " + QString::number(Pt[1]) + " z: " + QString::number(Pt[2]) + "\n");
          }
        }
      }
    }
  }

  textSource->SetInput(tempString.toLocal8Bit().data());
  textSource->GetTextProperty()->SetFontSize(18);
  textSource->GetTextProperty()->SetJustificationToLeft();
  textSource->GetTextProperty()->SetVerticalJustificationToBottom();
  textSource->GetTextProperty()->BoldOn();
  textSource->GetTextProperty()->SetColor(1, 1, 1);

  // kochanek function for spline
  vtkNew<vtkSplineFilter> kochsplinefilter;
  kochsplinefilter->SetSubdivideToSpecified();
  kochsplinefilter->SetNumberOfSubdivisions(50);
  kochsplinefilter->SetSpline(kochanekspline);
  kochsplinefilter->GetSpline()->ClosedOff();
  // Setup Anchor Point sphere
  vtkNew<vtkSphereSource> sphereAnchorPoint;
  sphereAnchorPoint->SetPhiResolution(19);
  sphereAnchorPoint->SetThetaResolution(19);
  sphereAnchorPoint->SetRadius(3);
  vtkNew<vtkPolyDataMapper> polyDataMapper;
  polyDataMapper->SetInputConnection(kochsplinefilter->GetOutputPort());
  // Actor
  vtkNew<vtkActor> splineFuncActor;
  splineFuncActor->SetMapper(polyDataMapper);
  splineFuncActor->GetProperty()->SetColor(colors->GetColor3d("Yellow").GetData());
  splineFuncActor->GetProperty()->SetRepresentationToWireframe();
  splineFuncActor->GetProperty()->SetLineWidth(3.0);
  splineFuncActor->GetProperty()->SetColor(1.0, 0.0, 0.0);
  splineFuncActor->GetMapper()->SetInputConnection(kochsplinefilter->GetOutputPort());
  // Create a polydata to store everything in and update
  vtkNew<vtkPolyData> polyData;
  polyData->SetPoints(splineTPMeasurements->ConvertMITKIntoVTKPointset(AnchorPointSet));
  polyData->UpdatePointGhostArrayCache();
  vtkNew<vtkGlyph3DMapper> pointMapper;
  pointMapper->SetInputData(polyData);
  pointMapper->SetSourceConnection(sphereAnchorPoint->GetOutputPort());

  vtkNew<vtkActor> sphereAnchorPointActor;
  sphereAnchorPointActor->SetMapper(pointMapper);
  sphereAnchorPointActor->GetProperty()->SetColor(colors->GetColor3d("Yellow").GetData());
  sphereAnchorPointActor->GetProperty()->SetColor(1.0, 1.0, 0.0);

  vtkNew<vtkActor> polydataActor;
  polydataActor->SetMapper(polyDataMapper);
  polydataActor->GetProperty()->SetColor(colors->GetColor3d("Red").GetData());
  polydataActor->GetProperty()->SetRepresentationToWireframe();
  polydataActor->GetProperty()->SetLineWidth(5.0);
  polydataActor->GetProperty()->SetColor(1.0, 0.0, 0.0);

  // make DataNode and PointSet as Data insertion
  mitk::DataNode::Pointer convertedDataNode = mitk::DataNode::New();
  convertedDataNode->SetName("Spline Function");
  convertedDataNode->SetData(AnchorPointSet);
  convertedDataNode->SetProperty("name", mitk::StringProperty::New("Spline Function"));
  convertedDataNode->SetProperty("pointsize", mitk::FloatProperty::New(4.5));
  convertedDataNode->SetProperty("line width", mitk::IntProperty::New(3));
  convertedDataNode->SetColor(1.0, 1.0, 0.0);
  convertedDataNode->SetVisibility(true);

  // convert Datanode
  splineVtkMapper->SetSplineResolution(3);
  convertedDataNode->SetMapper(mitk::BaseRenderer::StandardMapperSlot::Standard3D, splineVtkMapper);

  // reset window
  if (m_resetRenderer)
  {
    vtkrenderWindow->RemoveRenderer(vtkrenderer);
    vtkrenderer->New();
    vtkrenderer->SetBackground(colors->GetColor3d("Black").GetData());
    vtkrenderer->RemoveAllViewProps();
    vtkrenderer->ResetCamera();
    vtkrenderWindow->AddRenderer(vtkrenderer);
    vtkrenderWindow->Render();
  }
  // initialise window renderer
  vtkrenderer->New();
  vtkrenderWindow->SetDesiredUpdateRate(60.0);
  vtkrenderWindow->SetWindowName("Spline Visualisation");
  vtkrenderer->AddActor(polydataActor);
  vtkrenderer->AddActor(splineFuncActor);
  vtkrenderer->AddActor(sphereAnchorPointActor);
  vtkrenderer->AddActor(textSource);
  vtkrenderer->SetBackground(colors->GetColor3d("Black").GetData());
  vtkrenderWindow->SetSize(1000, 1000);
  vtkrenderWindow->AddRenderer(vtkrenderer);
  // vtkRenderWindow Interactor
  vtkrenderWindow->SetInteractor(renderWindowInteractor);
  // Render the scene
  int *winSize = vtkrenderWindow->GetSize();
  double size[2] = {0}; 
  textSource->GetSize(vtkrenderer, size);
  textSource->SetPosition(winSize[0] - size[0] - 30, winSize[1] - size[1] - 10);
  vtkNew<vtkPropPicker> picker;
  vtkCallbackCommand *pickerCommand = vtkCallbackCommand::New();
  pickerCommand->SetClientData(picker);
  picker->AddObserver(vtkCommand::LeftButtonPressEvent, pickerCommand);
  picker->AddObserver(vtkCommand::MouseMoveEvent, pickerCommand);
  picker->AddObserver(vtkCommand::LeftButtonReleaseEvent, pickerCommand);
  picker->AddObserver(vtkCommand::EndPickEvent, pickerCommand);

  vtkrenderWindow->Render();
  m_resetRenderer = true;

  result = {convertedDataNode, m_SplineReferencePointSet};

  return result;
  
  
  }

 SplineDataObjectVisualizationFilter::SplineReturnValues SplineDataObjectVisualizationFilter::Convert3DTubeRepresentation(mitk::PointSet::Pointer AnchorPointSet)  {
  mitk::SplineVtkMapper3D::Pointer splineVtkMapper = mitk::SplineVtkMapper3D::Pointer();
  // #1
  vtkNew<vtkNamedColors> colors;
  // parametric spline class
  vtkNew<vtkParametricSpline> parametricspline;
  // parametricspline->SetNumberOfPoints(8);
  vtkPoints* convertedAnchorpoints = splineTPMeasurements->ConvertMITKIntoVTKPointset(AnchorPointSet);
  parametricspline->SetPoints(convertedAnchorpoints);
  // the spline representation widget and the parametric function
  vtkNew<vtkSplineWidget2> splineWidget;
  vtkNew<vtkSplineRepresentation> splineRepresentation;
  splineRepresentation->SetParametricSpline(parametricspline);
  splineWidget->SetRepresentation(splineRepresentation);
  // Parametric function for spline
  vtkNew<vtkParametricFunctionSource> functionSource;
  functionSource->SetParametricFunction(parametricspline);
  functionSource->Update();
  // Create a polydata to store everything in and update
  vtkNew<vtkPolyData> polyData;
  polyData->SetPoints(convertedAnchorpoints);
  polyData->UpdatePointGhostArrayCache();
  vtkNew<vtkPolyDataMapper> vtkPolyDatamapper;
  vtkPolyDatamapper->SetInputData(polyData);
  // Create a tube (cylinder) around the line
  vtkNew<vtkTubeFilter> tubeFilter;
  vtkNew<vtkActor> tubeActor;
  tubeFilter->SetInputConnection(functionSource->GetOutputPort());
  tubeActor->GetProperty()->SetColor(colors->GetColor3d("Red").GetData());
  tubeActor->SetMapper(vtkPolyDatamapper);
  tubeFilter->SetRadius(.75); // default is .5
  tubeFilter->SetNumberOfSides(50);
  tubeFilter->Update();
  // Setup actor and mapper
  vtkPolyDatamapper->SetInputConnection(tubeFilter->GetOutputPort());
  tubeActor->GetProperty()->SetOpacity(0.75); // Make the tube have some transparency.
  tubeActor->SetMapper(vtkPolyDatamapper);
  // Read the data
  vtkNew<vtkDataReader> vtkdatareader;
  vtkdatareader->SetInputConnection(functionSource->GetOutputPort());
  vtkdatareader->SetFileName(functionSource->GetClassName());
  // Actor
  vtkNew<vtkActor> actor;
  actor->SetMapper(vtkPolyDatamapper);
  actor->GetProperty()->SetColor(colors->GetColor3d("DarkSlateGrey").GetData());
  actor->GetProperty()->SetRepresentationToWireframe();
  actor->GetProperty()->SetLineWidth(3.0);
  actor->GetProperty()->SetColor(1.0, 0.0, 0.0);
  actor->GetMapper()->SetInputConnection(vtkdatareader->GetOutputPort());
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
  // now create a new QmitkRenderWindow with this renderingManager as parameter
  vtkNew<vtkGlyph3DMapper> pointMapper;
  pointMapper->SetInputData(polyData);
  pointMapper->SetSourceConnection(sphereAnchorPoint->GetOutputPort());
  // vtkActor
  vtkNew<vtkActor> pointActor;
  pointActor->SetMapper(pointMapper);
  pointActor->GetProperty()->SetColor(colors->GetColor3d("Red").GetData());
  // add to vtkrenderer 
  vtkNew<vtkRenderer> vtkrenderer;
  vtkrenderer->AddActor(tubeActor);
  vtkrenderer->AddActor(actor);
  vtkrenderer->AddActor(pointActor);
  vtkrenderer->SetBackground(colors->GetColor3d("Black").GetData());

  mitk::DataNode::Pointer convertedDataNode = mitk::DataNode::New();
  convertedDataNode->SetName("Tube Pointset");
  // convertedDataNode->SetData(vtkrenderer->GetActors()->GetItemAsObject();
  convertedDataNode->SetProperty("name", mitk::StringProperty::New("Tube Function"));
  convertedDataNode->SetProperty("opacity", mitk::FloatProperty::New(1));
  convertedDataNode->SetProperty("pointsize", mitk::FloatProperty::New(4.5));
  convertedDataNode->SetProperty("line width", mitk::FloatProperty::New(2.5));
  convertedDataNode->SetColor(1.0, 1.0, 0.0);
  convertedDataNode->SetVisibility(true);

  result = {convertedDataNode, m_SplineReferencePointSet};

  return result;
}

 void SplineDataObjectVisualizationFilter::ExecuteVtkRendering() {}


mitk::BaseData::Pointer SplineDataObjectVisualizationFilter::GetRepresentationObject(unsigned int idx) const
{
  auto iter = m_RepresentationVectorMap.find(idx);
  if (iter != m_RepresentationVectorMap.end())
    return iter->second.at(0);

  return nullptr;
}


 void SplineDataObjectVisualizationFilter::SetRepresentationObject(unsigned int idx, mitk::BaseData::Pointer data)
{
  std::vector<mitk::BaseData::Pointer> dataVector;
  dataVector.push_back(data);
  this->SetRepresentationObjects(idx, dataVector);
}

 void SplineDataObjectVisualizationFilter::SetRepresentationObjects(unsigned int idx, const std::vector<mitk::BaseData::Pointer> &data)
{
  m_RepresentationVectorMap[idx] = data;
}
