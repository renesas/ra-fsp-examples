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
project(NetX_crypto_ek_ra8p1_ep_cmakebuild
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
	${CMAKE_CURRENT_SOURCE_DIR}/ra_cfg/fsp_cfg/middleware
	${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/private/inc
	${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/public/inc
	${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive
	${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/common
	${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce
	${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/inc/crypto_common
	${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/inc
	${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src
	${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/inc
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
    ${CMAKE_CURRENT_SOURCE_DIR}/src/aes_example_app.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/aes_thread_entry.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ecc_example_app.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ecc_thread_entry.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/hal_warmstart.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/rsa_example_app.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/rsa_thread_entry.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/terminal.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/terminal_thread_entry.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_gen/aes_thread.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_gen/common_data.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_gen/ecc_thread.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_gen/hal_data.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_gen/main.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_gen/pin_data.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_gen/rsa_thread.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_gen/terminal_thread.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra_gen/vector_data.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_block_allocate.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_block_pool_cleanup.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_block_pool_create.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_block_pool_delete.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_block_pool_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_block_pool_initialize.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_block_pool_performance_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_block_pool_performance_system_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_block_pool_prioritize.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_block_release.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_byte_allocate.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_byte_pool_cleanup.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_byte_pool_create.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_byte_pool_delete.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_byte_pool_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_byte_pool_initialize.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_byte_pool_performance_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_byte_pool_performance_system_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_byte_pool_prioritize.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_byte_pool_search.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_byte_release.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_event_flags_cleanup.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_event_flags_create.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_event_flags_delete.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_event_flags_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_event_flags_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_event_flags_initialize.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_event_flags_performance_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_event_flags_performance_system_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_event_flags_set.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_event_flags_set_notify.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_initialize_high_level.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_initialize_kernel_enter.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_initialize_kernel_setup.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_mutex_cleanup.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_mutex_create.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_mutex_delete.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_mutex_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_mutex_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_mutex_initialize.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_mutex_performance_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_mutex_performance_system_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_mutex_prioritize.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_mutex_priority_change.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_mutex_put.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_queue_cleanup.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_queue_create.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_queue_delete.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_queue_flush.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_queue_front_send.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_queue_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_queue_initialize.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_queue_performance_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_queue_performance_system_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_queue_prioritize.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_queue_receive.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_queue_send.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_queue_send_notify.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_semaphore_ceiling_put.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_semaphore_cleanup.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_semaphore_create.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_semaphore_delete.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_semaphore_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_semaphore_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_semaphore_initialize.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_semaphore_performance_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_semaphore_performance_system_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_semaphore_prioritize.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_semaphore_put.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_semaphore_put_notify.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_create.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_delete.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_entry_exit_notify.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_identify.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_initialize.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_performance_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_performance_system_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_preemption_change.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_priority_change.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_relinquish.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_reset.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_resume.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_shell_entry.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_sleep.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_stack_analyze.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_stack_error_handler.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_stack_error_notify.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_suspend.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_system_preempt_check.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_system_resume.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_system_suspend.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_terminate.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_time_slice.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_time_slice_change.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_timeout.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_thread_wait_abort.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_time_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_time_set.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_timer_activate.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_timer_change.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_timer_create.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_timer_deactivate.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_timer_delete.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_timer_expiration_process.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_timer_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_timer_initialize.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_timer_performance_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_timer_performance_system_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_timer_system_activate.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_timer_system_deactivate.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_timer_thread_entry.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_trace_buffer_full_notify.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_trace_disable.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_trace_enable.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_trace_event_filter.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_trace_event_unfilter.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_trace_initialize.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_trace_interrupt_control.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_trace_isr_enter_insert.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_trace_isr_exit_insert.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_trace_object_register.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_trace_object_unregister.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/tx_trace_user_event_insert.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_block_allocate.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_block_pool_create.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_block_pool_delete.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_block_pool_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_block_pool_prioritize.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_block_release.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_byte_allocate.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_byte_pool_create.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_byte_pool_delete.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_byte_pool_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_byte_pool_prioritize.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_byte_release.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_event_flags_create.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_event_flags_delete.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_event_flags_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_event_flags_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_event_flags_set.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_event_flags_set_notify.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_mutex_create.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_mutex_delete.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_mutex_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_mutex_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_mutex_prioritize.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_mutex_put.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_queue_create.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_queue_delete.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_queue_flush.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_queue_front_send.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_queue_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_queue_prioritize.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_queue_receive.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_queue_send.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_queue_send_notify.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_semaphore_ceiling_put.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_semaphore_create.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_semaphore_delete.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_semaphore_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_semaphore_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_semaphore_prioritize.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_semaphore_put.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_semaphore_put_notify.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_thread_create.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_thread_delete.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_thread_entry_exit_notify.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_thread_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_thread_preemption_change.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_thread_priority_change.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_thread_relinquish.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_thread_reset.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_thread_resume.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_thread_suspend.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_thread_terminate.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_thread_time_slice_change.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_thread_wait_abort.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_timer_activate.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_timer_change.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_timer_create.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_timer_deactivate.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_timer_delete.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/threadx/common/src/txe_timer_info_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_3des.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_des.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_dh.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_drbg.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_ec_secp192r1_fixed_points.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_ec_secp224r1_fixed_points.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_ec_secp256r1_fixed_points.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_ec_secp384r1_fixed_points.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_ec_secp521r1_fixed_points.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_ecjpake.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_hkdf.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_hmac.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_hmac_md5.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_hmac_sha1.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_hmac_sha2.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_hmac_sha5.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_huge_number.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_huge_number_extended.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_md5.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_methods.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_null_cipher.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_phash.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_pkcs1_v1.5.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_sha1.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_tls_prf_1.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_tls_prf_sha256.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_tls_prf_sha384.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_tls_prf_sha512.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/microsoft/azure-rtos/netxduo/crypto_libraries/src/nx_crypto_xcbc_mac.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_threadx_port/tx_iar.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_threadx_port/tx_initialize_low_level.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_threadx_port/tx_isr_end.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_threadx_port/tx_isr_start.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_threadx_port/tx_port_wait_thread_ready.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_threadx_port/tx_thread_interrupt_control.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_threadx_port/tx_thread_interrupt_disable.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_threadx_port/tx_thread_interrupt_restore.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_threadx_port/tx_thread_schedule.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_threadx_port/tx_thread_secure_stack_allocate.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_threadx_port/tx_thread_secure_stack_free.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_threadx_port/tx_thread_stack_build.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_threadx_port/tx_thread_system_return.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_threadx_port/tx_timer_interrupt.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_threadx_port/txe_thread_secure_stack_allocate.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_threadx_port/txe_thread_secure_stack_free.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/nx_crypto_aes_alt.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/nx_crypto_aes_alt_process.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/nx_crypto_cbc_alt.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/nx_crypto_cbc_alt_process.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/nx_crypto_ccm_alt.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/nx_crypto_ccm_alt_process.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/nx_crypto_ctr_alt.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/nx_crypto_ctr_alt_process.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/nx_crypto_ec_alt.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/nx_crypto_ec_alt_process.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/nx_crypto_ecdh_alt.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/nx_crypto_ecdh_alt_process.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/nx_crypto_ecdsa_alt.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/nx_crypto_ecdsa_alt_process.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/nx_crypto_gcm_alt.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/nx_crypto_gcm_alt_process.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/nx_crypto_generic_ciphersuites.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/nx_crypto_initialize_alt.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/nx_crypto_rsa_alt.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/nx_crypto_rsa_alt_process.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/nx_crypto_sha2_alt.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/nx_crypto_sha2_alt_process.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/nx_crypto_sha5_alt.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/nx_crypto_sha5_alt_process.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/rm_netx_secure_crypto/rm_netx_secure_crypto.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sci_b_uart/r_sci_b_uart.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/DomainParams.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/change_endian_long.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func008.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func012.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func013.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func016.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func017.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func027.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func028.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func031.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func043.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func044.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func048.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func049.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func052.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func053.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func054.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func055.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func056.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func057.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func058.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func059.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func061.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func062.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func063.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func065.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func068.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func070.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func071.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func073.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func074.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func075.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func076.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func077.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func078.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func079.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func081.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func082.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func083.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func086.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func087.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func088.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func089.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func090.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func091.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func092.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func093.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func094.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func095.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func100.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func101.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func102.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func103.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func202.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func209.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func214.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func215.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func216.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func302.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func303.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func304.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func305.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func310.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func311.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func312.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func313.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func314.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func315.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func316.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func317.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func318.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func319.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func320.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func321.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func322.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func323.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func324.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func401.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func402.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func403.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func404.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func405.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func406.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func501.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func502.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_func503.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p00.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p07.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p08.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p0a.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p0b.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p11.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p12.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p13.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p14.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p15.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p16.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p17.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p18.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p19.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p1a.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p1b.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p20.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p21.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p29a.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p29f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p29i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p29t.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p29u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p2b.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p2c.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p2d.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p2e.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p31.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p32a.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p32f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p32i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p32t.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p32u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p34a.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p34f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p34i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p34t.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p34u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p36a.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p36f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p36i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p36t.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p36u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p3a.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p3b.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p3c.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p3d.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p3e.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p3f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p40.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p41f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p41i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p41u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p44f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p44i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p44u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p47f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p47i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p47u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p49f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p49i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p49o.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p49r.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p49s.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p49t.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p49u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p50f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p50i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p50u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p53.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p54.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p55.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p56.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p57.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p58f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p58i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p58r.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p58s.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p58u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p6e.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p70.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p72.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p73f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p73i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p73r.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p73s.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p73u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p74.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p75.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p75f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p75i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p75r.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p75s.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p75u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p76f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p76i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p76u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p78f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p78i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p78r.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p78s.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p78u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p79.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p7a.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p7b.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p7c.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p7d.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p7e.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p7f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p81.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p82.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p83a.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p83f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p83i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p83t.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p83u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p85a.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p85f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p85i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p85t.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p85u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p87f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p87i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p87u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p89f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p89i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p89u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p95f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p95i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p95u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p96f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p96i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p96r.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p96s.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p96u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p97a.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p97f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p97i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p97r.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p97s.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p97t.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p97u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p98f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p98i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p98u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p9a.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p9b.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_p9c.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pa1f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pa1i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pa1u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pa4f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pa4i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pa4u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pa7f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pa7i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pa7u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pb0f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pb0i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pb0u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pb3f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pb3i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pb3u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pb6f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pb6i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pb6u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pb9f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pb9i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pb9u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pc2f.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pc2i.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pc2u.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pdcf.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pdci.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pdcu.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pf0.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pf1.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pf4.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pf5.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pf6.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/hw_sce_p_pf9.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/primitive/s_flash2.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_sce/crypto_procedures/src/rsip_e50d/plainkey/adaptors/r_sce_adapt.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/fsp/src/r_ioport/r_ioport.c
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
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/board/ra8p1_ek/board_init.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ra/board/ra8p1_ek/board_leds.c
)
