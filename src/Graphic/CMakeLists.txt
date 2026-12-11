
include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 2.6.1
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

add_library(GoGraphic)

target_sources(GoGraphic
    PRIVATE
        ${PROJECT_SOURCE_DIR}/src/Graphic/BoardPainter.cc
        ${PROJECT_SOURCE_DIR}/src/Graphic/GameGeometry.cc
        ${PROJECT_SOURCE_DIR}/src/Graphic/ResourceManager.cc
        ${PROJECT_SOURCE_DIR}/src/Graphic/UIManager.cc
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS
            ${PROJECT_SOURCE_DIR}/include
        FILES
            ${PROJECT_SOURCE_DIR}/include/Graphic/BoardPainter.h
            ${PROJECT_SOURCE_DIR}/include/Graphic/GameGeometry.h
            ${PROJECT_SOURCE_DIR}/include/Graphic/GoShapes/XShape.h
            ${PROJECT_SOURCE_DIR}/include/Graphic/GoShapes/Button.h
            ${PROJECT_SOURCE_DIR}/include/Graphic/UIManager.h
            ${PROJECT_SOURCE_DIR}/include/Graphic/ResourceManager.h
)

target_link_libraries(GoGraphic
    PUBLIC
        sfml-graphics
        sfml-audio
)