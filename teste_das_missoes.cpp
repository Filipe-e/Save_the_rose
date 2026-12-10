#include "./player/classes_player.hpp"
#include "./player/itens.hpp"
#include <iostream>
#include "./funcoes_save/save_party.hpp"
#include "./funcoes_save/load_party.hpp"
#include "./guild_manager.hpp"

using namespace std;

int main(){
    vector<Player*> players;
    team party;
    party.player = true;
    party.teammate1 = false;
    party.teammate2 = false; 
    
    players.push_back(playerCreator());
    equipamentGiver(*players.at(0));

    party = mission1(*players.at(0));

    return 0;
}