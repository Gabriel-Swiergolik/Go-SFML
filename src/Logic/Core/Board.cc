#include "Logic/Core/Board.h"
#include "Logic/Core/ZobristHash.h"
#include "pcg_random.hpp"
#include <iostream>
#include <cmath>
#include <queue>
#include <random>
#include <set>

namespace Go 
{
    /**
     * petla okresla granice planszy i wyznaczy jej sciany
     * sciany to niewidoczne dla gracza pozycje znajdujaca sie na skraju planszy,
     * potrzebna do obliczen stanu planszy
     * 
     * przykladowy output w postaci graficznej dla planszy 9x9:
     *   * * * * * * * * * * * 
     *   * - - - - - - - - - * 
     *   * - - - - - - - - - * 
     *   * - - - - - - - - - * 
     *   * - - - - - - - - - * 
     *   * - - - - - - - - - * 
     *   * - - - - - - - - - * 
     *   * - - - - - - - - - * 
     *   * - - - - - - - - - * 
     *   * - - - - - - - - - * 
     *   * * * * * * * * * * *
     */
    Board::Board(const unsigned playSize)
    {
        //improvised bound-check, to be refactored
        if(!(playSize == 9) && !(playSize == 13) && !(playSize == 19))
        {
            throw std::runtime_error("Invalid playSize!");
        }
    
        //black always starts first
        m_currentPlayerColor = Stone::Black;
        m_playSize = playSize;
        m_boardSize = playSize + 2;
        m_boardArea = m_boardSize * m_boardSize;

        for(size_t i = 0; i < m_boardArea; i++)
        {
            unsigned rowIndex = i / m_boardSize;
            unsigned columnIndex = i - ((m_boardSize) * rowIndex);
    
            if(rowIndex == 0  || columnIndex == 0 || rowIndex == m_boardSize-1 || columnIndex == m_boardSize-1)
            {
                m_board[i] = Intersection{Stone::Wall};
                m_emptyFieldArrayMap[i] = 0;
            }
            else
            {
                m_board[i] = Intersection{Stone::None};
                m_emptyFieldArray[m_emptyFieldCount] = i;
                m_emptyFieldArrayMap[i] = m_emptyFieldCount++;
            }
        }
    }
    
    unsigned Board::convertCoordinatesToIndex(Coordinate coordinates) const
    {
        return (m_boardSize * (coordinates.y + 1)) + (coordinates.x + 1);         
    }
    
    //is it even used?
    Coordinate Board::convertIndexToCoordinates(unsigned index) const
    {
        uint8_t y = static_cast<uint8_t>(index / m_boardSize);
        uint8_t x = static_cast<uint8_t>(index - ((m_boardSize) * y));

        x--;
        y--;
    
        return {x, y};
    }
    
    //checks if move is within bounds
    //never used?
    // bool Board::isLegal(unsigned index) const
    // {
    //     unsigned rowIndex = index / m_boardSize;
    //     unsigned columnIndex = index - ((m_boardSize) * rowIndex);

    //     return rowIndex > 0 && columnIndex > 0 && rowIndex < m_boardSize-1 && columnIndex < m_boardSize-1;
    // }
    
    // //checks if move is within bounds (cord version)
    // bool Board::isLegal(Coordinate coordinates) const
    // {
    //     return coordinates.x >= 0 && coordinates.y >= 0 && coordinates.x < m_boardSize  && coordinates.y < m_boardSize ;
    // }
    

    struct Board::Data
    {
            std::array<uint16_t,4> emptyNeighbours;      unsigned emptyCount = 0;
            std::array<uint16_t,4> friendlyRoots;        unsigned friendlyCount = 0;
            std::array<uint16_t,4> survivingEnemyRoots;  unsigned survivingCount = 0;
            std::array<uint16_t,4> capturedEnemyRoots;   unsigned capturedCount = 0;
            unsigned totalCapturedStones = 0;

            //a friendly chain that has more then 1 liberty
            bool hasFriendWithSpareLiberty = false;
    };

    void Board::moveEvaluation(Data& data, const unsigned sourceIndex)
    {
        const std::array<unsigned,4> orthogonalNeighbours = { 
            sourceIndex-m_boardSize, 
            sourceIndex+m_boardSize, 
            sourceIndex+1, 
            sourceIndex-1
        };

        //check every orthogonal neighbour
        for(const unsigned neighbourIndex : orthogonalNeighbours)
        {
            const Stone neighbourStone = m_board[neighbourIndex].stone;
            if(neighbourStone == Stone::Wall)
                continue;

            if(neighbourStone == Stone::None)
            {
                data.emptyNeighbours[data.emptyCount++] = neighbourIndex;
            }
            //neighbour is a friend
            else if(neighbourStone == m_currentPlayerColor)
            {
                unsigned root = findRoot(neighbourIndex);

                //validation to avoid adding one chain twice 
                bool visited = false;
                for(size_t i = 0; i < data.friendlyCount; i++)
                    if(data.friendlyRoots[i] == root) 
                    {
                        visited = true;
                        break;
                    }

                //mark neighbour as a part of a friendly group
                //only if he's not in group with other neighbours
                if(!visited)
                {
                    data.friendlyRoots[data.friendlyCount++] = root;
                    if(m_libertyArray[root].libertyCount() > 1)
                        data.hasFriendWithSpareLiberty = true;
                }
            }
            //neighbour is an enemy
            else 
            {
                unsigned root = findRoot(neighbourIndex);

                //same logic as with friendly groups
                //check if placing a stone will take out a group...
                if(m_libertyArray[root].libertyCount() == 1)
                {
                    bool visited = false;
                    //check to avoid double deletions
                    for(size_t i = 0; i < data.capturedCount; i++)
                        if(data.capturedEnemyRoots[i] == root)
                        {
                            visited = true;
                            break;
                        }
                    
                    if(!visited){
                        data.capturedEnemyRoots[data.capturedCount++] = root;
                        data.totalCapturedStones += m_sizeArray[root];
                    }
                }
                //if not then add it to the corresponding array
                else
                {
                    bool visited = false;
                    for(size_t i = 0; i < data.survivingCount; i++)
                        if(data.survivingEnemyRoots[i] == root)
                        {
                            visited = true;
                            break;
                        }
                    if(!visited)
                        data.survivingEnemyRoots[data.survivingCount++] = root;
                }
            }
        }
    }

    bool Board::moveValidation(const Data& data, const unsigned sourceIndex, const Stone enemyStoneColor) const
    {
        //suicide check
        if(data.emptyCount == 0 && data.capturedCount == 0 && !data.hasFriendWithSpareLiberty)
            return false;

        //simple ko check
        if(data.emptyCount == 0 && data.totalCapturedStones == 1 && data.friendlyCount == 0)
        {
            unsigned singleCapturedStoneIndex = data.capturedEnemyRoots[0];

            //we make a hypothetical move with hash
            //in practice we remove enemy stone and add ours to the hash
            uint64_t hypotheticalHash = (m_currentHash 
                ^ zobristHashTable[sourceIndex][static_cast<uint8_t>(m_currentPlayerColor)] 
                ^ zobristHashTable[singleCapturedStoneIndex][static_cast<uint8_t>(enemyStoneColor)]);

            //if our newly calculated hash i equal to the previous hash
            //we've got ourselfs a ko -> return false
            if(hypotheticalHash == m_previousHash)
                return false;
        }
        return true;
    }

    void Board::moveCommit(const Data& data, const unsigned sourceIndex, const Stone enemyStoneColor)
    {
        //update hashes first
        m_previousHash = m_currentHash;
        m_currentHash ^= zobristHashTable[sourceIndex][static_cast<uint8_t>(m_currentPlayerColor)];

        //update logic arrays to note placing a stone
        m_board[sourceIndex].stone = m_currentPlayerColor;
        m_rootArray[sourceIndex] = sourceIndex;
        m_circularRingArray[sourceIndex] = sourceIndex;
        m_sizeArray[sourceIndex]++;

        /**
         * Updating emptyFieldArrays
         * It could be made more concise; I have opted to leave it
         * in its verbose state for readability and easier understanding
         */
        //first get translated sourceIndex to 19x19 m_emptyFieldArray from the map
        unsigned filledEmptyGameIndex = m_emptyFieldArrayMap[sourceIndex];
        //get last unfilled index from emptyFieldArray
        unsigned lastValidIndex = m_emptyFieldArray[m_emptyFieldCount - 1];
        //override filled index  with last unfilled index(and thus save it)
        m_emptyFieldArray[filledEmptyGameIndex] = lastValidIndex;
        //note the fact that we have moved lastValidIndex to a new location
        m_emptyFieldArrayMap[lastValidIndex] = filledEmptyGameIndex;

        //for the sake of debbuging I assign garbage values 999 to invalid fields
        //m_emptyFieldArray[m_emptyFieldCount - 1] = 999;
        //sourceIndex is now occupied by a stone
        //in this state we should never have to ask for it
        //m_emptyFieldArrayMap[sourceIndex] = 999;

        //decrease the count thus ignoring everything that lays after this point
        //this here is the reason why we had to "save" last valid index
        m_emptyFieldCount--;

        unsigned sourceRoot = sourceIndex;
        //add a liberty to the root for each empty field
        for(size_t i = 0; i < data.emptyCount; i++)
            m_libertyArray[sourceRoot].setLiberty(data.emptyNeighbours[i]);

        //merge with each independent friendly group
        for(size_t i = 0; i < data.friendlyCount; i++)
        {
            unsigned friendRoot = data.friendlyRoots[i];
            m_libertyArray[friendRoot].clearLiberty(sourceIndex);
            //unionChains returns winning root
            sourceRoot = unionChains(sourceRoot, friendRoot);
        }

        //clear current index from surving enemies liberties
        for(size_t i = 0; i < data.survivingCount; i++)
            m_libertyArray[data.survivingEnemyRoots[i]].clearLiberty(sourceIndex);

        //capture logic
        for(size_t i = 0; i < data.capturedCount; i++)
        {
            unsigned deadRoot        = data.capturedEnemyRoots[i];
            bool     nakadePotential = (m_sizeArray[deadRoot] == 3) ? true : false; 

            //reset deadRoot's size and clear its liberty at sourceIndex
            m_sizeArray[deadRoot] = 0;
            m_libertyArray[deadRoot].clearLiberty(sourceIndex);

            unsigned currentIndex = deadRoot;
            do{
                unsigned nextIndex = m_circularRingArray[currentIndex];
                
                unsigned internalLinks = 0;

                //removing stone from the hash
                m_currentHash ^= zobristHashTable[currentIndex][static_cast<uint8_t>(enemyStoneColor)];

                //calculate indexes of orthogonal neighbours
                const std::array<unsigned,4> capturedStoneNeighbours = { 
                    currentIndex-m_boardSize, 
                    currentIndex+m_boardSize, 
                    currentIndex+1, 
                    currentIndex-1
                };
                //add liberty to captured stone's enemy root at its index
                for(const unsigned neighbour : capturedStoneNeighbours)
                {
                    if(m_board[neighbour].stone == m_currentPlayerColor)
                        m_libertyArray[findRoot(neighbour)].setLiberty(currentIndex);
                    /**
                     * Captured stone can be bordered orthogonally only by two types of fields:
                     *      - stone of his color
                     *      - stone of enemy's color
                     * yet, removing dead stone requires us to mark it as Stone::Empty,
                     * thus any neighbour of an enemy stone that is either his color
                     * or an empty field must have been a member of the same chain.
                     * 
                     * at this point != Stone:Wall is equivalent to == enemyStoneColor || == Stone::Empty
                     */
                    else if(m_board[neighbour].stone != Stone::Wall && nakadePotential)
                    {
                        if((++internalLinks) == 2)
                        {
                            m_nakadeMiddleStoneIndex = currentIndex;
                            nakadePotential = false;
                        }
                    }
                }
                //remove stone from logic board and zero both
                //the root he's point at and pointer to the next stone in the chain
                //note: by pointer I mean the index of the next stone, not cpp pointer
                m_board[currentIndex].stone = Stone::None;
                m_rootArray[currentIndex] = 0;
                m_circularRingArray[currentIndex] = 0;

                //emptyFieldArray update
                //replace garbage value 999 with the index of newly freed stone
                m_emptyFieldArray[m_emptyFieldCount] = currentIndex;
                //note that currentIndex now resides in m_emptyFieldArray on m_emptyFieldCount
                m_emptyFieldArrayMap[currentIndex] =  m_emptyFieldCount++;
                
                currentIndex = nextIndex;
                //stop after making a full circle
            } while(currentIndex != deadRoot);
        }
        //m_lastPlayedIndex = sourceIndex;
        m_lastPlayedIndex = sourceIndex;
    }

    bool Board::tryPlacingStone(const unsigned sourceIndex, MoveContext moveContext, MoveResult* moveResult)
    {
        if(!isEmptyAt(sourceIndex))
            return false;

        Data data{};
        Stone enemyStoneColor = m_currentPlayerColor == Stone::White ? Stone::Black : Stone::White;

        //evaluate effect of move on its surrounding
        moveEvaluation(data, sourceIndex);


        if(moveContext == MoveContext::Player)
        {
            if(data.capturedCount > 0)
                *moveResult = MoveResult::Captured;
            else
                *moveResult = MoveResult::Placed;
        }
            

        //check data for suicide and ko violation
        if(!moveValidation(data, sourceIndex, enemyStoneColor))
            return false;

        //commit move changes it caused on the board
        moveCommit(data, sourceIndex, enemyStoneColor);

        //add points to the current player if any stones were captured
        if(moveContext == MoveContext::Player && data.totalCapturedStones > 0)
            addPoints(data.totalCapturedStones, m_currentPlayerColor);

        changePlayer();

        //DEBUG
        // auto root = findRoot(sourceIndex);
        // m_libertyArray[root].printBits();
        //DEBUG

        return true;
    }

    void Board::addPoints(float points, Stone player)
    {
        if(player == Stone::Black)
            m_score.blackPoints += points;
        else
            m_score.whitePoints += points;
    }

    //passed index will never be wall, so no check
    MoveResult Board::placeStone(Coordinate coordinates)
    {
        //may god forgive me for what I am about to do here
        MoveResult moveResult = MoveResult::Invalid;

        int index = convertCoordinatesToIndex(coordinates);
        if(!tryPlacingStone(index, MoveContext::Player, &moveResult))
        {
            std::cerr << "error while placing a stone at index: " << index << '\n';
            return MoveResult::Invalid;
        }

        //move has been made
        m_passCounter = 0;
        m_lastPlayedIndex = 0;
        
        return moveResult;
    }
    
    //union by size
    //parentA is always < than parentB in later logic thanks to the swap
    unsigned Board::unionChains(unsigned parentA, unsigned parentB)
    { 
        //'swap' instead of 'else' allows me to save clock cycles 
        //probably meaningless but makes me feel cool
        //for parents that is
        if(m_sizeArray[parentA] > m_sizeArray[parentB])
            std::swap(parentA,parentB);
        
        m_rootArray[parentA] = parentB;

        //path compression optimalization
        unsigned currentIndex = m_circularRingArray[parentA];
        do{
            m_rootArray[currentIndex] = parentB;
            currentIndex = m_circularRingArray[currentIndex];
        } while(currentIndex != parentA);

        //liberty merge
        m_libertyArray[parentB].mergeWith(m_libertyArray[parentA]);

        //swapping the root positions in circular array connects two separate chains
        //now end points to beggining and vice versa
        std::swap(m_circularRingArray[parentA], m_circularRingArray[parentB]);
        m_sizeArray[parentB] += m_sizeArray[parentA];
        m_sizeArray[parentA] = 0;    

        return parentB;
    }


    void Board::changePlayer()
    {
        m_currentPlayerColor = (m_currentPlayerColor == Stone::Black) ? Stone::White : Stone::Black;
    }
    
    /**
     * Note:
     *  For an empty field to be a true eye, it needs to satisify those conditions:
     *      - all orthogonal neithbours are friends
     *      - 
     */
    bool Board::isTrueEye(const unsigned index) const
    {
        //uint16_t neighbourCount = 0;
        unsigned badFieldCount = 0;
        bool hasWall = false;

        const std::array<unsigned,4> orthogonalNeighbours = { 
            index-m_boardSize, 
            index+m_boardSize, 
            index+1, 
            index-1
        };

        const std::array<unsigned,4> diagonalNeighbours = {
            index-m_boardSize-1,
            index-m_boardSize+1,
            index+m_boardSize-1,
            index+m_boardSize+1
        };

        for(const unsigned neighbour : orthogonalNeighbours)
        {
            if(m_board[neighbour].stone == Stone::Wall)
                hasWall = true;
            else if(m_board[neighbour].stone != m_currentPlayerColor)
                return false;
        }

        Stone enemyStoneColor = m_currentPlayerColor == Stone::White ? Stone::Black : Stone::White;
        unsigned maxBadFields = hasWall ? 0 : 1;

        for(const unsigned neighbour : diagonalNeighbours)
            if(m_board[neighbour].stone == enemyStoneColor)
                if(++badFieldCount > maxBadFields)
                    return false;

        return true;
    }

    bool Board::tryAtariEscape()
    {
        if(m_lastPlayedIndex != 0 && !m_board[m_lastPlayedIndex].isEmpty())
        {
            //chech if there's a chain with only 1 liberty
            //bordering last placed enemy stone
            bool friendInDanger = false;
            //check if we can save chain in danger
            bool saveOrCapture = false;
            unsigned lastLiberty = 0;
            //uint16_t endangaredRoot = 0;
    
            Stone enemyStoneColor = m_currentPlayerColor == Stone::White ? Stone::Black : Stone::White;
    
            const std::array<unsigned,4> orthogonalNeighbours = { 
                m_lastPlayedIndex-m_boardSize, 
                m_lastPlayedIndex+m_boardSize, 
                m_lastPlayedIndex+1, 
                m_lastPlayedIndex-1
            };
    
            //scan neighbours of last placed enemy stone
            for(const unsigned neighbour : orthogonalNeighbours)
            {
                if(m_board[neighbour].stone == m_currentPlayerColor)
                {
                    unsigned neighbourRoot = findRoot(neighbour);
                    //if chains has only one liberty - its in danger, mark flag and break the loop
                    if(m_libertyArray[neighbourRoot].libertyCount() == 1)
                    {
                        friendInDanger = true;
                        lastLiberty = m_libertyArray[neighbourRoot].atariBitLocation();
                        //endangaredRoot = neighbourRoot;
                        break;
                    }
                }
            }
    
            if(friendInDanger && !isTrueEye(lastLiberty))
            {
                //neighbours of chain's last liberty
                const std::array<unsigned,4> orthogonalNeighbours = { 
                    lastLiberty-m_boardSize, 
                    lastLiberty+m_boardSize, 
                    lastLiberty+1, 
                    lastLiberty-1
                };
    
                //number of potential liberties that a move here will yeld
                //uint16_t potentialLiberties = 0;

                LibertyBitset potentialLiberties{};
    
                //small array to remember seen chains,
                //mainly to avoid adding liberties twice
                //if we see two or more stones of one chain
                for(const unsigned neighbour : orthogonalNeighbours)
                {
                    //if neighbour field is empty, we add a liberty
                    if(m_board[neighbour].stone == Stone::None)
                        potentialLiberties.setLiberty(neighbour);
                    //if we find a friend...
                    else if(m_board[neighbour].stone == m_currentPlayerColor)
                    {
                        unsigned neighbourRoot = findRoot(neighbour);
                        //sums liberties with the target
                        //becouse we OR bitsets, we don't have to worry about counting liberties twice
                        potentialLiberties.sumLibertiesWith(m_libertyArray[neighbourRoot]);
                    }
                    
                    //if we find an enemy...
                    else if(m_board[neighbour].stone == enemyStoneColor)
                    {
                        unsigned enemyRoot = findRoot(neighbour);

                        //find any root that has only one liberty left
                        //and thus playing on this liberty would result in its capture
                        if((m_libertyArray[enemyRoot].libertyCount() - 1) == 0)
                        {
                            saveOrCapture = true;
                            break;
                        }
                    }
                }
                //remove 1 liberty taken by placing a stone on lastLiberty index
                potentialLiberties.clearLiberty(lastLiberty);
                if(potentialLiberties.libertyCount() >= 2)
                    saveOrCapture = true;
            }
            //if placing stone on lastLiberty lets us save a chain
            //skip randomizer and place it there
            if(saveOrCapture && tryPlacingStone(lastLiberty, MoveContext::Simulation))
                return true;
        }
        //if not atari defence is possible return false
        return false;
    }

    bool Board::tryNakadeMove()
    {
        //if nakade has been found try playing it
        //nakade -> move that would prevent formation of enemy eye
        if(m_nakadeMiddleStoneIndex != 0)
        {
            if(tryPlacingStone(m_nakadeMiddleStoneIndex, MoveContext::Simulation))
            {
                m_nakadeMiddleStoneIndex = 0;
                return true;
            }
            m_nakadeMiddleStoneIndex = 0;
        }

        return false;
    }

    /**
     * Note on 'thread_local'
     *    - thread local functions identically to a static variable inside a function, 
     *      but the scope is limited to a current thread and not the function itself.
     */
    bool Board::tryRandomMove()
    {
        //pcg initialized with random_device as seed
        //note to self: in modern cpp {} initialization is prefer to = or () in most cases
        #ifdef GO_FIXED_PCG_SEED
            thread_local pcg32_fast rng { 100 };
        #else
            thread_local pcg32_fast rng { pcg_extras::seed_seq_from<std::random_device>{} };
        #endif
        

        //get random slot within the range of our m_emptyFieldArray
        //each slot contains an index of an empty field
        //std::uniform_int_distribution<uint16_t> range(0, m_emptyFieldCount - 1);
        unsigned currentSlot = rng(m_emptyFieldCount);
        //translate slot to board index
        unsigned currentIndex = m_emptyFieldArray[currentSlot];

        unsigned startSlot = currentSlot;
        do{
            if(!isTrueEye(currentIndex) && tryPlacingStone(currentIndex, MoveContext::Simulation))
                return true;
            //if the stone cannot be placed, move to the next free index
            currentSlot = (currentSlot + 1) % m_emptyFieldCount;
            currentIndex = m_emptyFieldArray[currentSlot];
        } while(startSlot != currentSlot);

        //no posible moves
        return false;
    }

    bool Board::tryPlacingRandomStone()
    {
        //no available moves safeguard
        if(m_emptyFieldCount == 0)
            return false;

        //check atari relfex 
        if(tryAtariEscape())
            return true;

        if(tryNakadeMove())
            return true;

        if(tryRandomMove())
            return true;

        //if no move can be placed change player
        changePlayer();
        m_previousHash = 0;
        m_lastPlayedIndex = 0;
        //return false if no more stone can be placed
        return false;
    }


    std::vector<int> Board::identifyDeadStones(std::array<float, MAX_BOARD_AREA> probabilityArray)
    {
        std::vector<int> removedStones;
        removedStones.reserve(10);

        for(size_t i = 0; i < m_boardArea; i++)
        {
            if(probabilityArray[i] >= 0.60f && m_board[i].stone == Stone::White)
            {
                addPoints(1, Stone::Black);
                removedStones.push_back(i);
            }
            else if(probabilityArray[i] <= -0.60f && m_board[i].stone == Stone::Black)
            {
                addPoints(1, Stone::White);
                removedStones.push_back(i);
            }
        }
        return removedStones;
    }

    void Board::playerPass()
    {
        m_passCounter++;
        changePlayer();
    }

    bool Board::bothPlayersPassed() 
    {
        if(m_passCounter == 2)
        {
            m_passCounter = 0;
            return true;
        }
        return false;
    }

    Stone Board::calculateFinalScore(const std::vector<int>& deadStones)
    {
        auto scoreBoard = m_board;

        for(int index : deadStones)
            scoreBoard[index].stone = Stone::None;

        std::array<bool, MAX_BOARD_AREA> visitedArray{false};

        for(unsigned i = 0; i < m_boardArea; i++)
        {
            if(visitedArray[i] == true)
                continue;
            else if(scoreBoard[i].stone == Stone::None)
                calculateFieldValue(visitedArray, scoreBoard, i);
        }

        //add Komi
        addPoints(6.5f, Stone::White);
        
        return (m_score.blackPoints > m_score.whitePoints) ? Stone::Black : Stone::White;
    }

    //uses BFS
    /**
     * Note: It is impossible for startIndex to be signed in this configuration.
     *       The template is used as a safeguard; should a signed integer be passed,
     *       the program will throw.
     */
    void Board::calculateFieldValue(std::array<bool, MAX_BOARD_AREA>& visitedArray, const std::array<Intersection, MAX_BOARD_AREA>& scoreBoard, const std::unsigned_integral auto startIndex)
    {
        std::queue<unsigned> indexQueue;
        bool seenWhite = false;
        bool seenBlack = false;
        //std::set<Stone> seenGroups;
        Stone fieldOwner;
        int points = 1;

        //notes visited empty nodes and walls
        //nodes occupied by a stone my border mutiple fields, thus they are not counted
        visitedArray[startIndex] = true;
        indexQueue.push(startIndex);

        
        while(!indexQueue.empty())
        {
            unsigned currentIndex = indexQueue.front();
            indexQueue.pop();

            std::array<unsigned,4> orthogonalNeighbours{
                currentIndex - m_boardSize,
                currentIndex + m_boardSize,
                currentIndex - 1,
                currentIndex + 1
            };

            for(const int neighbourIndex : orthogonalNeighbours)
            {
                Stone stoneColor = scoreBoard[neighbourIndex].stone;

                //in theory, this should be impossible, as we always pass empty field index
                //if(neighbourIndex < 0 || neighbourIndex >= MAX_BOARD_AREA)
                    //continue;
                if(visitedArray[neighbourIndex] == true)
                    continue;
                else if(stoneColor == Stone::Wall)
                    visitedArray[neighbourIndex] = true;
                else if(stoneColor == Stone::White)
                    seenWhite = true;
                else if(stoneColor == Stone::Black)
                    seenBlack = true;
                else
                {
                    visitedArray[neighbourIndex] = true;
                    indexQueue.push(neighbourIndex);
                    points++;
                }
            }
        }

        if(seenWhite && !seenBlack)
            addPoints(static_cast<float>(points),Stone::White);
        else if(!seenWhite && seenBlack)
            addPoints(static_cast<float>(points),Stone::Black);
    }
    
    /**
     * todo
     *      wrzucic gdzies indziej niz board.cc
     */
    void Board::printBoardState(bool verbose) const
    {
        int spaceCounter = 0;
        int indexCntr = 0;
        for(const auto& i : m_board)
        {
            if(indexCntr > m_boardArea-1)
                break;

            switch(i.stone)
            {
                case Stone::Wall:
                    printf("%s%c %s", Colors::WHITE , '*', Colors::NC);
                    //std::cout << "*" << " ";
                    break;
                case Stone::None:
                    printf("%s%c %s", Colors::RED , '-', Colors::NC);
                    //std::cout << "-" << " ";
                    break;
                case Stone::Black:
                    printf("%s%c %s", Colors::BLACK , 'B', Colors::NC);
                    //std::cout << "B" << " ";
                    break;
                case Stone::White:
                    printf("%s%c %s", Colors::WHITE , 'W', Colors::NC);
                    //std::cout << "W" << " ";
                    break;
                default:
                    throw std::runtime_error("Wrong input at m_board");
            }

            spaceCounter = (spaceCounter + 1) % (m_boardSize);
            if (spaceCounter == 0)
                std::cout << std::endl;
            indexCntr++;
        }
        std::cout << std::endl;

        #ifndef GO_BENCHMARK_MODE
            printScore();
        #endif

        if(verbose)
            printStats();
    }

    void Board::printScore() const
    {
        std::cout << "Points:\n";
        std::cout << "White: " << m_score.whitePoints << '\n';
        std::cout << "Black: " << m_score.blackPoints << '\n';
    }

    void Board::printEmptys(const auto& array, int breakCntr) const
    {
        int cntr = 0;
        for(size_t i = 0; i < m_emptyFieldCount; i++)
        {
            if(cntr == breakCntr){
                cntr = 0;
                std::cout << '\n';
            }
            cntr++;
            printf("%4d",m_emptyFieldArray[i]);
            // std::cout << m_emptyFieldArray[i] << " ";
        }
        std::cout << '\n';
    }


    void Board::printDataArray(const auto& array, int breakCntr) const
    {
        int cntr = 0;
        for(size_t i = 0; i < m_boardArea; i++)
        {
            if(cntr == breakCntr){
                cntr = 0;
                std::cout << '\n';
            }
            cntr++;
            printf("%4d",array[i]);
            //std::cout << i << " ";
        }
        // for(const auto i : array)
        // {
        //     if(cntr == breakCntr){
        //         cntr = 0;
        //         std::cout << '\n';
        //     }
        //     cntr++;
        //     printf("%4d",i);
        //     //std::cout << i << " ";
        // }
        std::cout << '\n';
    }

    void Board::printStats() const
    {
        std::cout << "parent array:\n";
        printDataArray(m_rootArray, m_boardSize);
        std::cout << "size array:\n";
        printDataArray(m_sizeArray, m_boardSize);
        std::cout << "ring array:\n";
        printDataArray(m_circularRingArray, m_boardSize);
        std::cout << "empty field array:\n";
        printEmptys(m_emptyFieldArray, m_playSize);
        std::cout << "empty field array map:\n";
        printDataArray(m_emptyFieldArrayMap, m_boardSize);
    }
}
