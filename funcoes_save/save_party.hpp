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
void savePlayer(Player &player, string partyMember);
//void savePlayerInventory(Player &player, string partyMember);
void saveWeapon(Equipment *weapon, string currentWeapon, string partyMember);
void saveArmor(Armor *armor, string partyMember);
void saveMission(int milestone);

#endif