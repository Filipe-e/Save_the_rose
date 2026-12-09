#include "./guild_manager.hpp"

vector<Player*> partyGenarator() 
{
    vector<string> nomes = {"Lucas", "Matheus", "Marcos", "João", "ademir", "Anderson", "Maurício", "Sobieranski", "Jim Lao", "Gustavo", "Legolas", "Vinte Mil", "Monaliso", "Leonardo da 10", "Imanuel Cante", "karlos Marques", "Olivia Palito", "Augusto Curry", "Flávio, o Hipotético", "LuLAdRoiD 4000", "Se perdemo na resenha", "Alanzoka verá"};
    vector<Player*> party;
    vector<int> partyint;
    bool flag = true;
    for (size_t i = 0; i < 4; i++) {
        int j = rand() % 6;
            for(size_t n = 0; n < partyint.size(); n++){
                if(partyint.at(n) == j){
                    j = rand() % 6;
                    n=0;
                }
            }
        partyint.push_back(j);
        int k  = rand() % (nomes.size());
        string name = nomes[k];
        double life = rand() % 120 + 50;
        double baseDamage = rand() % 40 + 10;
        double resistance = rand() % 10 + 3;
        int coins = rand() % 10 + 10;

        switch (j) {
            case 0: { // Muder
                int weight = rand() % 2 + 1;
                party.push_back(new Murder(name, life, baseDamage, resistance, weight, coins, new Daggers("Adaga de prata", (rand() % 41) + 20, (rand() % 41) + 10, (rand() % 1321) + 590, 1, 1), new Daggers("Adaga de prata", (rand() % 51) + 20, (rand() % 41) + 10, (rand() % 1321) + 590, 1, 1), new Armor("armadura de malha", (rand() % 2000) + 250, 1, (rand() % 30) + 20)));
                break;
            }
            
            case 1: { // Archer
                int weight = rand() % 3 + 1;
                party.push_back(new Archer(name, life, baseDamage, resistance, weight, coins, new Bow("Arco de carvalho", (rand() % 31) + 20, (rand() % 41) + 10, (rand() % 1321) + 590, 3, (rand() % 101) + 10, 100), nullptr, new Armor("armadura de malha", (rand() % 2000) + 250, 1, (rand() % 100) + 50)));
                break;
            }

            case 2:{ // Knight
                int weight = rand() % 2 + 1;
                party.push_back(new Knight(name, life, baseDamage, resistance, weight, coins, new LongSword("Excalibur ", (rand() % 31) + 20, (rand() % 41) + 10, (rand() % 2321) + 690, 5, 1), new Shield("Escudo de couro", 20, (rand() % 51) + 10, (rand() % 1321) + 590, 1, 1), new Armor("armadura de malha", (rand() % 2000) + 250, 1, (rand() % 50) + 50)));
                break;
            }
            case 3:{
                int weight;
                break;
            }

            case 4:{
                int weight;
                break;
            }

            case 5:{
                int weight;
                break;
            }

        }
    }
}