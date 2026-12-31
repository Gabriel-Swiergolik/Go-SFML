#pragma once
#include "Logic/Core/Board.h"
#include <future>
#include <vector>
#include <iostream>

namespace Go
{
    enum class SimulationState
    {
        Idle,
        Running,
        Finished,
        AwaitingInput
    };

    struct AlignedArray
    {
        alignas(64) std::array<int,MAX_BOARD_AREA> content;
    };

    class MonteCarloSimulation
    {
    private:
        const Board& m_board;

        std::array<float, MAX_BOARD_AREA> m_ownershipProbabilityArray{};

        std::atomic<SimulationState> m_state{SimulationState::Idle};
        unsigned m_batchCount{0};
        unsigned m_threadLoad{0};
        unsigned m_maxThreads{0};

        //void runSimulation(std::array<int,MAX_BOARD_AREA>& localOwnershipArray); 
        void runSimulation(AlignedArray& localOwnershipArray); 
        // void calculateProbabilityArray(std::vector<std::array<int,MAX_BOARD_AREA>>& simulationResults);
        void calculateProbabilityArray(std::vector<AlignedArray>& simulationResults);

    public:
        MonteCarloSimulation(const Board& board, const unsigned batchCount, const unsigned maxThreads = 0) :
            m_board(board),
            m_batchCount(batchCount)
        {   
            unsigned hc = std::thread::hardware_concurrency();
            if(hc == 0) 
                hc = 1;

            if(maxThreads > hc)
                throw std::runtime_error("Invalid thread number.");

            //1 thread is needed to run SFML event loop, so we have to remove it from our thread pool
            if(maxThreads == 0)
                m_maxThreads = (hc > 1) ? (hc - 1) : 1;
            else
                m_maxThreads = maxThreads;

            
            unsigned mod = m_batchCount % m_maxThreads;
            if(mod != 0)
            {
                m_batchCount += m_maxThreads - mod;
                //std::cout << "Padded batchCount to acount for number of thread.\nCurrent batchCount: " << m_batchCount << '\n';
            }
            m_threadLoad = m_batchCount / m_maxThreads;
        }

        const std::array<float, MAX_BOARD_AREA>& getOwnershipProbabilityArray() const { return m_ownershipProbabilityArray; }
        SimulationState getSimulationState() const { return m_state; }
        void initializeSimulation();
        void setSimulationState(const SimulationState state) { m_state = state; }
        unsigned getBatchCount() const { return m_batchCount; }

        //to do: yeet out of header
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

                float fieldProbability = m_ownershipProbabilityArray[i];
                if(fieldProbability >= 0.6f && fieldProbability <= 1.0f)
                    printf("%s%5.2f%s", Colors::BLACK , fieldProbability, Colors::NC);
                else if(fieldProbability <= -0.6f)
                    printf("%s%5.2f%s", Colors::WHITE , fieldProbability, Colors::NC);
                else if(fieldProbability == 0.0f)
                    printf("%s%5.2f%s", Colors::GREY , fieldProbability, Colors::NC);
                else 
                    printf("%s%5.2f%s", Colors::RED , fieldProbability, Colors::NC);
                //std::cout << i << " ";
            }
            std::cout << '\n';
        } 
           
    };
}