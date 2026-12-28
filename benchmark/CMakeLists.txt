add_executable(BM_aligned_memory
BM_aligned_memory.cpp
)
target_link_libraries(BM_aligned_memory benchmark)

add_executable(BM_if_else_vs_array
BM_if_else_vs_array.cpp
)
target_link_libraries(BM_if_else_vs_array benchmark)

add_executable(BM_snprintf_vs_strcpy
BM_snprintf_vs_strcpy.cpp
)
target_link_libraries(BM_snprintf_vs_strcpy benchmark)

add_executable(BM_ofstream_vs_fwrite
BM_ofstream_vs_fwrite.cpp
)
target_link_libraries(BM_ofstream_vs_fwrite benchmark)

add_executable(BM_memset_vs_gb_zeros
BM_memset_vs_gb_zeros.cpp
)
target_link_libraries(BM_memset_vs_gb_zeros benchmark gLIB)

# GUtils functions are inline, so the flag goes on the target which includes them
# (the binary will require a CPU like the build machine)
target_compile_options(BM_memset_vs_gb_zeros PRIVATE -march=native)
