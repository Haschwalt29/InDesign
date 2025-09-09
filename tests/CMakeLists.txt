# Simple test build without external frameworks

function(add_simple_test test_name)
	add_executable(${test_name} ${ARGN})
	target_link_libraries(${test_name} PRIVATE InDesignAutoStyler)
	add_test(NAME ${test_name} COMMAND ${test_name})
endfunction()

add_simple_test(test_template_parser test_template_parser.cpp)
add_simple_test(test_style_manager test_style_manager.cpp)
add_simple_test(test_document_manager test_document_manager.cpp)
