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
#include <vtkNamedColors.h>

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
	
	SplineVisualisationEvaluationUtil();
	~SplineVisualisationEvaluationUtil();


protected:
 


};

#endif /* MITKSPLINEVISUALISATIONEVALUATIONUTIL_H_HEADER_INCLUDED_ */
