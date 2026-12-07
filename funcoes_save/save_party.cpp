#include "save_party.hpp"

void savePlayer(Player &player, string partyMember)
{
    string filePath = "./save/" + partyMember + "/atributes" + ".txt";
    FILE *file = fopen(filePath.c_str(), "w");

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

void savePlayerInventory(Player &player, string partyMember)
{
    string filePath = "./save/" + partyMember + "/inventory.txt";
    FILE *file = fopen(filePath.c_str(), "w");

    if (file == NULL) {
        cout << "Erro ao abrir o arquivo de salvamento!" << endl;
        return;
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
        fprintf(file, "null\n");
    }
    itens->clear();

    fclose(file);
}

void saveWeapon(Equipment *weapon, string currentWeapon, string partyMember)
{
    string filePath = "./save/" + partyMember + "/" + currentWeapon + ".txt";
    FILE *file = fopen(filePath.c_str(), "w");

    if (file == NULL) {
        cout << "Erro ao abrir o arquivo de salvamento!" << endl;
        return;
    }

    if (weapon != nullptr) {
        fprintf(file, "%s\n", weapon->getName().c_str());
        fprintf(file, "%lf\n", weapon->getResistance());
        fprintf(file, "%lf\n", weapon->getWeight());
        fprintf(file, "%lf\n", weapon->getRange());
        fprintf(file, "%lf\n", weapon->getExdamage());
        fprintf(file, "%lf\n", weapon->getExdefense());
        if(LongRange *longweapon = dynamic_cast<LongRange*>(weapon)) {
            fprintf(file, "%d\n", longweapon->getCargo());
        }
    } else {
        fprintf(file, "null\n");
    }

    fclose(file);
}

void saveArmor(Armor *armor, string partyMember)
{
    string filePath = "./save/" + partyMember + "/armor.txt";
    FILE *file = fopen(filePath.c_str(), "w");

    if (file == NULL) {
        cout << "Erro ao abrir o arquivo de salvamento!" << endl;
        return;
    }

    if (armor != nullptr) {
        fprintf(file, "%s\n", armor->getName().c_str());
        fprintf(file, "%lf\n", armor->getResistance());
        fprintf(file, "%lf\n", armor->getWeight());
        fprintf(file, "%lf\n", armor->getDefenseResistense());
    } else {
        fprintf(file, "null\n");
    }

    fclose(file);
}