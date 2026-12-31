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

add_executable(Go)
target_sources(Go
    PRIVATE
        ${PROJECT_SOURCE_DIR}/src/App/main.cc
)

target_link_libraries(Go 
    PRIVATE
        # GoGraphic
        # GoLogic
        # GoSound
        GoApp
)

if(MSVC)
    target_compile_options(GoApp PRIVATE /W4)
else()
    target_compile_options(GoApp PRIVATE -Wall -Wextra -Wpedantic)
endif()

