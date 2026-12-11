#pragma once

#include <SFML/Window.hpp>
#include <thread>
#include <vector>
#include <iostream>
#include <optional>

#include "Graphic/BoardPainter.h"
#include "Graphic/BoardPainter.h"
#include "Graphic/UIManager.h"
#include "Logic/Core/Board.h"
#include "Logic/Analysis/MonteCarloSimulation.h"
#include "Sound/SoundPlayer.h"
#include "Common.h"

namespace Go
{
    enum class GameState
    {
        Menu,
        Gameloop,
        Scoring
    };

    struct GameData
    {
        unsigned boardSize; 
        float cellSize;
        float margin;
        float scoreBoxSize;
        unsigned batchCount;
        unsigned windowSize;

        GameData(unsigned boardSize = 9,float cellSize = 40.f,float margin = 50.f + 0.2f * 50.f, unsigned batchCount = 10000) :
            boardSize{boardSize},
            cellSize{cellSize},
            margin{margin},
            scoreBoxSize{margin / 2.f},
            batchCount{batchCount},
            windowSize{static_cast<unsigned>((boardSize - 1) * cellSize + 2 * margin)}
        {}
    };

    class GameManager
    {
    private:
        GameData m_gameData;
        sf::RenderWindow m_window;

        Board m_board;
        GameGeometry m_gameGeometry;
        ResourceManager m_resourceManager;
        std::optional<BoardPainter> m_boardPainter;

        UIManager m_uiManager;
        SoundPlayer m_soundPlayer;

        SimulationState m_simulationState{Go::SimulationState::Idle};
        std::optional<MonteCarloSimulation> m_simulation;
        std::thread m_simulationThread;

        Go::GameState m_gameState{Go::GameState::Menu};
        std::vector<int> m_deadStones;

        void readInputs();
        void mainLoopAction();
        void renderGraphics();

        public:
            GameManager(GameData& data);

            void runGameLoop();

    };
}