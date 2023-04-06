set(SRC_CPP_FILES
	
)

set(INTERNAL_CPP_FILES
  org_mitk_gui_qt_splinevisualisationplugin_Activator.cpp
  SplineVisualisationTPMeasurments.cpp
  mitkSplineDataObjectVisualizationFilter.cpp
  QmitkMITKIGTTrackingToolboxViewWorker.cpp
  #mitkFiberBundle.cpp
  #SplineLiveInteractionEditor.cpp
  #SplineOptimisationCalc.cpp
  #SplineTubeVisualization.cpp
)

set(UI_FILES
  src/internal/SplineVisualisationTPMeasurmentsControls.ui
  #src/internal/CustomQmitkMITKIGTTrackingToolboxViewControls.ui
)

set(MOC_H_FILES
  src/internal/org_mitk_gui_qt_splinevisualisationplugin_Activator.h
  src/internal/SplineVisualisationTPMeasurments.h
  src/internal/mitkSplineDataObjectVisualizationFilter.h
  src/internal/QmitkMITKIGTTrackingToolboxViewWorker.h
  #src/internal/CustomQmitkMITKIGTTrackingToolboxView.h
  #src/internal/mitkFiberBundle.h
  #src/internal/SplineLiveInteractionEditor.h
  #src/internal/SplineOptimisationCalc.h
  #src/internal/SplineTubeVisualization.h
)

# list of resource files which can be used by the plug-in
# system without loading the plug-ins shared library,
# for example the icon used in the menu and tabs for the
# plug-in views in the workbench
set(CACHED_RESOURCE_FILES
  resources/icon.xpm
  plugin.xml
)

# list of Qt .qrc files which contain additional resources
# specific to this plugin
set(QRC_FILES

)

set(CPP_FILES )

foreach(file ${SRC_CPP_FILES})
  set(CPP_FILES ${CPP_FILES} src/${file})
endforeach(file ${SRC_CPP_FILES})

foreach(file ${INTERNAL_CPP_FILES})
  set(CPP_FILES ${CPP_FILES} src/internal/${file})
endforeach(file ${INTERNAL_CPP_FILES})
