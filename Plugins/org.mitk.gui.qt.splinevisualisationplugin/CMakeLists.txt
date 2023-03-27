project(org_mitk_gui_qt_splinevisualisationplugin)




mitk_create_plugin(
  EXPORT_DIRECTIVE SPLINEVISUALISATIONPLUGIN_EXPORT
  EXPORTED_INCLUDE_SUFFIXES src ../../../org.mitk.gui.qt.igttracking/src/internal/ 
  PACKAGE_DEPENDS ITK VTK VTK|IOImage VTK|InfovisCore VTK|InfovisLayout VTK|CommonComputationalGeometry VTK|ViewsCore VTK|ViewsInfovis VTK|CommonColor VTK|CommonCore VTK|InteractionStyle VTK|InteractionWidgets VTK|RenderingCore VTK|RenderingFreeType 
  MODULE_DEPENDS MitkCore MitkQtWidgetsExt MitkIGT MitkIGTUI MitkLegacyGL MitkDICOM MitkContourModel MitkPlanarFigure MitkMapperExt MitkAlgorithmsExt MitkIGT MitkIGTUI MitkLegacyIO 
  
)

# ../../../org.mitk.gui.qt.igttracking/src/internal/ ../../../mitk\Modules\IGT\DataManagement\
#set(_my_prov_file "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/MyApp.provisioning")
#set(_my_plugins
#  org_mitk_gui_qt_splinevisualisationplugin
#  org.mitk.gui.qt.igttracking
#)
#FunctionCreateProvisioningFile(FILE ${_my_prov_file} PLUGINS ${_my_plugins})


