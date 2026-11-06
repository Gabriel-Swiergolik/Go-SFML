// #include "Logic/Core/Board.h"
// #include "Logic/Core/ZobristHash.h"
// #include "doctest.h"


// namespace Go 
// {
//     /**
//      * petla okresla granice planszy i wyznaczy jej sciany
//      * sciany to niewidoczne dla gracza pozycje znajdujaca sie na skraju planszy,
//      * potrzebna do obliczen stanu planszy
//      * 
//      * przykladowy output w postaci graficznej dla planszy 9x9:
//      *   * * * * * * * * * * * 
//      *   * - - - - - - - - - * 
//      *   * - - - - - - - - - * 
//      *   * - - - - - - - - - * 
//      *   * - - - - - - - - - * 
//      *   * - - - - - - - - - * 
//      *   * - - - - - - - - - * 
//      *   * - - - - - - - - - * 
//      *   * - - - - - - - - - * 
//      *   * - - - - - - - - - * 
//      *   * * * * * * * * * * *
//      */
//     Board::Board(const int playSize)
//     {
//         //improvised bound-check, to be refactored
//         if(!(playSize == 9) && !(playSize == 13) && !(playSize == 19))
//         {
//             std::cerr << "Invalid playSize" << '\n';
//             return;
//         }
    
//         //black always starts first
//         m_currentPlayerColor = Stone::Black;
//         m_playSize = playSize;
//         m_boardSize = playSize + 2;

//         m_currentHash = 0;
//         m_previousHash = 0;

//         m_passCounter = 0;
        
//         m_emptyFieldCount = MAX_PLAYABLE_SIZE*MAX_PLAYABLE_SIZE;
//         size_t freeIndex = 0;
//         for(size_t i = 0; i < m_boardSize*m_boardSize; i++)
//         {
//             int rowIndex = i / m_boardSize;
//             int columnIndex = i - ((m_boardSize) * rowIndex);
    
//             if(rowIndex == 0  || columnIndex == 0 || rowIndex == m_boardSize-1 || columnIndex == m_boardSize-1)
//                 m_board[i] = Intersection{Stone::Wall};
//             else
//             {
//                 m_board[i] = Intersection{Stone::None};
//                 m_emptyFieldArray[i++] = i;
//             }
//         }


//     }
    
//     int Board::getBoardSize() const
//     {
//         return m_boardSize;
//     }

//     const std::array<Intersection, MAX_BOARD_AREA>& Board::getBoard() const
//     {
//         return m_board;
//     }

//     Stone Board::getCurrentPlayer() const
//     {
//         return m_currentPlayerColor;
//     }

//     Stone Board::getStone(int index) const
//     {
//         return m_board[index].stone;
//     }

//     void Board::setStone(int index, Stone color)
//     {
//         m_board[index].stone = color;
//     }
    
//     int Board::convertCoordinatesToIndex(Coordinate coordinates) const
//     {
//         return (m_boardSize * (coordinates.y + 1)) + (coordinates.x + 1);         
//     }
    
//     //is it even used?
//     Coordinate Board::convertIndexToCoordinates(int index) const
//     {
//         int y = index / m_boardSize;
//         int x = index - ((m_boardSize) * y);
    
//         return {x-1, y-1};
//     }
    
//     bool Board::isEmptyAt(int index) const
//     {
//         return m_board[index].isEmpty();
//     }
    
//     //checks if move is within bounds
//     //never used?
//     bool Board::isLegal(int index) const
//     {
//         int rowIndex = index / m_boardSize;
//         int columnIndex = index - ((m_boardSize) * rowIndex);

//         return rowIndex > 0 && columnIndex > 0 && rowIndex < m_boardSize-1 && columnIndex < m_boardSize-1;
//     }
    
//     //checks if move is within bounds (cord version)
//     bool Board::isLegal(Coordinate coordinates) const
//     {
//         return coordinates.x >= 0 && coordinates.y >= 0 && coordinates.x < m_boardSize  && coordinates.y < m_boardSize ;
//     }
    
//     //always gets valid index, so no check
//     template <MoveContext context>
//     bool Board::tryPlacingStone(const int sourceIndex)
//     {
//         if(!isEmptyAt(sourceIndex))
//             return false;

//         const std::array<int,4> dirs = { 
//             sourceIndex-m_boardSize, 
//             sourceIndex+m_boardSize, 
//             sourceIndex+1, 
//             sourceIndex-1
//         };

//         //counts used later for validation
//         //each scanned neighbour is stored into one of these arrays
//         std::array<int,4> emptyNeighbours;      int emptyCount = 0;
//         std::array<int,4> friendlyRoots;        int friendlyCount = 0;
//         std::array<int,4> survivingEnemyRoots;  int survivingCount = 0;
//         std::array<int,4> capturedEnemyRoots;    int capturedCount = 0;
//         int totalCapturedStones = 0;
//         //a friendly chain that has more then 1 liberty
//         bool hasFriendWithSpareLiberty = false;
//         Stone enemyStoneColor = m_currentPlayerColor == Stone::White ? Stone::Black : Stone::White;

//         for(const int neighbourIndex : dirs)
//         {
//             //EVALUATION

//             const Stone neighbourStone = m_board[neighbourIndex].stone;
//             if(neighbourStone == Stone::Wall)
//                 continue;

//             if(neighbourStone == Stone::None)
//             {
//                 emptyNeighbours[emptyCount++] = neighbourIndex;
//             }
//             //neighbour is a friend
//             else if(neighbourStone == m_currentPlayerColor)
//             {
//                 unsigned root = findRoot(neighbourIndex);

//                 //validation to avoid adding one chain twice 
//                 bool visited = false;
//                 for(int i = 0; i < friendlyCount; i++)
//                     if(friendlyRoots[i] == root) 
//                     {
//                         visited = true;
//                         break;
//                     }

//                 //mark neighbour as a part of a friendly group
//                 //only if he's not in group with other neighbours
//                 if(!visited)
//                 {
//                     friendlyRoots[friendlyCount++] = root;
//                     if(m_libertyArray[root].libertyCount() > 1)
//                         hasFriendWithSpareLiberty = true;
//                 }
//             }
//             //neighbour is an enemy
//             else 
//             {
//                 unsigned root = findRoot(neighbourIndex);

//                 //same logic as with friendly groups
//                 //check if placing a stone will take out a group...
//                 if(m_libertyArray[root].libertyCount() == 1)
//                 {
//                     bool visited = false;
//                     for(int i = 0; i < capturedCount; i++)
//                         if(capturedEnemyRoots[i] == root)
//                         {
//                             visited = true;
//                             break;
//                         }
                    
//                     if(!visited){
//                         capturedEnemyRoots[capturedCount++] = root;
//                         totalCapturedStones += m_sizeArray[root];
//                     }
//                 }
//                 //if not then add it to the corresponding array
//                 else
//                 {
//                     bool visited = false;
//                     for(int i = 0; i < survivingCount; i++)
//                         if(survivingEnemyRoots[i] == root)
//                         {
//                             visited = true;
//                             break;
//                         }
//                     if(!visited)
//                         survivingEnemyRoots[survivingCount++] = root;
//                 }
//             }
//         }

//         //VALIDATION
//         //suicide check
//         if(emptyCount == 0 && capturedCount == 0 && !hasFriendWithSpareLiberty)
//             return false;

//         //simple ko check
//         if(emptyCount == 0 && totalCapturedStones == 1 && friendlyCount == 0)
//         {
//             unsigned singleCapturedStoneIndex = capturedEnemyRoots[0];

//             //we make a hypothetical move with hash
//             //in practice we remove enemy stone and add ours to the hash
//             uint64_t hypotheticalHash = (m_currentHash 
//                 ^ zobristHashTable[sourceIndex][static_cast<int>(m_currentPlayerColor)] 
//                 ^ zobristHashTable[singleCapturedStoneIndex][static_cast<int>(enemyStoneColor)]);

//             //if our newly calculated hash i equal to the previous hash
//             //we've got ourselfs a ko -> return false
//             if(hypotheticalHash == m_previousHash)
//                 return false;
//         }

//         //MOVE COMMIT

//         //update hashes first
//         m_previousHash = m_currentHash;
//         m_currentHash ^= zobristHashTable[sourceIndex][static_cast<int>(m_currentPlayerColor)];

//         //update logic arrays to note placing a stone
//         m_board[sourceIndex].stone = m_currentPlayerColor;
//         m_rootArray[sourceIndex] = sourceIndex;
//         m_circularRingArray[sourceIndex] = sourceIndex;
//         m_sizeArray[sourceIndex]++;

//         unsigned sourceRoot = sourceIndex;
//         //add a liberty to the root for each empty field
//         for(size_t i = 0; i < emptyCount; i++)
//             m_libertyArray[sourceRoot].setLiberty(emptyNeighbours[i]);

//         //merge with each independent friendly group
//         for(size_t i = 0; i < friendlyCount; i++)
//         {
//             unsigned friendRoot = friendlyRoots[i];
//             m_libertyArray[friendRoot].clearLiberty(sourceIndex);
//             //unionChains returns winning root
//             sourceRoot = unionChains(sourceRoot, friendRoot);
//         }

//         //clear current index from surving enemies liberties
//         for(size_t i = 0; i < survivingCount; i++)
//             m_libertyArray[survivingEnemyRoots[i]].clearLiberty(sourceIndex);

//         //capture logic
//         for(size_t i = 0; i < capturedCount; i++)
//         {
//             unsigned deadRoot = capturedEnemyRoots[i];

//             //reset deadRoot's size and clear its liberty at sourceIndex
//             m_sizeArray[deadRoot] = 0;
//             m_libertyArray[deadRoot].clearLiberty(sourceIndex);

//             unsigned currentIndex = deadRoot;
//             do{
//                 unsigned nextIndex = m_circularRingArray[currentIndex];

//                 //removing stone from the hash
//                 m_currentHash ^= zobristHashTable[currentIndex][static_cast<int>(enemyStoneColor)];

//                 //remove stone from logic board and zero both
//                 //the root he's point at and pointer to the next stone in the chain
//                 //note: by pointer I mean the index of the next stone, not cpp pointer
//                 m_board[currentIndex].stone = Stone::None;
//                 m_rootArray[currentIndex] = 0;
//                 m_circularRingArray[currentIndex] = 0;

//                 //calculate indexes of orthogonal neighbours
//                 const std::array<unsigned,4> capturedStoneNeighbours = { 
//                     currentIndex-m_boardSize, 
//                     currentIndex+m_boardSize, 
//                     currentIndex+1, 
//                     currentIndex-1
//                 };

//                 //add liberty to captured stone's enemy root at its index
//                 for(const int neighbour : capturedStoneNeighbours)
//                     if(m_board[neighbour].stone == m_currentPlayerColor)
//                         m_libertyArray[findRoot(neighbour)].setLiberty(currentIndex);
                
//                 currentIndex = nextIndex;
//                 //stop after making a full circle
//             } while(currentIndex != deadRoot);
//         }
//         m_lastPlayedIndex = sourceIndex;
//         changePlayer();
//         return true;
//     }

//     // template bool Board::tryPlacingStone<MoveContext::Player>(const int sourceIndex);
//     // template bool Board::tryPlacingStone<MoveContext::Simulation>(const int sourceIndex);

//     //passed index will never be wall, so no check
//     void Board::placeStone(int index)
//     {
//         if(!tryPlacingStone(index))
//         {
//             std::cerr << "error while placing a stone at index: " << index << '\n';
//             return;
//         }
//         // changePlayer();
//     }
    
//     //UnionFind helper methods
//     /**
//      * I am going to use path-halving instead of recursive or full-flatening
//      * - recursive version with TCO would end up using at least 2 whiles anyway
//      * - full flattening needs 2 while loops
//      * - path-halving works as full-flatening for trees with depth <= 3,
//      * so basically almost all cases in go -> mega big win
//      */
//     int Board::findRoot(int child)
//     {
//         //path halving
//         while(m_rootArray[child] != child)
//         {
//             m_rootArray[child] = m_rootArray[m_rootArray[child]]; //replace parent with grandparent
//             child = m_rootArray[child]; //replace child with its parent-turned-granparent
//         }
//         return child;
//     }


//     //union by size
//     //parentA is always < then parentB in later logic thanks to the swap
//     int Board::unionChains(int parentA, int parentB)
//     { 
//         //'swap' instead of 'else' allows me to save clock cycles 
//         //probably meaningless but makes me feel cool
//         //for parents that is
//         if(m_sizeArray[parentA] > m_sizeArray[parentB])
//             std::swap(parentA,parentB);
        
//         m_rootArray[parentA] = parentB;

//         //path compression optimalization
//         int currentIndex = m_circularRingArray[parentA];
//         do{
//             m_rootArray[currentIndex] = parentB;
//             currentIndex = m_circularRingArray[currentIndex];
//         } while(currentIndex != parentA);

//         //liberty merge
//         m_libertyArray[parentB].mergeWith(m_libertyArray[parentA]);

//         //swapping the roots connects two separate chains
//         std::swap(m_circularRingArray[parentA], m_circularRingArray[parentB]);
//         m_sizeArray[parentB] += m_sizeArray[parentA];
//         m_sizeArray[parentA] = 0;    

//         return parentB;
//     }


//     void Board::changePlayer()
//     {
//         m_currentPlayerColor = (m_currentPlayerColor == Stone::Black) ? Stone::White : Stone::Black;
//     }
    
//     /**
//      * Note:
//      *  For an empty field to be a true eye, it needs to satisify those conditions:
//      *      - all orthogonal neithbours are friends
//      *      - 
//      */
//     bool Board::isTrueEye(const unsigned index) const
//     {
//         //unsigned neighbourCount = 0;
//         unsigned badFieldCount = 0;
//         bool hasWall = false;

//         const std::array<unsigned,4> orthogonalNeighbours = { 
//             index-m_boardSize, 
//             index+m_boardSize, 
//             index+1, 
//             index-1
//         };

//         const std::array<unsigned,4> diagonalNeighbours = {
//             index-m_boardSize-1,
//             index-m_boardSize+1,
//             index+m_boardSize-1,
//             index+m_boardSize+1
//         };

//         for(const unsigned neighbour : orthogonalNeighbours)
//         {
//             if(m_board[neighbour].stone == Stone::Wall)
//                 hasWall = true;
//             else if(m_board[neighbour].stone != m_currentPlayerColor)
//                 return false;
//         }

//         Stone enemyStoneColor = m_currentPlayerColor == Stone::White ? Stone::Black : Stone::White;
//         unsigned maxBadFields = hasWall ? 0 : 1;

//         for(const unsigned neighbour : diagonalNeighbours)
//             if(m_board[neighbour].stone == enemyStoneColor)
//                 if(++badFieldCount > maxBadFields)
//                     return false;

//         return true;
//     }

//     TEST_CASE("Spotting true eye")
//     {
//         Board test_board(19);
        
//         SUBCASE("true eye (black stones, middle)")
//         {
//             test_board.tryPlacingStone(109);
//             test_board.tryPlacingStone(110);
//             test_board.tryPlacingStone(111);
//             test_board.tryPlacingStone(130);
//             test_board.tryPlacingStone(132);
//             test_board.tryPlacingStone(152);
//             test_board.tryPlacingStone(153);
//             test_board.printBoardState(0);

//             SUBCASE("for black")
//             {
//                 // if(test_board.getCurrentPlayer() != Stone::Black)
//                 //     test_board.changePlayer();
//                 CHECK(test_board.isTrueEye(131) == 1);
//             }

//             SUBCASE("for white")
//             {
//                 // if(test_board.getCurrentPlayer() != Stone::White)
//                 //     test_board.changePlayer();
//                 CHECK(test_board.isTrueEye(131) == 0);
//             }
//         }

//         SUBCASE("false eye (black stones, surounded by orthogonals)")
//         {
//             test_board.tryPlacingStone(110);
//             test_board.tryPlacingStone(130);
//             test_board.tryPlacingStone(132);
//             test_board.tryPlacingStone(152);
//             test_board.printBoardState(0);


//             SUBCASE("for black")
//             {
//                 // if(test_board.getCurrentPlayer() != Stone::Black)
//                 //     test_board.changePlayer();
//                 CHECK(test_board.isTrueEye(131) == 0);
//             }
    
//             SUBCASE("for white")
//             {
//                 // if(test_board.getCurrentPlayer() != Stone::White)
//                 //     test_board.changePlayer();
//                 CHECK(test_board.isTrueEye(131) == 0);
//             }
//         }
//     }


//     /**
//      * Note on 'thread_local'
//      *    - thread local functions identically to a static variable inside a function, 
//      *      but the scope is limited to a current thread and not the function itself.
//      */
//     bool Board::tryRandomFastMove()
//     {
//         //pcg initialized with random_device as seed
//         //note to self: in modern cpp {} initialization is prefer to = or () in most cases
//         thread_local pcg32_fast rng { pcg_extras::seed_seq_from<std::random_device>{} };

//         //check atari relfex only if there was no pass
//         //this check sucks ass, to be changed
//         //note change wording
//         if(m_lastPlayedIndex != 0 && !m_board[m_lastPlayedIndex].isEmpty())
//         {
//             //chech if there's a chain with only 1 liberty
//             //bordering last placed enemy stone
//             bool friendInDanger = false;
//             //check if we can save chain in danger
//             bool saveOrCapture = false;
//             unsigned lastLiberty = 0;
//             unsigned endangaredRoot = 0;
    
//             Stone enemyStoneColor = m_currentPlayerColor == Stone::White ? Stone::Black : Stone::White;
    
//             const std::array<unsigned,4> orthogonalNeighbours = { 
//                 m_lastPlayedIndex-m_boardSize, 
//                 m_lastPlayedIndex+m_boardSize, 
//                 m_lastPlayedIndex+1, 
//                 m_lastPlayedIndex-1
//             };
    
//             //scan neighbours of last placed enemy stone
//             for(const unsigned neighbour : orthogonalNeighbours)
//             {
//                 if(m_board[neighbour].stone == m_currentPlayerColor)
//                 {
//                     unsigned neighbourRoot = findRoot(neighbour);
//                     //if chains has only one liberty - its in danger, mark flag and break the loop
//                     if(m_libertyArray[neighbourRoot].libertyCount() == 1)
//                     {
//                         friendInDanger = true;
//                         lastLiberty = m_libertyArray[neighbourRoot].atariBitLocation();
//                         endangaredRoot = neighbourRoot;
//                         break;
//                     }
//                 }
//             }

//             if(isTrueEye(lastLiberty))
//                 return false;
    
//             if(friendInDanger)
//             {
//                 //neighbours of chain's last liberty
//                 const std::array<unsigned,4> orthogonalNeighbours = { 
//                     lastLiberty-m_boardSize, 
//                     lastLiberty+m_boardSize, 
//                     lastLiberty+1, 
//                     lastLiberty-1
//                 };
    
//                 //number of potential liberties that a move here will yeld
//                 unsigned potentialLiberties = 0;
    

//                 //small array to remember seen chains,
//                 //mainly to avoid adding liberties twice
//                 //if we see two or more stones of one chain
//                 std::array<unsigned,4> seenIndependentChains;      unsigned seenCount = 0;
//                 for(const unsigned neighbour : orthogonalNeighbours)
//                 {
//                     //if neighbour field is empty, we add a liberty
//                     if(m_board[neighbour].stone == Stone::None)
//                         potentialLiberties++;
//                     //if we find a friend...
//                     else if(m_board[neighbour].stone == m_currentPlayerColor)
//                     {
//                         unsigned neighbourRoot = findRoot(neighbour);

//                         bool visited = false;
//                         //... first check if we haven't seen his root ...
//                         for(size_t i = 0; i < seenCount; i++)
//                         {
//                             if(neighbourRoot == findRoot(seenIndependentChains[i]))
//                             {
//                                 visited = true;
//                                 break;
//                             }
//                         }

//                         //... and add its liberties (minus 1 to account for our new stone)
//                         // to the pontential liberties
//                         if(!visited)
//                         {
//                             seenIndependentChains[seenCount++] = neighbourRoot;
//                             potentialLiberties += m_libertyArray[neighbourRoot].libertyCount() - 1;
//                         }
//                     }
                    
//                     /**
//                      * we have to look for captured groups that are adjacent
//                      * to our chain that's in danger NOT any captured group
//                      */
//                     //if we find an enemy...
//                     else if(m_board[neighbour].stone == enemyStoneColor)
//                     {
//                         unsigned enemyRoot = findRoot(neighbour);

//                         //find any root that has only one liberty left
//                         //and thus playing on this liberty would result in its capture
//                         if((m_libertyArray[enemyRoot].libertyCount() - 1) == 0)
//                         {
//                             saveOrCapture = true;
//                             break;
//                             /**
//                              * code below was unnecessarly taxing of cycles
//                              * benefits it provided were outweighted by its computional toll
//                              */
//                             // unsigned currentIndex = enemyRoot;
//                             // unsigned nextIndex = 0;
//                             // //iterate through every stone in enemy chain
//                             // do{
//                             //     nextIndex = m_circularRingArray[currentIndex];
//                             //     const std::array<unsigned,4> currentNeighbours = { 
//                             //         currentIndex-m_boardSize, 
//                             //         currentIndex+m_boardSize, 
//                             //         currentIndex+1, 
//                             //         currentIndex-1
//                             //     };

//                             //     //scan orthogonal neighbours of each stone
//                             //     for(const unsigned dir : currentNeighbours)
//                             //         //if neighbour's color the same as our endangared chain
//                             //         //and have the same root -> this stone belongs to the
//                             //         //endangared chain. set flag and early break from the while loop
//                             //         if(m_board[dir].stone == m_currentPlayerColor && (findRoot(dir) == endangaredRoot))
//                             //         {
//                             //             saveOrCapture = true;
//                             //             break;
//                             //         }
                                
//                             //     currentIndex = nextIndex;
//                             // //run untill we've interated through all the stones
//                             // //or found out that the enemy borders our endangered chain
//                             // }while(currentIndex != enemyRoot && !saveOrCapture);

//                             // //set the flag if enemy borders an endangared chain
//                             // //and early break from the for loop
//                             // if(saveOrCapture)
//                             //     break;
//                         }
//                     }
//                 }
//                 if(potentialLiberties >= 2)
//                     saveOrCapture = true;
//             }
    
//             //if placing stone on lastLiberty lets us save a chain
//             //skip randomizer and place it there
//             if(saveOrCapture && tryPlacingStone(lastLiberty))
//                 return true;
//         }

//         //modified range to exclude upper and lower wall
//         std::uniform_int_distribution<unsigned> range(m_boardSize, (m_boardSize*m_boardSize) - m_boardSize);
//         unsigned index = range(rng);
//         unsigned start = index;

//         //try placing stone at random index
//         //if illegal, move to the field to your right
//         do{
//             if(m_board[index].isEmpty() && !isTrueEye(index) && tryPlacingStone(index))
//                 return true;
//             index = (index + 1) % (m_boardSize*m_boardSize);
//         } while(index != start);

//         //return false if no more stone can be placed
//         return false;
//     }






    
//     /**
//      * todo
//      *      wrzucic gdzies indziej niz board.cc
//      */
//     void Board::printBoardState(bool verbose) const
//     {
//         int spaceCounter = 0;
//         int indexCntr = 0;
//         for(const auto& i : m_board)
//         {
//             if(indexCntr > m_boardSize*m_boardSize-1)
//                 break;
//             if (i.isWall())
//                 std::cout << "*" << " ";
//             else if (i.isEmpty())
//                 std::cout << "-" << " ";
//             else if (i.stone == Stone::Black)
//                 std::cout << "B" << " ";
//             else
//                 std::cout << "W" << " ";

//             spaceCounter = (spaceCounter + 1) % (m_boardSize);
//             if (spaceCounter == 0)
//                 std::cout << std::endl;
//             indexCntr++;
//         }
//         std::cout << std::endl;
//         if(verbose)
//             printStats();
//     }

//     void Board::printDataArray(const auto& array) const
//     {
//         int cntr = 0;
//         for(const int i : array)
//         {
//             if(cntr == 21){
//                 cntr = 0;
//                 std::cout << '\n';
//             }
//             cntr++;
//             std::cout << i << " ";
//         }
//         std::cout << '\n';
//     }


//     void Board::printStats() const
//     {
//         std::cout << "parent array:\n";
//         printDataArray(m_rootArray);
//         std::cout << "size array:\n";
//         printDataArray(m_sizeArray);
//         std::cout << "ring array:\n";
//         printDataArray(m_circularRingArray);
//         std::cout << "empty field array:\n";
// }



//     //Depreciated
//     // std::vector<Intersection> Board::getBoardState() const
//     // {
//     //     return m_boardState;
//     // }
//     //Logic will never be handled by cords (I hope)
//     // Stone Board::getStone(Coordinate coordinates) const
//     // {
//     //     int index = this->convertCoordinatesToIndex(coordinates);
//     //     return m_board[index].stone;
//     // }
    
//     /**
//      * Floodfill
//      * will be used later, during initial points calculations
//      */
//     // Group Board::floodFill(Coordinate startCoordinates, Stone groupColor) const
//     // {
//     //     //nie potrzebne
//     //     //int boardSize = this->getBoardSize();
    
//     //     /**
//     //      * todo:
//     //      *      zastapic liberties int-em? 
//     //      *      done
//     //      */
//     //     std::vector<bool> visited(m_boardSize*m_boardSize, false);
//     //     std::vector<Coordinate> group;
//     //     //std::set<Coordinate> liberties;
//     //     int libertiesCount = 0;
//     //     std::queue<Coordinate> queue;
    
//     //     int startIndex = convertCoordinatesToIndex(startCoordinates);
//     //     visited[startIndex] = true;
//     //     queue.push(startCoordinates);
//     //     group.push_back(startCoordinates);
        
//     //     while(!queue.empty())
//     //     {
//     //         Coordinate currentStoneCoordinates = queue.front();
//     //         queue.pop();
    
    
//     //         for(const auto& direction : DIRECTIONS)
//     //         {
//     //             Coordinate neighbourCoordinates = {currentStoneCoordinates.x + direction.x, currentStoneCoordinates.y + direction.y};
    
//     //             //jezeli sciana, pomin
//     //             if(!isLegal(neighbourCoordinates))
//     //                 continue;
    
//     //             Stone neighbourColor = getStone(neighbourCoordinates);
//     //             int index = convertCoordinatesToIndex(neighbourCoordinates);
    
//     //             if(neighbourColor == groupColor && !visited[index])
//     //             {
//     //                 visited[index] = true;
//     //                 group.push_back(neighbourCoordinates);
//     //                 queue.push(neighbourCoordinates);
//     //             }
//     //             else if(neighbourColor == Stone::None)
//     //             {
//     //                 //liberties.insert(neighbourCoordinates);
//     //                 libertiesCount++;
//     //             }
//     //         }
//     //     }
//     //     //return {(int)liberties.size(), stones};
//     //     return {libertiesCount, group};
//     // }
//     //Logic will never be handled by cords (I hope)
//     // void Board::setStone(Coordinate coordinates, Stone color)
//     // {
//     //     int index = this->convertCoordinatesToIndex(coordinates);
//     //     m_board[index].stone = color;
//     // }
    
//     // void Board::setPreviousBoardState(std::vector<Intersection> boardState)
//     // {
//     //     m_previousBoardState = boardState;
//     // }
    
//     // std::vector<Intersection> Board::getPreviousBoardState() const
//     // {
//     //     return m_previousBoardState;
//     // }
//     // Depreciated
//     // void Board::setBoardState(const std::vector<Intersection>& newBoardState)
//     // {
//     //     m_boardState = newBoardState;
//     // }
// }
