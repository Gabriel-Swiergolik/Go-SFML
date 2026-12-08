add_library(GoSound)

target_sources(GoSound
    PRIVATE
        ${PROJECT_SOURCE_DIR}/src/Sound/SoundPlayer.cc
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS
            ${PROJECT_SOURCE_DIR}/include
        FILES
            ${PROJECT_SOURCE_DIR}/include/Sound/SoundPlayer.h
)

target_link_libraries(GoSound
    PUBLIC
        sfml-audio
)