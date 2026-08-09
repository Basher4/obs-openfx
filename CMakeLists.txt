cmake_minimum_required(VERSION 3.28...3.30)

include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/common/bootstrap.cmake" NO_POLICY_SCOPE)

project(${_name} VERSION ${_version})

option(ENABLE_FRONTEND_API "Use obs-frontend-api for UI functionality" OFF)
option(ENABLE_QT "Use Qt functionality" OFF)

include(compilerconfig)
include(defaults)
include(helpers)

add_library(${CMAKE_PROJECT_NAME} MODULE)

find_package(libobs REQUIRED)
target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE OBS::libobs)

if(ENABLE_FRONTEND_API)
  find_package(obs-frontend-api REQUIRED)
  target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE OBS::obs-frontend-api)
endif()

if(ENABLE_QT)
  find_package(Qt6 COMPONENTS Widgets Core)
  target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE Qt6::Core Qt6::Widgets)
  target_compile_options(
    ${CMAKE_PROJECT_NAME}
    PRIVATE $<$<C_COMPILER_ID:Clang,AppleClang>:-Wno-quoted-include-in-framework-header -Wno-comma>
  )
  set_target_properties(
    ${CMAKE_PROJECT_NAME}
    PROPERTIES AUTOMOC ON AUTOUIC ON AUTORCC ON
  )
endif()

# Fetch the OpenFX headers.
include(FetchContent)

FetchContent_Declare(
        openfx
        GIT_REPOSITORY https://github.com/AcademySoftwareFoundation/openfx.git
        GIT_TAG        OFX_Release_1.5.1
        GIT_SHALLOW    TRUE
        # Point at a subdir without a CMakeLists.txt so FetchContent only
        # downloads the headers instead of building the whole OpenFX project.
        SOURCE_SUBDIR  include
)
FetchContent_MakeAvailable(openfx)

add_library(openfx_headers INTERFACE)
target_include_directories(openfx_headers INTERFACE ${openfx_SOURCE_DIR}/include)
target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE openfx_headers)

target_sources(${CMAKE_PROJECT_NAME} PRIVATE src/plugin-main.cpp
        src/ofx_async_source.h src/ofx_async_source.cpp
        src/ofx/plugin/binary.h src/ofx/plugin/binary.cpp
        src/ofx/plugin/image_effect_plugin.h src/ofx/plugin/image_effect_plugin.cpp
)

set_target_properties_plugin(${CMAKE_PROJECT_NAME} PROPERTIES OUTPUT_NAME ${_name})
