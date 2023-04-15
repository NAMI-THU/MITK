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
#include <vector>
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

SplineDataObjectVisualizationFilter::SplineDataObjectVisualizationFilter(mitk::NavigationToolStorage *m_toolStorage,
                                                                         mitk::BaseRenderer *renderer,
                                                                         mitk::StandaloneDataStorage *dataStorage)
  : NavigationDataToNavigationDataFilter(),
    m_RepresentationVectorMap(),
    m_TrackingLoggingTimer(),
    m_RotationMode(mitk::NavigationDataObjectVisualizationFilter::RotationStandard)
{
  this->m_RepresentationVectorMap;
  this->m_toolStorage;
  this->renderer;
  this->dataStorage;
  vtkrenderer = vtkRenderer::New();
  m_resetRenderer = false;
}



SplineDataObjectVisualizationFilter::SplineReturnValues SplineDataObjectVisualizationFilter::InputTrackingData(
  QmitkNavigationDataSourceSelectionWidget *navidatasourceselection,
  mitk::StandaloneDataStorage *dataStorage,
  mitk::BaseRenderer *renderer,
  int currentSensoryIndex,
  int selectiontype)
{
  double bound = 5.0;
  mitk::DataInteractor *dataInteractor = mitk::DataInteractor::New();
  dataInteractor->EnableInteraction(true);
  vector<mitk::NavigationData::Pointer> vecEMBaseData = vector<mitk::NavigationData::Pointer>();
  mitk::PointSet::Pointer m_SplineReferencePointSet = mitk::PointSet::New();
  // Bounds (within the random numbers are generated) must be set before the tools are added
  mitk::ScalarType bounds[] = {-bound, bound, -bound, bound, -bound, bound};
  mitk::VirtualTrackingDevice::Pointer Emtracker = mitk::VirtualTrackingDevice::New();
  mitk::TrackingDeviceSource::Pointer Emsource = mitk::TrackingDeviceSource::New();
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
    double x_Reference_p = EmTool0->GetPosition()[0] + (EmTool0->GetPosition()[0] - EmTool1->GetPosition()[0]);
    double y_Reference_p = EmTool0->GetPosition()[1] + (EmTool0->GetPosition()[1] - EmTool1->GetPosition()[1]);
    double z_Reference_p = EmTool0->GetPosition()[2] + (EmTool0->GetPosition()[2] - EmTool1->GetPosition()[2]);
    m_SplineReferencePointSet->InsertPoint(x_Reference_p, y_Reference_p, z_Reference_p);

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
      double x_Reference_p = EmTool1->GetPosition()[0] + (EmTool1->GetPosition()[0] - EmTool2->GetPosition()[0]);
      double y_Reference_p = EmTool1->GetPosition()[1] + (EmTool1->GetPosition()[1] - EmTool2->GetPosition()[1]);
      double z_Reference_p = EmTool1->GetPosition()[2] + (EmTool1->GetPosition()[2] - EmTool2->GetPosition()[2]);
      m_SplineReferencePointSet->InsertPoint(x_Reference_p, y_Reference_p, z_Reference_p);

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
        double x_Reference_p = EmTool2->GetPosition()[0] + (EmTool2->GetPosition()[0] - EmTool3->GetPosition()[0]);
        double y_Reference_p = EmTool2->GetPosition()[1] + (EmTool2->GetPosition()[1] - EmTool3->GetPosition()[1]);
        double z_Reference_p = EmTool2->GetPosition()[2] + (EmTool2->GetPosition()[2] - EmTool3->GetPosition()[2]);
        m_SplineReferencePointSet->InsertPoint(x_Reference_p, y_Reference_p, z_Reference_p);
      }
    }
  }

  // get datanode for datastorage
  mitk::DataNode::Pointer splineNode = GetSplineDataNode(vecEMBaseData, selectiontype);

  // Filter for rendering the spline at correct postion and orientation
  this->SetInput(0, Emsource->GetOutput());
  this->SetRepresentationObject(0, splineNode->GetData());

  Emsource->Connect();
  this->mitk::NavigationDataToNavigationDataFilter::GenerateData();
  //! [Tracking]
  // Update the spline position
  this->Update();
  // Update rendering
  mitk::RenderingManager::GetInstance()->RequestUpdateAll();
 // Update all render windows
 mitk::RenderingManager::GetInstance()->ForceImmediateUpdateAll();
 SplineDataObjectVisualizationFilter::SplineReturnValues result = {splineNode, m_SplineReferencePointSet};

 return result;
}



mitk::DataNode::Pointer SplineDataObjectVisualizationFilter::GetSplineDataNode(
  std::vector<mitk::NavigationData::Pointer> vecEMToolData, int selectiontype)
{
  unsigned int i = 0;
  bool overwrite = false;
  mitk::DataNode::Pointer altSplineNode = mitk::DataNode::New();
  mitk::DataNode::Pointer outputDataNode = mitk::DataNode::New();
  mitk::PointSet::Pointer splinePointSet = mitk::PointSet::New();
  vtkNew<vtkPoints> vtkSpPoints;
  vtkNew<vtkCellArray> vcells;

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
    vtkSpPoints->InsertNextPoint(sPoint[0], sPoint[1], sPoint[2]);
    vcells->InsertNextCell(1);
    vcells->InsertCellPoint(i);
    i++;
  }

  if (selectiontype == 0)
  {
    outputDataNode = SplineDataObjectVisualizationFilter::ConvertVTK2DSplineRep(vtkSpPoints, splinePointSet, vcells, renderer);
  }
  if (selectiontype == 1)
  {
    outputDataNode = SplineDataObjectVisualizationFilter::ConvertVTK3DTubeRep(vtkSpPoints, vcells, renderer);
  }
  if (selectiontype==2)
  {
    outputDataNode->SetName("Contour Datanode");
    outputDataNode->SetData(splinePointSet);
    outputDataNode->SetProperty("name", mitk::StringProperty::New("Contour Datanode"));
    outputDataNode->SetBoolProperty("show contour", mitk::BoolProperty::New(true));
    outputDataNode->SetProperty("contoursize", mitk::FloatProperty::New(2.0));
    outputDataNode->SetProperty("opacity", mitk::FloatProperty::New(1));
    outputDataNode->SetProperty("pointsize", mitk::FloatProperty::New(4.5));
    outputDataNode->SetColor(0.0, 1.0, 1.0);
    outputDataNode->SetVisibility(true);
  }  

  return outputDataNode;
}

 

mitk::DataNode::Pointer SplineDataObjectVisualizationFilter::ConvertVTK2DSplineRep(
  vtkSmartPointer<vtkPoints> vtkSpPoints,
  mitk::PointSet *splinePointSet, vtkSmartPointer<vtkCellArray> vcells,
  mitk::BaseRenderer *renderer)
{
  mitk::SplineVtkMapper3D::Pointer splineVtkMapper = mitk::SplineVtkMapper3D::New();
  vtkNew<vtkPolyData> polyData;
  vtkNew<vtkNamedColors> colors;
  // parametric spline class
  vtkNew<vtkParametricSpline> parametricspline;
  vtkNew<vtkRenderWindowInteractor> renderWindowInteractor;
  // parametricspline->SetNumberOfPoints(8);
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
  vtkNew<vtkPolyDataMapper> polyDataMapper;
  polyDataMapper->SetInputConnection(functionSource->GetOutputPort());
  // Read the data
  vtkDataReader *vtkDataReader = vtkDataReader::New();
  vtkDataReader->SetInputConnection(functionSource->GetOutputPort());
  // Actor
  vtkNew<vtkActor> splineFuncActor;
  splineFuncActor->SetMapper(polyDataMapper);
  splineFuncActor->GetProperty()->SetColor(colors->GetColor3d("DarkSlateGrey").GetData());
  splineFuncActor->GetProperty()->SetRepresentationToWireframe();
  splineFuncActor->GetProperty()->SetLineWidth(3.0);
  splineFuncActor->GetProperty()->SetColor(1.0, 0.0, 0.0);
  splineFuncActor->GetMapper()->SetInputConnection(vtkDataReader->GetOutputPort());
  splineFuncActor->GetMapper()->SetInputConnection(functionSource->GetOutputPort());
  // Create a polydata to store everything in and update
  polyData->SetPoints(vtkSpPoints);
  polyData->UpdatePointGhostArrayCache();
  polyData->SetVerts(vcells);
  vtkNew<vtkPolyDataMapper> polydatamapper;
  polydatamapper->SetInputConnection(functionSource->GetOutputPort());
  polydatamapper->SetInputConnection(vtkDataReader->GetOutputPort());
  polydatamapper->SetInputData(polyData);
  // Setup Anchor Point sphere
  vtkNew<vtkSphereSource> sphereAnchorPoint;
  sphereAnchorPoint->SetPhiResolution(21);
  sphereAnchorPoint->SetThetaResolution(21);
  sphereAnchorPoint->SetRadius(0.1);
  sphereAnchorPoint->GetInput();
  sphereAnchorPoint->SetInputConnection(functionSource->GetOutputPort());
  vtkNew<vtkActor> polydataActor;
  polydataActor->SetMapper(polydatamapper);
  polydataActor->GetProperty()->SetColor(colors->GetColor3d("DarkSlateGrey").GetData());
  polydataActor->GetProperty()->SetRepresentationToWireframe();
  polydataActor->GetProperty()->SetLineWidth(3.0);
  polydataActor->GetProperty()->SetColor(1.0, 0.0, 0.0);

  // make DataNode and PointSet as Data insertion
  mitk::DataNode::Pointer convertedDataNode = mitk::DataNode::New();
  convertedDataNode->SetName("Spline Function");
  convertedDataNode->SetData(splinePointSet);
  convertedDataNode->SetProperty("name", mitk::StringProperty::New("Spline Function"));
  convertedDataNode->SetProperty("opacity", mitk::FloatProperty::New(1));
  convertedDataNode->SetProperty("pointsize", mitk::FloatProperty::New(4.5));
  convertedDataNode->SetProperty("line width", mitk::IntProperty::New(3));
  convertedDataNode->SetColor(1.0, 1.0, 0.0);
  convertedDataNode->SetVisibility(true);

  //mitk::DataNode::Pointer node = mitk::DataNode::New();
  //node->SetData(splinePointSet);
  //mitk::SplineVtkMapper3D::Pointer mapper = mitk::SplineVtkMapper3D::New();
  //node->SetMapper(mitk::BaseRenderer::StandardMapperSlot::Standard3D, mapper);
  
  // splineVtkMapper->SetInput(spline);
  
  convertedDataNode->SetMapper(mitk::BaseRenderer::StandardMapperSlot::Standard3D, splineVtkMapper);
  
  // splineVtkMapper->SetSplineResolution(5);
  //splineVtkMapper->SetDataNode(convertedDataNode); // Problem Error TODO set m_SplinesActor (Actor) somehow
  //splineVtkMapper->ApplyProperties(polydataActor, renderer);
  //splineVtkMapper->UpdateVtkTransform(renderer);
  //splineVtkMapper->SetObjectName("Spline Mapper");
  //splineVtkMapper->SetSplineResolution(3);
  //splineVtkMapper->ApplyShaderProperties(renderer);
  //splineVtkMapper->UpdateSpline();
  //splineVtkMapper->GetInput();

  //convertedDataNode = splineVtkMapper->GetDataNode();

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
  vtkrenderer->AddActor(polydataActor);
  vtkrenderer->AddActor(splineFuncActor);
  vtkrenderer->SetBackground(colors->GetColor3d("Black").GetData());
  vtkrenderWindow->SetSize(800, 800);
  vtkrenderWindow->AddRenderer(vtkrenderer);
  // vtkRenderWindow Interactor
  vtkrenderWindow->SetInteractor(renderWindowInteractor);
  // Render the scene
  vtkrenderWindow->Render();
  m_resetRenderer = true;
  return convertedDataNode;
}

 mitk::DataNode::Pointer SplineDataObjectVisualizationFilter::ConvertVTK3DTubeRep(vtkSmartPointer<vtkPoints> vtkSpPoints,
                                            vtkSmartPointer<vtkCellArray> vcells,
                                            mitk::BaseRenderer *renderer)
{
  mitk::SplineVtkMapper3D::Pointer splineVtkMapper = mitk::SplineVtkMapper3D::Pointer();
  // #1
  vtkNew<vtkNamedColors> colors;
  // parametric spline class
  vtkNew<vtkParametricSpline> parametricspline;
  // parametricspline->SetNumberOfPoints(8);
  parametricspline->SetPoints(vtkSpPoints);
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
  polyData->SetPoints(vtkSpPoints);
  polyData->UpdatePointGhostArrayCache();
  polyData->SetVerts(vcells);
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
  vtkDataReader *vtkDataReader = vtkDataReader::New();
  vtkDataReader->SetInputConnection(functionSource->GetOutputPort());
  vtkDataReader->SetFileName(functionSource->GetClassName());
  // Actor
  vtkNew<vtkActor> actor;
  actor->SetMapper(vtkPolyDatamapper);
  actor->GetProperty()->SetColor(colors->GetColor3d("DarkSlateGrey").GetData());
  actor->GetProperty()->SetRepresentationToWireframe();
  actor->GetProperty()->SetLineWidth(3.0);
  actor->GetProperty()->SetColor(1.0, 0.0, 0.0);
  actor->GetMapper()->SetInputConnection(vtkDataReader->GetOutputPort());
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
  vtkNew<vtkGlyph3DMapper> pointMapper; //ERROR LINKER!!!
  pointMapper->SetInputData(polyData);
  pointMapper->SetSourceConnection(sphereAnchorPoint->GetOutputPort());
  pointMapper->SetInputConnection(functionSource->GetOutputPort());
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

  return nullptr;
}

SplineDataObjectVisualizationFilter::~SplineDataObjectVisualizationFilter()
{
  m_RepresentationVectorMap.clear();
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
