#pragma once

#include "Common.h"
#include "LibertyBitset.h"
#include <array>
#include <cstdint>

//#include <iostream>
//#include <cmath>
//#include <random>
//#include "pcg_random.hpp"



namespace Go
{
    struct Score
    {   
        float White;
        float Black;
    };
    
    /**
     * Obiekt:
     *      Intersection
     * Rola:
     *      okresla charakter kazdego skrzyzowania na planszy i jej stan
     *      uzywana w trakcie rysowania planszy oraz obliczen jej stanu
     */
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
    
     // Prawdopodobnie potrzebny refactor //
    
    /**
     * Obiekt:
     *      Board
     * Rola:
     *      przechowuje stany planszy
     *      odpowiada za operacja logiczne na planszy
     */
    
     // Prawdopodobnie potrzebny refactor //
    
    class Board
    {
    private:
        //array holding root index of each element
        std::array<uint16_t, MAX_BOARD_AREA> m_rootArray{};
        //array holding chain size of each root
        std::array<uint16_t, MAX_BOARD_AREA> m_sizeArray{};
        //array holding index of the next stone of a given element
        std::array<uint16_t, MAX_BOARD_AREA> m_circularRingArray{};
        //array holding liberty bitsets of each element
        //big boy, 56*441 -> 24,696KB, will gobble up majorty of L1 cache (usually 32KB i think)
        std::array<LibertyBitset, MAX_BOARD_AREA> m_libertyArray {};
        //array holding board data
        std::array<Intersection, MAX_BOARD_AREA> m_board{};
        //array holding indexes of empty fields, used during random move search
        std::array<uint16_t, MAX_PLAYABLE_SIZE*MAX_PLAYABLE_SIZE> m_emptyFieldArray;     int16_t m_emptyFieldCount{0};
        //reverse-lookup table for m_emptyFieldArray
        //in practice it allows us to translate m_boardIndex(21x21) to m_emptyFieldArray index (19x19)
        //terribly confusing, I know
        std::array<uint16_t, MAX_BOARD_AREA> m_emptyFieldArrayMap;

        unsigned m_playSize{0};
        unsigned m_boardSize{0};
        uint64_t m_currentHash{0};
        uint64_t m_previousHash{0};

        Stone m_currentPlayerColor;
        Score m_score;  

        unsigned m_lastPlayedIndex{0};
        unsigned m_nakadeMiddleStoneIndex{0};

        //will be static variable in a function, for now its here
        unsigned m_passCounter{0};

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

    
    public:
        Board(const unsigned playSize);
    
        unsigned getBoardSize() const { return m_boardSize; }
        const std::array<Intersection, MAX_BOARD_AREA>& getBoard() const { return m_board; }

        Stone getCurrentPlayer() const { return m_currentPlayerColor; }

        Stone getStone(unsigned index) const { return m_board[index].stone; }
        void setStone(unsigned index, Stone color) { m_board[index].stone = color; }

        unsigned convertCoordinatesToIndex(Coordinate coordinates) const;
        Coordinate convertIndexToCoordinates(unsigned index) const;
    
        bool isEmptyAt(unsigned index) const { return m_board[index].isEmpty(); }
        bool isLegal(unsigned index) const;
        bool isLegal(Coordinate coordinates) const;

        //maybe private? should be used only within this class anyway

        //this output is an ugly hack
        //todo: 
        //          ask supervisor about it
        //          class parameter vs pointer
        //thought:  maybe move them to the montecarlo class?
        //          though I'd have to spam getters from the board
        //          maybe not that stupid
        // template <MoveContext context = MoveContext::Player>
        // bool tryPlacingStone(const uint16_t sourceIndex, uint16_t* nakadeOutput = nullptr, uint16_t* lastPlayedOut = nullptr);

        bool tryPlacingStone(const unsigned sourceIndex);
        void placeStone(unsigned index);

        void changePlayer();

        bool tryPlacingRandomStone();
        
        //test function
        void printBoardState(bool verbose = false) const;
        void printEmptys(const auto& array) const;
        void printDataArray(const auto& array, int breakCntr = 21) const;
        void printStats() const;


        //Depreciated
        // std::vector<Intersection> getBoardState() const;
        // void setBoardState(const std::vector<Intersection>& newBoardState);
        // Stone getStone(Coordinate coordinates) const;
        // void setPreviousBoardState(std::vector<Intersection> boardState);
        // std::vector<Intersection> getPreviousBoardState() const;
        // void setStone(Coordinate coordinates, Stone color);
        // Group floodFill(Coordinate startCoordinates, Stone groupColor) const;
    };
}

