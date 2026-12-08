add_executable(benchmark)

target_sources(benchmark
    PRIVATE
        ${PROJECT_SOURCE_DIR}/src/Benchmark/benchmark.cc
)

target_link_libraries(benchmark 
    PRIVATE
        GoLogicBenchmark
)


#target_compile_options(benchmark PRIVATE -g )