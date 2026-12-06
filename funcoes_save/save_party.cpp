#include "save_party.hpp"

void savePlayer(Player &player)
{
    FILE *file = fopen("player.txt", "w");

    if (file == NULL) {
        cout << "Erro ao abrir o arquivo de salvamento!" << endl;
        return;
    }

    fprintf(file, "%s\n", player.getName().c_str());
    fprintf(file, "%lf\n", player.getLife());
    fprintf(file, "%lf\n", player.getBaseDamage());
    fprintf(file, "%lf\n", player.getResistance());
    fprintf(file, "%i\n", player.getWeight());
    fprintf(file, "%i\n", player.getCoins());

    fclose(file);
}

void savePlayerInventory(Player &player)
{
    FILE *file = fopen("inventory.txt", "w");

    if (file == NULL) {
        cout << "Erro ao abrir o arquivo de salvamento!" << endl;
        return;
    }

    //salva primary weapon
    Equipment* primaryWeapon = player.getPrimaryWeapon();
    if (primaryWeapon != nullptr) {
        fprintf(file, "%s\n", primaryWeapon->getName().c_str());
        fprintf(file, "%lf\n", primaryWeapon->getResistance());
        fprintf(file, "%lf\n", primaryWeapon->getWeight());
        fprintf(file, "%lf\n", primaryWeapon->getRange());
        fprintf(file, "%lf\n", primaryWeapon->getExdamage());
        fprintf(file, "%lf\n", primaryWeapon->getExdefense());
        if(LongRange *longweapon = dynamic_cast<LongRange*>(primaryWeapon)) {
            fprintf(file, "%d\n", longweapon->getCargo());
        } else {
            fprintf(file, "0\n");
        }
    } else {
        fprintf(file, "null\n");
    }

    //salva secondary weapon
    Equipment* secondaryWeapon = player.getSecondaryWeapon();
    if (secondaryWeapon != nullptr) {
        fprintf(file, "%s\n", secondaryWeapon->getName().c_str());
        fprintf(file, "%lf\n", secondaryWeapon->getResistance());
        fprintf(file, "%lf\n", secondaryWeapon->getWeight());
        fprintf(file, "%lf\n", secondaryWeapon->getRange());
        fprintf(file, "%lf\n", secondaryWeapon->getExdamage());
        fprintf(file, "%lf\n", secondaryWeapon->getExdefense());
        if(LongRange *longweapon = dynamic_cast<LongRange*>(secondaryWeapon)) {
            fprintf(file, "%d\n", longweapon->getCargo());
        } else {
            fprintf(file, "0\n");
        }
    } else {
        fprintf(file, "null\n");
    }

    //salva armor
    Armor* armor = player.getArmor();
    if (armor != nullptr) {
        fprintf(file, "%s\n", armor->getName().c_str());
        fprintf(file, "%lf\n", armor->getResistance());
        fprintf(file, "%lf\n", armor->getWeight());
        fprintf(file, "%lf\n", armor->getDefenseResistense());
    } else {
        fprintf(file, "null\n");
    }
       
    //salva itens
    vector<Itens>* itens = player.getItens();
    if (itens != nullptr) {
        fprintf(file, "%d\n", itens->size());
        for (size_t i = 0; i < itens->size(); ++i) {
            fprintf(file, "%s\n", itens->at(i).getName().c_str());
            fprintf(file, "%lf\n", itens->at(i).getResistance());
            fprintf(file, "%lf\n", itens->at(i).getWeight());
        }
    } else {
        fprintf(file, "0\n");
    }
    itens->clear();

    fclose(file);
}
