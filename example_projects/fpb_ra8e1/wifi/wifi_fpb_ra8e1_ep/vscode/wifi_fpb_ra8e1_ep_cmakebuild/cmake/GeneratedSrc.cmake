# This file was automatically generated and updated by RASC and should not be edited by the user.
# Use CMakeLists.txt to override the settings in this file 

if (NOT IDE_SUPPORTS_PRE_POST_BUILD_ACTIONS)
# Pre-build step: run RASC to generate project content if configuration.xml is changed

	set_property(DIRECTORY APPEND PROPERTY
		ADDITIONAL_CLEAN_FILES
		"${CMAKE_CURRENT_BINARY_DIR}/rasc_timestamp.txt"
	)
    if (EXISTS "${CMAKE_CURRENT_BINARY_DIR}/rasc_timestamp.txt" )
		file(TIMESTAMP "${CMAKE_CURRENT_BINARY_DIR}/rasc_timestamp.txt" TS_LAST_CG "%s" UTC)
		file(TIMESTAMP "${CMAKE_CURRENT_SOURCE_DIR}/configuration.xml" TS_CONFIG "%s" UTC)
		message(STATUS "Configuration.xml timestamp  : ${TS_CONFIG}")
    	message(STATUS "Content generation timestamp : ${TS_LAST_CG}")
	else()
		SET(TS_LAST_CG "0")
		SET(TS_CONFIG "1")
	endif()

    if (TS_CONFIG LESS TS_LAST_CG)
        message(STATUS "Skipping content generation since configuration.xml is not updated since the last content generation")
	else()
		message("Running RASC for generating project ${PROJECT_NAME} content since modification is detected in configuration.xml:")

        if (EXISTS "${CMAKE_CURRENT_BINARY_DIR}/rasc_timestamp.txt")
           file(REMOVE "${CMAKE_CURRENT_BINARY_DIR}/rasc_timestamp.txt")
        endif()

		string(TIMESTAMP START_TIME "%s")
		execute_process(
			COMMAND_ECHO STDOUT
			COMMAND
				${RASC_EXE_PATH} -nosplash --launcher.suppressErrors --generate --devicefamily ra --compiler LLVMARM --toolchainversion ${CMAKE_C_COMPILER_VERSION} --buildconfiguration ${CMAKE_BUILD_TYPE} ${CMAKE_CURRENT_SOURCE_DIR}/configuration.xml
			ERROR_FILE  ${CMAKE_CURRENT_BINARY_DIR}/rasc_conf_cmd_err.txt
			RESULT_VARIABLE resultVar
			TIMEOUT 600
		)
		string(TIMESTAMP END_TIME "%s")
		math(EXPR ELAPSED "${END_TIME} -  ${START_TIME}")
		message("RASC content generation took:  ${ELAPSED} seconds")
		if (resultVar AND NOT resultVar EQUAL 0)
			message(FATAL_ERROR "RASC Execution is failed: ${resultVar}, check rasc_conf_cmd_err.txt")
		else()
			file(TOUCH "${CMAKE_CURRENT_BINARY_DIR}/rasc_timestamp.txt")
		endif()
	endif()
endif()

#source directories
file(GLOB_RECURSE Source_Files 
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_gen/*.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_gen/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_gen/*.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_gen/*.cxx
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_gen/*.S
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_gen/*.asm
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_gen/*.sx
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_gen/*.msa
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cxx
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.S
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.asm
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.sx
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.msa
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/*.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/*.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/*.cxx
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/*.S
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/*.asm
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/*.sx
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/*.msa)

# Exclude files from source build
list(REMOVE_ITEM Source_Files ${EXCLUDED_SOURCE_FILES})


file(GLOB_RECURSE Companion_Source_Files
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/*.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/*.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/*.cxx
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/*.S
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/*.asm
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/*.sx
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/*.msa
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/arm/*.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/arm/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/arm/*.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/arm/*.cxx
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/arm/*.S
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/arm/*.asm
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/arm/*.sx
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/arm/*.msa)
# Exclude files from source build
list(REMOVE_ITEM Source_Files ${EXCLUDED_SOURCE_FILES})

SET(ALL_FILES ${Source_Files})

SET(COMPANION_FILES ${Companion_Source_Files})

add_executable(${PROJECT_NAME}.elf ${ALL_FILES})




set(CMAKE_ASM_FLAGS_DEBUG "${RASC_ASM_DEBUG_FLAGS}")
set(CMAKE_ASM_FLAGS_MINSIZEREL "${RASC_ASM_MIN_SIZE_RELEASE_FLAGS}")
set(CMAKE_ASM_FLAGS_RELEASE "${RASC_ASM_RELEASE_FLAGS}")
set(CMAKE_ASM_FLAGS_RELWITHDEBINFO "${RASC_ASM_RELEASE_WITH_DEBUG_INFO}")

set(CMAKE_C_FLAGS_DEBUG "${RASC_C_DEBUG_FLAGS}")
set(CMAKE_C_FLAGS_MINSIZEREL "${RASC_C_MIN_SIZE_RELEASE_FLAGS}")
set(CMAKE_C_FLAGS_RELEASE "${RASC_C_RELEASE_FLAGS}")
set(CMAKE_C_FLAGS_RELWITHDEBINFO "${RASC_C_RELEASE_WITH_DEBUG_INFO}")

set(CMAKE_CXX_FLAGS_DEBUG "${RASC_CXX_DEBUG_FLAGS}")
set(CMAKE_CXX_FLAGS_MINSIZEREL "${RASC_CXX_MIN_SIZE_RELEASE_FLAGS}")
set(CMAKE_CXX_FLAGS_RELEASE "${RASC_CXX_RELEASE_FLAGS}")
set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "${RASC_CXX_RELEASE_WITH_DEBUG_INFO}")

target_compile_options(${PROJECT_NAME}.elf PRIVATE $<$<COMPILE_LANGUAGE:ASM>:${RASC_CMAKE_ASM_FLAGS}>)
target_compile_options(${PROJECT_NAME}.elf PRIVATE $<$<COMPILE_LANGUAGE:C>:${RASC_CMAKE_C_FLAGS}>)
target_compile_options(${PROJECT_NAME}.elf PRIVATE $<$<COMPILE_LANGUAGE:CXX>:${RASC_CMAKE_CXX_FLAGS}>)

target_link_options(${PROJECT_NAME}.elf PRIVATE $<$<LINK_LANGUAGE:ASM>:${RASC_CMAKE_EXE_LINKER_FLAGS}>)
target_link_options(${PROJECT_NAME}.elf PRIVATE $<$<LINK_LANGUAGE:C>:${RASC_CMAKE_EXE_LINKER_FLAGS}>)
target_link_options(${PROJECT_NAME}.elf PRIVATE $<$<LINK_LANGUAGE:CXX>:${RASC_CMAKE_EXE_LINKER_FLAGS}>)

target_compile_definitions(${PROJECT_NAME}.elf PRIVATE ${RASC_CMAKE_DEFINITIONS})

target_include_directories(${PROJECT_NAME}.elf
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_cfg/fsp_cfg/bsp
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_gen
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_cfg/fsp_cfg
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_cfg/aws
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/inc
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/inc/api
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/inc/instances
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_freertos_port
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/FreeRTOS/FreeRTOS/Source/include
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/arm/CMSIS_6/CMSIS/Core/Include
    ${CMAKE_CURRENT_SOURCE_DIR}/${ProjDirPath}/generate
    ${CMAKE_CURRENT_SOURCE_DIR}/.
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_cfg/arm
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/arm/mbedtls/library
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/arm/mbedtls/include
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/FreeRTOS/FreeRTOS-Plus/Source/corePKCS11/source/include
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/FreeRTOS/FreeRTOS-Plus/Source/corePKCS11/source/dependency/3rdparty/pkcs11
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_cfg/arm/littlefs
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/arm/littlefs
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip7/plainkey/private/inc
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip7/plainkey/public/inc
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip7/plainkey/primitive
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/common
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_aws_sockets_wrapper_wifi_silex
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_psa_crypto/inc
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_wifi_onchip_silex
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/FreeRTOS/FreeRTOS-Plus/Source/Application-Protocols/coreHTTP/source/interface
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/FreeRTOS/FreeRTOS-Plus/Source/Application-Protocols/coreHTTP/source/include
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/FreeRTOS/FreeRTOS-Plus/Source/Application-Protocols/coreHTTP/source/dependency/3rdparty/llhttp/include
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/FreeRTOS/FreeRTOS-Plus/Source/Utilities/logging
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/FreeRTOS/FreeRTOS-Plus/VisualStudio_StaticProjects/MbedTLS
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/FreeRTOS/FreeRTOS-Plus/Source/Application-Protocols/coreMQTT/source/interface
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/FreeRTOS/FreeRTOS-Plus/Source/Application-Protocols/network_transport
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/FreeRTOS/FreeRTOS-Plus/Source/corePKCS11/source/dependency/3rdparty/mbedtls_utils
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/amazon-freertos/demos/dev_mode_key_provisioning/include
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_cfg/arm/mbedtls
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/FreeRTOS/FreeRTOS-Plus/Source/corePKCS11/source/dependency/3rdparty/pkcs11/published/2-40-errata-1
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e51a/plainkey/private/inc
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e51a/plainkey/public/inc
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e51a/plainkey/primitive
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_BINARY_DIR}/
)


#target_link_directories is for gcc/llvm toolchain, is not suitalbe for ccrh toolchain
target_link_directories(${PROJECT_NAME}.elf
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/script
)

target_link_libraries(${PROJECT_NAME}.elf
    PRIVATE
    
)

# suppress compiler warnings for companion source files only
if (CMAKE_C_COMPILER_ID STREQUAL "GNU" AND CMAKE_C_COMPILER_VERSION VERSION_GREATER_EQUAL 14)
    # also downgrade errors to warnings with GCC 14 and later versions
    set_source_files_properties(${COMPANION_FILES} PROPERTIES COMPILE_FLAGS
        "-w -Wno-error=declaration-missing-parameter-type -Wno-error=implicit-function-declaration -Wno-error=implicit-int -Wno-error=incompatible-pointer-types -Wno-error=int-conversion -Wno-error=return-mismatch"
    )
else()
    set_source_files_properties(${COMPANION_FILES} PROPERTIES COMPILE_FLAGS "-w")
endif()

add_custom_command(
    TARGET
        ${PROJECT_NAME}.elf
    POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} ${PROJECT_NAME}.elf -O ihex  ${PROJECT_NAME}.hex
    COMMENT "Creating Intel Hex file in ${PROJECT_BINARY_DIR}"
)

set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/configuration.xml)

if (NOT IDE_SUPPORTS_PRE_POST_BUILD_ACTIONS)


	if (NOT RASC_GEN_BUNDLE_CMD)
		set(RASC_GEN_BUNDLE_CMD --gensmartbundle)
	endif()
	# Post-build step: run RASC to generate the SmartBundle file
	add_custom_command(
	    OUTPUT
	        ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.sbd
	    DEPENDS
	        ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.elf
	    COMMAND
	        echo "Running RASC post-build to generate Smart Bundle file for ${PROJECT_NAME}:"
	    COMMAND
	        echo ${RASC_EXE_PATH} -nosplash --launcher.suppressErrors ${RASC_GEN_BUNDLE_CMD} --devicefamily ra --compiler LLVMARM --toolchainversion ${CMAKE_C_COMPILER_VERSION} --buildconfiguration ${CMAKE_BUILD_TYPE} ${CMAKE_CURRENT_SOURCE_DIR}/configuration.xml ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.elf 
	    COMMAND
	        ${RASC_EXE_PATH} -nosplash --launcher.suppressErrors ${RASC_GEN_BUNDLE_CMD} --devicefamily ra --compiler LLVMARM --toolchainversion ${CMAKE_C_COMPILER_VERSION} --buildconfiguration ${CMAKE_BUILD_TYPE} ${CMAKE_CURRENT_SOURCE_DIR}/configuration.xml ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.elf  2> rasc_cmd_log.txt
	)

	add_custom_target(generate_sbd_${PROJECT_NAME} ALL
		DEPENDS
			${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.sbd
		VERBATIM
	)

endif()

if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/script/PostBuild.cmake)
	include(${CMAKE_CURRENT_SOURCE_DIR}/script/PostBuild.cmake)
endif()
