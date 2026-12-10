#ifndef LOAD_PARTY_HPP
#define LOAD_PARTY_HPP

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "../player/classes_player.hpp"

using namespace std;

Player* loadPlayer(string partyMember);
//vector<Itens*>* loadPlayerInventory(string partyMember);
Equipment* loadWeapon(string currentWeapon, string partyMember);
Armor* loadArmor(string partyMember);
int loadMission();

#endif 