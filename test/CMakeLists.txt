# Use Catch2WithMain for Catch2 v3 which provides the main function
if(TARGET Catch2::Catch2WithMain)
    set(CATCH2_MAIN_TARGET Catch2::Catch2WithMain)
    message(STATUS "Using Catch2::Catch2WithMain from FetchContent")
else()
    # Fallback: create testmain library with local Catch2
    add_library(testmain STATIC main.cc)
    target_include_directories(testmain PUBLIC 
        ${CMAKE_SOURCE_DIR}
        ${CMAKE_SOURCE_DIR}/externals
    )
    target_compile_definitions(testmain PUBLIC CATCH_CONFIG_NO_POSIX_SIGNALS=1)
    set(CATCH2_MAIN_TARGET testmain)
    message(STATUS "Using local Catch2 from externals/")
endif()

add_executable(integration_volume_test integration_volume.test.cc)
target_link_libraries(integration_volume_test PRIVATE ${CATCH2_MAIN_TARGET} CUBA::cuba GSL::gsl cubacpp_compiler_flags)
add_test(integration_volume_test integration_volume_test)

add_executable(integrand_traits_test integrand_traits.test.cc)
target_link_libraries(integrand_traits_test PRIVATE ${CATCH2_MAIN_TARGET} cubacpp_compiler_flags)
add_test(integrand_traits_test integrand_traits_test)

add_executable(integrand_test integrand.test.cc)
target_link_libraries(integrand_test PRIVATE ${CATCH2_MAIN_TARGET} CUBA::cuba GSL::gsl cubacpp_compiler_flags)
add_test(integrand_test integrand_test)

add_executable(integration_test integration.test.cc)
target_link_libraries(integration_test PRIVATE ${CATCH2_MAIN_TARGET} CUBA::cuba GSL::gsl cubacpp_compiler_flags)
add_test(integration_test integration_test)

add_executable(two_d_plot two_d_plot.cc)
target_link_libraries(two_d_plot PRIVATE CUBA::cuba cubacpp_compiler_flags)

add_executable(performance_comparison performance_comparison.cc)
target_link_libraries(performance_comparison PRIVATE CUBA::cuba cubacpp_compiler_flags)

add_executable(performance_comparison2 performance_comparison2.cc)
target_link_libraries(performance_comparison2 PRIVATE CUBA::cuba cubacpp_compiler_flags)

add_executable(performance_comparison3 performance_comparison3.cc)
target_link_libraries(performance_comparison3 PRIVATE CUBA::cuba cubacpp_compiler_flags)