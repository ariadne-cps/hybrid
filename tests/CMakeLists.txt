include(CTest)
set(UNIT_TESTS
    test_value
    test_hybrid_header_boundaries
    test_hybrid_set_interface
    test_discrete_location
    test_hybrid_space
    test_hybrid_variable_boxes
)
foreach(TEST IN LISTS UNIT_TESTS)
    add_executable(${TEST} ${TEST}.cpp)
    target_link_libraries(${TEST} PRIVATE ariadne-hybrid hybrid ariadne-testing)
    add_test(NAME ${TEST} COMMAND $<TARGET_FILE:${TEST}> --concise)
    set_property(TEST ${TEST} PROPERTY LABELS "hybrid")
endforeach()
add_custom_target(tests)
add_dependencies(tests ${UNIT_TESTS})
# Concrete hybrid-set tests are owned by Evolution.
