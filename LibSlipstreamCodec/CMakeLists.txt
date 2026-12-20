add_library(codec GCMD.cpp GCOE.cpp
        ../ProcessData/CsvReplay.h
        ../ProcessData/CsvReplay.cpp)

add_library(ExecutionEngine::codec ALIAS codec)

target_include_directories(codec
        PUBLIC
            ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(codec PUBLIC cxx_std_20)