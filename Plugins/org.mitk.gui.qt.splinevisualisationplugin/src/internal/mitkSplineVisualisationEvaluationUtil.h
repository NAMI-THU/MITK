/*============================================================================

The Medical Imaging Interaction Toolkit (MITK)

Copyright (c) German Cancer Research Center (DKFZ)
All rights reserved.

Use of this source code is governed by a 3-clause BSD license that can be
found in the LICENSE file.

============================================================================*/

#ifndef MITKSPLINEVISUALISATIONEVALUATIONUTIL_H_HEADER_INCLUDED_
#define MITKSPLINEVISUALISATIONEVALUATIONUTIL_H_HEADER_INCLUDED_

#include "mitkNavigationDataToNavigationDataFilter.h"
#include <itksys/SystemTools.hxx>
#include <mitkDataNode.h>
#include <mitkRenderWindow.h>
#include <mitkSplineVtkMapper3D.h>
#include <mitkStandaloneDataStorage.h>
#include <mitkTrackingTool.h>
#include <mitkSurfaceVtkMapper3D.h>

// VTK imports
#include <vtkParametricSpline.h>
#include <vtkTestUtilities.h>
#include <vtkTupleInterpolator.h>

class SplineVisualisationPlugin;

/**
 * \brief SplineVisualisationEvaluationUtil - A support class to fullfill the nessasary needs and methods for the main spline visualisationplugin class 
 * and deliver the output of the RSME calculation and other methods to evaluate the reults of the spline output method. 
 *
 *
 * \sa mitk::SplineVisualisationPlugin
 * \ingroup IGT //MITKIGT_EXPORT

 */
class SplineVisualisationEvaluationUtil
{
public:
	
  mitk::PointSet::Pointer m_SplineReferencePointSet; // all selected evaluated reference Points on the calculated spline
  SplineVisualisationPlugin *m_SplineVisualisationPlugin;
  mitk::StandaloneDataStorage::Pointer m_DataStorage;
  mitk::PointSet::Pointer m_CSVPointset;
  bool m_Debug;

  SplineVisualisationEvaluationUtil();
  ~SplineVisualisationEvaluationUtil();

  void SetDebug(bool setting);

  std::vector<double> CalculateAVGStandartDeviation(mitk::PointSet::Pointer groundtruth,
                                                               mitk::PointSet::Pointer measuredvalues);

  double CalculateEuclideanDistance(mitk::PointSet::Pointer groundtruth, mitk::PointSet::Pointer measuredvalues);

  mitk::Point3D CalculateMSE(mitk::PointSet::Pointer groundtruth, mitk::PointSet::Pointer measuredvalues);

  mitk::Point3D CalculateRMSE(mitk::Point3D AVGMSE);

  mitk::PointSet::Pointer KdTreeLocator(mitk::PointSet::Pointer groundtruth,
                                        mitk::PointSet::Pointer measuredvalues,
                                        bool writeToFile,
                                        std::string windowInput);

  void InitClearProps(
    mitk::BaseRenderer *renderer);

  mitk::SplineVtkMapper3D::Pointer ClearSplineVtkMapperProps(
    mitk::BaseRenderer *renderer,
    mitk::SplineVtkMapper3D::Pointer splineVtkMapper);

  mitk::SurfaceVtkMapper3D::Pointer ClearTubeVtkMapperProps(mitk::BaseRenderer *renderer,
                                                            mitk::SurfaceVtkMapper3D::Pointer tubeVtkMapper);

  double GetMinimumOfMap(std::map<double, double> inputMap);

  mitk::PointSet::Pointer GenerateAdditionalAnchorpoints(mitk::PointSet::Pointer Anchorpoints, int anchorpointsToGen);


  vtkPoints *ConvertMITKIntoVTKPointset(mitk::PointSet::Pointer pointSet);

  QString VtkQStringTextBlock(mitk::PointSet::Pointer Anchorpoints, mitk::PointSet::Pointer ReferenceSplinepoints);

  mitk::DataNode::Pointer StartReadPointSet();

  QString SearchForLogfiles();

  vtkSmartPointer<vtkTupleInterpolator> GetInterpolatedRadiusValuesFromTupleInterpolator(
    vtkSmartPointer<vtkTupleInterpolator> interpolatedRadius, mitk::PointSet::Pointer refPointSet);

   /*
   * \brief CSV Loading Functions
   */
  void ReadCSVPoints();

  mitk::PointSet::Pointer GenerateSplinePoints(vtkParametricSpline *parametricspline,
                                               mitk::PointSet::Pointer Anchorpoints,
                                               double iteration_range);

  void WriteToCSVFile(mitk::PointSet::Pointer input);

  mitk::PointSet::Pointer GetCSVPointset();

  void SetCSVPointset(mitk::PointSet::Pointer input);


  /*
   * \brief dynamically adjusts the bais, tention and continuity for the current spline
   */
  mitk::PointSet::Pointer GetKochanekOptimisations(
    vtkSmartPointer<vtkParametricSpline> parametricspline,
    mitk::PointSet::Pointer splinePointSet,
    double currentRefDoubleSelection);

  double CalculateDirectionalDerivativeDeviation(mitk::PointSet::Pointer groundtruth,
                                                 mitk::PointSet::Pointer measuredvalues);

  void CalculateParametricErrorMeasure(mitk::PointSet::Pointer  groundtruth,
                                        mitk::PointSet::Pointer measuredvalues,
                                       std::string windowInput,
                                       bool writeToFile,
                                       bool writeAllToFile,
                                       bool printheader);
  double CalculateAVGVTKPoints(mitk::PointSet::Pointer inputPoints, int xyz);

  void WriteToErrorDataFile(std::string MSEInputs,
                            std::string RMSEInputs,
                            std::string EuclidInputs,
                            std::string VarianceInputs, bool printheader);


  double GetconvertedPixelSizeInMM(mitk::BaseRenderer *renderer, const mitk::Point3D &pos);

  double RoundUp(double value);

 vtkSmartPointer<vtkImageData> convertVTKPolydataToVTKImagedata(vtkSmartPointer<vtkPolyData> polydata,
                                                                 std::vector<int> dimensions,
                                                                 int padding);
  
  vtkSmartPointer<vtkTupleInterpolator> GetInterpolatedRadiusValuesFromTupleInterpolatorTime(
    vtkSmartPointer<vtkTupleInterpolator> interpolatedRadius, mitk::PointSet::Pointer refPointSet);

protected:
  // PointSet
  static std::vector<double> TimeStamp_Tool0;
  static std::vector<double> Valid_Tool0;
  static std::vector<double> X_Tool0;
  static std::vector<double> Y_Tool0;
  static std::vector<double> Z_Tool0;
  static std::vector<double> QX_Tool0;
  static std::vector<double> QY_Tool0;
  static std::vector<double> QZ_Tool0;
  static std::vector<double> QR_Tool0;
  static std::vector<double> TimeStamp_Tool1;
  static std::vector<double> Valid_Tool1;
  static std::vector<double> X_Tool1;
  static std::vector<double> Y_Tool1;
  static std::vector<double> Z_Tool1;
  static std::vector<double> QX_Tool1;
  static std::vector<double> QY_Tool1;
  static std::vector<double> QZ_Tool1;
  static std::vector<double> QR_Tool1;
  static std::vector<double> TimeStamp_Tool2;
  static std::vector<double> Valid_Tool2;
  static std::vector<double> X_Tool2;
  static std::vector<double> Y_Tool2;
  static std::vector<double> Z_Tool2;
  static std::vector<double> QX_Tool2;
  static std::vector<double> QY_Tool2;
  static std::vector<double> QZ_Tool2;
  static std::vector<double> QR_Tool2;
  static std::vector<double> TimeStamp_Tool3;
  static std::vector<double> Valid_Tool3;
  static std::vector<double> X_Tool3;
  static std::vector<double> Y_Tool3;
  static std::vector<double> Z_Tool3;
  static std::vector<double> QX_Tool3;
  static std::vector<double> QY_Tool3;
  static std::vector<double> QZ_Tool3;
  static std::vector<double> QR_Tool3;

  long CounterCoordinates;
};

#endif /* MITKSPLINEVISUALISATIONEVALUATIONUTIL_H_HEADER_INCLUDED_ */
