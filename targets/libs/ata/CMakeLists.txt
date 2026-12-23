file(GLOB_RECURSE ATA_SOURCES src/*.cpp)
add_library(ata STATIC ${ATA_SOURCES})
elf_target(ata)
target_include_directories(ata PUBLIC include)
target_link_libraries(ata PUBLIC block common)

