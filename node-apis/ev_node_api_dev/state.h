#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "structures_ev.h"
#include "energy_management.h"
using namespace std;

class StateEv
{

public:

    EnergyManagement energyManagement;
	vector<int> borders;



    StateEv(vector<int> stateBorders,vector<int> energyBlocks):
    borders(std::move(stateBorders)),energyManagement(std::move(energyBlocks)) {}




};








