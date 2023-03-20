#ifndef SplineLiveInteractionEditor_h
#define SplineLiveInteractionEditor_h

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

  struct point
  {
    double x;
    double y;
    double z;
  };

  LiveInteractionEditor();

  ~LiveInteractionEditor();

  vector<point> AddRange(vector<point> m_points, unsigned int toadd);

  double magnitute(vector<point> inputVec);

  void ToggleClosed();

  vector<LiveInteractionEditor::point> GetPartVectorFromVector(vector<LiveInteractionEditor::point> vectorlist,
                                                               int idx);

  void AutoSetAllControlPoints();

  void AnchorControlPointsAutoSet(vector<point> anchor_points, unsigned int anchorInd);

  void AnchorControlPointsAutoSet(vector<point> anchor_points, unsigned int anchorInd);

  bool getAutoSetCtrPoints();

  bool setAutoSetCtrPoints(vector<point> &center_point, vector<point> &anchor_points,
                                                  bool reset);
  int LoopIndex(int i);

  vector<point> normalize(vector<point> input_vector);

  bool SplineLiveInteraction(vector<point> &center_point, vector<point> &anchor_points);

  vector<point> RemoveRange(vector<point> vectortoerase, unsigned int firsttoremove, unsigned int lasttoremove);

  template <typename L, typename R>
  L append(L &lhs, R const &rhs, int idx);

  vector<point> AddingToVector(vector<point> curr_points, vector<point> points_to_add);

  vector<point> RemovingFromVec(vector<point> curr_points, vector<point> points_to_sub);

  LiveInteractionEditor::point GetPointFromVector(vector<LiveInteractionEditor::point> vectorlist, int idx);
  
  void AllAffectedControlPointsAutoSet(unsigned int updatedAnchorIndex);

  void AutoSetStartAndEndControls();

};

#endif SplineLiveInteractionEditor_h;
