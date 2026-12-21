# stb, the image headers only (stb_image.h, stb_image_write.h), as a CMake package: find_package(stb), target
# stb::stb. Header-only: one source file of the consumer defines STB_IMAGE_IMPLEMENTATION /
# STB_IMAGE_WRITE_IMPLEMENTATION before the include. The version is ours (cscosine/CHANGELOG.md): upstream has no
# releases.
cmake_minimum_required(VERSION 3.22)

project(
  stb
  VERSION 1.0.0
  DESCRIPTION "stb single-file public domain libraries: image loading and writing"
  HOMEPAGE_URL "https://github.com/nothings/stb"
  LANGUAGES C
)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

set(STB_HEADERS stb_image.h stb_image_write.h)

add_library(stb INTERFACE)
add_library(stb::stb ALIAS stb)
target_include_directories(
  stb INTERFACE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}> $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

install(TARGETS stb EXPORT stbTargets)
install(FILES ${STB_HEADERS} DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(FILES LICENSE DESTINATION ${CMAKE_INSTALL_DATADIR}/licenses/stb)

set(STB_CMAKE_DIR ${CMAKE_INSTALL_DATADIR}/cmake/stb)
install(
  EXPORT stbTargets
  FILE stbConfig.cmake
  NAMESPACE stb::
  DESTINATION ${STB_CMAKE_DIR}
)
write_basic_package_version_file(
  ${CMAKE_CURRENT_BINARY_DIR}/stbConfigVersion.cmake COMPATIBILITY SameMajorVersion ARCH_INDEPENDENT
)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/stbConfigVersion.cmake DESTINATION ${STB_CMAKE_DIR})

# a smoke test: the two implementations compile together and an image goes through write and load
include(CTest)
if(BUILD_TESTING)
  add_executable(stb_smoke_test cscosine/stb_smoke_test.c)
  target_link_libraries(stb_smoke_test PRIVATE stb::stb)
  if(NOT WIN32)
    target_link_libraries(stb_smoke_test PRIVATE m)
  endif()
  add_test(NAME stb_smoke_test COMMAND stb_smoke_test)
endif()
