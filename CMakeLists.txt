cmake_minimum_required(VERSION 3.28)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(Go_SFML LANGUAGES CXX)


set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

#build SFML as static library, so it doesn't weight gazillion GBs
option(BUILD_SHARED_LIBS "Build using shared libraries" OFF)


include(FetchContent)

set(DOCTEST_VERSION v2.4.11)
FetchContent_Declare(doctest
    URL  https://raw.githubusercontent.com/doctest/doctest/${DOCTEST_VERSION}/doctest/doctest.h
    DOWNLOAD_NO_EXTRACT TRUE
)
FetchContent_MakeAvailable(doctest)


option(GO_BUILD_BENCHMARK "build benchmark executive" OFF)
if(GO_BUILD_BENCHMARK)
    option(GO_FIXED_PCG_SEED "enable fixed pcg seed" OFF)
endif()

add_subdirectory(src/Graphic)
add_subdirectory(src/Logic)
add_subdirectory(src/Sound)
#add_subdirectory(src/GameManager)
add_subdirectory(src/App)

if(GO_BUILD_BENCHMARK)
    add_subdirectory(src/Benchmark)
endif()



#vs-code workaround
set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT main)
#for debug, checks bounds
#add_compile_options(-D_GLIBCXX_ASSERTIONS)

