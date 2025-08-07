# UNIT TESTS

include_directories(
  ${OPENJPEG_BINARY_DIR}/src/lib/oci2 # ci_config.h
  ${OPENJPEG_SOURCE_DIR}/src/lib/oci2
)

set(unit_test
  testempty0
  testempty1
  testempty2
)
foreach(ut ${unit_test})
  add_executable(${ut} ${ut}.c)
  target_link_libraries(${ut} oci2)
  add_test(NAME ${ut} COMMAND ${ut})
endforeach()

add_executable(testjp2 testjp2.c)
target_link_libraries(testjp2 oci2)
add_test(NAME testjp2 COMMAND testjp2 ${CI_DATA_ROOT})
