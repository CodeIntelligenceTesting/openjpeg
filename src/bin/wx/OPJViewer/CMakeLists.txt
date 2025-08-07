project(viewer CXX)

find_package(wxWidgets REQUIRED)
include(${wxWidgets_USE_FILE})

include_directories(
  ${CMAKE_CURRENT_SOURCE_DIR}/../..
  ${CMAKE_CURRENT_SOURCE_DIR}/..
  ${OPENJPEG_SOURCE_DIR}/src/lib
  ${OPENJPEG_SOURCE_DIR}/src/bin
  ${OPENJPEG_SOURCE_DIR}/src/lib/oci2
  ${OPENJPEG_BINARY_DIR}/src/lib/oci2 # ci_config.h and ci_config_private.h
  )

# original flags:
# -DUSE_JPWL -DwxUSE_LIBOPENJPEG -DwxUSE_GUI=1 -DCI_STATIC -DCI_HTMLABOUT -DCI_INICONFIG -DUSE_JPSEC -DCI_MANYFORMATS
add_definitions(-DwxUSE_LIBOPENJPEG -DOPENJPEG_VERSION="1.5.0")
set(CIV_SRCS
  ${CMAKE_CURRENT_SOURCE_DIR}/source/imagjpeg2000.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/source/wxj2kparser.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/source/CIViewer.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/source/wxjp2parser.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/source/CIDialogs.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/source/CIThreads.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/source/CIAbout.cpp
  ${OPENJPEG_SOURCE_DIR}/src/bin/jp2/index.c
  )
add_executable(civiewer ${CIV_SRCS})
target_link_libraries(civiewer ${wxWidgets_LIBRARIES} openci)
