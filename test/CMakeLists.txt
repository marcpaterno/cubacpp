# Create the demo executable.
add_executable(test_integration test_integration.cc)
target_include_directories(test_integration
                           PRIVATE
                           ${CMAKE_SOURCE_DIR}
                           ${CUBA_INCLUDE_DIR})
target_link_libraries(test_integration PRIVATE ${CUBA_LIBRARIES})

# Tests follow
add_executable(test_integrand test_integrand.cc)
target_include_directories(test_integrand PRIVATE ${CMAKE_SOURCE_DIR})
add_test(test_integrand test_integrand)

