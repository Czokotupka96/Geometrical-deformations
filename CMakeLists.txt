cmake_minimum_required(VERSION 3.20)
project(Geometrical_deformations LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(wxWidgets REQUIRED COMPONENTS core base)
include(${wxWidgets_USE_FILE})

set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/Geometrical_deformations/Geometrical_deformations)

add_executable(Geometrical_deformations WIN32 MACOSX_BUNDLE
    ${SRC_DIR}/Source.cpp
    ${SRC_DIR}/GUI.cpp
    ${SRC_DIR}/GUIMyFrame1.cpp
    ${SRC_DIR}/Deformations.cpp
    ${SRC_DIR}/Rotation2D.cpp
    ${SRC_DIR}/Perspective3D.cpp
    ${SRC_DIR}/Lens.cpp
    ${SRC_DIR}/MeshWarp.cpp
)

target_link_libraries(Geometrical_deformations PRIVATE ${wxWidgets_LIBRARIES})

# MSVC builds pull all of wx/wx.h in through wx/wxprec.h; the sources (and the
# wxFormBuilder-generated GUI.cpp) rely on that, so do the same everywhere.
target_precompile_headers(Geometrical_deformations PRIVATE <wx/wx.h>)

# macOS: the file dialogs (NSOpenPanel/NSSavePanel) need a bundle identifier.
set_target_properties(Geometrical_deformations PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER "pl.agh.geometrical-deformations"
    MACOSX_BUNDLE_BUNDLE_NAME "Geometrical_deformations"
)
