cmake_minimum_required(VERSION 3.10)
cmake_policy(SET CMP0063 NEW)

project(flecs LANGUAGES C)

option(FLECS_STATIC "Build static flecs lib" ON)
option(FLECS_SHARED "Build shared flecs lib" ON)
option(FLECS_PIC "Compile static flecs lib with position independent code (PIC)" ON)
option(FLECS_TESTS "Build flecs tests" OFF)

# Variables are only added to the cache when not defined, so that values set by a
# parent project aren't discarded.
if(NOT DEFINED FLECS_CUSTOM_BUILD)
    option(FLECS_CUSTOM_BUILD "Only build addons that are explicitly enabled" OFF)
endif()

set(FLECS_ADDON_DEFINES "")
if(FLECS_CUSTOM_BUILD)
    list(APPEND FLECS_ADDON_DEFINES FLECS_CUSTOM_BUILD)
endif()

# Defaults and dependencies of addons are handled by the flecs headers
foreach(ADDON
        ALERTS APP CACHED_QUERIES CONSTRAINT_TRAITS CPP DOC ENTITY_RANGES FRAME
        HTTP JOURNAL JSON LOG META METRICS MODULE MULTI_WORLD OS_API_IMPL PARSER
        PIPELINE PREFAB QUERY_DSL QUERY_PLANS REST SCRIPT SCRIPT_ASYNC
        SCRIPT_EDIT SCRIPT_INPUT SCRIPT_MATH SCRIPT_PLATFORM SCRIPT_SHELL STATS
        SYSTEM TIMER UNITS)
    if(NOT DEFINED FLECS_${ADDON})
        set(FLECS_${ADDON} "" CACHE STRING "Build ${ADDON} addon (ON, OFF or empty for default)")
    endif()
    if(FLECS_${ADDON})
        # Empty value, to match the defines in flecs.h
        list(APPEND FLECS_ADDON_DEFINES FLECS_${ADDON}=)
    elseif(NOT "${FLECS_${ADDON}}" STREQUAL "")
        list(APPEND FLECS_ADDON_DEFINES FLECS_NO_${ADDON})
    endif()
endforeach()

include(cmake/target_default_compile_warnings.cmake)
include(cmake/target_default_compile_options.cmake)

# Automatically generate the same folder structure in Visual Studio as we have on disk
macro(GroupSources curdir)
	file(GLOB children RELATIVE ${PROJECT_SOURCE_DIR}/${curdir} ${PROJECT_SOURCE_DIR}/${curdir}/*)
	foreach(child ${children})
		if(IS_DIRECTORY ${PROJECT_SOURCE_DIR}/${curdir}/${child})
			GroupSources(${curdir}/${child})
		else()
			string(REPLACE "/" "\\" groupname ${curdir})
            source_group(${groupname} FILES ${PROJECT_SOURCE_DIR}/${curdir}/${child})
		endif()
	endforeach()
endmacro()

file(GLOB children RELATIVE ${PROJECT_SOURCE_DIR}/. ${PROJECT_SOURCE_DIR}/./*)
foreach(child ${children})
	if(IS_DIRECTORY ${PROJECT_SOURCE_DIR}/${curdir}/${child})
		GroupSources(${child})
	endif()
endforeach()

file(GLOB_RECURSE INC include/*.h include/*.hpp)
file(GLOB_RECURSE SRC src/*.c)

set(FLECS_TARGETS "")

macro(add_flecs_target TARGET CONFIG)
    add_library(${TARGET} ${CONFIG} ${INC} ${SRC})
    add_library(flecs::${TARGET} ALIAS ${TARGET})

    target_default_compile_options_c(${TARGET})
    target_default_compile_warnings_c(${TARGET})
    target_compile_definitions(${TARGET} PUBLIC ${FLECS_ADDON_DEFINES})
    if(WIN32)
        target_link_libraries(${TARGET} wsock32 ws2_32 dbghelp)
    endif()

    if(CMAKE_SYSTEM_NAME STREQUAL "Android")
        target_include_directories(${TARGET} PRIVATE  
        "${CMAKE_ANDROID_NDK}/toolchains/llvm/prebuilt/windows-x86_64/include/")  
        message(STATUS "building Android project...")
    endif()

    if (CMAKE_SYSTEM_NAME STREQUAL "Linux")
        target_link_libraries(${TARGET} pthread m)
    endif()

    if(FLECS_PIC)
        set_property(TARGET ${TARGET} PROPERTY POSITION_INDEPENDENT_CODE ON)
    endif()

    target_include_directories(${TARGET} PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>)

    list(APPEND FLECS_TARGETS ${TARGET})
endmacro()

if(FLECS_SHARED)
    add_flecs_target(flecs SHARED)
endif()

if(FLECS_STATIC)
    add_flecs_target(flecs_static STATIC)
    target_compile_definitions(flecs_static PUBLIC flecs_STATIC)
endif()

if(FLECS_TESTS)
    enable_testing()
    add_subdirectory(test)
endif()

message(STATUS "Targets: ${FLECS_TARGETS}")

# define the install steps
include(GNUInstallDirs)
install(DIRECTORY "${PROJECT_SOURCE_DIR}/include/"
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
        FILES_MATCHING
        PATTERN "*.h"
        PATTERN "*.hpp"
        PATTERN "*.inl")

install(TARGETS ${FLECS_TARGETS}
        EXPORT flecs-export
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

install(EXPORT flecs-export
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/flecs
        NAMESPACE flecs::
        FILE flecs-config.cmake)
