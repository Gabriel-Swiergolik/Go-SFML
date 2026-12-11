// #include <SFML/Window.hpp>
// #include <thread>
// #include <vector>
// #include <iostream>
// #include <optional>

// #include "Graphic/BoardPainter.h"
// #include "Graphic/BoardPainter.h"
// #include "Graphic/UIManager.h"
// #include "Logic/Core/Board.h"
// #include "Logic/Analysis/MonteCarloSimulation.h"
// #include "Sound/SoundPlayer.h"
// #include "Common.h"

#include "App/GameManager.h"


// namespace Go
// {
//     enum class GameState
//     {
//         Menu,
//         Gameloop,
//         Scoring
//     };

//     struct initializationData
//     {
//         unsigned boardSize; 
//         float cellSize;
//         float margin;
//         float scoreBoxSize;
//         unsigned batchCount;
//         unsigned windowSize;
//     };
// }

int main()
{
    //can be customized
    Go::GameData data{};

    Go::GameManager gameManager{data};

    gameManager.runGameLoop();

    // sf::ContextSettings settings;
    // settings.antialiasingLevel = 8;

    // //todo, load from dedicated ui menu
    // unsigned boardSize = 9; //controls board size, legal inputs: 9, 13, 19
    // float cellSize = 40.f;
    // float margin = 50.f + 0.2f * 50.f;
    // float scoreBoxSize = margin/2;
    // unsigned batchCount = 10000;
    // unsigned windowSize = (boardSize - 1) * cellSize + 2 * margin;

    // sf::RenderWindow window(sf::VideoMode(windowSize, windowSize + scoreBoxSize), "Go", sf::Style::Close , settings);
    // window.setFramerateLimit(60);
    // window.clear(sf::Color::Black);
    // window.display();


    // Go::Board board;
    // Go::GameGeometry gameGeometry;
    // Go::ResourceManager resourceManager{};
    // //std::unique_ptr<Go::BoardPainter> boardPainter = nullptr;
    // std::optional<Go::BoardPainter> boardPainter;

    // //good

    // Go::UIManager uiManager{cellSize, margin, boardSize, window, resourceManager};
    // Go::SoundPlayer soundPlayer{resourceManager};


    // //uber bad
    // Go::SimulationState simulationState = Go::SimulationState::Idle;
    // //std::unique_ptr<Go::MonteCarloSimulation> simulation = nullptr;
    // std::optional<Go::MonteCarloSimulation> simulation;
    // std::thread simulationThread;


    // //okay?
    // Go::GameState gameState = Go::GameState::Menu;
    // std::vector<int> deadStones;

    // while(window.isOpen())
    // {
    //     if(simulation.has_value())
    //         simulationState = simulation->getSimulationState();

    //     //event phase
    //     sf::Event event;
    //     while(window.pollEvent(event))
    //     {
    //         if (event.type == sf::Event::Closed)
    //             window.close();

    //         switch(gameState)
    //         {
    //             case(Go::GameState::Menu):
    //                 if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Left)                            
    //                     uiManager.nextMenuButton(Go::MoveDirection::Backward);                                                        
    //                 if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Right)                        
    //                     uiManager.nextMenuButton(Go::MoveDirection::Forward);    
                          
    //                 if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter)      
    //                 {
                        
    //                     unsigned windowSize = (boardSize - 1) * cellSize + 2 * margin;
    //                     window.setSize(sf::Vector2u{windowSize,windowSize + static_cast<unsigned>(scoreBoxSize)});

    //                     //magic scale fix
    //                     sf::FloatRect visibleArea(0.f, 0.f, static_cast<float>(windowSize), static_cast<float>(windowSize + scoreBoxSize));
    //                     window.setView(sf::View(visibleArea));

    //                     board = Go::Board{boardSize};
    //                     gameGeometry = Go::GameGeometry{cellSize,margin,static_cast<int>(boardSize)};
    //                     boardPainter.emplace(window,board,gameGeometry, resourceManager);

    //                     simulation.emplace(board, batchCount);

    //                     gameState = Go::GameState::Gameloop;
    //                 }                      
    //                 break;

    //             case(Go::GameState::Gameloop):
    //                 if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
    //                 {
    //                     auto CoordinateOpt = gameGeometry.pixelsToCoordinates(window, {event.mouseButton.x, event.mouseButton.y});
    //                     if(!CoordinateOpt.has_value())
    //                         continue;

    //                     Go::Coordinate coordinates = CoordinateOpt.value();
    //                     // Go::Coordinate coordinates = gameGeometry.pixelsToCoordinates(window);
    //                     Go::MoveResult moveResult = board.placeStone(coordinates);
    //                     if(moveResult != Go::MoveResult::Invalid)
    //                     {
    //                         switch(moveResult)
    //                         {
    //                             case Go::MoveResult::Placed:
    //                                 soundPlayer.play(Go::SoundType::PlaceStone);
    //                                 break;
    //                             case Go::MoveResult::Captured:
    //                                 soundPlayer.play(Go::SoundType::CaptureGroup);
    //                                 break;
    //                             //to silence warnings
    //                             case Go::MoveResult::Invalid:
    //                                 break;
    //                         }
    //                     }
                        
    //                     board.printBoardState(); //DEBUG   
    //                 }
    //                 if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Space)
    //                 {
    //                     board.playerPass();
    //                     //debug
    //                     std::cout << "Player " << static_cast<uint8_t>(board.getCurrentPlayer()) << " has passed." << '\n'; 
    //                     if(board.bothPlayersPassed())                        
    //                         gameState = Go::GameState::Scoring;
    //                 }
    //                 break;

    //             case(Go::GameState::Scoring):
    //                 if(simulationState == Go::SimulationState::AwaitingInput)
    //                 {
    //                     if(event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter)
    //                     {
    //                         //debug
    //                         boardSize = 9;
    //                         unsigned windowSize = (boardSize - 1) * cellSize + 2 * margin;
    //                         window.setSize(sf::Vector2u{windowSize,windowSize + static_cast<unsigned>(scoreBoxSize)});

    //                         sf::FloatRect visibleArea(0.f, 0.f, static_cast<float>(windowSize), static_cast<float>(windowSize + scoreBoxSize));
    //                         window.setView(sf::View(visibleArea));
    //                         gameState = Go::GameState::Menu;
    //                         // simulation = std::make_unique<Go::MonteCarloSimulation>(board, batchCount);
    //                         // //debug end
    //                         // simulation->setSimulationState(Go::SimulationState::Idle);
    //                     }
    //                 }
    //             default: break;
    //         }
    //     }

    //     //main loop phase
    //     switch(gameState)
    //     {
    //         case(Go::GameState::Scoring):
    //             if(!simulationThread.joinable() && simulationState == Go::SimulationState::Idle)
    //                 simulationThread = std::thread(&Go::MonteCarloSimulation::initializeSimulation, &simulation.value());
    //             else if(simulationState == Go::SimulationState::Finished)
    //             {
    //                 if(simulationThread.joinable())
    //                     simulationThread.join();

    //                 deadStones = board.identifyDeadStones(simulation->getOwnershipProbabilityArray());
    //                 board.calculateFinalScore(deadStones);
    //                 board.printScore();
                    
    //                 simulation->setSimulationState(Go::SimulationState::AwaitingInput);
    //             }
    //         default: break;
    //     }

    //     window.clear();
        
    //     //without it the screen blinks for some reason
    //     // if(gameState == Go::GameState::Scoring)
    //     // {
    //     //     boardPainter->drawBoard();
    //     //     boardPainter->drawFinalScore();
    //     // }

    //     //render
    //     switch(gameState)
    //     {
    //         case(Go::GameState::Menu):
    //         {
    //             //menuPainter.drawBoard();
    //             uiManager.drawMenu();
    //             //uiManager.drawMenuButtons();
    //             //button debug
    //             break;
    //         }

    //         case(Go::GameState::Gameloop):
    //         {
    //             boardPainter->drawBoard();
    //             boardPainter->drawScore();
    //             sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    //             boardPainter->drawStoneHighlight(board.getCurrentPlayer(), mousePos);
    //             break;
    //         }

    //         case(Go::GameState::Scoring):
    //         {
    //             if(simulationState == Go::SimulationState::AwaitingInput)
    //             {
    //                 boardPainter->drawBoard();
    //                 boardPainter->drawFinalScore();
    //                 boardPainter->markDeadStones(deadStones);
    //             }
    //             else
    //             {
    //                 boardPainter->drawBoard();
    //                 boardPainter->drawScore();
    //             }
    //         }
    //         default: break;
    //     }
    //     window.display();
    // }
    
    // if(simulationThread.joinable())
    //     simulationThread.join();

    // return 0;
}