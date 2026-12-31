#include "App/GameManager.h"

namespace Go
{
    GameManager::GameManager(GameData& data) :
        m_gameData{data},
        m_window{sf::VideoMode(m_gameData.windowSize, m_gameData.windowSize + m_gameData.scoreBoxSize), "Go", sf::Style::Close, sf::ContextSettings{0,0,8}},
        m_resourceManager{},
        m_uiManager{m_gameData.cellSize, m_gameData.margin, m_gameData.boardSize, m_window, m_resourceManager},
        m_soundPlayer{m_resourceManager}
    {
        m_window.setFramerateLimit(60);
    }

    void GameManager::readInputs()
    {
        sf::Event event;
        while(m_window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                m_window.close();

            switch(m_gameState)
            {
                case(Go::GameState::Menu):
                    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Left)                            
                        m_uiManager.nextMenuButton(Go::MoveDirection::Backward);                                                        
                    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Right)                        
                        m_uiManager.nextMenuButton(Go::MoveDirection::Forward);    
                          
                    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter)      
                    {
                        
                        unsigned windowSize = (m_gameData.boardSize - 1) * m_gameData.cellSize + 2 * m_gameData.margin;
                        m_window.setSize(sf::Vector2u{windowSize,windowSize + static_cast<unsigned>(m_gameData.scoreBoxSize)});

                        //magic scale fix
                        sf::FloatRect visibleArea(0.f, 0.f, static_cast<float>(windowSize), static_cast<float>(windowSize + m_gameData.scoreBoxSize));
                        m_window.setView(sf::View(visibleArea));

                        m_board = Go::Board{m_gameData.boardSize};
                        m_gameGeometry = Go::GameGeometry{m_gameData.cellSize,m_gameData.margin,static_cast<int>(m_gameData.boardSize)};
                        m_boardPainter.emplace(m_window,m_board,m_gameGeometry, m_resourceManager);

                        m_simulation.emplace(m_board, m_gameData.batchCount);

                        m_gameState = Go::GameState::Gameloop;
                    }                      
                    break;

                case(Go::GameState::Gameloop):
                    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
                    {
                        auto CoordinateOpt = m_gameGeometry.pixelsToCoordinates(m_window, {event.mouseButton.x, event.mouseButton.y});
                        if(!CoordinateOpt.has_value())
                            continue;

                        Go::Coordinate coordinates = CoordinateOpt.value();
                        // Go::Coordinate coordinates = gameGeometry.pixelsToCoordinates(window);
                        Go::MoveResult moveResult = m_board.placeStone(coordinates);
                        if(moveResult != Go::MoveResult::Invalid)
                        {
                            switch(moveResult)
                            {
                                case Go::MoveResult::Placed:
                                    m_soundPlayer.play(Go::SoundType::PlaceStone);
                                    break;
                                case Go::MoveResult::Captured:
                                    m_soundPlayer.play(Go::SoundType::CaptureGroup);
                                    break;
                                //to silence warnings
                                case Go::MoveResult::Invalid:
                                    break;
                            }
                        }
                        
                        m_board.printBoardState(); //DEBUG   
                    }
                    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Space)
                    {
                        m_board.playerPass();
                        //debug
                        std::cout << "Player " << static_cast<uint8_t>(m_board.getCurrentPlayer()) << " has passed." << '\n'; 
                        m_soundPlayer.play(Go::SoundType::Pass);
                        if(m_board.bothPlayersPassed())                        
                            m_gameState = Go::GameState::Scoring;
                    }
                    break;

                case(Go::GameState::Scoring):
                    if(m_simulationState == Go::SimulationState::AwaitingInput)
                    {
                        if(event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter)
                        {
                            m_gameData.boardSize = 9;
                            unsigned windowSize = (m_gameData.boardSize - 1) * m_gameData.cellSize + 2 * m_gameData.margin;
                            m_window.setSize(sf::Vector2u{windowSize,windowSize + static_cast<unsigned>(m_gameData.scoreBoxSize)});

                            sf::FloatRect visibleArea(0.f, 0.f, static_cast<float>(windowSize), static_cast<float>(windowSize + m_gameData.scoreBoxSize));
                            m_window.setView(sf::View(visibleArea));
                            m_gameState = Go::GameState::Menu;
                        }
                    }
                default: break;
            }
        }
    }

    void GameManager::mainLoopAction()
    {
        switch(m_gameState)
        {
            case(Go::GameState::Scoring):
                if(!m_simulationThread.joinable() && m_simulationState == Go::SimulationState::Idle)
                    m_simulationThread = std::thread(&Go::MonteCarloSimulation::initializeSimulation, &m_simulation.value());
                else if(m_simulationState == Go::SimulationState::Finished)
                {
                    if(m_simulationThread.joinable())
                        m_simulationThread.join();

                    m_deadStones = m_board.identifyDeadStones(m_simulation->getOwnershipProbabilityArray());
                    Stone winner = m_board.calculateFinalScore(m_deadStones);
                    m_board.printScore();
                    
                    winner == Stone::White ? m_soundPlayer.play(Go::SoundType::WhiteWins) : m_soundPlayer.play(Go::SoundType::BlackWins);
                    m_simulation->setSimulationState(Go::SimulationState::AwaitingInput);
                }
            default: break;
        }
    }

    void GameManager::renderGraphics()
    {
        switch(m_gameState)
        {
            case(Go::GameState::Menu):
            {
                //menuPainter.drawBoard();
                m_uiManager.drawMenu();
                //uiManager.drawMenuButtons();
                //button debug
                break;
            }

            case(Go::GameState::Gameloop):
            {
                m_boardPainter->drawBoard();
                m_boardPainter->drawScore();
                sf::Vector2i mousePos = sf::Mouse::getPosition(m_window);
                m_boardPainter->drawStoneHighlight(m_board.getCurrentPlayer(), mousePos);
                break;
            }

            case(Go::GameState::Scoring):
            {
                if(m_simulationState == Go::SimulationState::AwaitingInput)
                {
                    m_boardPainter->drawBoard();
                    m_boardPainter->drawFinalScore();
                    m_boardPainter->markDeadStones(m_deadStones);
                }
                else
                {
                    m_boardPainter->drawBoard();
                    m_boardPainter->drawScore();
                }
            }
            default: break;
        }
        m_window.display();
    }

    void GameManager::runGameLoop()
    {
        m_window.clear(sf::Color::Black);
        m_window.display();

        while(m_window.isOpen())
        {
            if(m_simulation.has_value())
                m_simulationState = m_simulation->getSimulationState();

            //event phase
            readInputs();

            //main loop phase
            mainLoopAction();

            m_window.clear();

            //render
            renderGraphics();
        }
        
        if(m_simulationThread.joinable())
            m_simulationThread.join();
    }
}