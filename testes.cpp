#include "./player/classes_player.hpp"
#include "./player/itens.hpp"
#include <iostream>
#include "./funcoes_save/save_party.hpp"
#include "./funcoes_save/load_party.hpp"
#include "./guild_manager.hpp"

using namespace std;

int main(){
    vector<Player*> players;
    //vector<Itens*> *itens;

    players.push_back(loadPlayer("player"));
    //itens = loadPlayerInventory("player");
    players[0]->equipPrimaryWeapon(loadWeapon("primary_weapon", "player"));
    players[0]->equipSecondaryWeapon(loadWeapon("secondary_weapon", "player"));
    players[0]->equipArmor(loadArmor("player"));

    //cout << "tamanho do inventário: " << itens->size() << endl;

    partyAssembler(players);
    cout << endl << "atual party" << endl << endl; 
    printPlayers(players);

    teamManeger(players);
    cout << endl << "nova party" << endl << endl;
    printPlayers(players);

    return 0;
}