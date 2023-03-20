#include "SplineLiveInteractionEditor.h"

#include <cmath>
#include <iterator>
#include <list>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>
#include <functional>
#include <algorithm>
#include <numeric>
#include <mitkVector.h>
#include <stdexcept>
#include <optional>

using namespace std;
bool isClosed;
bool autoSetControlpoints;
vector<LiveInteractionEditor::point> m_points;
vector<LiveInteractionEditor::point> anchor_points;
vector<LiveInteractionEditor::point> testvector;

/**
 * @brief Constructor
 *
 * @return     (unsigned int)
 */
LiveInteractionEditor::LiveInteractionEditor() {
  LiveInteractionEditor liveInteractionEditor = LiveInteractionEditor();
}

LiveInteractionEditor::~LiveInteractionEditor() {}


/**
 * @brief Anchor + Control point auto setup
 *
 * @return  void
 */
void LiveInteractionEditor::AnchorControlPointsAutoSet(vector<point> anchor_points,
                                                       unsigned int anchorInd)
{
  vector<point>::iterator anchorPosIter = m_points.begin();
  std::advance(anchorPosIter, anchorInd);
  vector<point> anchorPos;
  vector<point> dir = {{0.0, 0.0, 0.0}};
  vector<double> neighbourDistances(2, 0.0);

  if (anchorInd - 3 >= 0 || isClosed)
  {
    //vector<point> offset = anchor_points[LoopIndex(anchorInd - 3)] - anchorPos;
    unsigned int idx = LoopIndex(anchorInd - 3);
    vector<point> anchor_point = LiveInteractionEditor::GetPartVectorFromVector(anchor_points, idx); 

    std::transform(anchor_point.begin(), anchor_point.end(),
                   anchorPos.begin(),
                   anchorPos.begin(),
                   std::minus<point>());

    
    vector<point> offset_neg;
    vector<point> points_front = GetPartVectorFromVector(m_points, idx);
    std::advance(points_front, idx);

    std::set_difference(points_front.begin(), points_front.end(), anchorPos.begin(),
                        anchorPos.end(), std::back_inserter(offset_neg));

    dir = LiveInteractionEditor::AddingToVector(dir, normalize(offset_neg));

    neighbourDistances.assign(0, LiveInteractionEditor::magnitute(offset_neg));
  }
  if (anchorInd + 3 >= 0 || isClosed)
  {
    vector<point> offset_pos;
    unsigned int idx = LoopIndex(anchorInd + 3); // anchor_points[LoopIndex(anchorInd + 3)] - anchorPos;
    offset_pos = GetPartVectorFromVector(anchor_points, idx);
    offset_pos = RemovingFromVec(offset_pos, anchorPos);

    dir = LiveInteractionEditor::RemoveRange(
          normalize(offset_pos), 
          static_cast<unsigned int>(0.0), 
          static_cast<unsigned int> (dir.size()));

    neighbourDistances.assign(1, -(LiveInteractionEditor::magnitute(offset_pos)));
  }

  dir = normalize(dir);

  for (int i = 0; i < 2; i++)
  {
    int controlIndex = anchorInd + i * 2 - 1;
    if (controlIndex >= 0 && controlIndex < m_points.size() || isClosed)
    {
      auto i_neighbourDistances = neighbourDistances.begin();
      std::advance(i_neighbourDistances, i);
      auto temp_idx = anchorPos + dir.begin()[0] * (*i_neighbourDistances) * .5f;
      vector<point> single_point = GetPartVectorFromVector(m_points, LoopIndex(controlIndex));
      LiveInteractionEditor::append(single_point, m_points, LoopIndex(controlIndex));
      // points[LoopIndex(controlIndex)] = anchorPos + dir * (*i_neighbourDistances) * .5f;

    }
  }
  for (auto vect : anchor_points)
  {
    LiveInteractionEditor::append(vect, m_points, NULL);
  }
}



 bool LiveInteractionEditor::getAutoSetCtrPoints(){
  return autoSetControlpoints;
}

 bool LiveInteractionEditor::setAutoSetCtrPoints(vector<point> &center_point, vector<point> &anchor_points, bool reset)
{
   reset = true;

   if (autoSetControlpoints == TRUE && center_point.size() != 0 && center_point.capacity() != 0 
       &&
       anchor_points.size() != 0 && anchor_points.capacity() != 0)
    {
    autoSetControlpoints = reset;
    if (autoSetControlpoints)
    {
      AutoSetAllControlPoints();
    }
  }
}

/**
 * @brief Setup Method
 *
 * @return     (boolean)
 */
bool LiveInteractionEditor::SplineLiveInteraction(vector<point> &center_point, vector<point> &anchor_points)
{
  return true;
}
/**
 * @brief Remove certain Range (vector) from vector  
 *
 * @return     (unsigned int)
 */
vector<LiveInteractionEditor::point> LiveInteractionEditor::RemoveRange(vector<point> vectortoerase,
                                                  unsigned int firsttoremove,
                                                  unsigned int lasttoremove) {
  auto first = vectortoerase.begin() + firsttoremove;
  auto last = vectortoerase.begin() + lasttoremove + vectortoerase.size();
 // vectortoerase.erase(first, last);
  // std::remove(first, last, lasttoremove)
  auto result = vectortoerase.erase(vectortoerase.begin() + (vectortoerase.size() - last), vectortoerase.end());

  return ;
}
/**
 * @brief Add certain Range (vector) to vector
 *
 * @return     (unsigned vector<point>)
 */
vector<LiveInteractionEditor::point> LiveInteractionEditor::AddRange(vector<point> vectorToPush, unsigned int toadd)
{
  auto first = vectorToPush.begin() + toadd;
  auto last = vectorToPush.begin() + vectorToPush.size();
  vectorToPush.fill(toadd);

  // change if need to be
  //fill(vectorToPush.Begin(), vectorToPush.End(), toadd);
  return vectorToPush;
}

double LiveInteractionEditor::magnitute(vector<point> inputVec) {
  auto x = inputVec.begin()[0].x;
  auto y = inputVec.begin()[0].y;
  auto z = inputVec.begin()[0].z;
  return std::accumulate(inputVec.begin(), inputVec.end(), 0.0, x + y + z);
}

void LiveInteractionEditor::ToggleClosed()
{
  bool isClosed = !(isClosed);
  unsigned int i = 0;

  if (isClosed){

    // points.Add(points[points.Count - 1] * 2 - points[points.Count - 2]);
    vector<point> idx_point = LiveInteractionEditor::GetPartVectorFromVector(m_points, i);
    vector<point> fst_control_point = LiveInteractionEditor::GetPartVectorFromVector(m_points, m_points.size() - 1);
    vector<point> snd_control_point = LiveInteractionEditor::GetPartVectorFromVector(m_points, m_points.size() - 2);
    fst_control_point.begin()[0].x * 2;
    fst_control_point.begin()[0].y * 2;
    fst_control_point.begin()[0].z * 2;
    fst_control_point = RemovingFromVec(fst_control_point, snd_control_point);
    LiveInteractionEditor::append(m_points, fst_control_point, NULL);

    // points.Add(points[0] * 2 - points[1]);
    fst_control_point = LiveInteractionEditor::GetPartVectorFromVector(m_points, 0);
    fst_control_point.begin()[0].x * 2;
    fst_control_point.begin()[0].y * 2;
    fst_control_point.begin()[0].z * 2;
    snd_control_point = LiveInteractionEditor::GetPartVectorFromVector(m_points, 1);
    vector<point> thd_control_point = fst_control_point.begin()[0] - snd_control_point.begin()[0];

    LiveInteractionEditor::append(m_points, thd_control_point, NULL);

    if (autoSetControlpoints)
    {
      LiveInteractionEditor::AnchorControlPointsAutoSet(m_points, 0);
      LiveInteractionEditor::AnchorControlPointsAutoSet(m_points, m_points.size() - 3);
    } 
  } else
  {
    point ctr_point_removed = LiveInteractionEditor::GetPointFromVector(m_points, 0); 

    ctr_point_removed = LiveInteractionEditor::RemoveRange(ctr_point_removed, 
                                                            static_cast<unsigned int>(m_points.size() - 2), 
                                                            static_cast<unsigned int>(2));

    LiveInteractionEditor::append(ctr_point_removed, m_points, NULL);
    //points = LiveInteractionEditor::RemoveRange(points, points.size() - 2, 2);

  }
}

vector<LiveInteractionEditor::point> LiveInteractionEditor::GetPartVectorFromVector(
  vector<LiveInteractionEditor::point> vectorlist, int idx)
{
  int pos_i = 0;
  vector<LiveInteractionEditor::point>::iterator iter;
  vector<LiveInteractionEditor::point> outputlist;

  for (iter = vectorlist.begin(); iter != vectorlist.end(); ++iter)
  {
    pos_i++;
    if (pos_i == idx) 
    {
      outputlist.push_back(*iter);
      return outputlist;
    }
  }
}


vector<LiveInteractionEditor::point> LiveInteractionEditor::AddingToVector(vector<point> curr_points, 
                                                     vector<point> points_to_add)
{
   std::transform(curr_points.begin(), curr_points.end(), points_to_add.begin(), points_to_add.end(), std::plus<vector<point>>());
    //curr_points.insert(curr_points.end(), points_to_add.begin(), points_to_add.end());
   return curr_points;

}

vector<LiveInteractionEditor::point> LiveInteractionEditor::RemovingFromVec(
  vector<LiveInteractionEditor::point> curr_points, vector<LiveInteractionEditor::point> points_to_sub)
{
  std::transform(
    curr_points.begin(), curr_points.end(), points_to_sub.begin(), points_to_sub.end(), std::minus<point>());
  // curr_points.insert(curr_points.end(), points_to_add.begin(), points_to_add.end());
  return curr_points;
}

LiveInteractionEditor::point LiveInteractionEditor::GetPointFromVector(
  vector<LiveInteractionEditor::point> vectorlist, int idx)
{
  int pos_i = 0;
  vector<LiveInteractionEditor::point>::iterator iter;
  for (iter = vectorlist.begin(); iter != vectorlist.end(); ++iter)
  {
    pos_i++;
    if (pos_i == idx ) // && *iter == idx
    {
      return *iter;
    }
  }
}

void LiveInteractionEditor::AllAffectedControlPointsAutoSet(unsigned int updatedAnchorIndex)
{
  for (int i = updatedAnchorIndex - 3; i <= updatedAnchorIndex + 3; i += 3)
  {
    if (i >= 0 && i < m_points.size() || isClosed)
    {
      LiveInteractionEditor::AnchorControlPointsAutoSet(m_points, LoopIndex(i));
    }
  }
  LiveInteractionEditor::AutoSetStartAndEndControls();
}


void LiveInteractionEditor::AutoSetStartAndEndControls()
{
  if (!(isClosed))
  {
    // anchor point = 1st control point + 2nd control point
    // points[1] = (points[0] + points[2]) * .5f;
    point fst_control_point = LiveInteractionEditor::GetPointFromVector(m_points, 0);
    point snd_control_point = LiveInteractionEditor::GetPointFromVector(m_points, 2);
    double anchor_point_x = (fst_control_point.x + snd_control_point.x) * .5f;
    double anchor_point_y = (fst_control_point.y + snd_control_point.y) * .5f;
    double anchor_point_z = (fst_control_point.z + snd_control_point.z) * .5f;
    point anchor_point = {anchor_point_x, anchor_point_y, anchor_point_z};
    LiveInteractionEditor::append(m_points, anchor_point, 1);
    // points[points.size() - 2] = (points[points.size() - 1] + points[points.size() - 3]) * .5f;
    fst_control_point = LiveInteractionEditor::GetPointFromVector(m_points, m_points.size() - 1);
    snd_control_point = LiveInteractionEditor::GetPointFromVector(m_points, m_points.size() - 3);
    double anchor_point_x = (fst_control_point.x + snd_control_point.x) * .5f;
    double anchor_point_y = (fst_control_point.y + snd_control_point.y) * .5f;
    double anchor_point_z = (fst_control_point.z + snd_control_point.z) * .5f;
    point anchor_point = {anchor_point_x, anchor_point_y, anchor_point_z};
    LiveInteractionEditor::append(m_points, anchor_point, m_points.size() - 2);
  }
}

/*
* @brief Surrounding controlpoints 
*
* @param 
* 
* @return 
*/
void LiveInteractionEditor::AutoSetAllControlPoints()
{
  for (int i = 0; i < m_points.size(); i += 3)
  {
    LiveInteractionEditor::AnchorControlPointsAutoSet(anchor_points, i);
  }

  LiveInteractionEditor::AutoSetStartAndEndControls();
}

int LiveInteractionEditor::LoopIndex(int i)
{
  return (i + m_points.size()) % m_points.size();
}

vector<LiveInteractionEditor::point> LiveInteractionEditor::normalize(vector<point> input_vector)
{
  vector<point> output_vector; 
  vector<LiveInteractionEditor::point>::iterator iter;
  for (iter = input_vector.begin(); iter != input_vector.end(); ++iter)
  {
    double val = sqrt(iter->x * iter->x + iter->y * iter->y + iter->z * iter->z);
    iter->x /= val;
    iter->y /= val;
    iter->z /= val;
    output_vector.push_back(*iter);
  }
  return output_vector;
}
template <typename L, typename R>
L LiveInteractionEditor::append(L &lhs, R const &rhs, int idx)
{
  if (idx == NULL)
  {
    lhs.insert(lhs.end(), rhs.begin(), rhs.end());
    return lhs;
  }
  else
  {
    vector<T>::iterator iter = lhs.begin() + idx;
    lhs.insert(iter, rhs);
    return lhs;
  }
} 

template <typename T>
bool AutoSetAnchorControlPoints(vector<LiveInteractionEditor::point> &center_point,
                                vector<LiveInteractionEditor::point> &anchor_points, 
                                                    unsigned int anchorInd)
{
  bool autoSetControlPoints{};
  std::vector<LiveInteractionEditor::point> anchorPositon = anchor_points[anchorInd];
  std::vector<LiveInteractionEditor::point> direction; 
  direction.resize(10);
  std::fill(direction.begin(), direction.end(), 0);
  float neighboring_Distance[3] = {}; 

  if (anchorInd - 3 >= 0 || isClosed)
  {
    unsigned int loop_pos_anchor = \
        std::transform(loopIndex(anchorInd + 3).begin(),
                                                  loopIndex(anchorInd + 3).end(),
                                                  anchorPositon.begin(),
                                                  anchorPositon.begin(),
                                                  std::minus<T>());

    std::vector<point> offset = center_point[loopIndex(anchorInd + 3) - anchorPositon];

    LiveInteractionEditor::append(direction, LiveInteractionEditor::normalize(offset));
    neighboring_Distance[0] = offset.magnitude;
  }
  if (anchorInd - 3 >= 0 || isClosed){
    std::vector<point> offset = points[loopIndex(anchorInd + 3)] - anchorInd;
    direction -= offset.normalized;
    neighboring_Distance[1] = -offset.magnitude;
  }

  if (autoSetControlPoints)
  {
    return true;
  }
  else
  {
    return false;
  }

}



