#include "load_party.hpp"

Player* loadPlayer(string partyMember)
{
    string filePath = "./save/" + partyMember + "/atributes" + ".txt";
    ifstream file(filePath.c_str());

    if (!file.is_open()) {
        cout << "Erro ao abrir o arquivo de atributos de " << partyMember <<"!" << endl;
        return nullptr;
    }

    string name;
    getline(file, name);
    if (name.length() < 1) {
        cout << "player e nulo!!" << endl;
        return nullptr;
    }

    int id;
    double life;
    double baseDamage;
    double resistance;  
    int weight;
    int coins;
    double EspecificClassAtribute;

    file >> id;
    file >> life;
    file >> baseDamage;
    file >> resistance;
    file >> weight;
    file >> coins;
    

    if (id == 4) file >> EspecificClassAtribute;
    if (id == 5) file >> EspecificClassAtribute;
    if (id == 6) file >> EspecificClassAtribute;

    Player *player = nullptr;
    if (id == 0) player = new Player(name, life, baseDamage, resistance, weight, coins, nullptr, nullptr, nullptr);//, nullptr);
    else if (id == 1) player = new Archer(name, life, baseDamage, resistance, weight, coins, nullptr, nullptr, nullptr);//, nullptr);
    else if (id == 2) player = new Knight(name, life, baseDamage, resistance, weight, coins, nullptr, nullptr, nullptr);//, nullptr);
    else if (id == 3) player = new Murder(name, life, baseDamage, resistance, weight, coins, nullptr, nullptr, nullptr);//, nullptr);
    else if (id == 4) player = new Spearman(name, life, baseDamage, resistance, weight, EspecificClassAtribute, coins, nullptr, nullptr, nullptr);//, nullptr);
    else if (id == 5) player = new Warrior(name, life, baseDamage, resistance, weight, coins, EspecificClassAtribute, nullptr, nullptr, nullptr);//, nullptr);
    else if (id == 6) player = new Cleric(name, life, baseDamage, resistance, weight, coins, EspecificClassAtribute, nullptr, nullptr, nullptr);//, nullptr);
    else {
        cout << "id do arquivo txt invalido" << endl;
    }

    return player;
}

//vector<Itens*>* loadPlayerInventory(string partyMember) 
//{
//    string filePath = "./save/" + partyMember + "/inventory" + ".txt";
//    ifstream file(filePath.c_str());
//
//    if (!file.is_open()) {
//        cout << "Erro ao abrir o arquivo de inventário!" << endl;
//        return nullptr;
//    }
//
//    string verificacao;
//    getline(file, verificacao);
//    if (verificacao == "null") {
//        return nullptr;
//    }
//
//    int size = stoi(verificacao);
//    vector<Itens*>* itens = new vector<Itens*>();
//
//    cout << "tamanho do inventário: " << size << endl;
//
//    for (size_t i = 0; i < size; i++) {
//        int id;
//        string name;
//        double resistance;
//        double weight;
//
//        file >> id;
//        file.ignore();
//        getline(file, name);
//        file >> resistance;
//        file >> weight;
//
//        switch (id) {
//            case 0: { //Itens
//                Itens *item = new Itens(name, resistance, weight);
//                itens->push_back(item);
//            }
//
//            case 1: { //armor
//                double defenseResistense;
//                file >> defenseResistense;
//                Armor *armor = new Armor(name, resistance, weight, defenseResistense);
//                itens->push_back(armor);
//            }
//
//            case 2: { //equipment
//                int idWeapon;
//                double range;
//                double exdamage;
//                double exdefense;
//
//                file >> idWeapon;
//                file >> range;
//                file >> exdamage;
//                file >> exdefense;
//
//                switch (idWeapon) {
//                    case 1: {
//                        int cargo;
//                        file >> cargo;
//                        Crossbow *crossbow = new Crossbow(name, exdamage, exdefense, resistance, weight, range, cargo);
//                        itens->push_back(crossbow);
//                    }
//
//                    case 2: {
//                        SquareShield *squareShield = new SquareShield(name, exdamage, exdefense, resistance, weight, range);
//                        itens->push_back(squareShield);
//                    }
//
//                    case 3: {
//                        Shield *shield = new Shield(name, exdamage, exdefense, resistance, weight, range);
//                        itens->push_back(shield);
//                    }
//
//                    case 4: {
//                        LongSword *longSword = new LongSword(name, exdamage, exdefense, resistance, weight, range);
//                        itens->push_back(longSword);
//                    }
//
//                    case 5: {
//                        Daggers *daggers = new Daggers(name, exdamage, exdefense, resistance, weight, range);
//                        itens->push_back(daggers);
//                    }
//
//                    case 6: {
//                        SimpleAxe *simpleAxe = new SimpleAxe(name, exdamage, exdefense, resistance, weight, range);
//                        itens->push_back(simpleAxe);
//                    }
//
//                    case 7: {
//                        DoubleAxe *doubleAxe = new DoubleAxe(name, exdamage, exdefense, resistance, weight, range);
//                        itens->push_back(doubleAxe);
//                    }
//
//                    case 8: {
//                        Hammer *hammer = new Hammer(name, exdamage, exdefense, resistance, weight, range);
//                        itens->push_back(hammer);
//                    }
//
//                    case 9: {
//                        Lancer *lancer = new Lancer(name, exdamage, exdefense, resistance, weight, range);
//                        itens->push_back(lancer);
//                    }
//
//                    case 10: {
//                        int cargo;
//                        file >> cargo;
//                        Bow *bow = new Bow(name, exdamage, exdefense, resistance, weight, range, cargo);
//                        itens->push_back(bow);
//                    }
//                    break;
//                
//                    default:
//                        break;
//                }
//                break;
//            }
//        }
//    }
//
//    cout << "tamanho do inventário: " << itens->size() << endl;
//
//    return itens;
//}

Equipment* loadWeapon(string currentWeapon, string partyMember) 
{
    string filePath = "./save/" + partyMember + "/" + currentWeapon + ".txt";
    ifstream file(filePath.c_str());

    if (!file.is_open()) {
        cout << "Erro ao abrir o arquivo de " << currentWeapon << "!" << endl;
        return nullptr;
    }

    string verificacao;
    getline(file, verificacao);
    if (verificacao == "null") {
        return nullptr;
    }

    int idWeapon;
    string name;
    double exdamage;
    double exdefense;
    double resistance;
    double weight;
    double range;
   

    file >> idWeapon;
    file.ignore();
    getline(file, name);
    file >> resistance;
    file >> weight;
    file >> range;
    file >> exdamage;
    file >> exdefense;

    switch (idWeapon) {
        case 10: {
            int cargo;
            file >> cargo;

            Bow *bow = new Bow(name, exdamage, exdefense, resistance, weight, range, cargo);
            return bow;
        }

        case 1: {
            int cargo;
            file >> cargo;

            Crossbow *crossbow = new Crossbow(name, exdamage, exdefense, resistance, weight, range, cargo);
            return crossbow;
        }

        case 2: {
            SquareShield *squareShield = new SquareShield(name, exdamage, exdefense, resistance, weight, range);
            return squareShield;
        }

        case 3: {
            Shield *shield = new Shield(name, exdamage, exdefense, resistance, weight, range);
            return shield;
        }

        case 4: {
            LongSword *longSword = new LongSword(name, exdamage, exdefense, resistance, weight, range);
            return longSword;
        }

        case 5: {
            Daggers *daggers = new Daggers(name, exdamage, exdefense, resistance, weight, range);
            return daggers;
        }

        case 6: {
            SimpleAxe *simpleAxe = new SimpleAxe(name, exdamage, exdefense, resistance, weight, range);
            return simpleAxe;
        }

        case 7: {
            DoubleAxe *doubleAxe = new DoubleAxe(name, exdamage, exdefense, resistance, weight, range);
            return doubleAxe;
        }

        case 8: {
            Hammer *hammer = new Hammer(name, exdamage, exdefense, resistance, weight, range);
            return hammer;
        }

        case 9: {
            Lancer *lancer = new Lancer(name, exdamage, exdefense, resistance, weight, range);
            return lancer;
        }

        default:
            cout << "ID de arma inválido!" << endl;
            return nullptr;
    }
}

Armor*  loadArmor(string partyMember) 
{
    string filePath = "./save/" + partyMember + "/armor.txt";
    ifstream file(filePath.c_str());

    if (!file.is_open()) {
        cout << "Erro ao abrir o arquivo de armor!" << endl;
        return nullptr;
    }

    string verificacao;
    getline(file, verificacao);
    if (verificacao == "null") {
        return nullptr;
    }
    
    string name;
    double resistance;
    double weight;
    double defenseResistense;

    getline(file, name);
    file >> resistance;
    file >> weight;
    file >> defenseResistense;

    Armor *armor = new Armor(name, resistance, weight, defenseResistense);
    return armor;
}

int loadMission()
{
    string filePath = "./save/mission.txt";
    ifstream file(filePath.c_str());

    if (!file.is_open()) {
        cout << "Erro ao abrir o arquivo de mission!" << endl;
        return -1;
    }

    int milestone;
    file >> milestone;

    return milestone;
}