cmake_minimum_required(VERSION 3.16)
project(CitySim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Quick Qml)

qt_standard_project_setup()

add_executable(${PROJECT_NAME}
  src/main.cpp
  src/simulation/CitySimulator.h
  src/simulation/CitySimulator.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE src)

set_target_properties(${PROJECT_NAME} PROPERTIES
  MACOSX_BUNDLE_GUI_IDENTIFIER my.domain.${PROJECT_NAME}
  WIN32_EXECUTABLE TRUE
)

target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Core Qt6::Quick Qt6::Qml)

qt_add_qml_module(${PROJECT_NAME}
  URI CitySim
  VERSION 1.0
  QML_FILES
    qml/main.qml
)

qt_add_resources(${PROJECT_NAME} "qml_resources" qml)
