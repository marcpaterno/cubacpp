set(UNIT_TEST_LIST
    integration
    integrand)

foreach(NAME IN LISTS UNIT_TEST_LIST)
  list(APPEND UNIT_TEST_SOURCE_LIST
    ${NAME}.test.cc)
endforeach()

set(TARGET_NAME tests)

add_executable(${TARGET_NAME}
  main.cc
  ${UNIT_TEST_SOURCE_LIST})

target_link_libraries(${TARGET_NAME}
  PRIVATE ${CUBA_LIBRARIES})

target_include_directories(${TARGET_NAME}
                          PRIVATE
                          ${CMAKE_SOURCE_DIR}
                          ${CMAKE_SOURCE_DIR}/externals
                          ${CUBA_INCLUDE_DIR})

add_test(NAME ${TARGET_NAME}
         COMMAND ${TARGET_NAME} -r console)
