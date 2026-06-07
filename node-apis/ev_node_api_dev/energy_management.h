//
// Created by Duduka on 31.05.2026.
//
#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "structures_ev.h"
#include <unordered_map>
using namespace std;
#ifndef PROJECT_EV_ENERGY_MANAGEMENT_H
#define PROJECT_EV_ENERGY_MANAGEMENT_H

#endif //PROJECT_EV_ENERGY_MANAGEMENT_H



class EnergyManagement
{

public:
    static constexpr size_t BLOCK_SIZE = 8;
    unordered_map<uint64_t, int> gridMap;
    //один блок: тип, х, у - (верх левый), width, height , количество ѕ, периодичность обновлени€,  счетчик обновлени€
    // переодичность константа пример 50 счетчик обновлени€ в начале 50  если они равны происходит обновление и счетчки сбрасываетс€ в 0
    // если не равны счетчки +1
    vector<int> blocks;
    //size_t t = blocks.size() / BLOCK_SIZE;


    explicit EnergyManagement(vector<int> blocks1): blocks(std::move(blocks1)) {
        initGridMap();
        refreshGridMap();
    }


    inline static uint64_t makeKey(int32_t x, int32_t y) {
        return (static_cast<uint64_t>(static_cast<uint32_t>(x)) << 32) | static_cast<uint32_t>(y);
    }

    int& getSetElementBlocks(size_t blockIndex, size_t elementIndex) {
        return blocks[blockIndex * BLOCK_SIZE + elementIndex];
    }

    void initGridMap(){
        size_t totalPointsForAllSquares = 0;
        for(size_t i = 0; i<getBlocksCount(); i++){
            size_t width = getSetElementBlocks(i,3);
            size_t height = getSetElementBlocks(i,4);
            totalPointsForAllSquares += (width * height);
        }
        gridMap.reserve(totalPointsForAllSquares);
    }


    void refreshGridMap(){
       for(size_t i = 0; i<getBlocksCount(); i++){
           int x1 = getSetElementBlocks(i,1);
           int y1 = getSetElementBlocks(i,2);
           size_t width = getSetElementBlocks(i,3);
           size_t height= getSetElementBlocks(i,4);
           int energy = getSetElementBlocks(i,5);
           int period = getSetElementBlocks(i,6);
           int count = getSetElementBlocks(i,7);
           size_t endY = y1 + height;
           size_t endX = x1 + width;
           if(count==period){
               for (int y = y1; y <endY; ++y) {
                   for (int x = x1; x <endX; ++x) {
                       gridMap[makeKey(x, y)] = energy;
                   }
               }
               getSetElementBlocks(i,7) = 0;
           } else { ++getSetElementBlocks(i, 7); }
       }
    }

    int getEnergy(int x, int y){
        return gridMap[makeKey(x, y)];
    }


    size_t getBlocksCount() const {
        return blocks.size() / BLOCK_SIZE;
    }
};
