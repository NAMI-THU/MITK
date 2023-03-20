#ifndef SplineOptimisationCalc_h
#define SplineOptimisationCalc_h

#include<vector>
#include<mitkVector.h>
#include <QmitkAbstractView.h>
#include <mitkIRenderWindowPartListener.h>
#include <ui_SplineVisualisationTPMeasurmentsControls.h>
#include <ep/include/ITK-5.2/itksys/SystemTools.hxx>

enum Node_e
{
  eUNIFORM,
  eOPEN_UNIFORM ///< Connected to the first and last control points
};
using namespace std;
class SplineOptimisationCalc 
{

  public:
  struct point
  {
    double x;
    double y;
    double z;
  };

  std::vector<std::vector<double>> data_src; // 
  std::size_t n;                             // 
  Ui::SplineVisualisationTPMeasurmentsControls m_Controls; 

  SplineOptimisationCalc(); 
  virtual ~SplineOptimisationCalc();

  unsigned int get_size();

  unsigned int set_size();


  bool interpolate_spline(std::vector<std::vector<double>> &, std::vector<std::vector<double>> &);
 

  std::vector<point> bspline_optimisation(std::vector<point> &data_src, 
                                          std::vector<point> &data_res);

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




#endif SplineOptimisationCalc_h
