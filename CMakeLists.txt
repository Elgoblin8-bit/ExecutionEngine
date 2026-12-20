cmake_minimum_required(VERSION 3.20)
project(ExecutionEngine)

set(CMAKE_CXX_STANDARD 20)

enable_testing()

add_subdirectory(ThirdParty)
add_subdirectory(LibSlipstreamCodec)
add_subdirectory(ProcessData)
add_subdirectory(MarketData)
add_subdirectory(OrderEntry)
add_subdirectory(Testing)