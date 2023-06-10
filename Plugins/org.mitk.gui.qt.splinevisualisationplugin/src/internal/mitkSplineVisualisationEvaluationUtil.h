/*============================================================================

The Medical Imaging Interaction Toolkit (MITK)

Copyright (c) German Cancer Research Center (DKFZ)
All rights reserved.

Use of this source code is governed by a 3-clause BSD license that can be
found in the LICENSE file.

============================================================================*/

#ifndef MITKSPLINEVISUALISATIONEVALUATIONUTIL_H_HEADER_INCLUDED_
#define MITKSPLINEVISUALISATIONEVALUATIONUTIL_H_HEADER_INCLUDED_

#include "mitkBaseData.h"
#include "mitkDataStorage.h"
#include "mitkNavigationData.h"
#include "mitkNavigationDataObjectVisualizationFilter.h"
#include "mitkNavigationDataToNavigationDataFilter.h"
#include <QTimer>
#include <QTimerEvent>
#include <QWidget>
#include <internal/SplineVisualisationPlugin.h>
#include <itksys/SystemTools.hxx>
#include <mitkBaseRenderer.h>
#include <mitkDataNode.h>
#include <mitkGeometry3D.h>
#include <mitkNavigationData.h>
#include <mitkNavigationDataObjectVisualizationFilter.h>
#include <mitkNavigationToolStorage.h>
#include <mitkRenderWindow.h>
#include <mitkSplineVtkMapper3D.h>
#include <mitkStandaloneDataStorage.h>
#include <mitkTrackingDeviceSource.h>
#include <mitkTrackingTool.h>
#include <mitkVirtualTrackingDevice.h>
#include <mitkSurfaceVtkMapper3D.h>

// VTK imports
#include <vtkNamedColors.h>
#include "vtkGraphAlgorithm.h"
#include "vtkInfovisCoreModule.h"
#include <vtkCardinalSpline.h>
#include <vtkGraphHierarchicalBundleEdges.h>
#include <vtkGraphLayout.h>
#include <vtkGraphLayoutView.h>
#include <vtkImagePlaneWidget.h>
#include <vtkKochanekSpline.h>
#include <vtkOpenGLPolyDataMapper.h>
#include <vtkOutlineFilter.h>
#include <vtkParametricSpline.h>
#include <vtkPolyData.h>
#include <vtkRandomGraphSource.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkSplineFilter.h>
#include <vtkSplineWidget.h>
#include <vtkTestUtilities.h>
#include <vtkTreeLayoutStrategy.h>
#include <vtkVolume16Reader.h>
#include <vtkMitkRectangleProp.h>
#include <vtkPoints.h>

class SplineVisualisationPlugin;

/**
 * \brief SplineVisualisationEvaluationUtil - A support class to fullfill the nessasary needs and methods for the main spline visualisationplugin class 
 * and deliver the output of the RSME calculation and other methods to evaluate the reults of the spline output method. 
 *
 *
 * \sa mitk::SplineVisualisationPlugin
 * \ingroup IGT //MITKIGT_EXPORT

 */
class SplineVisualisationEvaluationUtil : public mitk::NavigationDataToNavigationDataFilter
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

  double CalculateJitter(mitk::PointSet::Pointer groundtruth, mitk::PointSet::Pointer measuredvalues);

  double CalculateEuclideanDistance(mitk::PointSet::Pointer groundtruth, mitk::PointSet::Pointer measuredvalues);

  mitk::Point3D CalculateMSE(mitk::PointSet::Pointer groundtruth, mitk::PointSet::Pointer measuredvalues);

  mitk::Point3D CalculateRMSE(mitk::Point3D AVGMSE);

  mitk::PointSet::Pointer KdTreeLocator(mitk::PointSet::Pointer groundtruth,
                                        mitk::PointSet::Pointer measuredvalues,
                                        bool writeToFile);

  void InitClearProps(
    mitk::BaseRenderer *renderer);

  mitk::SplineVtkMapper3D::Pointer ClearSplineVtkMapperProps(
    mitk::BaseRenderer *renderer,
    mitk::SplineVtkMapper3D::Pointer splineVtkMapper);

  mitk::SurfaceVtkMapper3D::Pointer ClearTubeVtkMapperProps(mitk::BaseRenderer *renderer,
                                                            mitk::SurfaceVtkMapper3D::Pointer tubeVtkMapper);

  double GetMinimumOfMap(std::map<double, double> inputMap);

  mitk::PointSet::Pointer GenerateAdditionalAnchorpoints(mitk::PointSet::Pointer Anchorpoints);

  vtkPoints *ConvertMITKIntoVTKPointset(mitk::PointSet::Pointer pointSet);

  QString VtkQStringTextBlock(mitk::PointSet::Pointer Anchorpoints, mitk::PointSet::Pointer ReferenceSplinepoints);

  mitk::DataNode::Pointer StartReadPointSet();

  QString SearchForLogfiles();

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
  mitk::PointSet::Pointer GetKochanekOptimisations(vtkSmartPointer<vtkParametricSpline> parametricspline,
                                                   mitk::PointSet::Pointer splinePointSet);

  void CalculateParametricErrorMeasure(mitk::PointSet::Pointer groundtruth, mitk::PointSet::Pointer measuredvalues);

  double GetconvertedPixelSizeInMM(mitk::BaseRenderer *renderer, const mitk::Point3D &pos);

  double RoundUp(double value);

  public slots:
    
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
