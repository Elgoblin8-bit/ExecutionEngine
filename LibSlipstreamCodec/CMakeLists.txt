add_library(codec GCMD.cpp GCOE.cpp
        ../ProcessData/CsvReplay.cpp
        Timer.h)

add_library(ExecutionEngine::codec ALIAS codec)

target_include_directories(codec
        PUBLIC
            ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(codec PUBLIC cxx_std_20)