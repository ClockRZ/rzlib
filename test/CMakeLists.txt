#add_executable(${PROJECT_NAME} WIN32 ${SOURCE_FILE} ${HEADER_FILE}) #添加WIN32无命令行黑窗
link_libraries(rz pthread)

add_executable(test test.c)
#add_executable(test_mem test_mem.c)

# container
#add_executable(test_vector container/test_vector.c)
#add_executable(test_deque container/test_deque.c)
#add_executable(test_stack container/test_stack.c)
#add_executable(test_queue container/test_queue.c)
#add_executable(test_list container/test_list.c)
#add_executable(test_nmap container/test_nmap.c)
# event
#add_executable(test_event test_event.c)
# base64
#add_executable(test_base64 test_base64.c)
# interface
#add_executable(test_interface interface/test_interface.c)

# for clangd
# cp compile_commands.json to project path after test_mem target generated
add_custom_command(
    TARGET test POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
        ${PROJECT_BINARY_DIR}/compile_commands.json
        ${PROJECT_SOURCE_DIR}/compile_commands.json
    COMMENT "Copying compile_commands.json to project root"
)
#target_link_libraries(main libm)
