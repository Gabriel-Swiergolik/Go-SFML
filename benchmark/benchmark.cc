#include "Logic/Analysis/MonteCarloSimulation.h"
#include <iostream>
#include <format>
#include <chrono>

int main()
{
    bool correctInput{false};
    unsigned boardSize{0};
    unsigned batchCount{0};

    while(!correctInput)
    {
        std::cout << "Enter board size (9, 13, 19):\n";
        std::cin >> boardSize;

        if(boardSize == 9 || boardSize == 13 || boardSize == 19)
            correctInput = true;
        else
            std::cout << "Wrong input.\n";
    }

    correctInput = false;
    while(!correctInput)
    {
        std::cout << "Enter batch count:\n";
        std::cin >> batchCount;

        if(batchCount <= 0)
            correctInput = true;
        else
            std::cout << "Batch count must be greater then 0.\n";
    }
    
    Go::Board benchmarkBoard{boardSize};
    Go::MonteCarloSimulation simulation{benchmarkBoard,batchCount};

    std::cout << "Starting benchmark...\n";
    const auto start{std::chrono::steady_clock::now()};

    /* Note: running thread on a method outside a class requires of us to pass a method adress and an object instance */
    std::thread simulationThread{&Go::MonteCarloSimulation::initializeSimulation, std::ref(simulation)};
    if(simulationThread.joinable())
        simulationThread.join();

    const auto finish{std::chrono::steady_clock::now()};
    const std::chrono::duration<double> elapsedSeconds{finish - start};
    std::cout << "Benchmark done!\n";
    std::cout << "Elapsed time: " << elapsedSeconds << "s\n";
}