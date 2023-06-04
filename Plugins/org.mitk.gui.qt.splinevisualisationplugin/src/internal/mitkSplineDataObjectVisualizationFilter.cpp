/*============================================================================

The Medical Imaging Interaction Toolkit (MITK)

Copyright (c) German Cancer Research Center (DKFZ)
All rights reserved.

Use of this source code is governed by a 3-clause BSD license that can be
found in the LICENSE file.

============================================================================*/
#include <mitkNavigationDataObjectVisualizationFilter.h>
#include <internal/mitkSplineDataObjectVisualizationFilter.h>
#include <internal/SplineVisualisationPlugin.h>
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
#include <vtkSCurveSpline.h>
// b spline specifc imports
#include <vtkImageBSplineCoefficients.h>
#include <vtkBSplineTransform.h>
#include <vtkThinPlateSplineTransform.h>
#include <vtkTransformPolyDataFilter.h>
#include <vtkTransformToGrid.h>


// Create text
#define vtkSPtr vtkSmartPointer
#define vtkSPtrNew(Var, Type) vtkSPtr<Type> Var = vtkSPtr<Type>::New();

SplineDataObjectVisualizationFilter::SplineDataObjectVisualizationFilter(
  mitk::NavigationToolStorage::Pointer m_toolStorage, mitk::StandaloneDataStorage::Pointer dataStorage)
  : NavigationDataToNavigationDataFilter(), m_RepresentationVectorMap(), m_TrackingLoggingTimer(), splineVisualPlugin(),
    m_RotationMode(mitk::NavigationDataObjectVisualizationFilter::RotationStandard)
{
  this->m_RepresentationVectorMap;
  this->m_toolStorage;
  this->dataStorage;
  vtkrenderer = vtkRenderer::New();
  vtkrenderWindow = vtkRenderWindow::New();
  m_resetRenderer = false;
  m_showVTKSubwindow = false;
  m_debug = false;
  dataInteractor = mitk::DataInteractor::New();
  m_SplineReferencePointSet = mitk::PointSet::New();
  splineVtkMapper = mitk::SplineVtkMapper3D::New();
  m_EMRefreshrate = 50;
  m_splineVisualisationEvalUtil = new SplineVisualisationEvaluationUtil();
  parametricRange = m_splineVisualisationEvalUtil->getStep(1).first;
  // Bounds (within the random numbers are generated) must be set before the tools are added
  bound = 5.0;
  bounds[0] = -bound;
  bounds[1] = bound;
  bounds[2] = -bound;
  bounds[3] = bound;
  bounds[4] = -bound;
  bounds[5] = bound;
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


mitk::DataNode::Pointer SplineDataObjectVisualizationFilter::InputTrackingData(
  QmitkNavigationDataSourceSelectionWidget *navidatasourceselection,
  mitk::StandaloneDataStorage::Pointer dataStorage,
  int currentSensoryIndex,
  int selectiontype,
  bool resetRenderer)
{
  dataInteractor->EnableInteraction(true);
  m_resetRenderer = resetRenderer;
  std::vector<mitk::NavigationData::Pointer> vecEMBaseData = std::vector<mitk::NavigationData::Pointer>();
  m_SplineReferencePointSet = mitk::PointSet::New();
  outputDataNode = mitk::DataNode::New();
  Emtracker = mitk::VirtualTrackingDevice::New();
  Emsource = mitk::TrackingDeviceSource::New();
  Emtracker->SetBounds(bounds);
  Emtracker->GetToolByName(navidatasourceselection->GetSelectedNavigationDataSource()->GetOutput(0)->GetName());
  Emtracker->SetRefreshRate(m_EMRefreshrate);
  Emsource->SetTrackingDevice(Emtracker);
  EmTool0 = navidatasourceselection->GetSelectedNavigationDataSource()->GetOutput(0);
  EmTool0->SetName(navidatasourceselection->GetSelectedNavigationDataSource()->GetOutput(0)->GetName());
  if (m_debug)
  {
    MITK_INFO << "Position EMtool 0: " << EmTool0->GetPosition() << std::endl;
  }
  vecEMBaseData.push_back(EmTool0);

  if (currentSensoryIndex >= 2)
  {
    Emtracker->SetBounds(bounds);
    Emtracker->GetToolByName(navidatasourceselection->GetSelectedNavigationDataSource()->GetOutput(1)->GetName());
    Emtracker->SetRefreshRate(m_EMRefreshrate);
    Emsource->SetTrackingDevice(Emtracker);
    EmTool1 = navidatasourceselection->GetSelectedNavigationDataSource()->GetOutput(1);
    EmTool1->SetName(navidatasourceselection->GetSelectedNavigationDataSource()->GetOutput(1)->GetName());
    if (m_debug)
    {
      MITK_INFO << "Position EMtool 1: " << EmTool1->GetPosition() << std::endl;
    }
    vecEMBaseData.push_back(EmTool1);

    if (currentSensoryIndex >= 3)
    {
      Emtracker->SetBounds(bounds);
      Emtracker->GetToolByName(navidatasourceselection->GetSelectedNavigationDataSource()->GetOutput(2)->GetName());
      Emtracker->SetRefreshRate(m_EMRefreshrate);
      Emsource->SetTrackingDevice(Emtracker);
      EmTool2 = navidatasourceselection->GetSelectedNavigationDataSource()->GetOutput(2);
      EmTool2->SetName(navidatasourceselection->GetSelectedNavigationDataSource()->GetOutput(2)->GetName());
      if (m_debug)
      {
        MITK_INFO << "Position EMtool 2: " << EmTool2->GetPosition() << std::endl;
      }
      vecEMBaseData.push_back(EmTool2);

      if (currentSensoryIndex >= 4)
      {
        Emtracker->SetBounds(bounds);
        Emtracker->AddTool(navidatasourceselection->GetSelectedNavigationDataSource()->GetOutput(3)->GetName());
        Emtracker->SetRefreshRate(m_EMRefreshrate);
        Emsource->SetTrackingDevice(Emtracker);
        EmTool3 = navidatasourceselection->GetSelectedNavigationDataSource()->GetOutput(3);
        EmTool3->SetName(navidatasourceselection->GetSelectedNavigationDataSource()->GetOutput(3)->GetName());
        if (m_debug)
        {
          MITK_INFO << "Position EMtool 3: " << EmTool3->GetPosition() << std::endl;
        } 
        vecEMBaseData.push_back(EmTool3);
      }
    }
  }

  // get datanode for datastorage
  outputDataNode = GetSplineDataNode(vecEMBaseData, selectiontype);

  if (selectiontype != 2)
  {
  // Filter for rendering the spline at correct postion and orientation
  this->SetInput(0, Emsource->GetOutput());
  this->SetRepresentationObject(0, outputDataNode->GetData());
  }
  Emsource->Connect();
  this->mitk::NavigationDataToNavigationDataFilter::GenerateData();
  // Update the spline position
  this->Update();

 return outputDataNode;
}

mitk::DataNode::Pointer SplineDataObjectVisualizationFilter::GetSplineDataNode(std::vector<mitk::NavigationData::Pointer> vecEMToolData, int selectiontype)
{
  unsigned int i = 0;
  bool overwrite = false;
  mitk::DataNode::Pointer outputDataNode = mitk::DataNode::New();
  mitk::PointSet::Pointer splinePointSet = mitk::PointSet::New();

  for (mitk::NavigationData::Pointer sToolData : vecEMToolData)
  {
    if (m_debug)
    {
      MITK_INFO << "Vtk Spline Pointset :"
                  << "IGT Timestap = " << sToolData->GetIGTTimeStamp() << std::endl
                  << "Position = " <<sToolData->GetPosition() << std::endl;   
    } 
    // make pointset and aquire 3d Point
    int timestep = sToolData->GetTimeStamp();
    mitk::Point3D sPoint = sToolData->GetPosition();
    splinePointSet->InsertPoint(sPoint);
    i++;
  }

  if (selectiontype == 0)
  {
    outputDataNode = SplineDataObjectVisualizationFilter::ConvertParametricSplineRepresentation(splinePointSet);
  }
  if (selectiontype == 1)
  {
    outputDataNode = SplineDataObjectVisualizationFilter::Convert3DTubeRepresentation(splinePointSet);
  }
  if (selectiontype==2)
  {
    outputDataNode = SplineDataObjectVisualizationFilter::ConvertSCurveRepresentation(splinePointSet);
  }  
  if (selectiontype == 3)
  {
    outputDataNode = SplineDataObjectVisualizationFilter::ConvertKochanekSplineRepresentation(splinePointSet);
  }
  if (selectiontype == 4)
  {
    outputDataNode = SplineDataObjectVisualizationFilter::ConvertCardinalSplineRepresentation(splinePointSet);
  }
  if (selectiontype == 5)
  {
    outputDataNode = SplineDataObjectVisualizationFilter::ConvertBSplineRepresentation(splinePointSet);
  }  
  return outputDataNode;
}


mitk::DataNode::Pointer  SplineDataObjectVisualizationFilter::ConvertParametricSplineRepresentation(mitk::PointSet::Pointer AnchorPointSet)
 {
  vtkNew<vtkNamedColors> colors;
  vtkSPtrNew(textSource, vtkTextActor);
  // the spline Range with absolute values
  vtkNew<vtkParametricSpline> parametricspline;
  parametricspline->SetPoints(m_splineVisualisationEvalUtil->ConvertMITKIntoVTKPointset(AnchorPointSet));
  vtkNew<vtkSplineWidget> splinewidget;
  splinewidget->SetParametricSpline(parametricspline);
  // create a loop to evaluate the parametric coordinate u from [0,1] u[0] , u[1], u[2],
  // Using void Evaluate(double u[3], double Pt[3], double Du[9]) override
  m_SplineReferencePointSet =
    m_splineVisualisationEvalUtil->GenerateSplinePoints(parametricspline, AnchorPointSet, parametricRange);
  tempString = m_splineVisualisationEvalUtil->VtkQStringTextBlock(AnchorPointSet, m_SplineReferencePointSet);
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
  polyData->SetPoints(m_splineVisualisationEvalUtil->ConvertMITKIntoVTKPointset(AnchorPointSet));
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
  mitk::DataNode::Pointer Referencepointsdatanode = mitk::DataNode::New();
  Referencepointsdatanode->SetName("Spline Function");
  Referencepointsdatanode->SetData(m_SplineReferencePointSet);
  Referencepointsdatanode->SetProperty("name", mitk::StringProperty::New("Spline Function"));
  Referencepointsdatanode->SetProperty("pointsize", mitk::FloatProperty::New(4.5));
  Referencepointsdatanode->SetProperty("line width", mitk::IntProperty::New(3));
  Referencepointsdatanode->SetColor(1.0, 1.0, 0.0);
  Referencepointsdatanode->SetVisibility(true);

  if (m_showVTKSubwindow)
  {
    ExecuteVtkRendering(colors.Get(), polydataActor.Get(), splineFuncActor.Get(), sphereAnchorPointActor.Get(), textSource);
  }
 
  return Referencepointsdatanode;
 }
 

 mitk::DataNode::Pointer SplineDataObjectVisualizationFilter::ConvertBSplineRepresentation(mitk::PointSet::Pointer AnchorPointSet)
 {
   //TODO apply vtkImageBSplineInterpolator or vtkBSplineTransform 
  vtkNew<vtkNamedColors> colors;
  vtkSPtrNew(textSource, vtkTextActor);
  vtkSmartPointer<vtkPoints> spoints = vtkSmartPointer<vtkPoints>::New();
  spoints->SetNumberOfPoints(10);
  spoints->SetPoint(0, 0.000, 0.000, 0.500);
  spoints->SetPoint(1, 0.000, 0.000, -0.500);
  spoints->SetPoint(2, 0.433, 0.000, 0.250);
  spoints->SetPoint(3, 0.433, 0.000, -0.250);
  spoints->SetPoint(4, -0.000, 0.433, 0.250);
  spoints->SetPoint(5, -0.000, 0.433, -0.250);
  spoints->SetPoint(6, -0.433, -0.000, 0.250);
  spoints->SetPoint(7, -0.433, -0.000, -0.250);
  spoints->SetPoint(8, 0.000, -0.433, 0.250);
  spoints->SetPoint(9, 0.000, -0.433, -0.250);

   vtkPoints *tempPoints = m_splineVisualisationEvalUtil->ConvertMITKIntoVTKPointset(AnchorPointSet);

   vtkSmartPointer<vtkThinPlateSplineTransform> thin = vtkSmartPointer<vtkThinPlateSplineTransform>::New();
   thin->SetSourceLandmarks(spoints);
   thin->SetTargetLandmarks(tempPoints);
   thin->SetBasisToR2LogR();

   vtkSmartPointer<vtkTransformToGrid> transformToGrid = vtkSmartPointer<vtkTransformToGrid>::New();
   transformToGrid->SetInput(thin);
   transformToGrid->SetGridOrigin(-1.5, -1.5, -1.5);
   transformToGrid->SetGridExtent(0, 60, 0, 60, 0, 60);
   transformToGrid->SetGridSpacing(0.05, 0.05, 0.05);

   vtkSmartPointer<vtkImageBSplineCoefficients> coeffs = vtkSmartPointer<vtkImageBSplineCoefficients>::New();
   coeffs->SetInputConnection(transformToGrid->GetOutputPort());
   coeffs->UpdateWholeExtent();

   vtkSmartPointer<vtkBSplineTransform> bsplinetransform = vtkSmartPointer<vtkBSplineTransform>::New();
   bsplinetransform->SetCoefficientConnection(coeffs->GetOutputPort());
   bsplinetransform->SetCoefficientData(coeffs->GetOutput());
   bsplinetransform->SetDisplacementScale(0.5);
   bsplinetransform->SetBorderModeToZero();
   // invert the transform before passing it to vtkImageReslice
   bsplinetransform->Inverse();
   vtkNew<vtkParametricSpline> parametricspline;
   parametricspline->SetPoints(m_splineVisualisationEvalUtil->ConvertMITKIntoVTKPointset(AnchorPointSet));
   
   // get evaluated points
   m_SplineReferencePointSet = m_splineVisualisationEvalUtil->GenerateSplinePoints(NULL, AnchorPointSet, parametricRange);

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

   vtkSmartPointer<vtkTransformPolyDataFilter> transformpolydatafilter =
   vtkSmartPointer<vtkTransformPolyDataFilter>::New();
   transformpolydatafilter->SetInputData(polyData);
   transformpolydatafilter->SetTransform(bsplinetransform);

   // create a loop to evaluate the parametric coordinate u from [0,1] @ u[0], u[1], u[2],
   // Using void Evaluate(double u[3], double Pt[3], double Du[9]) override
   tempString = m_splineVisualisationEvalUtil->VtkQStringTextBlock(AnchorPointSet, m_SplineReferencePointSet);
   textSource->SetInput(tempString.toLocal8Bit().data());
   textSource->GetTextProperty()->SetFontSize(18);
   textSource->GetTextProperty()->SetJustificationToLeft();
   textSource->GetTextProperty()->SetVerticalJustificationToBottom();
   textSource->GetTextProperty()->BoldOn();
   textSource->GetTextProperty()->SetColor(1, 1, 1);

   // Setup Anchor Point sphere
   vtkNew<vtkSphereSource> sphereAnchorPoint;
   sphereAnchorPoint->SetPhiResolution(19);
   sphereAnchorPoint->SetThetaResolution(19);
   sphereAnchorPoint->SetRadius(3);
   vtkNew<vtkPolyDataMapper> polyDataMapper;
   polyDataMapper->SetInputConnection(transformpolydatafilter->GetOutputPort());
   // Actor
   vtkNew<vtkActor> splineFuncActor;
   splineFuncActor->SetMapper(polyDataMapper);
   splineFuncActor->GetProperty()->SetColor(colors->GetColor3d("Yellow").GetData());
   splineFuncActor->GetProperty()->SetRepresentationToWireframe();
   splineFuncActor->GetProperty()->SetLineWidth(3.0);
   splineFuncActor->GetProperty()->SetColor(1.0, 0.0, 0.0);
   splineFuncActor->GetMapper()->SetInputConnection(transformpolydatafilter->GetOutputPort());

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
   splineVtkMapper->SetSplineResolution(1000);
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
   vtkrenderWindow->Render();
   m_resetRenderer = true;
   return convertedDataNode;
 }

 void SplineDataObjectVisualizationFilter::FreezeUnFreezeStandartView(bool freeze,
                                                                      int currentSensoryIndex)
 {
   m_Worker = new QmitkMITKIGTTrackingToolboxViewWorker;
   Emtracker = mitk::VirtualTrackingDevice::New();
   m_Worker->SetWorkerMethod(QmitkMITKIGTTrackingToolboxViewWorker::eConnectDevice);
   m_Worker->SetTrackingDevice(Emtracker);
   m_toolStorage = mitk::NavigationToolStorage::New();
   m_toolStorage->SetName("TrackingToolbox Default Storage");
   m_toolStorage->RegisterAsMicroservice();
   m_Worker->SetNavigationToolStorage(m_toolStorage);
   if (freeze)
   {
   m_Worker->GetTrackingDeviceSource()->Freeze();
   Emsource->Disconnect();
   EmTool0.GetPointer()->SetHasOrientation(false);
   EmTool0.GetPointer()->SetDataValid(false);
   if (currentSensoryIndex >= 2)
   {
     EmTool1.GetPointer()->SetHasOrientation(false);
     EmTool1.GetPointer()->SetDataValid(false);
   }
   if (currentSensoryIndex >= 3)
     {
     EmTool2.GetPointer()->SetHasOrientation(false);
     EmTool2.GetPointer()->SetDataValid(false);
   }
   if (currentSensoryIndex >= 4)
   {
     EmTool3.GetPointer()->SetHasOrientation(false);
     EmTool3.GetPointer()->SetDataValid(false);
   }
   }
   else
   {
     m_Worker->GetTrackingDeviceSource()->UnFreeze();
     Emsource->Connect();
     EmTool0.GetPointer()->SetHasOrientation(true);
     EmTool0.GetPointer()->SetDataValid(true);
     if (currentSensoryIndex >= 2)
     {
       EmTool1.GetPointer()->SetHasOrientation(true);
       EmTool1.GetPointer()->SetDataValid(true);
     }
     if (currentSensoryIndex >= 3)
     {
       EmTool2.GetPointer()->SetHasOrientation(true);
       EmTool2.GetPointer()->SetDataValid(true);
     }
     if (currentSensoryIndex >= 4)
     {
       EmTool3.GetPointer()->SetHasOrientation(true);
       EmTool3.GetPointer()->SetDataValid(true);
     }
   }
 }

 mitk::DataNode::Pointer SplineDataObjectVisualizationFilter::ConvertSCurveRepresentation(mitk::PointSet::Pointer AnchorPointSet)
 {
   vtkNew<vtkNamedColors> colors;
   vtkSPtrNew(textSource, vtkTextActor);

   // the spline class Range with absolute values
   vtkNew<vtkSCurveSpline> xSpline;
   vtkNew<vtkSCurveSpline> ySpline;
   vtkNew<vtkSCurveSpline> zSpline;

   vtkNew<vtkParametricSpline> parametricspline;
   parametricspline->SetXSpline(xSpline);
   parametricspline->SetYSpline(ySpline);
   parametricspline->SetZSpline(zSpline);
   vtkPoints *tempPoints = m_splineVisualisationEvalUtil->ConvertMITKIntoVTKPointset(AnchorPointSet);
   parametricspline->SetPoints(tempPoints);

   vtkNew<vtkParametricFunctionSource> functionSource;
   functionSource->SetParametricFunction(parametricspline);
   functionSource->SetUResolution(500);
   functionSource->SetVResolution(500);
   functionSource->SetWResolution(500);
   functionSource->Update();

   m_SplineReferencePointSet =
     m_splineVisualisationEvalUtil->GenerateSplinePoints(parametricspline, AnchorPointSet, parametricRange);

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
   // create a loop to evaluate the parametric coordinate u from [0,1] @ u[0], u[1], u[2],
   // Using void Evaluate(double u[3], double Pt[3], double Du[9]) override
   tempString = m_splineVisualisationEvalUtil->VtkQStringTextBlock(AnchorPointSet, m_SplineReferencePointSet);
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
   splineFilter->SetSpline(xSpline);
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

   vtkrenderWindow->Render();
   m_resetRenderer = true;
   return convertedDataNode;
 }


 mitk::DataNode::Pointer SplineDataObjectVisualizationFilter::ConvertCardinalSplineRepresentation(mitk::PointSet::Pointer AnchorPointSet)
{
   vtkNew<vtkNamedColors> colors;
   vtkSPtrNew(textSource, vtkTextActor);

   // the spline class Range with absolute values
   vtkNew<vtkCardinalSpline> xSpline;
   vtkNew<vtkCardinalSpline> ySpline;
   vtkNew<vtkCardinalSpline> zSpline;

   vtkNew<vtkParametricSpline> parametricspline;
   parametricspline->SetXSpline(xSpline);
   parametricspline->SetYSpline(ySpline);
   parametricspline->SetZSpline(zSpline);
   vtkPoints *tempPoints = m_splineVisualisationEvalUtil->ConvertMITKIntoVTKPointset(AnchorPointSet);
   parametricspline->SetPoints(tempPoints);

   vtkNew<vtkParametricFunctionSource> functionSource;
   functionSource->SetParametricFunction(parametricspline);
   functionSource->SetUResolution(500);
   functionSource->SetVResolution(500);
   functionSource->SetWResolution(500);
   functionSource->Update();

   m_SplineReferencePointSet = m_splineVisualisationEvalUtil->GenerateSplinePoints(parametricspline, AnchorPointSet, parametricRange);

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
   // create a loop to evaluate the parametric coordinate u from [0,1] @ u[0], u[1], u[2],
   // Using void Evaluate(double u[3], double Pt[3], double Du[9]) override
   tempString = m_splineVisualisationEvalUtil->VtkQStringTextBlock(AnchorPointSet, m_SplineReferencePointSet);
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
   splineFilter->SetSpline(xSpline);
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

   vtkrenderWindow->Render();
   m_resetRenderer = true;
   return convertedDataNode;
 }


mitk::DataNode::Pointer SplineDataObjectVisualizationFilter::ConvertKochanekSplineRepresentation(mitk::PointSet::Pointer AnchorPointSet)
 {

  vtkNew<vtkNamedColors> colors;
  vtkSPtrNew(textSource, vtkTextActor);
  tempString = "";
  for (auto iter = AnchorPointSet->Begin(); iter != AnchorPointSet->End(); iter++)
  {
    tempString.append("Anchor Point" + QString::number(iter.Index()) + " x: " + QString::number(iter.Value()[0]) +
                      " y: " + QString::number(iter.Value()[1]) + " z: " + QString::number(iter.Value()[2]) + "\n");
  }
  tempString.append("\n");
  // parametric spline class
  vtkNew<vtkKochanekSpline> xSpline;
  vtkNew<vtkKochanekSpline> ySpline;
  vtkNew<vtkKochanekSpline> zSpline;
  vtkNew<vtkParametricSpline> parametricspline;
  parametricspline->SetXSpline(xSpline);
  parametricspline->SetYSpline(ySpline);
  parametricspline->SetZSpline(zSpline);
  parametricspline->SetPoints(m_splineVisualisationEvalUtil->ConvertMITKIntoVTKPointset(AnchorPointSet));

  vtkNew<vtkParametricFunctionSource> functionSource;
  functionSource->SetParametricFunction(parametricspline);
  functionSource->SetUResolution(500);
  functionSource->SetVResolution(500);
  functionSource->SetWResolution(500);
  functionSource->Update();
  vtkNew<vtkRenderWindowInteractor> renderWindowInteractor;
  vtkNew<vtkSplineWidget2> splineWidget;
  vtkNew<vtkSplineRepresentation> splinerepresent;
  splineWidget->SetRepresentation(splinerepresent);
  splineWidget->SetInteractor(renderWindowInteractor);
  splineWidget->SetPriority(1.0);
  splineWidget->KeyPressActivationOff();

  // create a  loop to evaluate the kochanek coordinate u from [0,1] u[0] , u[1], u[2],
  // Using void Evaluate(double t) override;
  m_SplineReferencePointSet =
    m_splineVisualisationEvalUtil->GenerateSplinePoints(parametricspline, AnchorPointSet, parametricRange);

  textSource->SetInput(tempString.toLocal8Bit().data());
  textSource->GetTextProperty()->SetFontSize(18);
  textSource->GetTextProperty()->SetJustificationToLeft();
  textSource->GetTextProperty()->SetVerticalJustificationToBottom();
  textSource->GetTextProperty()->BoldOn();
  textSource->GetTextProperty()->SetColor(1, 1, 1);

  // kochanek function for spline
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
  // Create a polydata to store everything in and update
  vtkNew<vtkPolyData> polyData;
  polyData->SetPoints(m_splineVisualisationEvalUtil->ConvertMITKIntoVTKPointset(AnchorPointSet));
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
  splineVtkMapper->SetSplineResolution(1000);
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
  vtkrenderWindow->Render();
  m_resetRenderer = true;

  return convertedDataNode;
  }

 mitk::DataNode::Pointer SplineDataObjectVisualizationFilter::Convert3DTubeRepresentation(mitk::PointSet::Pointer AnchorPointSet)
  {
  mitk::SplineVtkMapper3D::Pointer splineVtkMapper = mitk::SplineVtkMapper3D::Pointer();
  vtkNew<vtkNamedColors> colors;
  // parametric spline class
  vtkNew<vtkParametricSpline> parametricspline;
  // parametricspline->SetNumberOfPoints(8);
  vtkPoints *convertedAnchorpoints = m_splineVisualisationEvalUtil->ConvertMITKIntoVTKPointset(AnchorPointSet);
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

  return convertedDataNode;
  }

 void SplineDataObjectVisualizationFilter::ExecuteVtkRendering(vtkSmartPointer<vtkNamedColors> colors,
                                                                vtkActor *polydataActor,
                                                                vtkActor *splineFuncActor,
                                                                vtkActor *sphereAnchorPointActor, 
                                                                vtkSmartPointer<vtkTextActor> textSource)
  {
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
   vtkrenderWindow->Render();
   m_resetRenderer = true;
 }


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
