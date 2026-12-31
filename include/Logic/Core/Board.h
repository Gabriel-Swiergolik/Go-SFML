#pragma once

#include "Common.h"
#include "LibertyBitset.h"
#include <array>
#include <cstdint>
#include <vector>
#include <memory>

#include <functional>

namespace Go
{
    struct Score
    {   
        float whitePoints{0.0f};
        float blackPoints{0.0f};
    };
    
    
    struct Intersection 
    {
        Stone stone = Stone::None;
    
        //check if field has value Stone::None
        bool isEmpty() const { return stone == Stone::None; }
        //check if field has value Stone::Wall
        bool isWall() const { return stone == Stone::Wall; }
    
        bool operator==(const Intersection& i) const {return stone == i.stone; }
    };
    
    enum class MoveContext
    {
        Player,
        Simulation
    };
    
    enum class MoveResult
    {
        Invalid,
        Placed,
        Captured
    };

    class Board
    {
    private:
        //array holding liberty bitsets of each element
        //big boy, 56*441 -> 24,696KB, will gobble up majorty of L1 cache (usually 32KB i think)
        std::array<LibertyBitset, MAX_BOARD_AREA> m_libertyArray {};

        uint64_t m_currentHash{0};
        uint64_t m_previousHash{0};
        Score m_score;

        uint32_t m_playSize{0};
        uint32_t m_boardSize{0};
        uint32_t m_boardArea{0};

        uint32_t m_lastPlayedIndex{0};
        uint32_t m_nakadeMiddleStoneIndex{0};

        //array holding root index of each element
        std::array<uint16_t, MAX_BOARD_AREA> m_rootArray{};
        //array holding chain size of each root
        std::array<uint16_t, MAX_BOARD_AREA> m_sizeArray{};
        //array holding index of the next stone of a given element
        std::array<uint16_t, MAX_BOARD_AREA> m_circularRingArray{};
        //reverse-lookup table for m_emptyFieldArray
        //in practice it allows us to translate m_boardIndex(21x21) to m_emptyFieldArray index (19x19)
        //terribly confusing, I know
        // MAX_BOARD_AREA -> MAX_PLAYABLE_AREA
        std::array<uint16_t, MAX_BOARD_AREA> m_emptyFieldArrayMap{};
        //array holding indexes of empty fields, used during random move search
        // MAX_PLAY_SIZE*MAX_PLAY_SIZE -> MAX_PLAYABLE_AREA
        std::array<uint16_t, MAX_PLAYABLE_AREA> m_emptyFieldArray{};     
        //array holding board data
        std::array<Intersection, MAX_BOARD_AREA> m_board{};

        int16_t m_emptyFieldCount{0};
        //will be static variable in a function, for now its here
        //note from future: it did not become static variable
        uint8_t m_passCounter{0};

        Stone m_currentPlayerColor;

        //unionFind helpers
        //union chains and returns winning root's index
        unsigned unionChains(unsigned parentA, unsigned parentB);
        //find root of any stone using its index
        unsigned findRoot(const unsigned child) const { return m_rootArray[child]; }

        //move helper functions
        struct Data;
        void moveEvaluation(Data& data, const unsigned sourceIndex);
        bool moveValidation(const Data& data, const unsigned sourceIndex, const Stone enemyStoneColor) const;
        void moveCommit(const Data& data, const unsigned sourceIndex, const Stone enemyStoneColor);

        //monteCarlo helper functions
        bool isTrueEye(const unsigned index) const;
        bool tryAtariEscape();
        bool tryNakadeMove();
        bool tryRandomMove();

        void addPoints(float points, Stone player);

        void calculateFieldValue(std::array<bool, MAX_BOARD_AREA>& visitedArray, const std::array<Intersection, MAX_BOARD_AREA>& scoreBoard, const std::unsigned_integral auto startIndex);
        //void changePlayer() { m_currentPlayerColor = m_currentPlayerColor == Stone::White ? Stone::Black : Stone::White; }

    
    public:
        Board(const unsigned playSize);
        Board() = default;
    
        
        unsigned getBoardSize() const { return m_boardSize; }
        const std::array<Intersection, MAX_BOARD_AREA>& getBoard() const { return m_board; }

        Stone getCurrentPlayer() const { return m_currentPlayerColor; }
        unsigned getBoardArea() const { return m_boardArea; }

        Stone getStone(unsigned index) const { return m_board[index].stone; }
        void setStone(unsigned index, Stone color) { m_board[index].stone = color; }

        unsigned convertCoordinatesToIndex(Coordinate coordinates) const;
        Coordinate convertIndexToCoordinates(unsigned index) const;
    
        bool isEmptyAt(unsigned index) const { return m_board[index].isEmpty(); }
        //depreciated
        // bool isLegal(unsigned index) const;
        // bool isLegal(Coordinate coordinates) const;

        MoveResult placeStone(Coordinate coordinates);

        void changePlayer();
        void setPlayer(Stone color) { m_currentPlayerColor = color; }

        bool tryPlacingStone(const unsigned sourceIndex, MoveContext moveContext, MoveResult* moveResult = nullptr);
        //overloadForBenchmark
        bool tryPlacingRandomStone();
        //bool tryPlacingRandomStone(bool atariEscapeFlag, bool nakadeMoveFlag);

        std::vector<int> identifyDeadStones(std::array<float, MAX_BOARD_AREA> probabilityArray);

        void playerPass();
        bool bothPlayersPassed();
        Stone calculateFinalScore(const std::vector<int>& deadStones);
        
        //test function
        void printBoardState(bool verbose = false) const;
        void printScore() const;
        void printEmptys(const auto& array, int breakCntr = MAX_PLAYABLE_SIZE) const;
        void printDataArray(const auto& array, int breakCntr = MAX_BOARD_SIZE) const;
        void printStats() const;

        const Score& getScore() const { return m_score; }
    };
}

