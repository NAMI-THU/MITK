#ifndef SplineLiveInteractionEditor
#define SplineLiveInteractionEditor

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

using namespace std;

class LiveInteractionEditor
{


public:

  LiveInteractionEditor();

  ~LiveInteractionEditor();

  mitk::Vector3D AddRange(mitk::Vector3D points, unsigned int toadd);

  double magnitute(mitk::Vector3D inputVec);

  void ToggleClosed();

  void AutoSetAllControlPoints();

  void AnchorControlPointsAutoSet(list<mitk::Vector3D> anchor_points, unsigned int anchorInd);

  bool getAutoSetCtrPoints();

 bool setAutoSetCtrPoints(mitk::Vector3D &center_point,
                                                  mitk::Vector3D &anchor_points,
                                                  bool reset);
  int LoopIndex(int i);

  mitk::Vector3D normalize(mitk::Vector3D input_vector);

  bool SplineLiveInteraction(mitk::Vector3D &center_point, mitk::Vector3D &anchor_points);

  mitk::Vector3D RemoveRange(mitk::Vector3D vectortoerase, unsigned int firsttoremove, unsigned int lasttoremove);

  template <typename L, typename R>
  L append(L &lhs, R const &rhs, int idx);

  mitk::Vector3D AddingToVector(mitk::Vector3D curr_points, mitk::Vector3D points_to_add);

  mitk::Vector3D RemovingFromVec(mitk::Vector3D curr_points, mitk::Vector3D points_to_sub);
  
  mitk::Vector3D GetVectorFromList(list<mitk::Vector3D> vectorlist, int idx);

  void AllAffectedControlPointsAutoSet(unsigned int updatedAnchorIndex);

  void AutoSetStartAndEndControls();

};

#endif;
