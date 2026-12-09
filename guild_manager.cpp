#include "./guild_manager.hpp"

vector<Player*> partyGenarator() 
{
    vector<string> nomes = {"Lucas", "Matheus", "Marcos", "João", "ademir", "Anderson", "Maurício", "Sobieranski", "Jim Lao", "Gustavo", "Legolas", "Vinte Mil", "Monaliso", "Leonardo da 10", "Imanuel Cante", "karlos Marques", "Olivia Palito", "Augusto Curry", "Flávio, o Hipotético", "LuLAdRoiD 4000", "Se perdemo na resenha", "Alanzoka verá"};
    vector<Player*> party;

    for (size_t i = 0; i < 4; i++) {
        int j = rand() % 6;

        int k  = rand() % (nomes.size());
        string name = nomes[k];
        double life = rand() % 400 + 100;
        double baseDamage = rand() % 40 + 10;
        double resistance = rand() % 10 + 3;
        int coins = rand() % 10 + 10;

        switch (j) {
            case 0: {
                int weight;
                break;
            }
            
            case 1: {
                int weight;
                break;
            }

            case 2:{
                int weight;
                break;
            }
        }
    }
}