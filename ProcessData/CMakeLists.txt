add_library(csvParser CsvReplay.cpp)

add_library(ExecutionEngine::csvParser ALIAS csvParser)

target_include_directories(csvParser
        PUBLIC
            ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(csvParser PUBLIC cxx_std_20)