#include "save_party.hpp"

void savePlayer(Player &player, string partyMember)
{
    string filePath = "./save/" + partyMember + "/atributes" + ".txt";
    FILE *file = fopen(filePath.c_str(), "w");

    if (file == NULL) {
        cout << "Erro ao abrir o arquivo de salvamento!" << endl;
        fclose(file);
        return;
    }

    fprintf(file, "%s\n", player.getName().c_str());
    fprintf(file, "%i\n", player.getId());
    fprintf(file, "%lf\n", player.getLife());
    fprintf(file, "%lf\n", player.getBaseDamage());
    fprintf(file, "%lf\n", player.getResistance());
    fprintf(file, "%i\n", player.getWeight());
    fprintf(file, "%i\n", player.getCoins());

    fclose(file);
}

//void savePlayerInventory(Player &player, string partyMember)
//{
//    string filePath = "./save/" + partyMember + "/inventory.txt";
//    FILE *file = fopen(filePath.c_str(), "w");
//
//    if (file == NULL) {
//        cout << "Erro ao abrir o arquivo de salvamento!" << endl;
//        return;
//    }
//       
//    //salva itens
//    vector<Itens*>* itens = player.getItens();
//
//    if (itens != nullptr) {
//        fprintf(file, "%d\n", itens->size());
//        for (size_t i = 0; i < itens->size(); ++i) {    
//            int id = itens->at(i)->getId();
//            fprintf(file, "%d\n", itens->at(i)->getId());
//            fprintf(file, "%s\n", itens->at(i)->getName().c_str());
//            fprintf(file, "%lf\n", itens->at(i)->getResistance());
//            fprintf(file, "%lf\n", itens->at(i)->getWeight());
//            
//            switch (id) {
//                case 1: // Armor
//                    if (Armor *armor = dynamic_cast<Armor*>(itens->at(i))) {
//                        fprintf(file, "%lf\n", armor->getDefenseResistense());
//                    }
//                    break;
//                case 2: // Equipment
//                    if (Equipment *equipment = dynamic_cast<Equipment*>(itens->at(i))) {
//                        fprintf(file, "%ld\n", equipment->getIdWeapon());
//                        fprintf(file, "%lf\n", equipment->getRange());
//                        fprintf(file, "%lf\n", equipment->getExdamage());
//                        fprintf(file, "%lf\n", equipment->getExdefense());
//                        if (LongRange *longRange = dynamic_cast<LongRange*>(equipment)) {
//                            fprintf(file, "%d\n", longRange->getCargo());
//                        }
//                    }
//                    break;
//                default:
//                    break;
//            }
//        }
//    } else {
//        fprintf(file, "null\n");
//    }
//
//    if (itens != nullptr) itens->clear();
//
//    fclose(file);
//}

void saveWeapon(Equipment *weapon, string currentWeapon, string partyMember)
{
    string filePath = "./save/" + partyMember + "/" + currentWeapon + ".txt";
    FILE *file = fopen(filePath.c_str(), "w");

    if (file == NULL) {
        cout << "Erro ao abrir o arquivo de salvamento!" << endl;
        return;
    }

    if (weapon == nullptr) {
        fprintf(file, "null\n");
        fclose(file);
        return;
    }

    fprintf(file, "%d\n", weapon->getId());
    fprintf(file, "%d\n", weapon->getIdWeapon());
    fprintf(file, "%s\n", weapon->getName().c_str());
    fprintf(file, "%lf\n", weapon->getResistance());
    fprintf(file, "%lf\n", weapon->getWeight());
    fprintf(file, "%lf\n", weapon->getRange());
    fprintf(file, "%lf\n", weapon->getExdamage());
    fprintf(file, "%lf\n", weapon->getExdefense());
    if(LongRange *longweapon = dynamic_cast<LongRange*>(weapon)) {
        fprintf(file, "%d\n", longweapon->getCargo());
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

    if (armor == nullptr) {
        fprintf(file, "null\n");
        fclose(file);
        return;
    }

    fprintf(file, "%d\n", armor->getId());
    fprintf(file, "%s\n", armor->getName().c_str());
    fprintf(file, "%lf\n", armor->getResistance());
    fprintf(file, "%lf\n", armor->getWeight());
    fprintf(file, "%lf\n", armor->getDefenseResistense());    

    fclose(file);
}

void saveMission(int milestone)
{
    string filePath = "./save/mission.txt";
    FILE *file = fopen(filePath.c_str(), "w");

    if (file == NULL) {
        cout << "Erro ao abrir o arquivo de salvamento!" << endl;
        return;
    }

    fprintf(file, "%i\n", milestone);
    fclose(file);
}