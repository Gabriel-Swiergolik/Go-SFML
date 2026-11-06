#pragma once
#include "Logic/Core/Board.h"
#include <future>
#include <vector>
#include <iostream>

namespace Go
{
    //using futureOutputArray = std::future<std::array<float,MAX_BOARD_AREA>>;

    class MonteCarloSimulation
    {
    private:
        Board m_board;

        unsigned m_batchCount{0};
        unsigned m_threadLoad{0};
        unsigned m_maxThreads{0};
        std::atomic<bool> m_isFinished{false};

        std::array<float, MAX_BOARD_AREA> m_ownershipProbabilityArray{};

        void runSimulation(std::array<int,MAX_BOARD_AREA>& localOwnershipArray); 
        void calculateProbabilityArray(std::vector<std::array<int,MAX_BOARD_AREA>>& simulationResults);

    public:
        MonteCarloSimulation(const Board& board, const unsigned batchCount) :
            m_board(board),
            m_batchCount(batchCount)
        {   
            //1 thread is needed to run SFML event loop, so we have to remove it from our thread pool
            unsigned hc = std::thread::hardware_concurrency();
            m_maxThreads = (hc > 1) ? (hc - 1) : 1;
            
            unsigned mod = m_batchCount % m_maxThreads;
            if(mod != 0)
            {
                m_batchCount += m_maxThreads - mod;
                std::cout << "Padded batchCount to acount for number of thread.\nCurrent batchCount: " << m_batchCount << '\n';
            }
            m_threadLoad = m_batchCount / m_maxThreads;
        }

        const std::array<float, MAX_BOARD_AREA>& getOwnershipProbabilityArray() const { return m_ownershipProbabilityArray; }
        void setFinishFlag(bool flag) { m_isFinished = flag; }

        bool isFinished() const { return m_isFinished; } 

        void initializeSimulation();

        void printResult(int breakCntr) const 
        { 
            int cntr = 0;
            for(size_t i = 0; i < m_board.getBoardSize()*m_board.getBoardSize(); i++)
            {
                if(cntr == breakCntr){
                    cntr = 0;
                    std::cout << '\n';
                }
                cntr++;
                if(m_ownershipProbabilityArray[i] >= 0.6f)
                    printf("%s%5.2f%s", Colors::BLACK , m_ownershipProbabilityArray[i], Colors::NC);
                else if(m_ownershipProbabilityArray[i] <= -0.6f)
                    printf("%s%5.2f%s", Colors::WHITE , m_ownershipProbabilityArray[i], Colors::NC);
                else if(m_ownershipProbabilityArray[i] == 0)
                    printf("%s%5.2f%s", Colors::GREY , m_ownershipProbabilityArray[i], Colors::NC);
                else 
                    printf("%s%5.2f%s", Colors::RED , m_ownershipProbabilityArray[i], Colors::NC);
                //std::cout << i << " ";
            }
            std::cout << '\n';
        } 
           
    };
}