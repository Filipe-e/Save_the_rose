#ifndef GUILD_MANAGER_HPP
#define GUILD_MANAGER_HPP

#include <iostream>
#include <string>
#include <vector>
#include <ctime>

#include "./player/classes_player.hpp"

using namespace std;

vector<Player*> partyGenarator();
void printPlayers (vector<Player*> players);
void teamManeger (vector<Player*> &party);
void partyAssembler (vector<Player*> &party);

#endif 