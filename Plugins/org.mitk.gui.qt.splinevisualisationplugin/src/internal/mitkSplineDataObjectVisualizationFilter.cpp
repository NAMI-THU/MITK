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
  : NavigationDataObjectVisualizationFilter(),
    m_RepresentationVectorMap(),
    m_TrackingLoggingTimer(),
    m_TransformPosition(),
    m_TransformOrientation(),
    m_RotationMode(RotationStandard)
{
  this->m_RepresentationVectorMap;
  this->m_TransformPosition;
  this->m_toolStorage;
  this->renderer;
  this->dataStorage;
 
}

void SplineDataObjectVisualizationFilter::InputTrackingData(
  QWidget *parent,
  mitk::StandaloneDataStorage *dataStorage,
  mitk::BaseRenderer *renderer)
{
  SplineVisualisationTPMeasurments *splineTPMeasurements = new SplineVisualisationTPMeasurments();
  mitk::DataInteractor *dataInteractor = mitk::DataInteractor::New();
  vector<mitk::TrackingTool::Pointer> vecEMBaseData = vector<mitk::TrackingTool::Pointer>();

  int currentSensoryIndex = splineTPMeasurements->m_Controls.VisMethodcomboBox->currentIndex();
  // Bounds (within the random numbers are generated) must be set before the tools are added
  double bound = 5.0;
  mitk::ScalarType bounds[] = {-bound, bound, -bound, bound, -bound, bound};
  mitk::VirtualTrackingDevice::Pointer Emtracker = mitk::VirtualTrackingDevice::New();
  mitk::TrackingDeviceSource::Pointer Emsource = mitk::TrackingDeviceSource::New();
  Emtracker->SetBounds(bounds);
  Emtracker->AddTool("Tool_0");
  Emtracker->SetRefreshRate(50);
  Emsource->SetTrackingDevice(Emtracker);
  EmNode0 = mitk::DataNode::Pointer();
  EmNode0->SetName("Tool_0");
  EmNode0->SetBoolProperty("show contour", true);
  EmNode0->SetFloatProperty("pointsize", 5);
  EmNode0 = this->GetToolMetaData("Tool_0")->GetDataNode();
  EmNode0->SetDataInteractor(dataInteractor);
  EmTool0->SetToolName("Tool_0");
  EmTool0->SetDebug(true);
  EmTool0->Enable();

  // get the BaseData from the current Repeprenstantion Object to convert later to Datanode
  auto EmBaseData0 = this->GetRepresentationObject(0);
  vecEMBaseData.push_back(EmTool0);
  dataStorage->Add(EmNode0);
  if (currentSensoryIndex == 1 || currentSensoryIndex == 2 || currentSensoryIndex == 3)
  {
    Emtracker->AddTool("Tool_1");
    Emtracker->SetRefreshRate(50);
    Emsource->SetTrackingDevice(Emtracker);
    EmNode1 = mitk::DataNode::Pointer();
    EmNode1->SetName("Tool_1");
    EmNode1->SetBoolProperty("show contour", true);
    EmNode1->SetFloatProperty("pointsize", 5);
    EmNode1 = this->GetToolMetaData("Tool_1")->GetDataNode();
    EmTool1->SetToolName("Tool_1");
    EmTool1->SetDebug(true);
    EmTool1->Enable();
    auto EmBaseData1 = this->GetRepresentationObject(1);
    vecEMBaseData.push_back(EmTool1);
    EmNode1->SetDataInteractor(dataInteractor);
    dataStorage->Add(EmNode1);

    if (currentSensoryIndex == 2 || currentSensoryIndex == 3)
    {
      Emtracker->SetBounds(bounds);
      Emtracker->AddTool("Tool_2");
      Emtracker->SetRefreshRate(50);
      Emsource->SetTrackingDevice(Emtracker);
      EmNode2 = mitk::DataNode::Pointer();
      EmNode2->SetName("Tool_2");
      EmNode2->SetBoolProperty("show contour", true);
      EmNode2->SetFloatProperty("pointsize", 5);
      EmNode2 = this->GetToolMetaData("Tool_2")->GetDataNode();
      EmNode2->SetDataInteractor(dataInteractor);
      EmTool2->SetToolName("Tool_2");
      EmTool2->SetDebug(true);
      EmTool2->Enable();
      auto EmBaseData2 = this->GetRepresentationObject(2);
      vecEMBaseData.push_back(EmTool2);
      dataStorage->Add(EmNode2);

      if (currentSensoryIndex == 3)
      {
        Emtracker->AddTool("Tool_3");
        Emtracker->SetRefreshRate(50);
        Emsource->SetTrackingDevice(Emtracker);
        EmNode3 = mitk::DataNode::Pointer();
        EmNode3->SetName("Tool_3");
        EmNode3->SetBoolProperty("show contour", true);
        EmNode3->SetFloatProperty("pointsize", 5);
        EmNode3->SetDataInteractor(dataInteractor);
        EmNode3 = this->GetToolMetaData("Tool_3")->GetDataNode();
        EmNode3->SetDataInteractor(dataInteractor);
        EmTool3->SetToolName("Tool_3");
        EmTool3->SetDebug(true);
        EmTool3->Enable();
        auto EmBaseData3 = this->GetRepresentationObject(3);
        vecEMBaseData.push_back(EmTool3);
        dataStorage->Add(EmNode3);
      }
    }
  }
 
  Emsource->Connect();
  this->GenerateData();


  //get datanode for datastorage 
  mitk::DataNode *splineNode = GetSplineDataNode(vecEMBaseData);
  splineNode->SetName("All trackers and spline function");
  splineNode->SetColor(0.0, 1.0, 1.0);
  dataInteractor->SetDataNode(splineNode);
  dataStorage->Add(splineNode);

  // Filter for rendering the spline at correct postion and orientation
  this->SetInput(0, Emsource->GetOutput());
  this->SetRepresentationObject(0, splineNode->GetData());

  mitk::NavigationDataDisplacementFilter::Pointer displacer = mitk::NavigationDataDisplacementFilter::New();
  mitk::Vector3D offset;
  mitk::FillVector3D(offset, 10.0, 100.0, 1.0); // initialize the offset
  displacer->SetOffset(offset);                 // now set the offset in the NavigationDataDisplacementFilter object

  // Connect the two filters. You can use the ConnectTo method to automatically connect all outputs from one filter
  // to inputs from another filter.
  displacer->ConnectTo(Emsource.GetPointer());
  Emsource->StartTracking();        // start the tracking

 using namespace std::this_thread; // sleep_for, sleep_until
 using namespace std::chrono;      // nanoseconds, system_clock, seconds
 time_point startTime = system_clock::now();
 // do the UpdateTimer for 3 minutes the stop the update mechanism 
  do 
  {
    splineTPMeasurements->UpdateTimer(false, parent, renderer, dataStorage);
    Sleep(1);
  } while (startTime + seconds(180) == system_clock::now());
  splineTPMeasurements->UpdateTimer(true, parent, renderer, dataStorage);
}

mitk::DataNode::Pointer SplineDataObjectVisualizationFilter::GetSplineDataNode(
  std::vector<mitk::TrackingTool::Pointer> vecEMToolData)
{
  unsigned int i = 0;
  mitk::PointSet::Pointer splinePointSet = mitk::PointSet::New();
  vtkNew<vtkPoints> vtkSpPoints;
  vtkNew<vtkCellArray> vcells;
  vtkNew<vtkPolyData> polyData;

  for (mitk::TrackingTool::Pointer sToolData : vecEMToolData)
  {
      MITK_INFO << "Vtk Spline Pointset " << sToolData.GetPointer()->GetToolTipPosition().Begin()<< " "
              << sToolData.GetPointer()->GetToolTipPosition().End() << " "
              << ";"
              << "\n"
              << std::endl;
    // make pointset and aquire 3d Point
      double timesteps;
      mitk::Point3D sPoint;

      for (auto iter = sToolData.GetPointer()->GetToolTipPosition().Begin();
           iter != sToolData.GetPointer()->GetToolTipPosition().End(); iter++)
      {
        timesteps = *iter;
        sPoint = iter;
      }
      //double timesteps = sToolData.GetPointer()->GetIGTTimeStamp();
      //sPoint = sToolData.GetPointer()->GetToolTipPosition();

    //get the xyz values (mitk::ScalarType) from the single Point value (mitk::Point3d)
    for (auto pIter = sPoint.Begin(); pIter != sPoint.End(); pIter++)
      {
      auto xsPoint = pIter[0];
      auto ysPoint = pIter[1];
      auto zsPoint = pIter[2];
      splinePointSet->InsertPoint(xsPoint, ysPoint, zsPoint);
      vcells->InsertNextCell(1);
      vcells->InsertCellPoint(i);
      i++;
    }

    
  }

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
  vtkNew<vtkTubeFilter> tubeFilter;
  vtkNew<vtkActor> tubeActor;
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

  vtkNew<vtkGlyph3DMapper> pointMapper;
  pointMapper->SetInputData(polyData);
  pointMapper->SetSourceConnection(sphereAnchorPoint->GetOutputPort());
  pointMapper->SetInputConnection(functionSource->GetOutputPort());
  // make DataNode and PointSet as Data insertion
  mitk::DataNode::Pointer splineDataNode = mitk::DataNode::New();
  splineDataNode->SetName("Spline Example");
  splineDataNode->SetData(splinePointSet);
  splineDataNode->SetProperty("name", mitk::StringProperty::New("spline function"));
  splineDataNode->SetProperty("opacity", mitk::FloatProperty::New(1));
  splineDataNode->SetBoolProperty("show contour", mitk::BoolProperty::New(true));
  splineDataNode->SetProperty("contoursize", mitk::FloatProperty::New(0.9));
  splineDataNode->SetProperty("pointsize", mitk::FloatProperty::New(1.15));
  splineDataNode->SetColor(1.0, 1.0, 0.0);
  splineDataNode->SetVisibility(true);

  return splineDataNode;
}


SplineDataObjectVisualizationFilter::~SplineDataObjectVisualizationFilter()
{
  m_RepresentationVectorMap.clear();
  m_OffsetList.clear();
}


mitk::BaseData::Pointer SplineDataObjectVisualizationFilter::GetRepresentationObject(unsigned int idx) const
{
  auto iter = m_RepresentationVectorMap.find(idx);
  if (iter != m_RepresentationVectorMap.end())
    return iter->second.at(0);

  return nullptr;
}

std::vector<mitk::BaseData::Pointer> SplineDataObjectVisualizationFilter::GetAllRepresentationObjects(
  unsigned int idx) const
{
  RepresentationVectorPointerMap::const_iterator iter = m_RepresentationVectorMap.find(idx);
  if (iter != m_RepresentationVectorMap.end())
    return iter->second;

  std::vector<SplineDataObjectVisualizationFilter::RepresentationPointer> empty;
  return empty;
}

mitk::AffineTransform3D::Pointer SplineDataObjectVisualizationFilter::GetOffset(int index)
{
  OffsetPointerMap::const_iterator iter = m_OffsetList.find(index);
  if (iter != m_OffsetList.end())
    return iter->second;
  return nullptr;
}

void SplineDataObjectVisualizationFilter::SetRepresentationObject(unsigned int idx,mitk::BaseData::Pointer data)
{
  std::vector<mitk::BaseData::Pointer> dataVector;
  dataVector.push_back(data);
  SetRepresentationObjects(idx, dataVector);
}

void SplineDataObjectVisualizationFilter::SetRepresentationObjects(unsigned int idx,
                                                                             const std::vector<mitk::BaseData::Pointer> &data)
{
  m_RepresentationVectorMap[idx] = data;
}

void SplineDataObjectVisualizationFilter::SetOffset(int index, mitk::AffineTransform3D::Pointer offset)
{
  m_OffsetList[index] = offset;
}

void SplineDataObjectVisualizationFilter::SetRotationMode(RotationMode r)
{
  m_RotationMode = r;
}

void SplineDataObjectVisualizationFilter::GenerateData()
{
  /*get each input, lookup the associated BaseData and transfer the data*/
  DataObjectPointerArray inputs = this->GetInputs(); // get all inputs
  for (unsigned int index = 0; index < inputs.size(); index++)
  {
    // get the needed variables
    const mitk::NavigationData *nd = this->GetInput(index);
    assert(nd);

    mitk::NavigationData *output = this->GetOutput(index);
    assert(output);

    // check if the data is valid
    if (!nd->IsDataValid())
    {
      output->SetDataValid(false);
      continue;
    }
    output->Graft(nd); // copy all information from input to output

    const std::vector<SplineDataObjectVisualizationFilter::RepresentationPointer> data =
      this->GetAllRepresentationObjects(index);

    for (unsigned int dataIdx = 0; dataIdx < data.size(); dataIdx++)
    {
      if (data.at(dataIdx) == nullptr)
      {
        MITK_WARN << "No BaseData associated with input " << index;
        continue;
      }

      // get the transform from data
      mitk::AffineTransform3D::Pointer affineTransform = data.at(dataIdx)->GetGeometry()->GetIndexToWorldTransform();
      if (affineTransform.IsNull())
      {
        MITK_WARN << "AffineTransform IndexToWorldTransform not initialized!";
        continue;
      }

      // check for offset
      mitk::AffineTransform3D::Pointer offset = this->GetOffset(index);

      // store the current scaling to set it after transformation
      mitk::Vector3D spacing = data.at(dataIdx)->GetGeometry()->GetSpacing();
      // clear spacing of data to be able to set it again afterwards
      mitk::ScalarType scale[] = {1.0, 1.0, 1.0};
      data.at(dataIdx)->GetGeometry()->SetSpacing(scale);

      /*now bring quaternion to affineTransform by using vnl_Quaternion*/
      affineTransform->SetIdentity();

      if (this->GetTransformOrientation(index) == true)
      {
        mitk::NavigationData::OrientationType orientation = nd->GetOrientation();

        /* because of an itk bug, the transform can not be calculated with float data type.
        To use it in the mitk geometry classes, it has to be transfered to mitk::ScalarType which is float */
        static mitk::AffineTransform3D::MatrixType m;

        // convert quaternion to rotation matrix depending on the rotation mode
        if (m_RotationMode == RotationStandard)
        {
          // calculate the transform from the quaternions
          static itk::QuaternionRigidTransform<double>::Pointer quatTransform =
            itk::QuaternionRigidTransform<double>::New();
          // convert mitk::ScalarType quaternion to double quaternion because of itk bug
          vnl_quaternion<double> doubleQuaternion(orientation.x(), orientation.y(), orientation.z(), orientation.r());
          quatTransform->SetIdentity();
          quatTransform->SetRotation(doubleQuaternion);
          quatTransform->Modified();
          mitk::TransferMatrix(quatTransform->GetMatrix(), m);
        }

        else if (m_RotationMode == RotationTransposed)
        {
          vnl_matrix_fixed<mitk::ScalarType, 3, 3> rot = orientation.rotation_matrix_transpose();
          for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
              m[i][j] = rot[i][j];
        }
        affineTransform->SetMatrix(m);
      }
      if (this->GetTransformPosition(index) == true)
      {
        ///*set the offset by convert from itkPoint to itkVector and setting offset of transform*/
        mitk::Vector3D pos;
        pos.SetVnlVector(nd->GetPosition().GetVnlVector());
        affineTransform->SetOffset(pos);
      }
      affineTransform->Modified();

      // set the transform to data
      if (offset.IsNotNull()) // first use offset if there is one.
      {
        mitk::AffineTransform3D::Pointer overallTransform = mitk::AffineTransform3D::New();
        overallTransform->SetIdentity();
        overallTransform->Compose(offset);
        overallTransform->Compose(affineTransform);
        data.at(dataIdx)->GetGeometry()->SetIndexToWorldTransform(overallTransform);
      }
      else
      {
        data.at(dataIdx)->GetGeometry()->SetIndexToWorldTransform(affineTransform);
      }

      // set the original spacing to keep scaling of the geometrical object
      data.at(dataIdx)->GetGeometry()->SetSpacing(spacing);
      data.at(dataIdx)->GetGeometry()->Modified();
      data.at(dataIdx)->Modified();
      output->SetDataValid(true); // operation was successful, therefore data of output is valid.
    }
  }
}

void SplineDataObjectVisualizationFilter::SetTransformPosition(unsigned int index, bool applyTransform)
{
  MITK_INFO << "setting TransformPosition for index " << index << " to " << applyTransform << std::endl;
  //TODO: itkDebugMacro("setting TransformPosition for index " << index << " to " << applyTransform);
  BooleanInputMap::const_iterator it = this->m_TransformPosition.find(index);
  if ((it != this->m_TransformPosition.end()) && (it->second == applyTransform))
    return;

  this->m_TransformPosition[index] = applyTransform;
  this->mitk::NavigationDataObjectVisualizationFilter::Modified();
}

bool SplineDataObjectVisualizationFilter::GetTransformPosition(unsigned int index) const
{
  MITK_INFO << "returning TransformPosition for index " << index << std::endl;
  // TODO find def: itkDebugMacro("returning TransformPosition for index " << index);
  BooleanInputMap::const_iterator it = this->m_TransformPosition.find(index);
  if (it != this->m_TransformPosition.end())
    return it->second;
  else
    return true; // default to true
}

void SplineDataObjectVisualizationFilter::TransformPositionOn(unsigned int index)
{
  this->SetTransformPosition(index, true);
}

void SplineDataObjectVisualizationFilter::TransformPositionOff(unsigned int index)
{
  this->SetTransformPosition(index, false);
}

void SplineDataObjectVisualizationFilter::SetTransformOrientation(unsigned int index, bool applyTransform)
{
  MITK_INFO<< "setting TransformOrientation for index " << index << " to " << applyTransform << std::endl;
  // TODO : itkDebugMacro("setting TransformOrientation for index " << index << " to " << applyTransform);
  BooleanInputMap::const_iterator it = this->m_TransformOrientation.find(index);
  if ((it != this->m_TransformOrientation.end()) && (it->second == applyTransform))
    return;

  this->m_TransformOrientation[index] = applyTransform;
  this->mitk::NavigationDataObjectVisualizationFilter::Modified();
}

bool SplineDataObjectVisualizationFilter::GetTransformOrientation(unsigned int index) const
{
  MITK_INFO << "returning TransformOrientation for index " << index << std::endl;
  // itkDebugMacro("returning TransformOrientation for index " << index);
  BooleanInputMap::const_iterator it = this->m_TransformOrientation.find(index);
  if (it != this->m_TransformOrientation.end())
    return it->second;
  else
    return true; // default to true
}

void SplineDataObjectVisualizationFilter::TransformOrientationOn(unsigned int index)
{
  this->SetTransformOrientation(index, true);
}

void SplineDataObjectVisualizationFilter::TransformOrientationOff(unsigned int index)
{
  this->SetTransformOrientation(index, false);
}


