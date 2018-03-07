# I'm not sure what is the lowest minimum version that really
# is acceptable, but much older than this seems unlikely.
cmake_minimum_required(VERSION 3.0 FATAL_ERROR)
project(cubacpp VERSION 0.1.0 LANGUAGES CXX)
enable_testing()

# These flags are used by everything in the project.
# Put anything that affects the ABI here -- e.g., the standard level.
add_compile_options(-W -Wall -Werror)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Create the demo executable.
add_executable(test_integration test_integration.cc)
target_include_directories(test_integration PRIVATE ${CMAKE_SOURCE_DIR}
    ${CUBA_INCLUDE_DIR})
target_link_libraries(test_integration PRIVATE ${CUBA_LIBRARIES})

# Tests follow
add_executable(test_integrand test_integrand.cc)
target_include_directories(test_integrand PRIVATE ${CMAKE_SOURCE_DIR})
add_test(test_integrand test_integrand)

