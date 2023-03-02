#ifndef SplineOptimisationCalc
#define SplineOptimisationCalc

#include<vector>
#include<mitkVector.h>

enum Node_e
{
  eUNIFORM,
  eOPEN_UNIFORM ///< Connected to the first and last control points
};
using namespace std;
using namespace mitk;
class Calc
{

  public:
  std::vector<std::vector<double>> data_src; // 
  std::size_t n;                             // 

  bool calc_a(std::vector<double> &,
              std::vector<double> &); // a 
  bool calc_b(std::vector<double> &,
              std::vector<double> &); //  b 
  bool calc_c(std::vector<double> &,
              std::vector<double> &); //  c 
  bool calc_d(std::vector<double> &,
              std::vector<double> &); //  d 
  bool calc_h(std::vector<std::vector<double>> &,
              std::vector<double> &); //  h 
  bool calc_v(std::vector<std::vector<double>> &,
              std::vector<double> &); //  v 
  bool calc_w(std::vector<std::vector<double>> &, std::vector<double> &,
              std::vector<double> &); //  w 
  bool gen_mtx(std::vector<double> &, std::vector<double> &,
               std::vector<std::vector<double>> &); // 
  bool solve_gauss_jordan(std::vector<std::vector<double>> &,
                          std::vector<double> &); // Gauss-Jordan 
  unsigned int search_i(double);                  // 

  Calc(std::vector<std::vector<double>> &data_src) : data_src(data_src), n(get_size()) {} 
  ~Calc();

  unsigned int get_size();


  bool interpolate_spline(std::vector<std::vector<double>> &,
                          std::vector<std::vector<double>> &); 

  bool bspline_optimisation(std::vector<std::vector<double>> &data_src, 
                            std::vector<std::vector<double>> &data_res);

  mitk::Vector3D lerp_mitk(mitk::Vector3D a, mitk::Vector3D b, float t);

  mitk::Vector3D mitkQuadraticInterpolation(mitk::Vector3D a, mitk::Vector3D b, mitk::Vector3D c, float t);

  mitk::Vector3D mitkCublicInterpolation(mitk::Vector3D a, mitk::Vector3D b, mitk::Vector3D c, float t);

  template <typename T>
  vector<T> lerp_generic(vector<T> &a, vector<T> &b, float t);
  template <typename T>
  vector<T> quadraticInterpolation(vector<T> a, vector<T> b, vector<T> c, float t);
  template <typename T>
  vector<T> cublicInterpolation(vector<T> a, vector<T> b, vector<T> c, vector<T> d, float t);

};




#endif
