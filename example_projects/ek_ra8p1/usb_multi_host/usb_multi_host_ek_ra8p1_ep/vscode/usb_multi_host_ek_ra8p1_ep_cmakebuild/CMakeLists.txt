# Please see README.md for build instructions

cmake_minimum_required(VERSION 3.16.4...4.4.3)

set(CMAKE_SYSTEM_NAME Generic)

set(CMAKE_SYSTEM_PROCESSOR arm)

# Use add_library() with the STATIC option to name the source file in the generated project.
# This avoids running the linker and is intended for use with cross-compiling toolchains that
# cannot link without custom flags or linker scripts
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

set(CMAKE_CONFIGURATION_TYPES Debug Release RelWithDebInfo MinSizeRel)

if(BUILD_KIT)
	message(NOTICE "Build Kit is defined as ${BUILD_KIT}")
endif()

message(NOTICE "CMAKE_CURRENT_BINARY_DIR is defined as ${CMAKE_CURRENT_BINARY_DIR}")

get_property(isMultiConfig GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)

if(isMultiConfig)
    message(NOTICE "Multi-config generator(${CMAKE_GENERATOR}) is active")
else()
    message(NOTICE "Single-config generator(${CMAKE_GENERATOR}) is active")
	if(DEFINED CMAKE_BUILD_TYPE)
	 	message(NOTICE "CMAKE_BUILD_TYPE is defined as ${CMAKE_BUILD_TYPE}")
	elseif(DEFINED BUILD_TYPE)
		set(CMAKE_BUILD_TYPE ${BUILD_TYPE})
		message(NOTICE "CMAKE_BUILD_TYPE is set to BUILD_TYPE ENV ${CMAKE_BUILD_TYPE}")
	else()
		message(FATAL_ERROR "Please specify the CMAKE_BUILD_TYPE with -DCMAKE_BUILD_TYPE=")
	endif()
    #set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_BUILD_TYPE})
	message(NOTICE "CMAKE_RUNTIME_OUTPUT_DIRECTORY is defined as ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")
endif()

cmake_minimum_required(VERSION 3.16.4...4.4.3)

# Project configuration
project(usb_multi_host_ek_ra8p1_ep_cmakebuild
	VERSION 1.0.0
	LANGUAGES C CXX ASM)

set(CMAKE_CROSSCOMPILING "TRUE")
set(CMAKE_EXPORT_COMPILE_COMMANDS "TRUE")

include(${CMAKE_CURRENT_LIST_DIR}/Config.cmake)

include(${CMAKE_CURRENT_LIST_DIR}/cmake/GeneratedCfg.cmake)
# --- Match e2studio Managed-Build compiler flags ---
# The stray size-optimization flag is "-Os" on the LLVM/clang_arm toolchain but
# "-Oz" on the GCC/gcc-arm-embedded toolchain - remove both to cover either.
list(REMOVE_ITEM RASC_CMAKE_C_FLAGS "-Os" "-Oz")
list(REMOVE_ITEM RASC_CMAKE_CXX_FLAGS "-Os" "-Oz")
list(REMOVE_ITEM RASC_CMAKE_ASM_FLAGS "-Os" "-Oz")
# e2studio Managed-Build (config Debug) actually compiles with "-Os", not RASC's own assumed default for this config.
list(REMOVE_ITEM RASC_DEBUG_FLAGS "-O0" "-O1" "-O2" "-O3" "-Os" "-Oz")
list(APPEND RASC_DEBUG_FLAGS "-Os")
if(DEFINED RASC_C_DEBUG_FLAGS)
    string(REPLACE " " ";" _rasc_opt "${RASC_C_DEBUG_FLAGS}")
    list(REMOVE_ITEM _rasc_opt "-O0" "-O1" "-O2" "-O3" "-Os" "-Oz")
    list(APPEND _rasc_opt "-Os")
    string(REPLACE ";" " " RASC_C_DEBUG_FLAGS "${_rasc_opt}")
endif()
if(DEFINED RASC_CXX_DEBUG_FLAGS)
    string(REPLACE " " ";" _rasc_opt "${RASC_CXX_DEBUG_FLAGS}")
    list(REMOVE_ITEM _rasc_opt "-O0" "-O1" "-O2" "-O3" "-Os" "-Oz")
    list(APPEND _rasc_opt "-Os")
    string(REPLACE ";" " " RASC_CXX_DEBUG_FLAGS "${_rasc_opt}")
endif()
# Source .cproject (config Debug) is configured "-funsigned-char", not RASC's default "-fsigned-char".
list(TRANSFORM RASC_CMAKE_C_FLAGS REPLACE "^-fsigned-char$" "-funsigned-char")
list(TRANSFORM RASC_CMAKE_CXX_FLAGS REPLACE "^-fsigned-char$" "-funsigned-char")
list(TRANSFORM RASC_CMAKE_ASM_FLAGS REPLACE "^-fsigned-char$" "-funsigned-char")
list(TRANSFORM RASC_CMAKE_EXE_LINKER_FLAGS REPLACE "^-fsigned-char$" "-funsigned-char")
# e2studio Managed-Build actually compiles with "-mcpu=cortex-m85" (RASC's own -mcpu may be missing a device extension modifier like "+nopacbti").
list(TRANSFORM RASC_CMAKE_C_FLAGS REPLACE "^-mcpu=.*$" "-mcpu=cortex-m85")
list(TRANSFORM RASC_CMAKE_CXX_FLAGS REPLACE "^-mcpu=.*$" "-mcpu=cortex-m85")
list(TRANSFORM RASC_CMAKE_ASM_FLAGS REPLACE "^-mcpu=.*$" "-mcpu=cortex-m85")
list(TRANSFORM RASC_CMAKE_EXE_LINKER_FLAGS REPLACE "^-mcpu=.*$" "-mcpu=cortex-m85")
# Match e2studio Managed-Build's __FILE__ expansion (affects assert()/configASSERT() in RTOS projects)
list(APPEND RASC_CMAKE_C_FLAGS "-fmacro-prefix-map=${CMAKE_SOURCE_DIR}/=../")
list(APPEND RASC_CMAKE_CXX_FLAGS "-fmacro-prefix-map=${CMAKE_SOURCE_DIR}/=../")


# If required user can amend RASC generated flags here, e.g. list(REMOVE_ITEM RASC_CMAKE_C_FLAGS "-Wall")

include(${CMAKE_CURRENT_LIST_DIR}/cmake/GeneratedSrc.cmake)

target_include_directories(${PROJECT_NAME}.elf
    BEFORE
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)



target_include_directories(${PROJECT_NAME}.elf
	PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}/.
	${CMAKE_CURRENT_SOURCE_DIR}/ra_cfg/freertos
	${CMAKE_CURRENT_SOURCE_DIR}/ra_cfg/fsp_cfg/middleware
	${CMAKE_CURRENT_SOURCE_DIR}/ra_cfg/driver
	${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/driver/inc
	${CMAKE_CURRENT_SOURCE_DIR}/ra/freertos/Lab-Project-FreeRTOS-FAT/include
	${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_hcdc/src/inc
)

target_link_options(${PROJECT_NAME}.elf
    PRIVATE
        $<$<CONFIG:Debug>:
            "SHELL:-Wl,-z,norelro"
        >
)

target_link_options(${PROJECT_NAME}.elf
    PRIVATE
        $<$<CONFIG:Release>:
            "SHELL:-Wl,-z,norelro"
        >
)


target_compile_options(${PROJECT_NAME}.elf PRIVATE
    $<$<AND:$<CONFIG:Debug>,$<COMPILE_LANGUAGE:C>>:-flax-vector-conversions>
)

target_compile_options(${PROJECT_NAME}.elf PRIVATE
    $<$<AND:$<CONFIG:Release>,$<COMPILE_LANGUAGE:C>>:-flax-vector-conversions>
)

target_link_libraries(${PROJECT_NAME}.elf PRIVATE
    crt0
    c++abi
)



# --- Match e2studio Managed-Build link-time optimization flag ---
# RASC's own per-config target_link_options() calls above never include one
target_link_options(${PROJECT_NAME}.elf PRIVATE
    $<$<CONFIG:Debug>:-Os>
)


# --- Always also emit .hex, matching e2studio Managed-Build output ---
# Some RASC-converted projects only emit .srec/.bin regardless of build
# config; harmless duplicate if GeneratedSrc.cmake already emits .hex too.
add_custom_command(
    TARGET ${PROJECT_NAME}.elf
    POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex ${PROJECT_NAME}.elf ${PROJECT_NAME}.hex
    COMMENT "Creating hex file in ${PROJECT_BINARY_DIR}"
)


# --- Match e2studio Managed-Build object link order ---
set_property(TARGET ${PROJECT_NAME}.elf PROPERTY SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/console/syscalls_gcc.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/console/syscalls_llvm.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/console/uart_console.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/hal_warmstart.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/usb_common_thread_entry.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/usb_hcdc_thread_entry.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/usb_hmsc_thread_entry.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/usb_multi_host_ep.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/usb_multi_host_example_app.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_gen/common_data.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_gen/hal_data.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_gen/main.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_gen/pin_data.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_gen/usb_common_thread.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_gen/usb_hcdc_thread.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_gen/usb_hmsc_thread.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_gen/vector_data.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_freertos_port/port.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_freertos_plus_fat/ff_locking.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_freertos_plus_fat/rm_freertos_plus_fat.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_block_media_usb/rm_block_media_usb.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_hmsc/src/r_usb_hmsc_driver.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_hmsc/src/r_usb_hstorage_driver.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_hmsc/r_usb_hmsc.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_hcdc/src/r_usb_hcdc_driver.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_hcdc/r_usb_hcdc.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/hw/r_usb_creg_abs.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/hw/r_usb_creg_access.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/hw/r_usb_dma.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/hw/r_usb_hostelectrical.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/hw/r_usb_hreg_abs.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/hw/r_usb_hreg_access.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/hw/r_usb_mcu.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/hw/r_usb_preg_abs.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/hw/r_usb_preg_access.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/driver/r_usb_cdataio.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/driver/r_usb_clibusbip.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/driver/r_usb_cstd_rtos.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/driver/r_usb_hbc.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/driver/r_usb_hcontrolrw.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/driver/r_usb_hdriver.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/driver/r_usb_hhubsys.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/driver/r_usb_hintfifo.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/driver/r_usb_hinthandler_usbip0.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/driver/r_usb_hinthandler_usbip1.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/driver/r_usb_hlibusbip.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/driver/r_usb_hmanager.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/driver/r_usb_hscheduler.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/driver/r_usb_hsignal.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/driver/r_usb_hstdfunction.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/driver/r_usb_pbc.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/driver/r_usb_pcontrolrw.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/driver/r_usb_pdriver.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/driver/r_usb_pintfifo.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/driver/r_usb_pinthandler_usbip0.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/driver/r_usb_plibusbip.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/driver/r_usb_psignal.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/driver/r_usb_pstdfunction.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/src/driver/r_usb_pstdrequest.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_usb_basic/r_usb_basic.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sci_b_uart/r_sci_b_uart.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_ioport/r_ioport.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_dmac/r_dmac.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/bsp/mcu/ra8p1/bsp_linker.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/bsp/mcu/all/bsp_clocks.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/bsp/mcu/all/bsp_common.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/bsp/mcu/all/bsp_delay.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/bsp/mcu/all/bsp_group_irq.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/bsp/mcu/all/bsp_guard.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/bsp/mcu/all/bsp_io.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/bsp/mcu/all/bsp_ipc.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/bsp/mcu/all/bsp_irq.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/bsp/mcu/all/bsp_macl.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/bsp/mcu/all/bsp_ospi_b.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/bsp/mcu/all/bsp_register_protection.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/bsp/mcu/all/bsp_sbrk.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/bsp/mcu/all/bsp_sdram.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/bsp/mcu/all/bsp_security.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/bsp/cmsis/Device/RENESAS/Source/startup.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/bsp/cmsis/Device/RENESAS/Source/system.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/freertos/Lab-Project-FreeRTOS-FAT/ff_crc.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/freertos/Lab-Project-FreeRTOS-FAT/ff_dir.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/freertos/Lab-Project-FreeRTOS-FAT/ff_error.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/freertos/Lab-Project-FreeRTOS-FAT/ff_fat.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/freertos/Lab-Project-FreeRTOS-FAT/ff_file.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/freertos/Lab-Project-FreeRTOS-FAT/ff_format.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/freertos/Lab-Project-FreeRTOS-FAT/ff_ioman.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/freertos/Lab-Project-FreeRTOS-FAT/ff_memory.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/freertos/Lab-Project-FreeRTOS-FAT/ff_stdio.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/freertos/Lab-Project-FreeRTOS-FAT/ff_string.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/freertos/Lab-Project-FreeRTOS-FAT/ff_sys.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/freertos/Lab-Project-FreeRTOS-FAT/ff_time.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/board/ra8p1_ek/board_init.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/board/ra8p1_ek/board_leds.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/FreeRTOS/FreeRTOS/Source/portable/MemMang/heap_4.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/FreeRTOS/FreeRTOS/Source/event_groups.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/FreeRTOS/FreeRTOS/Source/list.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/FreeRTOS/FreeRTOS/Source/queue.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/FreeRTOS/FreeRTOS/Source/stream_buffer.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/FreeRTOS/FreeRTOS/Source/tasks.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/aws/FreeRTOS/FreeRTOS/Source/timers.c
)
