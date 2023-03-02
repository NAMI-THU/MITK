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
#include <mitkPixelTypeList.h>
#include <numeric>
#include <mitkVector.h>
#include <stdexcept>
#include <optional>

using namespace std;
bool isClosed;
bool autoSetControlpoints;
list< mitk::Vector3D > points;
list<mitk::Vector3D> anchor_points;

mitk::Vector3D testvector;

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
void LiveInteractionEditor::AnchorControlPointsAutoSet(list<mitk::Vector3D> anchor_points,
                                                       unsigned int anchorInd)
{
  list<mitk::Vector3D>::iterator anchorPosIter = points.begin();
  std::advance(anchorPosIter, anchorInd);
  mitk::Vector3D anchorPos;
  mitk::Vector3D dir = (0.0, 0.0, 0.0);
  list<double> neighbourDistances(2, 0.0);


  if (anchorInd - 3 >= 0 || isClosed)
  {
    //mitk::Vector3D offset = anchor_points[LoopIndex(anchorInd - 3)] - anchorPos;
    unsigned int idx = LoopIndex(anchorInd - 3);
    mitk::Vector3D anchor_point = LiveInteractionEditor::GetVectorFromList(anchor_points, idx); 

    std::transform(anchor_point.Begin(), anchor_point.End(),
                   anchorPos.Begin(),
                   anchorPos.Begin(),
                   std::minus<double>());
    
    mitk::Vector3D offset_neg;
    mitk::Vector3D points_front = GetVectorFromList(points, idx);
    std::advance(points_front, idx);

    std::set_difference(points_front.Begin(), points_front.End(), anchorPos.Begin(),
                        anchorPos.End(), std::back_inserter(offset_neg));

    dir = LiveInteractionEditor::AddingToVector(dir, normalize(offset_neg));

    neighbourDistances.assign(0, LiveInteractionEditor::magnitute(offset_neg));
  }
  if (anchorInd + 3 >= 0 || isClosed)
  {
    mitk::Vector3D offset_pos;
    unsigned int idx = LoopIndex(anchorInd + 3); // anchor_points[LoopIndex(anchorInd + 3)] - anchorPos;
    offset_pos = GetVectorFromList(anchor_points, idx);
    offset_pos = RemovingFromVec(offset_pos, anchorPos);

    dir = LiveInteractionEditor::RemoveRange(
          normalize(offset_pos), 
          static_cast<unsigned int>(0.0), 
          static_cast<unsigned int> (dir.Size()));

    neighbourDistances.assign(1, -(LiveInteractionEditor::magnitute(offset_pos)));
  }

  dir = normalize(dir);

  for (int i = 0; i < 2; i++)
  {
    int controlIndex = anchorInd + i * 2 - 1;
    if (controlIndex >= 0 && controlIndex < points.size() || isClosed)
    {
      auto i_neighbourDistances = neighbourDistances.begin();
      std::advance(i_neighbourDistances, i);
      auto temp_idx = anchorPos + dir * (*i_neighbourDistances) * .5f;
      mitk::Vector3D single_point = GetVectorFromList(points, LoopIndex(controlIndex));
      LiveInteractionEditor::append(single_point, points, LoopIndex(controlIndex));
      // points[LoopIndex(controlIndex)] = anchorPos + dir * (*i_neighbourDistances) * .5f;

    }
  }
  for (auto vect : anchor_points)
  {
    LiveInteractionEditor::append(vect, points, NULL);
  }
}



 bool LiveInteractionEditor::getAutoSetCtrPoints(){
  return autoSetControlpoints;
}

 bool LiveInteractionEditor::setAutoSetCtrPoints(mitk::Vector3D &center_point, mitk::Vector3D &anchor_points, bool reset)
{
   reset = true;

   if (autoSetControlpoints == TRUE && center_point.Length != 0 && center_point.GetNumberOfComponents != 0 
       &&
      anchor_points.Length != 0 && anchor_points.GetNumberOfComponents != 0)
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
bool LiveInteractionEditor::SplineLiveInteraction(mitk::Vector3D &center_point, mitk::Vector3D &anchor_points)
{
  return true;
}
/**
 * @brief Remove certain Range (vector) from vector  
 *
 * @return     (unsigned int)
 */
mitk::Vector3D LiveInteractionEditor::RemoveRange(mitk::Vector3D vectortoerase,
                                                  unsigned int firsttoremove,
                                                  unsigned int lasttoremove) {
  auto first = vectortoerase.Begin() + firsttoremove;
  auto last = vectortoerase.Begin() + lasttoremove + vectortoerase.Size();
 // vectortoerase.erase(first, last);
 //vectortoerase.erase(vectortoerase.Begin() + (vectortoerase.Size() - toremove), vectortoerase.End());
  return std::remove(first, last, lasttoremove);
}

mitk::Vector3D LiveInteractionEditor::AddRange(mitk::Vector3D vectorToPush, unsigned int toadd) {
  auto first = vectorToPush.Begin() + toadd;
  auto last = vectorToPush.Begin() + vectorToPush.Size();
  vectorToPush.Fill(toadd);
  // change if need to be
  //fill(vectorToPush.Begin(), vectorToPush.End(), toadd);
  return vectorToPush;
}

double LiveInteractionEditor::magnitute(mitk::Vector3D inputVec) {
  return std::accumulate(inputVec.Begin(), inputVec.End(), 0.0, inputVec[0] + inputVec[1] + inputVec[2]);
}

void LiveInteractionEditor::ToggleClosed()
{
  bool isClosed = !(isClosed);
  unsigned int i = 0;

  if (isClosed){

    // points.Add(points[points.Count - 1] * 2 - points[points.Count - 2]);
    mitk::Vector3D idx_point = LiveInteractionEditor::GetVectorFromList(points, i);
    mitk::Vector3D fst_control_point = LiveInteractionEditor::GetVectorFromList(points, points.size() - 1);
    mitk::Vector3D snd_control_point = LiveInteractionEditor::GetVectorFromList(points, points.size() - 2);
    fst_control_point = fst_control_point * 2;
    fst_control_point = RemovingFromVec(fst_control_point, snd_control_point);
    LiveInteractionEditor::append(points, fst_control_point, NULL);

    // points.Add(points[0] * 2 - points[1]);
    fst_control_point = LiveInteractionEditor::GetVectorFromList(points, 0);
    fst_control_point = fst_control_point * 2;
    snd_control_point = LiveInteractionEditor::GetVectorFromList(points, 1);
    mitk::Vector3D thd_control_point = fst_control_point - snd_control_point;
    LiveInteractionEditor::append(points, thd_control_point, NULL);

    if (autoSetControlpoints)
    {
      LiveInteractionEditor::AnchorControlPointsAutoSet(points, 0);
      LiveInteractionEditor::AnchorControlPointsAutoSet(points, points.size() - 3);
    } 
  } else
  {
    mitk::Vector3D ctr_point_removed = LiveInteractionEditor::GetVectorFromList(points, 0); 

    ctr_point_removed = LiveInteractionEditor::RemoveRange(ctr_point_removed, 
                                                            static_cast<unsigned int>(points.size() - 2), 
                                                            static_cast<unsigned int>(2));

    LiveInteractionEditor::append(ctr_point_removed, points, NULL);
    //points = LiveInteractionEditor::RemoveRange(points, points.size() - 2, 2);

  }
}

mitk::Vector3D LiveInteractionEditor::AddingToVector(mitk::Vector3D curr_points, 
                                                     mitk::Vector3D points_to_add)
{
   std::transform(curr_points.Begin(), curr_points.End(), points_to_add.Begin(), points_to_add.End(), std::plus<mitk::Vector3D>());
    //curr_points.insert(curr_points.end(), points_to_add.begin(), points_to_add.end());
   return curr_points;

}

mitk::Vector3D LiveInteractionEditor::RemovingFromVec(mitk::Vector3D curr_points, mitk::Vector3D points_to_sub)
{
  std::transform(
    curr_points.Begin(), curr_points.End(), points_to_sub.Begin(), points_to_sub.End(), std::minus<mitk::Vector3D>());
  // curr_points.insert(curr_points.end(), points_to_add.begin(), points_to_add.end());
  return curr_points;
}

mitk::Vector3D LiveInteractionEditor::GetVectorFromList(list<mitk::Vector3D> vectorlist, int idx)
{
  int pos_i = 0;
  list<mitk::Vector3D>::iterator iter;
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
    if (i >= 0 && i < points.size() || isClosed)
    {
      LiveInteractionEditor::AnchorControlPointsAutoSet(points, LoopIndex(i));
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
    mitk::Vector3D fst_control_point = LiveInteractionEditor::GetVectorFromList(points, 0);
    mitk::Vector3D snd_control_point = LiveInteractionEditor::GetVectorFromList(points, 2);
    mitk::Vector3D anchor_point = (fst_control_point + snd_control_point) * .5f;
    LiveInteractionEditor::append(points, anchor_point, 1);
    // points[points.size() - 2] = (points[points.size() - 1] + points[points.size() - 3]) * .5f;
    fst_control_point = LiveInteractionEditor::GetVectorFromList(points, points.size() - 1);
    snd_control_point = LiveInteractionEditor::GetVectorFromList(points, points.size() - 3);
    anchor_point = (fst_control_point + snd_control_point) * .5f;
    LiveInteractionEditor::append(points, anchor_point, points.size() - 2);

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
  for (int i = 0; i < points.size(); i += 3)
  {
    LiveInteractionEditor::AnchorControlPointsAutoSet(anchor_points, i);
  }

  LiveInteractionEditor::AutoSetStartAndEndControls();
}

int LiveInteractionEditor::LoopIndex(int i)
{
  return (i + points.size()) % points.size();
}

mitk::Vector3D LiveInteractionEditor::normalize(mitk::Vector3D input_vector) {
  return input_vector.Normalize();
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
bool AutoSetAnchorControlPoints(mitk::Vector3D &center_point,
                                                    mitk::Vector3D &anchor_points, 
                                                    unsigned int anchorInd)
{
  bool autoSetControlPoints{};
  std::mitk::Vector3D anchorPositon = anchor_points[anchorInd];
  std::mitk::Vector3D direction; 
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

    std::mitk::Vector3D offset = center_point[loopIndex(anchorInd + 3) - anchorPositon];

    LiveInteractionEditor::append(direction, LiveInteractionEditor::normalize(offset));
    neighboring_Distance[0] = offset.magnitude;
  }
  if (anchorInd - 3 >= 0 || isClosed){
    std::mitk::Vector3D offset = points[loopIndex(anchorInd + 3)] - anchorInd;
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



