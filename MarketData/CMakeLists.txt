add_executable(MDClient md_client.cpp)

target_link_libraries(MDClient PRIVATE ExecutionEngine::codec)