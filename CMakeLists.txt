cmake_minimum_required(VERSION 3.10)

project(MCStatus VERSION 1.0.2)

include(FetchContent)

add_definitions(-g)

set(SOURCES
        src/mcstatus.c
        src/errors.c
        src/server_status.c
        src/protocols/java.c
        src/protocols/legacy_java.c
        src/utils/tcp.c
        src/utils/chat_parser.c
        src/utils/ms.c
        src/utils/text_converter.c
)

add_executable(mcstatus ${SOURCES})

# getopt (Windows)

IF (MSVC)
	FetchContent_Declare(
		wingetopt
		GIT_REPOSITORY https://github.com/alex85k/wingetopt.git
		GIT_TAG	       master
		GIT_SHALLOW    TRUE
	)

	FetchContent_MakeAvailable(wingetopt)

	target_link_libraries(mcstatus PRIVATE wingetopt)
ENDIF()

# cJSON

set(ENABLE_CJSON_UTILS ON CACHE BOOL "" FORCE)
set(ENABLE_CJSON_TESTS OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
	cJSON
	GIT_REPOSITORY https://github.com/DaveGamble/cJSON.git
	GIT_TAG        6d9f2443ab071f86e5d9b43025a40929ec41c46c
	GIT_SHALLOW    TRUE
)

FetchContent_MakeAvailable(cJSON)

target_link_libraries(mcstatus PRIVATE cjson)
target_link_libraries(mcstatus PRIVATE cjson_utils)

file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/include/cjson")
configure_file("${cJSON_SOURCE_DIR}/cJSON.h"       "${CMAKE_CURRENT_BINARY_DIR}/include/cjson/" COPYONLY)
configure_file("${cJSON_SOURCE_DIR}/cJSON_Utils.h" "${CMAKE_CURRENT_BINARY_DIR}/include/cjson/" COPYONLY)
target_include_directories(cjson INTERFACE $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/include>)

# b64

FetchContent_Declare(
	libb64
	GIT_REPOSITORY https://git.code.sf.net/p/libb64/git
	GIT_TAG        Release-1.2.1
	GIT_SHALLOW    TRUE
)

FetchContent_Populate(libb64)

add_library(libb64 STATIC
	${libb64_SOURCE_DIR}/src/cencode.c
	${libb64_SOURCE_DIR}/src/cdecode.c
)

target_include_directories(libb64 PUBLIC
	${libb64_SOURCE_DIR}/include
)

target_link_libraries(mcstatus PRIVATE libb64)
