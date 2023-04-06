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
#include <vtkDataReader.h>
#include "vtkGarbageCollector.h"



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
}



SplineDataObjectVisualizationFilter::SplineReturnValues SplineDataObjectVisualizationFilter::InputTrackingData(
  QmitkNavigationDataSourceSelectionWidget *navidatasourceselection,
  mitk::StandaloneDataStorage *dataStorage,
  mitk::BaseRenderer *renderer,
  int currentSensoryIndex)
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
  mitk::DataNode::Pointer splineNode = GetSplineDataNode(vecEMBaseData);
  splineNode->SetName("spline_function");
  splineNode->SetColor(0.0, 1.0, 1.0);
  dataStorage->Add(splineNode);

  // Filter for rendering the spline at correct postion and orientation
  this->SetInput(0, Emsource->GetOutput());
  this->SetRepresentationObject(0, splineNode->GetData());

  mitk::NavigationDataDisplacementFilter::Pointer displacer = mitk::NavigationDataDisplacementFilter::New();
  mitk::Vector3D offset;
  mitk::FillVector3D(offset, 10.0, 100.0, 1.0); // initialize the offset
  displacer->SetOffset(offset);                 // now set the offset in the   

  //! [Initialize views]
  // Global reinit with the bounds of the virtual tracking device
  auto timeGeometry = dataStorage->ComputeBoundingGeometry3D(dataStorage->GetAll());
  mitk::BaseGeometry::Pointer geometry = timeGeometry->GetGeometryForTimeStep(0);
  geometry->SetBounds(bounds);

  mitk::RenderingManager::GetInstance()->InitializeViews(geometry);
  Emsource->Connect();
  displacer->ConnectTo(Emsource.GetPointer());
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
  std::vector<mitk::NavigationData::Pointer> vecEMToolData)
{
  unsigned int i = 0;
  bool overwrite = false;
  mitk::DataNode::Pointer altSplineNode = mitk::DataNode::New();
  mitk::DataNode::Pointer mitkSplineDataNode = mitk::DataNode::New();
  mitk::PointSet::Pointer splinePointSet = mitk::PointSet::New();
  vtkNew<vtkPoints> vtkSpPoints;
  vtkNew<vtkCellArray> vcells;

  for (mitk::NavigationData::Pointer sToolData : vecEMToolData)
  {
    MITK_INFO << "Vtk Spline Pointset :" << sToolData.GetPointer() << ", " << sToolData->GetIGTTimeStamp() << ", "
              << sToolData->GetPosition() << ", " << sToolData->GetSource() << ", "
              << sToolData.GetPointer()->GetDataReleased() << " "
              << ";"
              << "\n"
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

  mitk::Vector3D plane_vec;
  plane_vec.Fill(0.0);
  mitk::Point3D plane_origin;
  plane_origin.Fill(0.0);

  // mitkSplineDataNode = SplineDataObjectVisualizationFilter::ConvertVTKSplineRep(vtkSpPoints, vcells);
  mitk::DataNode::Pointer contourDataNode = mitk::DataNode::New();
  contourDataNode->SetName("contour_function");
  contourDataNode->SetData(splinePointSet);
  contourDataNode->SetProperty("name", mitk::StringProperty::New("spline Function"));
  contourDataNode->SetProperty("opacity", mitk::FloatProperty::New(1));
  contourDataNode->SetProperty("pointsize", mitk::FloatProperty::New(4.5));
  contourDataNode->SetColor(1.0, 1.0, 0.0);
  contourDataNode->SetVisibility(true);

  return contourDataNode;
}

mitk::DataNode::Pointer SplineDataObjectVisualizationFilter::ConvertVTKSplineRep(vtkNew<vtkPoints> vtkSpPoints, vtkNew<vtkCellArray> vcells)
{
  vtkNew<vtkPolyData> polyData;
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
  vtkNew<vtkPolyDataMapper> mapper;
  mapper->SetInputConnection(functionSource->GetOutputPort());
  // Read the data
  vtkDataReader *vtkDataReader = vtkDataReader::New();
  vtkDataReader->SetInputConnection(functionSource->GetOutputPort());
  // Actor
  vtkNew<vtkActor> actor;
  actor->SetMapper(mapper);
  actor->GetProperty()->SetColor(colors->GetColor3d("DarkSlateGrey").GetData());
  actor->GetProperty()->SetRepresentationToWireframe();
  actor->GetProperty()->SetLineWidth(3.0);
  actor->GetProperty()->SetColor(1.0, 0.0, 0.0);
  actor->GetMapper()->SetInputConnection(vtkDataReader->GetOutputPort());
  actor->GetMapper()->SetInputConnection(functionSource->GetOutputPort());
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

  // make DataNode and PointSet as Data insertion
  mitk::DataNode::Pointer convertedDataNode = mitk::DataNode::New();
  convertedDataNode->SetName("spline_function");
  //convertedDataNode->SetData(...);
  convertedDataNode->SetProperty("name", mitk::StringProperty::New("spline Function"));
  convertedDataNode->SetProperty("opacity", mitk::FloatProperty::New(1));
  convertedDataNode->SetProperty("pointsize", mitk::FloatProperty::New(4.5));
  convertedDataNode->SetColor(1.0, 1.0, 0.0);
  convertedDataNode->SetVisibility(true);

  return convertedDataNode;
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

 void SplineDataObjectVisualizationFilter::SetRepresentationObjects(unsigned int idx,
                                                                             const std::vector<mitk::BaseData::Pointer> &data)
{
  m_RepresentationVectorMap[idx] = data;
}
