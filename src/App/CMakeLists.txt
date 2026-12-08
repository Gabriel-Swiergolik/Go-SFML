add_executable(main)

target_sources(main
    PRIVATE
        ${PROJECT_SOURCE_DIR}/src/App/main.cc
)

target_link_libraries(main 
    PRIVATE
        GoGraphic
        GoLogic
        GoSound
)

target_compile_options(main PRIVATE -Wall -Wextra -Wpedantic -O3)
