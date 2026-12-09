#ifndef GUILD_MANAGER_HPP
#define GUILD_MANAGER_HPP

#include <iostream>
#include <string>
#include <vector>

#include "./player/classes_player.hpp"

using namespace std;

vector<Player*> partyGenarator();
void teamManeger (vector<Player*> party, vector<Player*> choices);

#endif 