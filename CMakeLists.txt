cmake_minimum_required(VERSION 3.15 FATAL_ERROR)
project(cubacpp VERSION 0.2.0 LANGUAGES C CXX)
enable_testing()

# Set default build type to Release if not specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type (default: Release)" FORCE)
endif()

# Set C++ standard globally - this affects ABI
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Create an interface library to hold common compile options and include paths
# This prevents flags from leaking to external dependencies
add_library(cubacpp_compiler_flags INTERFACE)
target_compile_options(cubacpp_compiler_flags INTERFACE
    -Wall -Werror -Wextra
)
target_include_directories(cubacpp_compiler_flags INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH}
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules)

# Dependency Management Options
# ==============================
# Control whether dependencies are built from source or use system libraries.
# When OFF, CMake will use find_package() to locate system-installed libraries.
#
# Examples:
#   Use Homebrew GSL and build CUBA from source:
#     cmake -B build -DUSE_FETCHCONTENT_CUBA=ON -DUSE_FETCHCONTENT_GSL=OFF
#
#   Use system libraries for both:
#     cmake -B build -DUSE_FETCHCONTENT=OFF
#
#   Build both from source (default):
#     cmake -B build
#
option(USE_FETCHCONTENT_CUBA "Download and build CUBA via FetchContent" ON)
option(USE_FETCHCONTENT_GSL "Download and build GSL via FetchContent" ON)

# Legacy option for compatibility
option(USE_FETCHCONTENT "Download and build dependencies via FetchContent" ON)

# If USE_FETCHCONTENT is explicitly set to OFF, override individual options
if(NOT USE_FETCHCONTENT)
    set(USE_FETCHCONTENT_CUBA OFF)
    set(USE_FETCHCONTENT_GSL OFF)
endif()

if(USE_FETCHCONTENT_CUBA OR USE_FETCHCONTENT_GSL)
    include(FetchContent)
    message(STATUS "Using FetchContent to download and build dependencies at configure time")
    
    # Suppress deprecation warning for FetchContent_Populate with non-CMake projects
    # CMP0169: FetchContent_Populate should not be called directly
    if(POLICY CMP0169)
        cmake_policy(SET CMP0169 OLD)
    endif()
    
    # Fetch Catch2 test framework (v3.12.0)
    message(STATUS "Fetching Catch2 v3.12.0...")
    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.12.0
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(Catch2)
    
    # Set install directories
    set(DEPS_INSTALL_DIR ${CMAKE_BINARY_DIR}/deps-install)
    set(CUBA_INSTALL_DIR ${DEPS_INSTALL_DIR}/cuba)
    set(GSL_INSTALL_DIR ${DEPS_INSTALL_DIR}/gsl)
endif()

if(USE_FETCHCONTENT_CUBA)
    # Download and configure CUBA library at configure time
    message(STATUS "Downloading and configuring CUBA 4.2...")
    FetchContent_Declare(
        cuba_download
        URL http://www.feynarts.de/cuba/Cuba-4.2.tar.gz
        URL_HASH MD5=42ca67a0d6b2704112f1ec6763ddbd40
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
        SOURCE_DIR ${CMAKE_BINARY_DIR}/_deps/cuba-src
    )
    
    # Get properties without populating
    FetchContent_GetProperties(cuba_download)
    if(NOT cuba_download_POPULATED)
        # Manually populate to get source directory
        FetchContent_Populate(cuba_download)
        
        # Patch Fork.c to fix compilation issue when HAVE_FORK is not defined
        file(READ ${cuba_download_SOURCE_DIR}/src/common/Fork.c FORK_C_CONTENT)
        string(REPLACE 
            "Extern void SUFFIX(cubafork)(Spin **pspin) {}"
            "Extern void SUFFIX(cubafork)(Spin **pspin) {}\n\n/* Stub for MasterExit when fork is disabled */\n#ifndef HAVE_FORK\n#undef MasterExit\n#define MasterExit() do {} while(0)\n#endif"
            FORK_C_CONTENT "${FORK_C_CONTENT}")
        file(WRITE ${cuba_download_SOURCE_DIR}/src/common/Fork.c "${FORK_C_CONTENT}")
    endif()
    
    # Configure CUBA at configure time (build at build time)
    set(CUBA_CONFIGURED_STAMP ${cuba_download_SOURCE_DIR}/.cuba_configured)
    if(NOT EXISTS ${CUBA_CONFIGURED_STAMP})
        message(STATUS "Configuring CUBA library without forking support...")
        file(MAKE_DIRECTORY ${CUBA_INSTALL_DIR})
        file(MAKE_DIRECTORY ${CUBA_INSTALL_DIR}/include)
        file(MAKE_DIRECTORY ${CUBA_INSTALL_DIR}/lib)
        
        # Set environment to disable fork detection
        set(ENV{ac_cv_func_fork} "no")
        
        execute_process(
            COMMAND ${cuba_download_SOURCE_DIR}/configure 
                --prefix=${CUBA_INSTALL_DIR}
                CC=${CMAKE_C_COMPILER}
                CFLAGS=-fPIC
            WORKING_DIRECTORY ${cuba_download_SOURCE_DIR}
            RESULT_VARIABLE CUBA_CONFIGURE_RESULT
            OUTPUT_QUIET
            ERROR_QUIET
        )
        
        if(NOT CUBA_CONFIGURE_RESULT EQUAL 0)
            message(FATAL_ERROR "CUBA configure failed")
        endif()
        
        # Mark as configured
        file(TOUCH ${CUBA_CONFIGURED_STAMP})
        message(STATUS "CUBA configured successfully")
    else()
        message(STATUS "CUBA already configured")
    endif()
    
    # Create custom command to build CUBA at build time
    add_custom_command(
        OUTPUT ${CUBA_INSTALL_DIR}/lib/libcuba.a
        COMMAND make lib
        COMMAND make install
        WORKING_DIRECTORY ${cuba_download_SOURCE_DIR}
        COMMENT "Building CUBA library..."
        VERBATIM
    )
    
    # Create custom target that depends on the build output
    add_custom_target(build_cuba
        DEPENDS ${CUBA_INSTALL_DIR}/lib/libcuba.a
    )
    
    # Create imported target for CUBA
    add_library(CUBA::cuba STATIC IMPORTED GLOBAL)
    set_target_properties(CUBA::cuba PROPERTIES
        IMPORTED_LOCATION ${CUBA_INSTALL_DIR}/lib/libcuba.a
        INTERFACE_INCLUDE_DIRECTORIES ${CUBA_INSTALL_DIR}/include
    )
    add_dependencies(CUBA::cuba build_cuba)
    
    # Legacy variables for compatibility (prefer using targets directly)
    set(CUBA_LIBRARIES CUBA::cuba)
else()
    # Use system/Homebrew CUBA
    find_package(CUBA REQUIRED)
endif()

if(USE_FETCHCONTENT_GSL)
    # Download and configure GSL library at configure time
    message(STATUS "Downloading and configuring GSL 2.8...")
    FetchContent_Declare(
        gsl_download
        URL https://ftp.gnu.org/gnu/gsl/gsl-2.8.tar.gz
        URL_HASH SHA256=6a99eeed15632c6354895b1dd542ed5a855c0f15d9ad1326c6fe2b2c9e423190
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
        SOURCE_DIR ${CMAKE_BINARY_DIR}/_deps/gsl-src
    )
    
    # Get properties without populating
    FetchContent_GetProperties(gsl_download)
    if(NOT gsl_download_POPULATED)
        # Manually populate to get source directory
        FetchContent_Populate(gsl_download)
    endif()
    
    # Configure GSL at configure time (build at build time)
    set(GSL_CONFIGURED_STAMP ${gsl_download_SOURCE_DIR}/.gsl_configured)
    if(NOT EXISTS ${GSL_CONFIGURED_STAMP})
        message(STATUS "Configuring GSL library...")
        file(MAKE_DIRECTORY ${GSL_INSTALL_DIR})
        file(MAKE_DIRECTORY ${GSL_INSTALL_DIR}/include)
        file(MAKE_DIRECTORY ${GSL_INSTALL_DIR}/lib)
        
        execute_process(
            COMMAND ${gsl_download_SOURCE_DIR}/configure 
                --prefix=${GSL_INSTALL_DIR}
                --disable-shared
                --enable-static
                CC=${CMAKE_C_COMPILER}
                CFLAGS=-fPIC
            WORKING_DIRECTORY ${gsl_download_SOURCE_DIR}
            RESULT_VARIABLE GSL_CONFIGURE_RESULT
            OUTPUT_QUIET
            ERROR_QUIET
        )
        
        if(NOT GSL_CONFIGURE_RESULT EQUAL 0)
            message(FATAL_ERROR "GSL configure failed")
        endif()
        
        # Mark as configured
        file(TOUCH ${GSL_CONFIGURED_STAMP})
        message(STATUS "GSL configured successfully")
    else()
        message(STATUS "GSL already configured")
    endif()
    
    # Ensure directories exist for CMake validation
    file(MAKE_DIRECTORY ${GSL_INSTALL_DIR}/include)
    file(MAKE_DIRECTORY ${GSL_INSTALL_DIR}/lib)
    
    # Create custom command to build GSL at build time
    add_custom_command(
        OUTPUT 
            ${GSL_INSTALL_DIR}/lib/libgsl.a
            ${GSL_INSTALL_DIR}/lib/libgslcblas.a
        COMMAND make -j4
        COMMAND make install
        WORKING_DIRECTORY ${gsl_download_SOURCE_DIR}
        COMMENT "Building GSL library (this may take a few minutes)..."
        VERBATIM
    )
    
    # Create custom target that depends on the build output
    add_custom_target(build_gsl
        DEPENDS 
            ${GSL_INSTALL_DIR}/lib/libgsl.a
            ${GSL_INSTALL_DIR}/lib/libgslcblas.a
    )
    
    # Create imported targets for GSL
    add_library(GSL::gsl STATIC IMPORTED GLOBAL)
    add_library(GSL::gslcblas STATIC IMPORTED GLOBAL)
    
    set_target_properties(GSL::gsl PROPERTIES
        IMPORTED_LOCATION ${GSL_INSTALL_DIR}/lib/libgsl.a
        INTERFACE_INCLUDE_DIRECTORIES ${GSL_INSTALL_DIR}/include
        INTERFACE_LINK_LIBRARIES GSL::gslcblas
    )
    
    set_target_properties(GSL::gslcblas PROPERTIES
        IMPORTED_LOCATION ${GSL_INSTALL_DIR}/lib/libgslcblas.a
        INTERFACE_INCLUDE_DIRECTORIES ${GSL_INSTALL_DIR}/include
    )
    
    add_dependencies(GSL::gsl build_gsl)
    add_dependencies(GSL::gslcblas build_gsl)
    
    # Legacy variables for compatibility (prefer using targets directly)
    set(GSL_LIBRARIES GSL::gsl GSL::gslcblas)
else()
    # Use system/Homebrew GSL
    find_package(GSL REQUIRED)
    
    # Homebrew's FindGSL might not create the gslcblas target, ensure it exists
    if(NOT TARGET GSL::gslcblas)
        add_library(GSL::gslcblas INTERFACE IMPORTED)
    endif()
endif()

if(USE_FETCHCONTENT_CUBA OR USE_FETCHCONTENT_GSL)
    message(STATUS "All dependencies configured successfully")
    if(USE_FETCHCONTENT_CUBA)
        message(STATUS "CUBA will be installed to: ${CUBA_INSTALL_DIR}")
    endif()
    if(USE_FETCHCONTENT_GSL)
        message(STATUS "GSL will be installed to: ${GSL_INSTALL_DIR}")
    endif()
    message(STATUS "Dependencies will be built when you run the build command")
endif()

add_subdirectory(test)
