add_library(libc STATIC src/string.cpp)
target_include_directories(libc PUBLIC include)
set_target_properties(libc PROPERTIES OUTPUT_NAME c)
install(DIRECTORY include/ DESTINATION include COMPONENT libc-headers EXCLUDE_FROM_ALL)
