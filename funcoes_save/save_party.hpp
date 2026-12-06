#ifndef SAVE_PARTY_HPP
#define SAVE_PARTY_HPP

//includes padrão
#include <iostream>
#include <fstream>
#include <vector>

//nossos includes
#include "../player/classes_player.hpp"
#include "../player/itens.hpp"

using namespace std;

//funções
void savePlayer(Player &player);
void savePlayerInventory(Player &player);

#endif