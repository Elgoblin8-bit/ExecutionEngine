add_executable(OEClient oe_client.cpp)

target_link_libraries(OEClient PRIVATE ExecutionEngine::codec)