cmake_minimum_required(VERSION 3.10)
project(Polymod)

set(CMAKE_CXX_STANDARD 17)
set(PROJECT_SOURCE_DIR src)

set(SOURCES
	${PROJECT_SOURCE_DIR}/ApplicationContext.cc
	${PROJECT_SOURCE_DIR}/AxisGrid.cc
	${PROJECT_SOURCE_DIR}/EditorUI.cc
	${PROJECT_SOURCE_DIR}/OrbitalCameraController.cc
	${PROJECT_SOURCE_DIR}/GeometryManager.cc
	${PROJECT_SOURCE_DIR}/GeometryEditor.cc
	${PROJECT_SOURCE_DIR}/GeometryWireframeRenderer.cc
	${PROJECT_SOURCE_DIR}/MaterialManager.cc
	${PROJECT_SOURCE_DIR}/ShortcutManager.cc
	${PROJECT_SOURCE_DIR}/Geometry/Face.cc
	${PROJECT_SOURCE_DIR}/Geometry/Geometry.cc
	${PROJECT_SOURCE_DIR}/Geometry/GeometryPrimitives.cc
	${PROJECT_SOURCE_DIR}/Geometry/GeometryRaycasting.cc
	${PROJECT_SOURCE_DIR}/Geometry/Timeline.cc

	${PROJECT_SOURCE_DIR}/Geometry/Operations/AbstractGeometryOperation.cc
	${PROJECT_SOURCE_DIR}/Geometry/Operations/CreatePrimitiveOperation.cc
	${PROJECT_SOURCE_DIR}/Geometry/Operations/ExtrudeOperation.cc
	${PROJECT_SOURCE_DIR}/Geometry/Operations/MoveOperation.cc
	${PROJECT_SOURCE_DIR}/Geometry/Operations/RotateOperation.cc
	${PROJECT_SOURCE_DIR}/Geometry/Operations/ScaleOperation.cc
	${PROJECT_SOURCE_DIR}/Geometry/Operations/VertexSpinOperation.cc
	${PROJECT_SOURCE_DIR}/Geometry/Operations/EngineSpecific/AssignMaterial.cc

	${PROJECT_SOURCE_DIR}/Geometry/Formats/GeometryFileHandler.cc
	${PROJECT_SOURCE_DIR}/Geometry/Formats/GeometryFormatFactory.cc
	${PROJECT_SOURCE_DIR}/Geometry/Formats/WavefrontObj.cc

	${PROJECT_SOURCE_DIR}/PolymodProject/PolymodProject.cc
	
	${PROJECT_SOURCE_DIR}/Ui/Toolbar.cc
	${PROJECT_SOURCE_DIR}/Ui/GeometryEditor/EditorModeSelector.cc
	${PROJECT_SOURCE_DIR}/Ui/GeometryEditor/SceneTree.cc
	${PROJECT_SOURCE_DIR}/Ui/GeometryEditor/SideWindow.cc
	${PROJECT_SOURCE_DIR}/Ui/MenuBar/Menu.cc
	${PROJECT_SOURCE_DIR}/Ui/MenuBar/MenuBar.cc
	${PROJECT_SOURCE_DIR}/Ui/MenuBar/MenuBarItem.cc
	${PROJECT_SOURCE_DIR}/Ui/OperationArgumentPanel.cc
	${PROJECT_SOURCE_DIR}/Ui/OperationArguments/Vector3OperationArgument.cc
	${PROJECT_SOURCE_DIR}/Ui/OperationArguments/FloatOperationArgument.cc
	${PROJECT_SOURCE_DIR}/Ui/OperationArguments/IntOperationArgument.cc
	${PROJECT_SOURCE_DIR}/Ui/Primitives/CreateNewGeometryPanel.cc
	${PROJECT_SOURCE_DIR}/Ui/Primitives/PrimitiveSelector.cc
)

set(HEADERS 
	${PROJECT_SOURCE_DIR}/ApplicationContext.h
	${PROJECT_SOURCE_DIR}/AxisFlags.h
	${PROJECT_SOURCE_DIR}/AxisGrid.h
	${PROJECT_SOURCE_DIR}/EditorUI.h
	${PROJECT_SOURCE_DIR}/OrbitalCameraController.h
	${PROJECT_SOURCE_DIR}/GeometryManager.h
	${PROJECT_SOURCE_DIR}/GeometryEditor.h
	${PROJECT_SOURCE_DIR}/GeometryWireframeRenderer.h
	${PROJECT_SOURCE_DIR}/MaterialManager.h
	${PROJECT_SOURCE_DIR}/ShortcutManager.h

	${PROJECT_SOURCE_DIR}/Init/GeometryEditorShortcuts.h
	${PROJECT_SOURCE_DIR}/Init/InitCommonFunc.h
	${PROJECT_SOURCE_DIR}/Init/MainMenuBar.h
	${PROJECT_SOURCE_DIR}/Init/ProjectShortcuts.h
	${PROJECT_SOURCE_DIR}/Init/Toolbar.h

	${PROJECT_SOURCE_DIR}/Geometry/Face.h
	${PROJECT_SOURCE_DIR}/Geometry/Geometry.h
	${PROJECT_SOURCE_DIR}/Geometry/GeometryPrimitives.cc
	${PROJECT_SOURCE_DIR}/Geometry/GeometryRaycasting.h
	${PROJECT_SOURCE_DIR}/Geometry/GeometryShadingType.h
	${PROJECT_SOURCE_DIR}/Geometry/Timeline.h

	${PROJECT_SOURCE_DIR}/Geometry/Operations/AbstractGeometryOperation.h
	${PROJECT_SOURCE_DIR}/Geometry/Operations/CreatePrimitiveOperation.h
	${PROJECT_SOURCE_DIR}/Geometry/Operations/ExtrudeOperation.h
	${PROJECT_SOURCE_DIR}/Geometry/Operations/MoveOperation.h
	${PROJECT_SOURCE_DIR}/Geometry/Operations/RotateOperation.h
	${PROJECT_SOURCE_DIR}/Geometry/Operations/ScaleOperation.h
	${PROJECT_SOURCE_DIR}/Geometry/Operations/VertexSpinOperation.h
	${PROJECT_SOURCE_DIR}/Geometry/Operations/EngineSpecific/AssignMaterial.h

	${PROJECT_SOURCE_DIR}/Geometry/Formats/AbstractGeometryFormat.h
	${PROJECT_SOURCE_DIR}/Geometry/Formats/GeometryFileHandler.h
	${PROJECT_SOURCE_DIR}/Geometry/Formats/GeometryFormatFactory.h
	${PROJECT_SOURCE_DIR}/Geometry/Formats/GeometryFormatSpec.h
	${PROJECT_SOURCE_DIR}/Geometry/Formats/GeometryFormats.h
	${PROJECT_SOURCE_DIR}/Geometry/Formats/WavefrontObj.h

	${PROJECT_SOURCE_DIR}/PolymodProject/ProjectManager.h
	${PROJECT_SOURCE_DIR}/PolymodProject/PolymodProject.h
	${PROJECT_SOURCE_DIR}/PolymodProject/RecentProjects.h

	${PROJECT_SOURCE_DIR}/Ui/OperationArgumentPanel.h
	${PROJECT_SOURCE_DIR}/Ui/Toolbar.h
	${PROJECT_SOURCE_DIR}/Ui/MenuBar/Menu.h
	${PROJECT_SOURCE_DIR}/Ui/MenuBar/MenuBar.h
	${PROJECT_SOURCE_DIR}/Ui/MenuBar/MenuBarItem.h
	${PROJECT_SOURCE_DIR}/Ui/GeometryEditor/EditorModeSelector.h
	${PROJECT_SOURCE_DIR}/Ui/GeometryEditor/SceneTree.h
	${PROJECT_SOURCE_DIR}/Ui/GeometryEditor/SideWindow.h
	${PROJECT_SOURCE_DIR}/Ui/GeometryEditor/PropertiesWindow/MaterialPanel.h
	${PROJECT_SOURCE_DIR}/Ui/GeometryEditor/PropertiesWindow/PropertiesPanel.h
	${PROJECT_SOURCE_DIR}/Ui/GeometryEditor/PropertiesWindow/PropertiesWindow.h
	${PROJECT_SOURCE_DIR}/Ui/ToolbarTool.h
	${PROJECT_SOURCE_DIR}/Ui/OperationArguments/AbstractOperationArgument.h
	${PROJECT_SOURCE_DIR}/Ui/OperationArguments/DropdownOperationArgument.h
	${PROJECT_SOURCE_DIR}/Ui/OperationArguments/Vector3OperationArgument.h
	${PROJECT_SOURCE_DIR}/Ui/OperationArguments/FloatOperationArgument.h
	${PROJECT_SOURCE_DIR}/Ui/OperationArguments/IntOperationArgument.h
	${PROJECT_SOURCE_DIR}/Ui/Primitives/CreateNewGeometryPanel.h
	${PROJECT_SOURCE_DIR}/Ui/Primitives/PrimitiveOperationPanels.h
	${PROJECT_SOURCE_DIR}/Ui/Primitives/PrimitiveSelector.h
	${PROJECT_SOURCE_DIR}/Ui/Screens/Home/HomeScreen.h
	${PROJECT_SOURCE_DIR}/Ui/ToolbarTool/ExtrudeTool.h
	${PROJECT_SOURCE_DIR}/Ui/ToolbarTool/MoveTool.h
	${PROJECT_SOURCE_DIR}/Ui/ToolbarTool/RotateTool.h
	${PROJECT_SOURCE_DIR}/Ui/ToolbarTool/ScaleTool.h
	${PROJECT_SOURCE_DIR}/Ui/ToolbarTool/VertexSpinTool.h
)

source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}
    FILES ${HEADERS} ${SOURCES} 
)

# Build the main executable
add_subdirectory(Engine)
add_subdirectory(src/Directory)
add_subdirectory(src/ReferenceImages)

add_executable(Polymod)

add_subdirectory(external/json)
add_subdirectory(external/nativefiledialog-extended)

if (MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE $<$<CONFIG:Debug>:/ZI>)

    # Enable Incremental Linking (/INCREMENTAL) required by Hot Reload
    target_link_options(${PROJECT_NAME} PRIVATE $<$<CONFIG:Debug>:/INCREMENTAL>)
endif()

target_link_libraries(Polymod
	PUBLIC
	Engine
	DirectoryResolver
	ReferenceImages
	PRIVATE
	nlohmann_json
	nfd
)

target_include_directories(Polymod
	PUBLIC 	${PROJECT_SOURCE_DIR}/
)

target_sources(Polymod
	PRIVATE
	${PROJECT_SOURCE_DIR}/main.cc
	${SOURCES}
	${HEADERS}
)

set(TESTS 
	tests/Geometry_Tests/test_raycasting.h
	tests/Geometry_Tests/test_loops.h
	tests/Geometry_Tests/Format/test_wavefront_obj.h
)

 # Build the tests
 add_executable(PolymodTests
	tests/testmain.cc
	tests/Common/test_log.h
 )

 target_sources(PolymodTests
	PRIVATE
	${SOURCES}
	${HEADERS}
	${TESTS}
 )

 target_link_libraries(PolymodTests
	PUBLIC
	Engine
	DirectoryResolver
	ReferenceImages
	PRIVATE
	nlohmann_json
	nfd
)

target_include_directories(PolymodTests
	PUBLIC 	${PROJECT_SOURCE_DIR}/ tests/
)

source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}
    FILES ${TESTS}
)
