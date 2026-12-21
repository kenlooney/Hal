add_library(output INTERFACE)
target_include_directories(output INTERFACE include)
target_link_libraries(output INTERFACE runtime abi)
