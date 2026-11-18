#pragma once

#include <cstdint>

namespace Go
{
    inline constexpr uint16_t MAX_PLAYABLE_SIZE = 19;
    inline constexpr uint16_t MAX_PLAYABLE_AREA = 19;
    inline constexpr uint16_t MAX_BOARD_SIZE    = MAX_PLAYABLE_SIZE + 2;
    inline constexpr uint16_t MAX_BOARD_AREA    = MAX_BOARD_SIZE * MAX_BOARD_SIZE;

    //optymalizacja do monte-carlo, 4 bytes -> 1 byte
    enum class Stone : uint8_t {
        White,
        Black,
        None,
        Wall,
    };

    enum class SoundContext {
        None,
        PlaceStoneSound,
        CaptureGroupSound
    };

    struct Coordinate
    {
        uint8_t x;
        uint8_t y;

        bool operator<(const Coordinate& other) const 
        {
            if (x != other.x)
                return x < other.x;
            return y < other.y;
        }
    };

    struct Colors
    {
        static constexpr const char* BLACK = "\033[38;5;240m";
        static constexpr const char* RED   = "\033[0;31m";
        static constexpr const char* GREY  = "\033[1;30m";
        static constexpr const char* WHITE = "\033[1;37m";
        static constexpr const char* NC    = "\033[0m"; 
    };
}

