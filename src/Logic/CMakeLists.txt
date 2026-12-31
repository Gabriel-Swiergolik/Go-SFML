
FetchContent_Declare(pcg_cpp
    GIT_REPOSITORY      https://github.com/imneme/pcg-cpp.git
    GIT_TAG master    
)
FetchContent_MakeAvailable(pcg_cpp)

add_library(pcg_cpp INTERFACE)    
target_include_directories(pcg_cpp
    SYSTEM INTERFACE
        ${pcg_cpp_SOURCE_DIR}/include
)

set(GOLOGIC_SOURCES
    ${PROJECT_SOURCE_DIR}/src/Logic/Core/Board.cc
    ${PROJECT_SOURCE_DIR}/src/Logic/Analysis/MonteCarloSimulation.cc
)

set(GOLOGIC_HEADERS
    ${PROJECT_SOURCE_DIR}/include/Common.h
    ${PROJECT_SOURCE_DIR}/include/Logic/Core/Board.h
    ${PROJECT_SOURCE_DIR}/include/Logic/Core/LibertyBitset.h
    ${PROJECT_SOURCE_DIR}/include/Logic/Core/SplitMix.h
    ${PROJECT_SOURCE_DIR}/include/Logic/Core/ZobristHash.h
    ${PROJECT_SOURCE_DIR}/include/Logic/Analysis/MonteCarloSimulation.h
)

add_library(GoLogic)

target_sources(GoLogic
    PRIVATE
        ${GOLOGIC_SOURCES}
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS
            ${PROJECT_SOURCE_DIR}/include
        FILES
            ${GOLOGIC_HEADERS}
)
target_link_libraries(GoLogic
    PUBLIC
        pcg_cpp
)

if(GO_BUILD_BENCHMARK)
    add_library(GoLogicBenchmark)
    target_sources(GoLogicBenchmark
        PRIVATE 
            ${GOLOGIC_SOURCES}
        PUBLIC 
            FILE_SET HEADERS 
            BASE_DIRS 
                ${PROJECT_SOURCE_DIR}/include 
            FILES 
                ${GOLOGIC_HEADERS}
    )
    target_link_libraries(GoLogicBenchmark PUBLIC pcg_cpp)

    if(GO_FIXED_PCG_SEED)
        target_compile_definitions(GoLogicBenchmark PUBLIC GO_FIXED_PCG_SEED)
    endif() 

endif()
