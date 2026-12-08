#include "Graphic/BoardPainter.h"
#include "GameState.h"
#include <format>

namespace Go
{
    BoardPainter::BoardPainter(sf::RenderWindow& window, const Board& board, const GameGeometry& gameGeometry, const ResourceManager& resourceManager) :
        m_window(window),
        m_resourceManager(resourceManager),
        m_board(board),
        m_gameGeometry(gameGeometry)
    {
        int boardSize = m_gameGeometry.getBoardSize();
        float cellSize = m_gameGeometry.getCellSize();
        float margin = m_gameGeometry.getMargin();
        float stoneGap = 0.05 * cellSize;

        //ASCII for A
        int letterASCII = 65;
        //ASCII for 1
        int onesASCII = 49;
        int tensASCII = 48;

        //initializing line identificators
        for(size_t i = 0; i < MAX_PLAYABLE_SIZE; i++)
        {
            float x,y;

            m_fieldLetters[i].setFont(m_resourceManager.getFont(FontType::FiraSans));
            m_fieldLetters[i].setString(std::string{static_cast<char>(letterASCII++)});
            m_fieldLetters[i].setCharacterSize(16);
            auto textBounds = m_fieldLetters[i].getLocalBounds();
            m_fieldLetters[i].setOrigin(sf::Vector2f(
                textBounds.left + textBounds.width / 2.0f,
                textBounds.top + textBounds.height / 2.0f
            ));
            x = margin / 2.f;
            y = margin + cellSize * (boardSize - 1 - i);
            m_fieldLetters[i].setPosition({x,y});
            m_fieldLetters[i].setFillColor(sf::Color::Black);


            float verticalOffset = i * cellSize;
            m_fieldNumbers[i].setFont(m_resourceManager.getFont(FontType::FiraSans));
            if(onesASCII == 49 + 9)
            {
                onesASCII -= 10;
                tensASCII += 1;
                //m_fieldNumbers[i].setString(std::string{static_cast<char>(tensASCII), static_cast<char>(onesASCII++});
            }
            if(i < 9)
                m_fieldNumbers[i].setString(std::string{static_cast<char>(onesASCII++)});
            else
                m_fieldNumbers[i].setString(std::string{static_cast<char>(tensASCII), static_cast<char>(onesASCII++)});
            m_fieldNumbers[i].setCharacterSize(16);
            textBounds = m_fieldNumbers[i].getLocalBounds();
            m_fieldNumbers[i].setOrigin(sf::Vector2f(
                textBounds.left + textBounds.width / 2.0f,
                textBounds.top + textBounds.height / 2.0f
            ));
            x = margin + verticalOffset;
            y = margin /  2.f;
            m_fieldNumbers[i].setPosition({x, y});
            m_fieldNumbers[i].setFillColor(sf::Color::Black);
        }
    
        /**
         * Painting lines that make the grid of the board.
         * Lines are aggregated in VortexArray, each line has x and y
         */
        m_linesArray = sf::VertexArray(sf::Lines, m_gameGeometry.getBoardSize() * 4);
        for(int i = 0; i < boardSize; ++i)
        {
            float offset = i * cellSize;
            int baseIndex = i * 4;
    
            /* horizontal lines */
            m_linesArray[baseIndex + 0].position = {margin, margin + offset};
            m_linesArray[baseIndex + 1].position = {margin + (boardSize - 1) * cellSize, margin + offset};
    
            /* vertical lines */
            m_linesArray[baseIndex + 2].position = {margin + offset, margin};
            m_linesArray[baseIndex + 3].position = {margin + offset, margin + (boardSize - 1) * cellSize};
    
            for(int j = 0; j < 4; j++)
                m_linesArray[baseIndex + j].color = sf::Color(28, 21, 14,255);
        }
    
        m_hoshiShape = sf::CircleShape(3.f);  
        m_hoshiShape.setFillColor(sf::Color(28, 21, 14,255));
        m_hoshiShape.setOrigin(m_hoshiShape.getRadius(), m_hoshiShape.getRadius());
        std::vector<sf::Vector2f> relativeHoshiPoints;
        switch(boardSize)
        {
            case 9:
                relativeHoshiPoints = {{2,2}, {6,2},
                                          {4, 4}, 
                                       {2,6}, {6,6}};
                break;
            case 13:
                relativeHoshiPoints = {{3,3}, {9,3}, 
                                          {6, 6},
                                       {3,9}, {9,9}};
                break;
            case 19:
                relativeHoshiPoints = {{3, 3}, {9, 3}, {15, 3},
                                       {3, 9}, {9, 9}, {15, 9},
                                       {3,15}, {9,15}, {15,15}}; 
                break;
            default:
                //todo
                break;
        }
    
        for(const auto& point : relativeHoshiPoints)
        {
            m_hoshiPositions.push_back(
            {
                margin + point.x * cellSize, 
                margin + point.y * cellSize
            });
        }
        
        //radius of a stone is equal to cellsize - 5% of its size to create a gap
        m_stoneShape = sf::CircleShape((cellSize / 2) - stoneGap, 50);
        m_stoneShape.setOrigin(m_stoneShape.getRadius(), m_stoneShape.getRadius());

        float xlength = 1.414f * (cellSize / 2 - stoneGap);
        float xthickness = 2;
        m_xShape = XShape(sf::Vector2f(xlength,xthickness));
    
        float boardPixelSize = (boardSize - 1) * cellSize + 2 * margin; 
        m_boardShape = sf::RectangleShape(sf::Vector2f(boardPixelSize, boardPixelSize));
        m_boardShape.setFillColor(sf::Color(245, 170, 59, 255));
        m_boardShape.setOrigin(0,0);
        // m_boardShape.setOrigin(m_boardShape.getSize() / 2.f);
        // m_boardShape.setPosition(boardPixelSize / 2.f, boardPixelSize / 2.f);
        // m_boardShape.setPosition(sf::Vector2f(m_window.getSize()) / 2.f);

        float scoreBoxY = margin/2;
        m_scoreBox = sf::RectangleShape({boardPixelSize, scoreBoxY});
        m_scoreBox.setFillColor(sf::Color(245, 170, 59, 255));
        m_scoreBox.setOrigin(0,0);
        m_scoreBox.move({0, boardPixelSize});
        m_scoreBox.setOutlineColor(sf::Color::Black);
        m_scoreBox.setOutlineThickness(1);


        m_whiteCapturedTitle.setFont(m_resourceManager.getFont(FontType::FiraSans));
        m_whiteCapturedTitle.setFillColor(sf::Color::Black);
        m_whiteCapturedTitle.setString("White captured");
        m_whiteCapturedTitle.setCharacterSize(16);
        auto textBounds = m_whiteCapturedTitle.getLocalBounds();
        m_whiteCapturedTitle.setOrigin(sf::Vector2f(
                textBounds.left + textBounds.width / 2.0f,
                textBounds.top + textBounds.height / 2.0f
        ));
        int xPos = (boardPixelSize / 4.0f);
        int yPos = boardPixelSize + (scoreBoxY / 2.0f);
        m_whiteCapturedTitle.setPosition(xPos, yPos);


        m_blackCapturedTitle.setFont(m_resourceManager.getFont(FontType::FiraSans));
        m_blackCapturedTitle.setFillColor(sf::Color::Black);
        m_blackCapturedTitle.setString("Black captured");
        m_blackCapturedTitle.setCharacterSize(16);
        textBounds = m_blackCapturedTitle.getLocalBounds();
        m_blackCapturedTitle.setOrigin(sf::Vector2f(
                textBounds.left + textBounds.width / 2.0f,
                textBounds.top + textBounds.height / 2.0f
        ));
        xPos = boardPixelSize - (boardPixelSize / 4.0f);
        yPos = boardPixelSize + (scoreBoxY / 2.0f);
        m_blackCapturedTitle.setPosition(xPos, yPos);


        m_scoreText.setFont(m_resourceManager.getFont(FontType::FiraSans));
        m_scoreText.setFillColor(sf::Color::Black);
        m_scoreText.setString(std::format("{} : {}", 0, 0));
        m_scoreText.setCharacterSize(16);
        textBounds = m_scoreText.getLocalBounds();
        m_scoreText.setOrigin(sf::Vector2f(
                textBounds.left + textBounds.width / 2.0f,
                textBounds.top + textBounds.height / 2.0f
        ));
        xPos = boardPixelSize / 2.0f;
        yPos = boardPixelSize + (scoreBoxY / 2.0f);
        m_scoreText.setPosition(xPos, yPos);

    }
    
    void BoardPainter::drawLines()
    {
        m_window.draw(m_linesArray);
    }
    
    void BoardPainter::drawHoshi()
    {
        for (const auto& position : m_hoshiPositions)
        {
            m_hoshiShape.setPosition(position);
            m_window.draw(m_hoshiShape);
        }
    }
    
    void BoardPainter::drawStoneHighlight(Stone currentPlayer, const sf::Vector2i mousePos)
    {
        currentPlayer == Stone::Black ? m_stoneShape.setFillColor(sf::Color(0, 0, 0, 128)) : m_stoneShape.setFillColor(sf::Color(255, 255, 255, 128));

        //Maybe do a function later?
        // Coordinate coordinates = m_gameGeometry.pixelsToCoordinates(m_window);
        auto CoordinateOpt = m_gameGeometry.pixelsToCoordinates(m_window, mousePos);
        if(!CoordinateOpt.has_value())
            return;

        Coordinate coordinates = CoordinateOpt.value();

        int index = m_board.convertCoordinatesToIndex(coordinates);
        //endComment
    
        const auto& boardState = m_board.getBoard();
        float margin = m_gameGeometry.getMargin();
        float cellSize = m_gameGeometry.getCellSize();
        if(boardState[index].isEmpty())
        {
            m_stoneShape.setPosition(margin + coordinates.x * cellSize, margin + coordinates.y * cellSize);
            m_window.draw(m_stoneShape);
        }
    
    }
    
    void BoardPainter::drawStone(int index)
    {
        Stone logicStone = m_board.getStone(index);
        logicStone == Stone::Black ? m_stoneShape.setFillColor(sf::Color(33, 26, 18,255)) : m_stoneShape.setFillColor({250, 234, 210,255});
        //logicStone == Stone::Black ? m_stoneShape.setTexture(&m_resourceManager.getTexture(TextureType::BlackStone)) : m_stoneShape.setTexture(&m_resourceManager.getTexture(TextureType::WhiteStone));

        Coordinate coordinates = m_board.convertIndexToCoordinates(index);
        float cellSize = m_gameGeometry.getCellSize();
        float margin = m_gameGeometry.getMargin();
        m_stoneShape.setPosition(margin + coordinates.x * cellSize, margin + coordinates.y * cellSize);
        m_window.draw(m_stoneShape);
    }

    void BoardPainter::markDeadStones(const std::vector<int>& deadStones)
    {
        for(const auto index : deadStones)
        {
            Coordinate coordinates = m_board.convertIndexToCoordinates(index);
            float cellSize = m_gameGeometry.getCellSize();
            float margin = m_gameGeometry.getMargin();
            m_xShape.setPosition(margin + coordinates.x * cellSize, margin + coordinates.y * cellSize);
            m_window.draw(m_xShape);
        }
    }

    void BoardPainter::drawFieldMarkings()
    {
        const float cellSize = m_gameGeometry.getCellSize();
        const float boardSize = m_gameGeometry.getBoardSize();
        const float margin = m_gameGeometry.getMargin();
        const float moveOffest = (boardSize-1) * cellSize + margin;

        for(size_t i = 0; i < m_gameGeometry.getBoardSize(); i++)
        {
            m_window.draw(m_fieldLetters[i]);
            m_fieldLetters[i].move({moveOffest, 0.f});
            m_window.draw(m_fieldLetters[i]);
            m_fieldLetters[i].move({-moveOffest, 0.f});


            m_window.draw(m_fieldNumbers[i]);
            m_fieldNumbers[i].move({0.f, moveOffest});
            m_window.draw(m_fieldNumbers[i]);
            m_fieldNumbers[i].move({0.f, -moveOffest});
        }
    }

    void BoardPainter::drawScore()
    {
        const Score score = m_board.getScore();

        m_scoreText.setString(std::format("{} : {}", score.whitePoints, score.blackPoints));

        m_window.draw(m_scoreText);
        m_window.draw(m_blackCapturedTitle);
        m_window.draw(m_whiteCapturedTitle);
    }

    void BoardPainter::drawFinalScore()
    {
        const Score score = m_board.getScore();

        if(score.whitePoints > score.blackPoints)
        {
            m_whiteCapturedTitle.setString("White score (w)");
            m_blackCapturedTitle.setString("Black score");
        }
        else
        {
            m_whiteCapturedTitle.setString("White score");
            m_blackCapturedTitle.setString("Black score (w)");
        }

        m_scoreText.setString(std::format("{} : {}", score.whitePoints, score.blackPoints));

        m_window.draw(m_scoreText);
        m_window.draw(m_blackCapturedTitle);
        m_window.draw(m_whiteCapturedTitle);
    }

    void BoardPainter::drawBoard()
    {
        m_window.draw(m_boardShape);
        m_window.draw(m_scoreBox);

        drawLines();
        drawHoshi();
        drawFieldMarkings();
        //drawScore();
    
        const auto& boardState = m_board.getBoard();
        unsigned boardArea = m_board.getBoardArea();

        m_stoneShape.setFillColor({255,255,255,255});
        for(int index = 0; index < boardArea; index++)
        {
            auto intersection = boardState[index];
            if( !(intersection.isEmpty() || intersection.isWall()) )
                drawStone(index);
        }
    }
}
