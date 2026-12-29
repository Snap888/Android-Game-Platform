cmake_minimum_required(VERSION 3.22)
project(AndroidGamePlatform VERSION 0.1.0 LANGUAGES C CXX)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(AGP_BUILD_TESTS "Build host-side tests" ON)
option(BUILD_SHARED_LIBS "Build reusable shared libraries" ON)
option(AGP_ENABLE_VULKAN "Build Android Vulkan helper" ON)
option(AGP_ENABLE_OBOE "Build optional Oboe adapter (network required)" OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(agp_core src/core/platform.cpp src/core/input_queue.cpp src/core/frame_stats.cpp src/core/android_input.cpp)
add_library(AGP::Core ALIAS agp_core)
set_target_properties(agp_core PROPERTIES
  POSITION_INDEPENDENT_CODE ON
  EXPORT_NAME Core
  VERSION ${PROJECT_VERSION}
  SOVERSION 0
)
target_include_directories(agp_core PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
target_compile_options(agp_core PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wshadow)

if(ANDROID)
  target_link_libraries(agp_core PUBLIC android log)
  target_compile_definitions(agp_core PUBLIC AGP_PLATFORM_ANDROID=1)
endif()

if(ANDROID AND AGP_ENABLE_VULKAN)
  find_library(AGP_VULKAN_LIBRARY vulkan)
  if(AGP_VULKAN_LIBRARY)
    add_library(agp_vulkan src/vulkan/android_surface.cpp)
    add_library(AGP::Vulkan ALIAS agp_vulkan)
    set_target_properties(agp_vulkan PROPERTIES EXPORT_NAME Vulkan VERSION ${PROJECT_VERSION} SOVERSION 0)
    target_include_directories(agp_vulkan PUBLIC
      $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
      $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
    )
    target_link_libraries(agp_vulkan PUBLIC AGP::Core ${AGP_VULKAN_LIBRARY})
    target_compile_definitions(agp_vulkan PUBLIC AGP_HAS_VULKAN=1)
    install(TARGETS agp_vulkan EXPORT AGPTargets
      LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
      ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
      RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    )
  else()
    message(WARNING "Vulkan loader unavailable; helper disabled")
  endif()
endif()

if(ANDROID AND AGP_ENABLE_OBOE)
  include(FetchContent)
  FetchContent_Declare(oboe
    GIT_REPOSITORY https://github.com/google/oboe.git
    GIT_TAG 1.9.3
    GIT_SHALLOW TRUE
  )
  FetchContent_MakeAvailable(oboe)
  add_library(agp_audio_oboe src/audio/oboe_output.cpp)
  add_library(AGP::AudioOboe ALIAS agp_audio_oboe)
  target_include_directories(agp_audio_oboe PUBLIC include)
  target_link_libraries(agp_audio_oboe PUBLIC AGP::Core oboe)
  target_compile_definitions(agp_audio_oboe PUBLIC AGP_HAS_OBOE=1)
endif()

install(TARGETS agp_core EXPORT AGPTargets
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT AGPTargets NAMESPACE AGP:: DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/AGP)
configure_package_config_file(cmake/AGPConfig.cmake.in
  ${CMAKE_CURRENT_BINARY_DIR}/AGPConfig.cmake
  INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/AGP
)
write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/AGPConfigVersion.cmake
  VERSION ${PROJECT_VERSION}
  COMPATIBILITY SameMajorVersion
)
install(FILES
  ${CMAKE_CURRENT_BINARY_DIR}/AGPConfig.cmake
  ${CMAKE_CURRENT_BINARY_DIR}/AGPConfigVersion.cmake
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/AGP
)

if(AGP_BUILD_TESTS AND NOT ANDROID)
  enable_testing()
  add_executable(agp_core_tests tests/core_tests.cpp)
  target_link_libraries(agp_core_tests PRIVATE AGP::Core)
  add_test(NAME agp_core_tests COMMAND agp_core_tests)
endif()
