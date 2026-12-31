#include "Logic/Analysis/MonteCarloSimulation.h"
#include <iostream>
#include <format>
#include <chrono>
#include <vector>

namespace Go
{
    void initializeBoardFromString(const std::string& boardString, Board& board)
    {

        int index = 0;

        for(auto c : boardString)
        {
            if(!std::isspace(c) && index < MAX_BOARD_AREA)
            {
                switch(c)
                {
                    case '*':
                        break;
                    case '-':
                        break;
                    case 'W':
                        board.setPlayer(Stone::White);
                        board.tryPlacingStone(index, MoveContext::Simulation);
                        break;
                    case 'B':
                        board.setPlayer(Stone::Black);
                        board.tryPlacingStone(index, MoveContext::Simulation);
                        break;
                    default:
                        std::cout << "input: " << c << ", index: " << index << '\n';
                        throw std::runtime_error("Wrong input at boardString\n");
                }
                index++;
            }
        }
    }

    // void readData(unsigned& boardSize, unsigned& batchCount, unsigned& simulationCount, int& coreCount)
    // {
    //     bool correctInput{false};

    //     boardSize = 19;

        // while(!correctInput)
        // {
        //     std::cout << "Enter board size (9, 13, 19): ";
        //     std::cin >> boardSize;
    
        //     if(boardSize == 9 || boardSize == 13 || boardSize == 19)
        //         correctInput = true;
        //     else
        //         std::cout << "Wrong input.\n";
        // }
    
        // correctInput = false;
        // while(!correctInput)
        // {
        //     std::cout << "Enter initial batch count(will be padded if necessary): ";
        //     std::cin >> batchCount;
    
        //     if(batchCount <= 0)
        //         std::cout << "Batch count must be greater then 0.\n";
        //     else
        //         correctInput = true;
        // }

        // correctInput = false;
        // while(!correctInput)
        // {
        //     std::cout << "Enter number of performed simulations:  ";
        //     std::cin >> simulationCount;
    
        //     if(simulationCount <= 0)
        //         std::cout << "Number of performed simulations must be greater then 0.\n";
        //     else
        //         correctInput = true;
        // }


        // correctInput = false;
        // while(!correctInput)
        // {
        //     std::cout << "Enter number of cores to run on:  ";
        //     std::cin >> coreCount;
    
        //     if(coreCount <= 0)
        //         std::cout << "Number of cores must be greater then 0.\n";
        //     else
        //         correctInput = true;
        // }

    //}

    void printBenchmarkTitle(const std::string& message)
    {
        std::cout << '\n';
        std::string title = "* Benchmark name: " + message + "  *\n";
        for(auto el : title)
            std::cout << "*";
        std::cout << '\n';

        std::cout << title;

        for(auto el : title)
            std::cout << "*";
        std::cout << '\n';
        std::cout << '\n';
    }

    double benchmarkInitialization(const unsigned& boardSize, const unsigned& batchCount, const std::string& message, const int& coreCount, const std::string& boardString = "")
    {
        //printBenchmarkTitle(message);

        Go::Board benchmarkBoard{boardSize};
        Go::MonteCarloSimulation simulation{benchmarkBoard,batchCount, static_cast<unsigned>(coreCount)};
    
        if(boardString != "")
            Go::initializeBoardFromString(boardString, benchmarkBoard);
    
        //benchmarkBoard.printBoardState();
        
        //std::cout << "Starting benchmark...\n";
        const auto start{std::chrono::steady_clock::now()};
    
        /* Note: running thread on a method outside a class requires of us to pass a method adress and an object instance */
        std::thread simulationThread{&Go::MonteCarloSimulation::initializeSimulation, std::ref(simulation)};
        if(simulationThread.joinable())
            simulationThread.join();
    
        const auto finish{std::chrono::steady_clock::now()};
        const std::chrono::duration<double> elapsedSeconds{finish - start};
    
    
        // std::cout << "Benchmark done!\n";
        // std::cout << "Elapsed time: " << elapsedSeconds << "s\n\n";

        return elapsedSeconds.count();
    }
}



int main(int argc, char** argv)
{
    if(argc != 4){
        throw std::runtime_error("Invalid parameter count, use: ./benchmark batchCount simulationCount coreCount");
    }

    unsigned boardSize{19};
    unsigned batchCount{static_cast<unsigned>(std::stoi(argv[1]))};
    unsigned simulationCount{static_cast<unsigned>(std::stoi(argv[2]))};
    int coreCount{std::stoi(argv[3])};

    // Go::readData(boardSize, batchCount, simulationCount, coreCount);
    
    std::string endGame {R"(* * * * * * * * * * * * * * * * * * * * *
                            * - - B B B B W W - - - B W W B B - - - *
                            * - - B W B W B W - B - - W W W B B B - *
                            * - B B W W W - - W W W W W B W B - B - *
                            * - W B W - - W - - W B B B B B W B B B *
                            * - B W W - - - - B W W B - - B W W W B *
                            * - B B W - - - - - W B B - W W B W - W *
                            * - B W W W - W W W B B - - B - B W W - *
                            * - B W - W B W B B - - - B - B B B W W *
                            * - B B W W W B - - - - - - B W B W - - *
                            * B - - B B B B B - - - B B W W B W - - *
                            * - B - B - W W W B B B W B W W W W - - *
                            * B B - B W W - - W W W W W - W - W - - *
                            * B W B B B B W W W - B - W - - - W W - *
                            * W W W W W B B B W B B W W - W W B W W *
                            * W W B W W W W B B W B W - W - B B B W *
                            * W B B B W W - W W W B W B W W W B - B *
                            * B - B W W W - - W W B B B W B B - B - *
                            * - B - B W W W - - W W W B B B - - - - *
                            * B - B B B W - W W W B B B - - - - - - *
                            * * * * * * * * * * * * * * * * * * * * *
    )"};

    std::string midGame {R"(* * * * * * * * * * * * * * * * * * * * *
                            * - - - - - - - - - - - - - - - - - - - *
                            * - - B - B W - - - - - - - W W B B - - *
                            * - - B W - W - - W - W W W B W B - B - *
                            * - - B W - - W - - - - B B B B W B B - *
                            * - - - W - - - - B - - - - - B W W W - *
                            * - B B W - - - - - - - B - W W B W - - *
                            * - B W - W - - - - - - - - - - B W - - *
                            * - B W - - - - - - - - - B - - B - - - *
                            * - B B W W W B - - - - - - - - B W - - *
                            * - - W B B B B B - - - - B W W B W - - *
                            * - - W B - - W W - - B - B W B W W - - *
                            * - B W B W W B B - W W W W B - B W - - *
                            * - - - B B B W W W - - - - B B B W - - *
                            * - - W W W B B B W B B - W B W W B - - *
                            * - W - - - W W B B W B - - - - - B - - *
                            * - B B B W - B W W W - - - W W W B - - *
                            * - - - - W - B - - W - B - W B B - - - *
                            * - B - B W - - - - - - - - - - - - - - *
                            * - - - - - - - - - - - - - - - - - - - *
                            * * * * * * * * * * * * * * * * * * * * *
    )"};

    // std::string endGame {R"(* * * * * * * * * * * * * * * * * * * * *
    //                         * - - - W W W B - B B W W - W - W W B - *
    //                         * - - W - W B B B - B W - W W W W B B - *
    //                         * - - W W W B B - - B B W W B W B - B - *
    //                         * - - - - W W B - B W B B B B B - B - - *
    //                         * - - - - - B W B - - B B - - - B B B - *
    //                         * - - W - W W W B - W W B W W - B - - B *
    //                         * - - - W W B B B B B B B B W W W B B B *
    //                         * - - W B B - B W W B - B W - B W W W B *
    //                         * - - W W B B B - W B W W - W W B B B B *
    //                         * - - W B B W W W W B B B W W W W B W W *
    //                         * W W W W B B B W - W B W W - W B B W - *
    //                         * W B W - W W W W W W B W - W W B W - W *
    //                         * B B B B W B B B W B - B W - W B W W - *
    //                         * - B W B B W W B W B B B W B W B B W B *
    //                         * - - W B - - B B W W - B W B W B W - W *
    //                         * - - B - B - B B B W W B W W B W W W - *
    //                         * - - - - B B - B W - W W B B B B W W W *
    //                         * - - B B W B B W - W W B B B B - B W B *
    //                         * - - - B W W W W W - W W B B - B B B - *
    //                         * * * * * * * * * * * * * * * * * * * * *
    // )"};

    // std::string midGame {R"(* * * * * * * * * * * * * * * * * * * * *
    //                         * - - - - - - - - - B W W - - - - - - - *
    //                         * - - - B W B - - - B W - W - W W B - - *
    //                         * - - W W - B - - W B B W W - W B - - - *
    //                         * - - - - - - - - - - - B B B - - B - - *
    //                         * - - - - - B - - - - B - - - - B B - - *
    //                         * - - W - - - - - - - - - - - - B W W - *
    //                         * - - - - W B - - - - - - - W W W B B B *
    //                         * - - - B B - - - - - - - - - B W W W B *
    //                         * - - - - - - - - W B - - B W W B B B - *
    //                         * - - W B B - W - W B - - W W B - B W - *
    //                         * - - W W - - - - B W B - - - W B B W - *
    //                         * - - - - - W - - - - - - - - W B W B - *
    //                         * - - - B - - - B - - - - W - W B W W - *
    //                         * - - W B - W W - - B - B W - W B - - - *
    //                         * - - - - - - B - W - - B W B W B W - - *
    //                         * - - B - B - - B - - - B W W B W W - - *
    //                         * - - - - - B W B W - W W B B B B W W - *
    //                         * - - - - W - B W - W W - W B B - B W - *        
    //                         * - - - - - - - - W - - W - B - B - B - *
    //                         * * * * * * * * * * * * * * * * * * * * *
    // )"};

    //--------------//
    // Benchmarks   //
    //--------------//
    
    //i could parallelize it, but boss, i'm tired
    std::vector<double> timeVector(3);
    

    for(size_t i = 0; i < simulationCount; i++)
    {
        timeVector[0] += (Go::benchmarkInitialization(boardSize, batchCount, "blank board", coreCount));
        timeVector[1] += (Go::benchmarkInitialization(boardSize, batchCount, "mid game", coreCount, midGame));
        timeVector[2] += (Go::benchmarkInitialization(boardSize, batchCount, "late game", coreCount, endGame));
    }

    for(auto& time : timeVector)
        time /= simulationCount;


    std::cout << "*********************************************************************************\n";
    std::cout << "* Benchmark : boardSize : coreCount : batchCount : simulationCount : avrgtime(s) *\n";
    std::cout << "**********************************************************************************\n";
    int i = 1;
    for(const auto time : timeVector)
        std::cout << "  Benchmark nr." << i++ << " : " << boardSize << " : " << coreCount << " : " << batchCount << " : " << simulationCount << " : " << time << "s" << '\n';
}