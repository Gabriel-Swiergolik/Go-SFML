#pragma once

// #include <bitset>
// #include <iostream>
#include <array>
#include <bit>
#include <cstdint>
#include "Common.h"


namespace Go 
{
    /**
     * Defined here to guarantee its inlined.
     * During monte carlo these function will be called in thousands,
     * so I opted to make then inline, as to avoid the overhead caused
     * by excessive calls
     */
    /**
     * no use of std::bitset, as we need to lookup the position of the last liberty when in atari.
     * We can do it manually by using countr_zero from <bit>, with std::bitset we'd have to use for loop -> much slower
     * this trailing zeros count neatly tells us the exact bit position of the last liberty - very handy!
     * 
     * L -> libertyIndex
     * 
     * Setting liberty:
     * 1. row provided by caller
     * 2. find column -> int col = ceil(L/64)
     * 3. set correct bit:
     *  - create a bit mask at liberty index -> int bitMask = 1 << (L % 64)
     *  - set the bit at libertyArray        -> col | bitMask
     * 
     * 
     * 
     * This struct has a size of 56 Bytes
     */
    struct LibertyBitset{
        static constexpr uint16_t bitsPerWord = sizeof(uint64_t) * 8;
        static constexpr uint16_t bitsetSize = (MAX_BOARD_SIZE * MAX_BOARD_SIZE + bitsPerWord - 1) / bitsPerWord;
        std::array<uint64_t, bitsetSize> bitset{};
    
        void setLiberty(uint16_t libertyBitLocation){
            uint16_t column = libertyBitLocation / bitsPerWord; //floor insteal of ceil i guess
            //if not for uint64 cast next to 1 it is interpeted as int and breaks up everything (32 vs 64 bits)
            uint64_t bitMask = uint64_t{1} << (libertyBitLocation % bitsPerWord);
            bitset[column] |= bitMask;
        }
    
        void clearLiberty(uint16_t libertyBitLocation){
            uint16_t column = libertyBitLocation / bitsPerWord;
            uint64_t bitMask = uint64_t{1} << (libertyBitLocation % bitsPerWord);
            //all bits set to 1 execpt for the bit to be reseted
            bitMask = ~bitMask;
            bitset[column] &= bitMask;
        }

        //argument get AND'ed with the source
        void sumLibertiesWith(LibertyBitset& otherLibertyBitset)
        {
            for(uint16_t i = 0; i < bitset.size(); i++)
                bitset[i] |= otherLibertyBitset.bitset[i];
            
        }
    
        //argument is getting absorbed and zeroed
        void mergeWith(LibertyBitset& otherLibertyBitset){
            for(uint16_t i = 0; i < bitset.size(); i++){
                bitset[i] |= otherLibertyBitset.bitset[i];
                otherLibertyBitset.bitset[i] ^= otherLibertyBitset.bitset[i];
            }   
        }
    
        //no discards spits out a warning if returning value is ignored
        [[nodiscard("LibertyCount ignored")]]
        uint16_t libertyCount(){ 
            uint16_t libertyCount = 0;
            for(const uint64_t bitSection : bitset)
                libertyCount += std::popcount(bitSection);
            return libertyCount;
        }
    
        [[nodiscard("AtariBitLocation igored")]]
        uint16_t atariBitLocation(){
            uint16_t libertyBitLocation = 0;
    
            for(uint16_t i = 0; i < bitset.size(); i++){
                if(bitset[i] == 0)
                    libertyBitLocation += bitsPerWord;
                else{
                    libertyBitLocation += std::countr_zero(bitset[i]);
                    break;
                }
            }
    
            return libertyBitLocation;
        }
    
        //debug function, to be yeeted out of here, needs not be inlined
        // void printBits(int boardSize = 21){
        //     unsigned long filler = 0;
        //     for(const long unsigned word : bitset)
        //     {
        //         auto bits = std::bitset<sizeof(word)*8>(word);
        //         for(auto bit : bits)
        //         std::cout << std::bitset<sizeof(word)*8>(word) << '\n';
        //         // for (int i = 0; i < 64; i++) 
        //         // {
        //         //     if (word & (1ul << i)) 
        //         //     {
        //         //         std::cout << i+filler << " ";
        //         //     }
        //         // }
        //         // filler+=64;
        //     std::cout << '\n';
        //     }
        // }
    };

}