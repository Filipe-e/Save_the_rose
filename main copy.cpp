#include "./player/classes_player.hpp"
#include "./player/itens.hpp"
#include <iostream>
#include "./funcoes_save/save_party.hpp"

using namespace std;

int main(){
    vector<Player*> players; 
    vector<Itens*> itens;

    itens.push_back(new Bow("Bow", 15, 5, 10, 2, 50, 20));
    itens.push_back(new Crossbow("Crossbow", 222, 222, 222, 222, 222, 222));
    itens.push_back(new LongSword("Long Sword", 222, 222, 222, 222, 222));

    Archer archer("legolas", 222, 2, 52, 2, 555, new Bow("Bow", 15, 5, 10, 2, 50, 20), new Crossbow("Crossbow", 222, 222, 222, 222, 222, 222), new Armor("Leather Armor", 20, 5), &itens);
    players.push_back(&archer);

    cout << "Primary Weapon ID: " << archer.getPrimaryWeapon()->getId() << endl;

    savePlayer(*players.at(0), "player");
    savePlayerInventory(*players.at(0), "player");
    saveWeapon(players.at(0)->getPrimaryWeapon(), "primary_weapon", "player");
    saveWeapon(players.at(0)->getSecondaryWeapon(), "secondary_weapon", "player");
    saveArmor(players.at(0)->getArmor(), "player");




    
    return 0;
}