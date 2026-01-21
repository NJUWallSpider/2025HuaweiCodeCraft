cmake_minimum_required(VERSION 3.8)  # Do not modify
project(CodeCraft)                   # Do not modify

set(CMAKE_CXX_STANDARD      17)      # Do not modify
set(CMAKE_C_STANDARD        11)      # Do not modify

set(EXECUTABLE_OUTPUT_PATH  ${PROJECT_SOURCE_DIR}/) # Do not modify
option(BUILD_SHARED_LIBS    ""  OFF) # Do not modify

# # For compilation checks
# # Enable all warnings and treat them as errors
if (MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

# # Additional static analysis options
if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(
        -Wshadow
        -Wformat=2
        -Wunused
        -Wconversion
        -Wsign-conversion
        -Wnull-dereference
        -Wdouble-promotion
        -Wundef
    )

    if (CMAKE_CXX_COMPILER_ID MATCHES "GNU")
        add_compile_options(-Wuseless-cast)
    endif()
endif()


aux_source_directory(./                     cur_src) # Do not modify

# Use aux_source_directory to add directories if needed

add_executable(code_craft                   ${cur_src}) # !!! Do not modify the code_craft name, it directly affects the result; you can append to ${cur_src} based on syntax

# Add libraries to link as needed below
#if (NOT WIN32)
#    target_link_libraries(code_craft  pthread  rt  m)
#endif (NOT WIN32)