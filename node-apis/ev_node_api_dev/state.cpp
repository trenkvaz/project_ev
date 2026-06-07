#pragma once
#include "state.h"
#include "structures_ev.h"
#include <random>
#include <array>

static uint32_t getRandom(int start,int end) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<int> dist(start, end);
    return dist(gen);
}


