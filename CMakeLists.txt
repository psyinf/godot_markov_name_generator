cmake_minimum_required(VERSION 3.22)
project(markov_names VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Godot GDExtension CMake configuration
set(GODOT_GDEXTENSION_DIR "${CMAKE_CURRENT_SOURCE_DIR}/godot-cpp" CACHE STRING "Path to GDExtension interface")
set(CMAKE_INSTALL_PREFIX "${CMAKE_CURRENT_SOURCE_DIR}/demo/addons/markov_names/bin" CACHE PATH "Installation directory")

# Add godot-cpp as a subdirectory
add_subdirectory(godot-cpp)

# Collect all source files
file(GLOB_RECURSE INTERNAL_SOURCES 
    "src/internal/*.cpp"
)

file(GLOB_RECURSE WRAPPER_SOURCES 
    "src/wrappers/*.cpp"
)

file(GLOB REGISTER_SOURCES 
    "src/*.cpp"
)

set(SOURCES 
    ${INTERNAL_SOURCES}
    ${WRAPPER_SOURCES}
    ${REGISTER_SOURCES}
)

# Create the GDExtension library
add_library(${PROJECT_NAME} SHARED ${SOURCES})

# Link against godot-cpp
target_link_libraries(${PROJECT_NAME} PRIVATE godot::cpp)

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/internal
    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrappers
)

# Platform-specific settings
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4 /WX-)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra)
endif()

# Determine build type for naming (template_debug or template_release)
if(CMAKE_BUILD_TYPE MATCHES "Debug")
    set(GODOT_BUILD_TYPE "template_debug")
else()
    set(GODOT_BUILD_TYPE "template_release")
endif()

# Platform-specific library naming to match .gdextension file
if(WIN32)
    set(LIBRARY_NAME "libmarkov_names.windows.${GODOT_BUILD_TYPE}.x86_64")
    set(LIBRARY_EXTENSION ".dll")
elseif(APPLE)
    set(LIBRARY_NAME "libmarkov_names.macos.${GODOT_BUILD_TYPE}.universal")
    set(LIBRARY_EXTENSION ".framework")
else() # Linux
    set(LIBRARY_NAME "libmarkov_names.linux.${GODOT_BUILD_TYPE}.x86_64")
    set(LIBRARY_EXTENSION ".so")
endif()

# Set output directory and naming
set(OUTPUT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/demo/addons/markov_names/bin")

set_target_properties(${PROJECT_NAME} PROPERTIES
    OUTPUT_NAME "${LIBRARY_NAME}"
    PREFIX ""
    SUFFIX "${LIBRARY_EXTENSION}"
    # Prevent MSVC from adding Debug/Release subdirectories
    LIBRARY_OUTPUT_DIRECTORY "${OUTPUT_DIR}"
    RUNTIME_OUTPUT_DIRECTORY "${OUTPUT_DIR}"
    LIBRARY_OUTPUT_DIRECTORY_DEBUG "${OUTPUT_DIR}"
    LIBRARY_OUTPUT_DIRECTORY_RELEASE "${OUTPUT_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG "${OUTPUT_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${OUTPUT_DIR}"
    ARCHIVE_OUTPUT_DIRECTORY "${OUTPUT_DIR}"
    ARCHIVE_OUTPUT_DIRECTORY_DEBUG "${OUTPUT_DIR}"
    ARCHIVE_OUTPUT_DIRECTORY_RELEASE "${OUTPUT_DIR}"
)

# Install target for manual installation
install(TARGETS ${PROJECT_NAME}
    LIBRARY DESTINATION .
    RUNTIME DESTINATION .
)

# Add build info
message(STATUS "Building Markov Names GDExtension")
message(STATUS "  Version: ${PROJECT_VERSION}")
message(STATUS "  Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  Godot build type: ${GODOT_BUILD_TYPE}")
message(STATUS "  Output: ${OUTPUT_DIR}/${LIBRARY_NAME}${LIBRARY_EXTENSION}")
message(STATUS "  Install prefix: ${CMAKE_INSTALL_PREFIX}")
