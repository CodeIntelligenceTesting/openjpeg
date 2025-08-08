#cifuzz:build-template:begin
#add_fuzz_test({{ .FuzzTestName }} {{ .FileName }})
#target_include_directories({{ .FuzzTestName }} PRIVATE ${CMAKE_SOURCE_DIR}/src/lib/oci2 ${CMAKE_BINARY_DIR}/src/lib/oci2 ${CMAKE_SOURCE_DIR}/src/bin/common ${CMAKE_BINARY_DIR}/src/bin/common)
#target_link_libraries({{ .FuzzTestName }} PRIVATE "$<LINK_LIBRARY:WHOLE_ARCHIVE,oci2_static>")
#target_include_directories(
#  {{ .FuzzTestName }} PRIVATE
#  ${OPENJPEG_BINARY_DIR}/src/lib/oci2 # ci_config.h
#  ${OPENJPEG_BINARY_DIR}/src/bin/common # ci_apps_config.h
#  ${OPENJPEG_SOURCE_DIR}/src/lib/oci2
#  ${OPENJPEG_SOURCE_DIR}/src/bin/jp2
#  ${OPENJPEG_SOURCE_DIR}/src/bin/common
#  ${Z_INCLUDE_DIRNAME}
#  ${PNG_INCLUDE_DIRNAME}
#  ${TIFF_INCLUDE_DIRNAME}
#  )
#cifuzz:build-template:end
