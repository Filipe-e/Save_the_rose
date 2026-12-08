#include "./player/classes_player.hpp"
#include "./player/itens.hpp"
#include <iostream>
#include "./funcoes_save/save_party.hpp"

using namespace std;

int main(){
    vector<Player*> players; 

    Archer archer("legolas", 100, 10, 5, 2, 100, new Bow("Bow", 15, 5, 10, 2, 50, 20), new Crossbow("Crossbow", 20, 10, 15, 3, 60, 15), new Armor("Leather Armor", 20, 5), nullptr);
    players.push_back(&archer);

    cout << "Primary Weapon ID: " << archer.getPrimaryWeapon()->getId() << endl;

    //savePlayer(*players.at(0), "player");
    //savePlayerInventory(*players.at(0), "player");
    //saveWeapon(players.at(0)->getPrimaryWeapon(), "primary_weapon", "player");
    //saveWeapon(players.at(0)->getSecondaryWeapon(), "secondary_weapon", "player");
    //saveArmor(players.at(0)->getArmor(), "player");

    savePlayer(archer, "player");
    savePlayerInventory(archer, "player");
    saveWeapon(archer.getPrimaryWeapon(), "primary_weapon", "player");
    saveWeapon(archer.getSecondaryWeapon(), "secondary_weapon", "player");
    saveArmor(archer.getArmor(), "player");

    return 0;
}