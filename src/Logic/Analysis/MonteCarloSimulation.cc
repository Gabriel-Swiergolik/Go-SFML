#include "Logic/Analysis/MonteCarloSimulation.h"
#include <thread>
#include <array>
#include <vector>
#include "Common.h"

#include <syncstream>

namespace Go
{
    void MonteCarloSimulation::initializeSimulation()
    {
        m_state = SimulationState::Running;
        std::vector<AlignedArray> simulationResults(m_maxThreads);
        // std::vector<std::array<int,MAX_BOARD_AREA>> simulationResults(m_maxThreads);
        std::vector<std::thread> threads;
        threads.reserve(m_maxThreads - 1);

        for(int i = 0; i < m_maxThreads - 1; i++)
            threads.push_back(std::thread(&MonteCarloSimulation::runSimulation, this, std::ref(simulationResults[i])));
        
        //function thread runs last simulation
        runSimulation(std::ref(simulationResults[m_maxThreads - 1]));
        
        //all threads join back to the function thread
        for(auto& thread : threads)
            thread.join();

        calculateProbabilityArray(simulationResults);     
        m_state = SimulationState::Finished;   
        printResult(m_board.getBoardSize());
    }

    void MonteCarloSimulation::calculateProbabilityArray(std::vector<AlignedArray>& simulationResults)
    {
        for(const auto& result : simulationResults)
            for(size_t i = 0; i < MAX_BOARD_AREA; i++)
            //change here - content
                m_ownershipProbabilityArray[i] += result.content[i];

        float reciprocal = 1.0f / m_batchCount;
        for(size_t i = 0; i < MAX_BOARD_AREA; i++)
            m_ownershipProbabilityArray[i] *= reciprocal;

    }
    

    void MonteCarloSimulation::runSimulation(AlignedArray& localOwnershipArray)
    {
        //local array to avoid cache false sharing
        //std::array<int, MAX_BOARD_AREA> localCounts{};
        
        for(unsigned sim = 0; sim < m_threadLoad; sim++)
        {   
            //probably should be its own function
            Board localBoard{m_board};
            unsigned passCounter{0};

            unsigned boardSize{localBoard.getBoardSize()};
            unsigned maxMoves{3 * boardSize * boardSize};
            unsigned moveCounter{0};
            while(passCounter != 2 && moveCounter < maxMoves)
            {
                if(!localBoard.tryPlacingRandomStone())
                    passCounter++;
                else
                    passCounter = 0;
                moveCounter++;
            }
            
            /**
             * Translation finished board into an ownership array.
             * - value at each field is decremented if it:
             *      a) is occupied by a white stone,
             *      b) is an empty field that borders at least 1 white stone.
             * - value at each field is incremented if it:
             *      a) is occupied by a black stone
             *      b) is an empty field that borders at least 1 black stone.
             */
            for(unsigned i = 0; i < boardSize * boardSize; i++)
            {
                Stone stone = localBoard.getStone(i);

                switch(stone)
                {
                    case Stone::Wall:
                        continue;
                    case Stone::White:
                        localOwnershipArray.content[i]--;
                        // localCounts[i]--;
                        break; 
                    case Stone::Black:
                        //localCounts[i]++;
                        localOwnershipArray.content[i]++;
                        break;
                    case Stone::None:
                        const std::array<unsigned,4> orthogonalNeighbours = { 
                            i-boardSize,
                            i+boardSize, 
                            i+1, 
                            i-1
                        };
                        for(const unsigned neighbour : orthogonalNeighbours)
                        {
                            if(localBoard.getStone(neighbour) == Stone::White)
                            {
                                localOwnershipArray.content[i]--;
                                //localCounts[i]--;
                                break;
                            }
                            else if(localBoard.getStone(neighbour) == Stone::Black)
                            {
                                localOwnershipArray.content[i]++;
                                //localCounts[i]++;
                                break;
                            }
                        }
                        break;
                }
            }
            //std::osyncstream(std::cout) << "[Thread id: " << std::this_thread::get_id() << "]: sim nr. " << sim + 1 << " done.\n";
        }
        //localOwnershipArray = localCounts;
    }
    // void MonteCarloSimulation::runSimulation(std::array<int,MAX_BOARD_AREA>& localOwnershipArray)
    // {
    //     //local array to avoid cache false sharing
    //     std::array<int, MAX_BOARD_AREA> localCounts{};
        
    //     for(unsigned sim = 0; sim < m_threadLoad; sim++)
    //     {   
    //         //probably should be its own function
    //         Board localBoard{m_board};
    //         unsigned passCounter{0};

    //         unsigned boardSize{localBoard.getBoardSize()};
    //         unsigned maxMoves{3 * boardSize * boardSize};
    //         unsigned moveCounter{0};
    //         while(passCounter != 2 && moveCounter < maxMoves)
    //         {
    //             if(!localBoard.tryPlacingRandomStone())
    //                 passCounter++;
    //             else
    //                 passCounter = 0;
    //             moveCounter++;
    //         }
            
    //         /**
    //          * Translation finished board into an ownership array.
    //          * - value at each field is decremented if it:
    //          *      a) is occupied by a white stone,
    //          *      b) is an empty field that borders at least 1 white stone.
    //          * - value at each field is incremented if it:
    //          *      a) is occupied by a black stone
    //          *      b) is an empty field that borders at least 1 black stone.
    //          */
    //         for(unsigned i = 0; i < boardSize * boardSize; i++)
    //         {
    //             Stone stone = localBoard.getStone(i);

    //             switch(stone)
    //             {
    //                 case Stone::Wall:
    //                     continue;
    //                 case Stone::White:
    //                     localCounts[i]--;
    //                     break; 
    //                 case Stone::Black:
    //                     localCounts[i]++;
    //                     break;
    //                 case Stone::None:
    //                     const std::array<unsigned,4> orthogonalNeighbours = { 
    //                         i-boardSize,
    //                         i+boardSize, 
    //                         i+1, 
    //                         i-1
    //                     };
    //                     for(const unsigned neighbour : orthogonalNeighbours)
    //                     {
    //                         if(localBoard.getStone(neighbour) == Stone::White)
    //                         {
    //                             localCounts[i]--;
    //                             break;
    //                         }
    //                         else if(localBoard.getStone(neighbour) == Stone::Black)
    //                         {
    //                             localCounts[i]++;
    //                             break;
    //                         }
    //                     }
    //                     break;
    //             }
    //         }
    //         //std::osyncstream(std::cout) << "[Thread id: " << std::this_thread::get_id() << "]: sim nr. " << sim + 1 << " done.\n";
    //     }
    //     localOwnershipArray = localCounts;
    // }
}