#include <SFML/Graphics.hpp>
#include <iostream>

#include "Graphic/BoardPainter.h"
#include "Graphic/BoardPainter.h"
#include "Logic/Core/Board.h"
#include "Logic/Analysis/MonteCarloSimulation.h"
#include "Common.h"
#include "main.h"
#include "Sound/SoundPlayer.h"
#include <thread>
#include <vector>

//#include "Graphic/GoShapes/Button.h"
#include "Graphic/UIManager.h"

/**
 * funkcja: 
 *      main.cc
 * rola: 
 *      entry-point dla aplikacji, 
 *      wczytywanie parametrow
 */

int main()
{
    sf::ContextSettings settings;
    settings.antialiasingLevel = 8;

    //todo, load from dedicated ui menu
    unsigned boardSize = 9; //controls board size, legal inputs: 9, 13, 19
    float cellSize = 40.f;
    float margin = 25.f;
    unsigned windowSize = (boardSize - 1) * cellSize + 2 * margin;

    sf::RenderWindow window(sf::VideoMode(windowSize, windowSize), "Go Prot", sf::Style::Close | sf::Style::Resize, settings);
    window.setFramerateLimit(30);

    // Go::Board board{boardSize};
    Go::Board board;
    //board = Go::Board{boardSize};
    // Go::GameGeometry gameGeometry{cellSize,margin,static_cast<int>(boardSize)};
    // Go::BoardPainter boardPainter{window,board,gameGeometry};
    Go::GameGeometry gameGeometry;
    std::unique_ptr<Go::BoardPainter> boardPainter = nullptr;
    Go::SoundPlayer soundPlayer{};

    //probably should be inside board.c
    //to be initialized in menu probably
    // std::shared_ptr<Go::SoundContext> soundContext = std::make_shared<Go::SoundContext>(Go::SoundContext::None);
    // std::unique_ptr<Go::MonteCarloSimulation> simulation = std::make_unique<Go::MonteCarloSimulation>(board, 10000);

    Go::SimulationState simulationState = Go::SimulationState::Idle;
    std::shared_ptr<Go::SoundContext> soundContext = nullptr;
    std::unique_ptr<Go::MonteCarloSimulation> simulation = nullptr;
    std::thread simulationThread;

    //Go::GameState gameState = Go::GameState::Gameloop;
    Go::GameState gameState = Go::GameState::Menu;

    std::vector<int> deadStones;


    //debug button
    //Go::Button button;
    unsigned menuBoardSize = 9;
    Go::Board menuBoard{menuBoardSize};
    Go::GameGeometry menuGeometry{cellSize,margin,static_cast<int>(menuBoardSize)};
    Go::BoardPainter menuPainter{window,menuBoard,menuGeometry};
    Go::UIManager uiManager{cellSize, margin, boardSize, window};
    // Go::Button button{sf::Vector2f{80.0f,40.0f}, "19x19", 19};
    // button.setPosition(sf::Vector2f(window.getSize()) / 2.f);

    while(window.isOpen())
    {
        if(simulation != nullptr)
            simulationState = simulation->getSimulationState();

        //event phase
        sf::Event event;
        while(window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            switch(gameState)
            {
                case(Go::GameState::Menu):
                    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Left)                            
                        uiManager.nextButton(Go::MoveDirection::Backward);                                                        
                    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Right)                        
                        uiManager.nextButton(Go::MoveDirection::Forward);      
                    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter)      
                    {
                        unsigned windowSize = (boardSize - 1) * cellSize + 2 * margin;
                        window.setSize(sf::Vector2u{windowSize,windowSize});
                        sf::FloatRect visibleArea(0.f, 0.f, static_cast<float>(windowSize), static_cast<float>(windowSize));
                        window.setView(sf::View(visibleArea));

                        board = Go::Board{boardSize};
                        gameGeometry = Go::GameGeometry{cellSize,margin,static_cast<int>(boardSize)};
                        boardPainter = std::make_unique<Go::BoardPainter>(window,board,gameGeometry);

                        soundContext = std::make_shared<Go::SoundContext>(Go::SoundContext::None);
                        simulation = std::make_unique<Go::MonteCarloSimulation>(board, 10000);

                        gameState = Go::GameState::Gameloop;
                    }                      
                    break;

                case(Go::GameState::Gameloop):
                    if (event.type == sf::Event::MouseButtonPressed)
                    {
                        Go::Coordinate coordinates = gameGeometry.pixelsToCoordinates(window);
                        if(board.placeStone(coordinates, soundContext))
                            soundPlayer.playSound(*soundContext);
                        
                        board.printBoardState(); //DEBUG   
                    }
                    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Space)
                    {
                        board.playerPass();
                        //debug
                        std::cout << "Player " << static_cast<uint8_t>(board.getCurrentPlayer()) << " has passed." << '\n'; 
                        if(board.bothPlayersPassed())                        
                            gameState = Go::GameState::Scoring;
                    }
                    break;

                case(Go::GameState::Scoring):
                    if(simulationState == Go::SimulationState::AwaitingInput)
                    {
                        if(event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter)
                        {
                            //debug
                            gameState = Go::GameState::Gameloop;
                            simulation = std::make_unique<Go::MonteCarloSimulation>(board, 130000);
                            //debug end
                            simulation->setSimulationState(Go::SimulationState::Idle);
                        }
                    }
                default: break;
            }
        }

        //main loop phase
        switch(gameState)
        {
            case(Go::GameState::Scoring):
                if(simulationState == Go::SimulationState::Idle)
                    simulationThread = std::thread(&Go::MonteCarloSimulation::initializeSimulation, simulation.get());
                else if(simulationState == Go::SimulationState::Finished)
                {
                    if(simulationThread.joinable())
                        simulationThread.join();

                    deadStones = board.identifyDeadStones(simulation->getOwnershipProbabilityArray());
                    board.calculateFinalScore(deadStones);
                    board.printScore();
                    
                    simulation->setSimulationState(Go::SimulationState::AwaitingInput);
                }
            default: break;
        }

        window.clear();
        
        if(gameState == Go::GameState::Scoring)
            boardPainter->drawBoard();

        //render
        switch(gameState)
        {
            case(Go::GameState::Menu):
                menuPainter.drawBoard();
                uiManager.drawButtons();
                //button debug
                break;

            case(Go::GameState::Gameloop):
                boardPainter->drawBoard();
                boardPainter->drawStoneHighlight(board.getCurrentPlayer());
                break;

            case(Go::GameState::Scoring):
                if(simulationState == Go::SimulationState::AwaitingInput)
                {
                    boardPainter->drawBoard();
                    boardPainter->markDeadStones(deadStones);
                }
            default: break;
        }
        window.display();
    }
    
    if(simulationThread.joinable())
        simulationThread.join();

    return 0;
}