cmake_minimum_required(VERSION 3.17)
project(
		CS251Projects
		VERSION 0.1
		DESCRIPTION "CS251Projects"
)

# Set a default build type if none was specified
set(default_build_type "Release")

if (NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
	message(STATUS "Setting build type to '${default_build_type}' as none was specified.")
	set(CMAKE_BUILD_TYPE "${default_build_type}" CACHE
			STRING "Choose the type of build." FORCE)
	# Set the possible values of build type for cmake-gui
	set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS
			"Debug" "Release")
endif ()

if (CMAKE_BUILD_TYPE MATCHES "^[Rr]elease")
    set(DEBUG_STATUS NDEBUG)
elseif (CMAKE_BUILD_TYPE MATCHES "[Dd]ebug")
    set(DEBUG_STATUS _DEBUG)
endif ()

set(CMAKE_CXX_STANDARD 17)
# Options that control optimization: http://gcc.gnu.org/onlinedocs/gcc/Optimize-Options.html



set(CMAKE_POSITION_INDEPENDENT_CODE ON)
include_directories(${CMAKE_CURRENT_BINARY_DIR})

# ------------------------------------------------------------------
# Project 3
# ------------------------------------------------------------------
file(GLOB LOCAL_PROJECTS_SOURCES "src/*.cpp")

add_library(project3
    STATIC
    ${LOCAL_PROJECTS_SOURCES}
)

target_compile_definitions(project3
    PRIVATE
    NOMINMAX
)

set(LOCAL_PROJECTS_INCLUDES
    ${CMAKE_CURRENT_BINARY_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_include_directories(project3
    PUBLIC
    ${LOCAL_PROJECTS_INCLUDES}
)

add_executable(better-hash-table-app
    "src/hash_table_app.cpp")

target_link_libraries(better-hash-table-app
    project3
)

target_compile_definitions(better-hash-table-app
    PRIVATE
    NOMINMAX
)

add_executable(bloom-filter-app
    "src/bloom_filter_app.cpp")

target_link_libraries(bloom-filter-app
    project3
)

target_compile_definitions(bloom-filter-app
    PRIVATE
    NOMINMAX
)

add_executable(palindrome-protocol-app
    "src/palindrome_protocol_app.cpp")

target_link_libraries(palindrome-protocol-app
    project3
)

target_compile_definitions(palindrome-protocol-app
    PRIVATE
    NOMINMAX
)

add_executable(prob-firewall-app
    "src/prob_firewall_app.cpp")

target_link_libraries(prob-firewall-app
    project3
)

target_compile_definitions(prob-firewall-app
    PRIVATE
    NOMINMAX
)
