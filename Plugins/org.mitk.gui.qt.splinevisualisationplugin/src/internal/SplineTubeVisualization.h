#ifndef SplineTubeVisualizationEditor
#define SplineTubeVisualizationEditor

#include <cmath>
#include <iterator>
#include <list>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>
#include <functional>
#include <algorithm>
#include <mitkPixelTypeList.h>
#include <numeric>
#include <mitkVector.h>
#include <stdexcept>
#include <internal/SplineOptimisationCalc.h>

using namespace std;
//using namespace mitk;

class TubeVisualization
{

public:

     struct point
  {
    double x;
    double y;
    double z;
  };

	TubeVisualization();

	~TubeVisualization();

	SplineOptimisationCalc splineOptimisationCalc;

	mitk::Vector3D BezierCurveEvaluateCubic(
    mitk::Vector3D vector1, mitk::Vector3D vector2, mitk::Vector3D vector3, mitk::Vector3D vector4, float time);

	mitk::Vector3D BezierCurveEvaluateQuadratic(mitk::Vector3D &vector1,
                                              mitk::Vector3D &vector2,
                                              mitk::Vector3D &vector3,
                                              float time);

     void Path(mitk::Vector3D centre);

     template <typename T>
     double vectorDistance(mitk::Vector3D first, mitk::Vector3D last, bool euclidean);

     template <typename T>
     vector<mitk::Vector3D> CalculateGeneratedAnchorPoints(vector<mitk::Vector3D> points,
                                                          double spacing,
                                                          double resolution = 1);


    protected:


private:

};


#endif;

