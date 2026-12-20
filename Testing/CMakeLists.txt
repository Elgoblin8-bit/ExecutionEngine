add_executable(UnitTests test_core.cpp
        codec_tests.cpp
        market_data_tests.cpp
        order_entry_tests.cpp
        replay_tests.cpp
)

target_link_libraries(UnitTests PRIVATE codec doctest)



