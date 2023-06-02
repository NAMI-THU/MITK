/*===================================================================

The Medical Imaging Interaction Toolkit (MITK)

Copyright (c) German Cancer Research Center,
Division of Medical and Biological Informatics.
All rights reserved.

This software is distributed WITHOUT ANY WARRANTY; without
even the implied warranty of MERCHANTABILITY or FITNESS FOR
A PARTICULAR PURPOSE.

See LICENSE.txt or http://www.mitk.org for details.

===================================================================*/

// Blueberry
#include <berryISelectionListener.h>
#include <berryISelectionService.h>
#include <berryIWorkbenchWindow.h>
#include <internal/berryTemporaryObjectManager.h>

// Qmitk
#include "SplineVisualisationPlugin.h"
#include "org_mitk_gui_qt_splinevisualisationplugin_Activator.h"
#include <errno.h>
#include <filesystem>
#include <internal/mitkSplineDataObjectVisualizationFilter.h>
#include "ui_SplineVisualisationPluginControls.h"
#include <map>
#include <sys/types.h>
#include <tchar.h>
#include <vector>

// Qt
#include <QFileDialog>
#include <QMessageBox>
#include <QPushButton>
#include <QSettings>
#include <QTimer>
#include <QWidget.h>
#include <qthread.h>

// mitk image
#include <mitkImage.h>
// PointSet
#include <mitkPointSet.h>
#include <mitkProperties.h>

// inheriting MITK classes...
#include <QmitkRenderWindow.h>
#include <QmitkSliceWidget.h>
#include <mitkContourModel.h>
#include <mitkGL.h>
#include <mitkGeometry3D.h>
#include <mitkIFileReader.h>
#include <mitkNavigationData.h>
#include <mitkNavigationDataObjectVisualizationFilter.h>
#include <mitkPlanarFigure.h>
#include <mitkPointSet.h>
#include <mitkPointSetVtkMapper3D.h>
#include <mitkRenderingManager.h>
#include <mitkTrackingDeviceSource.h>
#include <mitkVector.h>
#include <mitkVirtualTrackingDevice.h>
#include <vtkMitkRectangleProp.h>

// standard imports
#include <algorithm>
#include <boost/timer/progress_display.hpp>
#include <chrono>
#include <ctkServiceEvent.h>
#include <dirent_win32.h>
#include <fstream>
#include <iostream>
#include <list>
#include <new.h>
#include <sstream>
#include <string>
#include <vector>

// MITK imports
#include "QmitkStdMultiWidget.h"
#include "mitkCircularProfileTubeElement.h"
#include "mitkTubeGraph.h"
#include "mitkVtkMapper3D.h"
#include <../../../org.mitk.gui.qt.igttracking/src/internal/QmitkMITKIGTTrackingToolboxView.h>
#include <MitkTubeGraphExports.h>
#include <QInputDialog>
#include <QmitkAbstractView.h>
#include <QmitkSliceNavigationListener.h>
#include <internal/QmitkMITKIGTTrackingToolboxViewWorker.h>
#include <mitkAnnotation.h>
#include <mitkBaseRenderer.h>
#include <mitkBoundingObjectGroup.h>
#include <mitkClippingProperty.h>
#include <mitkDataInteractor.h>
#include <mitkDataNode.h>
#include <mitkDispatcher.h>
#include <mitkGradientBackground.h>
#include <mitkIGTException.h>
#include <mitkIOUtil.h>
#include <mitkIRenderWindowPart.h>
#include <mitkLocalStorageHandler.h>
#include <mitkLog.h>
#include <mitkManualPlacementAnnotationRenderer.h>
#include <mitkNavigationDataToNavigationDataFilter.h>
#include <mitkNavigationToolStorageDeserializer.h>
#include <mitkNeedleProjectionFilter.h>
#include <mitkNodePredicateAnd.h>
#include <mitkNodePredicateDataType.h>
#include <mitkNodePredicateNot.h>
#include <mitkNodePredicateOr.h>
#include <mitkNodePredicateProperty.h>
#include <mitkPlaneGeometryData.h>
#include <mitkRenderWindow.h>
#include <mitkRenderWindowBase.h>
#include <mitkStandaloneDataStorage.h>
#include <mitkTextAnnotation3D.h>
#include <mitkTrackingTool.h>
#include <mitkTrackingVolumeGenerator.h>
#include <mitkTubeGraphVtkMapper3D.h>
#include <mitkVectorProperty.h>
#include <mitkVtkAnnotation3D.h>
#include <mitkVtkLoggingAdapter.h>
#include <mitkVtkMapper.h>
#include <mitkVtkPropRenderer.h>
#include <mitkTubeGraphDataInteractor.h>
#include "mitkSplineVisualisationEvaluationUtil.h"

//  VTK imports
#include "vtkAttributesErrorMetric.h"
#include "vtkGarbageCollector.h"
#include "vtkGeometricErrorMetric.h"
#include <mitkCameraVisualization.h>
#include <mitkRotationOperation.h>
#include <mitkSurfaceVtkMapper3D.h>
#include <mitkVtkLayerController.h>
#include <vtkCamera.h>
#include <vtkCardinalSpline.h>
#include <vtkCellArray.h>
#include <vtkCleanPolyData.h>
#include <vtkColor.h>
#include <vtkContourFilter.h>
#include <vtkDataReader.h>
#include <vtkDepthSortPolyData.h>
#include <vtkDoubleArray.h>
#include <vtkFloatArray.h>
#include <vtkGenericDataSet.h>
#include <vtkGenericSubdivisionErrorMetric.h>
#include <vtkGlyph3DMapper.h>
#include <vtkGraphAlgorithm.h>
#include <vtkGraphHierarchicalBundleEdges.h>
#include <vtkGraphLayout.h>
#include <vtkGraphLayoutView.h>
#include <vtkIdFilter.h>
#include <vtkImagePlaneWidget.h>
#include <vtkInfovisCoreModule.h>
#include <vtkInteractorStyleImage.h>
#include <vtkKdTreePointLocator.h>
#include <vtkKochanekSpline.h>
#include <vtkLookupTable.h>
#include <vtkMath.h>
#include <vtkMitkRenderProp.h>
#include <vtkNamedColors.h>
#include <vtkNew.h>
#include <vtkOpenGLHelper.h>
#include <vtkOpenGLPolyDataMapper.h>
#include <vtkOpenGLRenderWindow.h>
#include <vtkOutlineFilter.h>
#include <vtkParametricFunctionSource.h>
#include <vtkParametricSpline.h>
#include <vtkPlane.h>
#include <vtkPointData.h>
#include <vtkPolyData.h>
#include <vtkPolyDataMapper.h>
#include <vtkPolyLine.h>
#include <vtkPropAssembly.h>
#include <vtkProperty.h>
#include <vtkQuadricDecimation.h>
#include <vtkRandomGraphSource.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkRenderer.h>
#include <vtkRibbonFilter.h>
#include <vtkShaderProgram.h>
#include <vtkSmartPointer.h>
#include <vtkSphereSource.h>
#include <vtkSplineFilter.h>
#include <vtkSplineRepresentation.h>
#include <vtkSplineWidget.h>
#include <vtkSplineWidget2.h>
#include <vtkTestUtilities.h>
#include <vtkTextActor.h>
#include <vtkTextProperty.h>
#include <vtkTreeLayoutStrategy.h>
#include <vtkTubeFilter.h>
#include <vtkTupleInterpolator.h>
#include <vtkVolume16Reader.h>
#include <vtkWin32RenderWindowInteractor.h>
#include <vtkImageBSplineCoefficients.h>
#include <vtkSCurveSpline.h>






SplineVisualisationEvaluationUtil::SplineVisualisationEvaluationUtil() {}

SplineVisualisationEvaluationUtil::~SplineVisualisationEvaluationUtil() {}
