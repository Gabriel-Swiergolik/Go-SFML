add_library(GoApp)

target_sources(GoApp
    PRIVATE
        ${PROJECT_SOURCE_DIR}/src/App/GameManager.cc

    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS
            ${PROJECT_SOURCE_DIR}/include
        FILES
            ${PROJECT_SOURCE_DIR}/include/App/GameManager.h
)

target_link_libraries(GoApp 
    PUBLIC
        GoGraphic
        GoLogic
        GoSound
)

add_executable(main)
target_sources(main
    PRIVATE
        ${PROJECT_SOURCE_DIR}/src/App/main.cc
)

target_link_libraries(main 
    PRIVATE
        # GoGraphic
        # GoLogic
        # GoSound
        GoApp
)

target_compile_options(GoApp PRIVATE -Wall -Wextra -Wpedantic -O3)
