cmake_minimum_required(VERSION 3.20)
project(vsgInspector LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Current Windows dependencies are Debug-only, so constrain multi-config generators.
if(CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_CONFIGURATION_TYPES Debug CACHE STRING "Available build configurations" FORCE)
endif()

find_package(vsg REQUIRED)
find_package(vsgImGui CONFIG QUIET)
find_package(imgui CONFIG QUIET)

# Some prebuilt VSG packages only provide Debug import location.
# Synthesize other configurations to keep Visual Studio multi-config generation working.
if(TARGET vsg::vsg)
    get_target_property(_vsg_imported_configs vsg::vsg IMPORTED_CONFIGURATIONS)
    get_target_property(_vsg_location_debug vsg::vsg IMPORTED_LOCATION_DEBUG)
    get_target_property(_vsg_location_release vsg::vsg IMPORTED_LOCATION_RELEASE)

    if(_vsg_location_debug AND NOT _vsg_location_release)
        set_property(TARGET vsg::vsg APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE RELWITHDEBINFO MINSIZEREL)
        set_target_properties(vsg::vsg PROPERTIES
            IMPORTED_LINK_INTERFACE_LANGUAGES_RELEASE "CXX"
            IMPORTED_LINK_INTERFACE_LANGUAGES_RELWITHDEBINFO "CXX"
            IMPORTED_LINK_INTERFACE_LANGUAGES_MINSIZEREL "CXX"
            IMPORTED_LOCATION_RELEASE "${_vsg_location_debug}"
            IMPORTED_LOCATION_RELWITHDEBINFO "${_vsg_location_debug}"
            IMPORTED_LOCATION_MINSIZEREL "${_vsg_location_debug}"
        )
    endif()
endif()

add_library(vsgInspector STATIC
    src/inspector/NodeInfo.h
    src/inspector/CommandInfo.h
    src/inspector/InspectorVisitor.h
    src/inspector/InspectorVisitor.cpp
    src/inspector/CommandCollectorVisitor.h
    src/inspector/CommandCollectorVisitor.cpp
    src/inspector/SceneTreePanel.h
    src/inspector/SceneTreePanel.cpp
    src/inspector/VulkanCommandPanel.h
    src/inspector/VulkanCommandPanel.cpp
    src/app/InspectorLayer.h
    src/app/InspectorLayer.cpp
)

target_include_directories(vsgInspector PUBLIC src)
target_link_libraries(vsgInspector PUBLIC vsg::vsg)

if(vsgImGui_FOUND)
    target_compile_definitions(vsgInspector PUBLIC VSGINSPECTOR_HAS_IMGUI=1)
    target_link_libraries(vsgInspector PUBLIC vsgImGui::vsgImGui)
elseif(imgui_FOUND)
    target_compile_definitions(vsgInspector PUBLIC VSGINSPECTOR_HAS_IMGUI=1)
    target_link_libraries(vsgInspector PUBLIC imgui::imgui)
else()
    target_compile_definitions(vsgInspector PUBLIC VSGINSPECTOR_HAS_IMGUI=0)
    message(WARNING "Neither vsgImGui nor imgui package was found. Add one dependency before building vsgInspector.")
endif()

if(vsgImGui_FOUND)
    add_executable(vsgInspectorSceneTreeExample
        examples/SceneTreeExample.cpp
    )
    target_link_libraries(vsgInspectorSceneTreeExample PRIVATE vsgInspector vsg::vsg vsgImGui::vsgImGui)
endif()
