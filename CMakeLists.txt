cmake_minimum_required(VERSION 3.25)

project(Coody-Ecosystem
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CONFIGURATION_TYPES "Debug;Release" CACHE STRING "" FORCE)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)

add_subdirectory(Ecosystem)

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT Ecosystem)