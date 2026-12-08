cmake_minimum_required(VERSION 3.28)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(Go_SFML LANGUAGES CXX)


set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# ==============================================================================
# Dependencies
# ==============================================================================
include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 2.6.1
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

set(DOCTEST_VERSION v2.4.11)
FetchContent_Declare(doctest
    URL  https://raw.githubusercontent.com/doctest/doctest/${DOCTEST_VERSION}/doctest/doctest.h
    DOWNLOAD_NO_EXTRACT TRUE
)
FetchContent_MakeAvailable(doctest)

# set(DOCTEST_INCLUDE_DIR ${doctest_SOURCE_DIR})

# FetchContent_Declare(pcg_cpp
#     GIT_REPOSITORY      https://github.com/imneme/pcg-cpp.git
#     GIT_TAG master    
# )
# FetchContent_MakeAvailable(pcg_cpp)

#pcg segment
# add_library(pcg_cpp INTERFACE)    
# target_include_directories(pcg_cpp
#     SYSTEM INTERFACE
#         ${pcg_cpp_SOURCE_DIR}/include
# )

#Logic segment
# add_library(GoLogic)
# target_sources(GoLogic
#     PRIVATE
#         src/Logic/Core/Board.cc
#         src/Logic/Analysis/MonteCarloSimulation.cc
#     PUBLIC
#         FILE_SET HEADERS
#         BASE_DIRS
#             include
#         FILES
#             include/Common.h
#             include/Logic/Core/Board.h
#             include/Logic/Analysis/MonteCarloSimulation.h
#             include/Logic/Core/LibertyBitset.h
#             include/Logic/Core/SplitMix.h
#             include/Logic/Core/ZobristHash.h
# )
# target_link_libraries(GoLogic
#     PUBLIC
#         pcg_cpp
# )

#Graphic segment
# add_library(GoGraphic)
# target_sources(GoGraphic
#     PRIVATE
#         src/Graphic/BoardPainter.cc
#         src/Graphic/GameGeometry.cc
#         src/Graphic/ResourceManager.cc
#         src/Graphic/UIManager.cc
#     PUBLIC
#         FILE_SET HEADERS
#         BASE_DIRS
#             include
#         FILES
#             include/Graphic/BoardPainter.h
#             include/Graphic/GameGeometry.h
#             include/Graphic/GoShapes/XShape.h
#             include/Graphic/GoShapes/Button.h
#             include/Graphic/UIManager.h
#             include/Graphic/ResourceManager.h
# )
# target_link_libraries(GoGraphic
#     PUBLIC
#         sfml-graphics
#         #pcg_cpp
# )

# add_library(GoSound)
# target_sources(GoSound
#     PRIVATE
#         src/Sound/SoundPlayer.cc
#     PUBLIC
#         FILE_SET HEADERS
#         BASE_DIRS
#             include
#         FILES
#             include/Sound/SoundPlayer.h
# )
# target_link_libraries(GoSound
#     PUBLIC
#         sfml-audio
# )

#main segment
# add_executable(main)
# target_sources(main
#     PRIVATE
#         src/App/main.cc
#         include/main.h
        
# )
# target_link_libraries(main 
#     PRIVATE
#         GoGraphic
#         GoLogic
#         GoSound
# )

#stinky, to be deleted. release/debug should be used instead
# target_compile_options(main PRIVATE -Wall -Wextra -Wpedantic -O3)

#tests
# add_executable(unit_tests)
# target_sources(unit_tests
#     PRIVATE
#         tests/main_test.cc
#         tests/Logic/Core/Board_test.cc    
# )
# target_include_directories(unit_tests
#     PRIVATE
#         ${DOCTEST_INCLUDE_DIR}
# )
# target_link_libraries(unit_tests
#     PRIVATE
#         GoLogic
# )

# add_executable(debug)
# target_sources(debug
#     PRIVATE
#         src/main.cc
# )
# target_link_libraries(debug 
#     PRIVATE
#         GoGraphic
#         GoLogic
#         GoSound
# )
# target_compile_options(debug PRIVATE -Wall -Wextra -Wpedantic -ggdb -fsanitize=address)
# target_link_options(debug PRIVATE -fsanitize=address)

# file(ARCHIVE_CREATE
#     OUTPUT "go.zip"
#     PATHS 
#         "${CMAKE_CURRENT_SOURCE_DIR}/build/bin/main"
#         "${CMAKE_CURRENT_SOURCE_DIR}"
#     FORMAT "zip")


option(GO_BUILD_BENCHMARK "build benchmark executive" OFF)

add_subdirectory(src/Graphic)
add_subdirectory(src/Logic)
add_subdirectory(src/Sound)
add_subdirectory(src/App)

if(GO_BUILD_BENCHMARK)
    add_subdirectory(src/Benchmark)
endif()



#vs-code workaround
set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT main)
#for debug, checks bounds
#add_compile_options(-D_GLIBCXX_ASSERTIONS)

