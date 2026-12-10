#ifndef GUILD_MANAGER_HPP
#define GUILD_MANAGER_HPP

#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <thread>   // Para controlar a thread atual
#include <chrono>   // Para definir o tempo (segundos, milissegundos)
#include <stdlib.h>

#include "../screens/screensScenes.hpp"
#include "../screens/screensWeapons.hpp"
#include "../player/classes_player.hpp"

using namespace std;

struct team
{
    bool player;
    bool teammate1;
    bool teammate2;
};

Player* playerCreator(void);
void equipamentGiver(Player &player);
vector<Player*> partyGenarator();
void printPlayers (vector<Player*> players);
void printEquipament (vector<Equipment*> equipamentos);
void teamManeger (vector<Player*> &party);
void partyAssembler (vector<Player*> &party);
team mission1(Player& player);
team mission2(vector<Player*>& players);
team mission3(vector<Player*>& players);
void wait(int milisecond);
void clear_screen();
#endif 