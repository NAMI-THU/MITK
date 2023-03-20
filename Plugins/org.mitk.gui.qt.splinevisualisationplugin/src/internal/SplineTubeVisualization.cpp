#include "SplineTubeVisualization.h"

#include <list> 
#include <math.h>
#include <cmath>
 #include <numeric> 
#include <vtkActor.h>
#include <vtkCamera.h>
#include <vtkInteractorStyleTrackballCamera.h>
#include <vtkMultiBlockDataSet.h>
#include <vtkMultiBlockPLOT3DReader.h>
#include <vtkNamedColors.h>
#include <vtkNew.h>
#include <vtkPlaneSource.h>
#include <vtkPolyDataMapper.h>
#include <vtkProperty.h>
#include <vtkRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkRenderer.h>
#include <vtkStreamTracer.h>
#include <vtkStructuredGridOutlineFilter.h>
#include <internal/SplineOptimisationCalc.h>
#include <internal/SplineLiveInteractionEditor.h>


SplineOptimisationCalc splineOptimisationCalc;

LiveInteractionEditor liveInteraction;

using namespace std;
bool isClosed;
bool autoSetControlpoints;
vector<TubeVisualization::point> points;
vector<TubeVisualization::point> anchor_points;

/**
 * @brief Constructor
 *	and 3D Tube Visualisation of endoscope/coloscope  
 * 
 * @return     (unsigned int)
 */
TubeVisualization::TubeVisualization() {
 
  TubeVisualization splinetubeVisualization = TubeVisualization();

  // 3D 
  vtkNew<vtkNamedColors> namedColors;

  std::string xyzFile = "combxyz.bin";
  std::string qFile = "combq.bin";

  vtkNew<vtkMultiBlockPLOT3DReader> pl3d;
  pl3d->SetXYZFileName(xyzFile.c_str());
  pl3d->SetQFileName(qFile.c_str());
  pl3d->SetScalarFunctionNumber(100);
  pl3d->SetVectorFunctionNumber(202);
  pl3d->Update();

  // Source of the streamlines
  vtkNew<vtkPlaneSource> seeds;
  seeds->SetXResolution(4);
  seeds->SetYResolution(4);
  seeds->SetOrigin(2, -2, 26);
  seeds->SetPoint1(2, 2, 26);
  seeds->SetPoint2(2, -2, 32);

  // Streamline itself
  vtkNew<vtkStreamTracer> streamLine;
  pl3d->Update();
  streamLine->SetInputData(pl3d->GetOutput()->GetBlock(0));
  streamLine->SetSourceConnection(seeds->GetOutputPort());
  streamLine->SetMaximumPropagation(100);
  streamLine->SetInitialIntegrationStep(0.1);
  streamLine->SetIntegrationDirectionToBoth();
  streamLine->SetStartPosition(2,-2,30);

  vtkNew<vtkPolyDataMapper> streamLineMapper;
  streamLineMapper->SetInputConnection(streamLine->GetOutputPort());

  vtkNew<vtkActor> streamLineActor;
  streamLineActor->SetMapper(streamLineMapper);
  streamLineActor->VisibilityOn();

  // Outline-Filter for the grid
  vtkNew<vtkStructuredGridOutlineFilter> outline;
  outline->SetInputData(pl3d->GetOutput()->GetBlock(0));

  vtkNew<vtkPolyDataMapper> outlineMapper;
  outlineMapper->SetInputConnection(outline->GetOutputPort());

  vtkNew<vtkActor> outlineActor;
  outlineActor->SetMapper(outlineMapper);
  outlineActor->GetProperty()->SetColor(namedColors->GetColor3d("White").GetData());

  // Create the RenderWindow, Renderer and Actors
  vtkNew<vtkRenderer> renderer;
  vtkNew<vtkRenderWindow> renderWindow;
  renderWindow->AddRenderer(renderer);
  renderWindow->SetWindowName("StreamLines");

  vtkNew<vtkRenderWindowInteractor> interactor;
  interactor->SetRenderWindow(renderWindow);

  vtkNew<vtkInteractorStyleTrackballCamera> style;
  interactor->SetInteractorStyle(style);

  renderer->AddActor(streamLineActor);
  renderer->AddActor(outlineActor);

  // Add the actors to the renderer, set the background and size
  renderer->SetBackground(namedColors->GetColor3d("MidnightBlue").GetData());
  renderWindow->SetSize(300, 300);
  interactor->Initialize();
  renderWindow->Render();
  renderer->GetActiveCamera()->SetPosition(-32.8, -12.3, 46.3);
  renderer->GetActiveCamera()->SetFocalPoint(8.3, 0.03, 29.8);
  renderer->GetActiveCamera()->SetViewUp(0.2, 0.5, 0.9);
  renderWindow->Render();

  interactor->Start();

  return;


}
/*
* @brief  Destructor
* 
* @param
* 
* @return
*/
TubeVisualization::~TubeVisualization() {}

mitk::Vector3D BezierCurveEvaluateQuadratic(mitk::Vector3D &vector1,
                                                               mitk::Vector3D &vector2,
                                                               mitk::Vector3D &vector3,
                                                               float time)
{
  mitk::Vector3D point0 = splineOptimisationCalc.lerp_mitk(vector1, vector2, time);
  mitk::Vector3D point1 = splineOptimisationCalc.lerp_mitk(vector2, vector3, time);
  return splineOptimisationCalc.lerp_mitk(point0, point1, time);
}


mitk::Vector3D BezierCurveEvaluateCubic(mitk::Vector3D vector1,
                                                 mitk::Vector3D vector2,
                                                 mitk::Vector3D vector3,
                                                 mitk::Vector3D vector4,
                                                 float time)
{
  mitk::Vector3D p0 = BezierCurveEvaluateQuadratic(vector1, vector2, vector3, time);
  mitk::Vector3D p1 = BezierCurveEvaluateQuadratic(vector2, vector3, vector4, time);
  return splineOptimisationCalc.lerp_mitk(p0, p1, time);
}

 void Path(mitk::Vector3D centre)
{   
   mitk::Vector3D vector_left = (-1.0, 0.0, 0.0);
   mitk::Vector3D vector_right = (0.0, -1.0, 0.0);
   mitk::Vector3D vector_up = (0.0, -1.0, 0.0);
   mitk::Vector3D vector_down = (0.0, -1.0, 0.0);

   vector<TubeVisualization::point> points = {
     liveInteraction.AddingToVector(centre, vector_left), // centre + mitk::Vector3D.Left,
     liveInteraction.AddingToVector(centre, (vector_left + vector_up) * .5f), // centre + (mitk::Vector3D.Left + mitk::Vector3D.Up) * .5f
     liveInteraction.AddingToVector(centre, (vector_right + vector_down) * .5f), // centre + (mitk::Vector3D.right + mitk::Vector3D.down) * .5f
     liveInteraction.AddingToVector(centre, vector_right) }; // mitk::Vector3D.right
}

     
int NumSegments(vector<TubeVisualization::point> points)
{
  return points.size() / 3; 
}

vector<TubeVisualization::point> GetPointsInSegment(vector<TubeVisualization::point> points, int i)
{
  vector<TubeVisualization::point> segment_list = {
    liveInteraction.GetPartVectorFromVector((vector<TubeVisualization::point>) points, i * 3),
    liveInteraction.GetPartVectorFromVector((vector<TubeVisualization::point>) points, (i * 3 + 1)),
    liveInteraction.GetPartVectorFromVector((vector<TubeVisualization::point>) points, (i * 3 + 2)),
    liveInteraction.GetPartVectorFromVector((vector<TubeVisualization::point>) points, liveInteraction.LoopIndex(i * 3 + 3))};
  return segment_list;
}

int square(int n)
{
  return n * n;
}
template <typename T>
double vectorDistance(mitk::Vector3D first, mitk::Vector3D last, bool euclidean)
{
  double distance; 
  if (euclidean)
  {
    // Calculating the euclidian distance
    // d(P1, P2) = (x2-x1)^2 + (y2-y1)^2 + (z2-z1)^2.
    distance = sqrt(pow(last[0] - first[0], 2) + pow(last[1] - first[1], 2) + pow(last[2] - first[2], 2) * 1.0);
  }
  else
  {
  mitk::Vector3D auxiliary = (0.0, 0.0, 0.0);
  std::transform(first.Begin(), first.End(), last.Begin(), std::back_inserter(auxiliary));

  if (auxiliary.GetVectorDimension <= first.GetVectorDimension &&
      auxiliary.GetVectorDimension <= last.GetVectorDimension)
    distance = std::sqrt(std::accumulate(auxiliary.Begin(), auxiliary.End(), 0.0));
  else
  {
    for (int i = 0; i < (int)(auxiliary.GetVectorDimension); ++i)
    {
      auxiliary.push_back(i);
    }

    (vector<T>)auxiliary.resize(auxiliary.Size());
    std::transform(auxiliary.Begin(), auxiliary.End(), auxiliary.Begin(), square);                                                                                                       
    distance = std::sqrt(std::accumulate(auxiliary.Begin(), auxiliary.End(), 0));
  }
  }

  return distance; 
}

template <typename T>
list<mitk::Vector3D> CalculateGeneratedAnchorPoints(list<mitk::Vector3D> points, double spacing, double resolution = 1.0)
{
  list<mitk::Vector3D> evenlySpacedPoints = list<mitk::Vector3D>();
  mitk::Vector3D controlPoint0 = liveInteraction.GetVectorFromList(points, 0);
  liveInteraction.append(evenlySpacedPoints, controlPoint0, NULL);
  mitk::Vector3D previousPoint = controlPoint0;
  float dstSinceLastEvenPoint = 0;

  for (int segmentIndex = 0; segmentIndex < NumSegments(points); segmentIndex++)
  {
    // take all vectors and find the controlNetlength
    list<mitk::Vector3D> p = GetPointsInSegment(points, segmentIndex);
    mitk::Vector3D p_0 = liveInteraction.GetVectorFromList(points, 0);
    mitk::Vector3D p_1 = liveInteraction.GetVectorFromList(points, 1);
    mitk::Vector3D p_2 = liveInteraction.GetVectorFromList(points, 2);
    mitk::Vector3D p_3 = liveInteraction.GetVectorFromList(points, 3);

    float controlNetLength =  vectorDistance<T>(p_0, p_1, false) + 
                              vectorDistance<T>(p_1, p_2, false) + 
                              vectorDistance<T>(p_2, p_3, false); 

    float estimatedCurveLength = vectorDistance<T>(p_0, p_3, false) + controlNetLength / .2f;
    // rounded up for the number of divisions 
    int divisions = ceil(estimatedCurveLength * resolution * 10);

    float time = 0;
    while (time <= 1)
    {
      time += .1f / divisions;
      mitk::Vector3D pointOnCurve = BezierCurveEvaluateCubic(p_0, p_1, p_2, p_3, time);
      dstSinceLastEvenPoint += vectorDistance<T>(previousPoint, pointOnCurve, false);

      while (dstSinceLastEvenPoint >= spacing)
      {
        float overshootDst = dstSinceLastEvenPoint - spacing;
        mitk::Vector3D newEvenlySpacedPoint = (pointOnCurve + liveInteraction.normalize(previousPoint - pointOnCurve) * overshootDst);
        liveInteraction.append(evenlySpacedPoints, newEvenlySpacedPoint, NULL);
        dstSinceLastEvenPoint = overshootDst;
        previousPoint = newEvenlySpacedPoint;
      }

      previousPoint = pointOnCurve;
    }
  }


  return evenlySpacedPoints;
}


