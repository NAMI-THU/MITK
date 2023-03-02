#include "SplineOptimisationCalc.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>
#include <functional>
#include <algorithm>
#include <mitkVector.h>


/**
 * @brief       Get array size
 *
 * @return     (unsigned int)
 */
unsigned int Calc::get_size()
{
  return data_src.size();
}

Calc::~Calc() {}

/**
/*
 * @brief LERP - Linear Interpolation
 *
 * @return linear interpolated std::vector<double>
 *
 */
template <typename T>
vector<T> Calc::lerp_generic(vector<T>& a, vector<T>& b, float t)
{
  vector<T> difference_a_b;
  sort(a.begin(), a.end());
  sort(b.begin(), b.end());
  set_difference(a.begin(), a.end(), b.begin(), b.end(), back_inserter(difference_a_b));
  vector<T> temp_result = std::transform(
  difference_a_b.begin(), difference_a_b.end(), difference_a_b.begin(), std::bind1st(std::multiplies<T>(), t));
  vector<T> result = std::transform(a.begin(), a.end(), temp_result.begin(), temp_result.begin(), std::plus<T>());
  return result;
}



mitk::Vector3D lerp_mitk(mitk::Vector3D a, mitk::Vector3D b, float t)
{
  mitk::Vector3D difference_a_b;
  sort(a.Begin(), a.End());
  sort(b.Begin(), b.End());
  set_difference(a.Begin(), a.End(), b.Begin(), b.End(), back_inserter(difference_a_b));
  mitk::Vector3D temp_result = std::transform(difference_a_b.Begin(),
                                              difference_a_b.End(),
                                              difference_a_b.Begin(),
                                              std::bind(std::multiplies<mitk::Vector3D>(), t));
  mitk::Vector3D result = std::transform(a.Begin(), a.End(), temp_result.Begin(), temp_result.Begin(), std::plus<mitk::Vector3D>());
  return result;
}


template <typename T>
vector<T> Calc::quadraticInterpolation(vector<T> a, vector<T> b, vector<T> c, float t) {
  vector<T> temp_a = lerp(a, b, t);
  vector<T> temp_b = lerp(a, c, t);
  return lerp(temp_a, temp_b, t);
}

mitk::Vector3D mitkQuadraticInterpolation(mitk::Vector3D a, mitk::Vector3D b, mitk::Vector3D c, float t)
{
  mitk::Vector3D temp_a = lerp_mitk(a, b, t);
  mitk::Vector3D temp_b = lerp_mitk(a, c, t);
  return lerp_mitk(temp_a, temp_b, t);
}

template <typename T>
vector<T> Calc::cublicInterpolation(vector<T> a, vector<T> b, vector<T> c, vector<T> d, float t)
{
    vector<T> temp_a = quadraticInterpolation(a, b, c, t);
    vector<T> temp_b = quadraticInterpolation(b, c, d, t);
    return lerp(temp_a, temp_b, t);
}

mitk::Vector3D mitkCublicInterpolation(mitk::Vector3D a, mitk::Vector3D b, mitk::Vector3D  c, float t)
{
  mitk::Vector3D temp_a = lerp_mitk(a, b, t);
  mitk::Vector3D temp_b = lerp_mitk(a, c, t);
  return lerp_mitk(temp_a, temp_b, t);
}
}