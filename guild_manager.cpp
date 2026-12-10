#include "./guild_manager.hpp"

vector<Player*> partyGenarator() 
{
    srand(time(NULL));

    vector<string> nomes = {"Lucas", "Matheus", "Marcos", "João", "ademir", "Anderson", "Maurício", "Sobieranski", "Jim Lao", "Gustavo", "Legolas", "Vinte Mil", "Monaliso", "Leonardo da 10", "Imanuel Cante", "karlos Marques", "Olivia Palito", "Augusto Curry", "Flávio, o Hipotético", "LuLAdRoiD 4000", "Se perdemo na resenha", "Alanzoka verá"};
    vector<Player*> party;
    vector<int> partyint;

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
            case 0: { // Murder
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
            case 3:{ // Spearman
                int weight = rand() % 2 + 1;
                party.push_back(new Spearman(name, life, baseDamage, resistance, weight, 1, coins, new Lancer("Palito de Dente ", (rand() % 31) + 20, (rand() % 41) + 10, (rand() % 2321) + 690, 5, 1), new SquareShield("Escudo Quadrado de Madeira", 20, (rand() % 51) + 10, (rand() % 1321) + 590, 1, 1), new Armor("armadura de malha", (rand() % 2000) + 250, 1, (rand() % 50) + 50)));
                break;
            }
            case 4:{ // Warrior
                int weight = rand() % 4 + 1;
                party.push_back(new Warrior(name, life, baseDamage, resistance, weight, coins, life, new SimpleAxe("Machado Simples de Ferro ", (rand() % 31) + 20, (rand() % 41) + 10, (rand() % 2321) + 690, 5, 1), new SimpleAxe("Machado Simples de Ferro", 20, (rand() % 51) + 10, (rand() % 1321) + 590, 1, 1), new Armor("armadura de malha", (rand() % 2000) + 250, 1, (rand() % 50) + 50)));
                break;
            }
            case 5:{ // Cleric
                int weight = rand() % 3 + 1;
                party.push_back(new Cleric(name, life, baseDamage, resistance, weight, coins, 1, new LongSword("Espada Longa de Aço ", (rand() % 31) + 20, (rand() % 41) + 10, (rand() % 2321) + 690, 5, 1), new Shield("Escudo de couro", 20, (rand() % 51) + 10, (rand() % 1321) + 590, 1, 1), new Armor("armadura de malha", (rand() % 2000) + 250, 1, (rand() % 50) + 50)));
                break;
            }
        }
    }

    return party;
}

void printPlayers (vector<Player*> players)
{
    for (size_t i = 0; i < players.size(); i++) {
        cout << "Nome: " << players.at(i)->getName() << endl;
        cout << "Classe: ";
        if (dynamic_cast<Archer*>(players.at(i))) cout << "Arqueiro" << endl;
        if (dynamic_cast<Knight*>(players.at(i))) cout << "Cavaleiro" << endl;
        if (dynamic_cast<Murder*>(players.at(i))) cout << "Assassino" << endl;
        if (dynamic_cast<Spearman*>(players.at(i))) cout << "Lanceiro" << endl;
        if (dynamic_cast<Warrior*>(players.at(i))) cout << "Guerreiro" << endl;
        if (dynamic_cast<Cleric*>(players.at(i))) cout << "Clérigo" << endl;

        cout << "Vida: " << players.at(i)->getLife() << endl;
        cout << "Dano Base: " << players.at(i)->getBaseDamage() << endl;
        cout << "Resistência: " << players.at(i)->getResistance() << endl;
        cout << "Peso: " << players.at(i)->getWeight() << endl;
        cout << "Moedas: " << players.at(i)->getCoins() << endl;
        cout << "Arma Primária: ";
        if (players.at(i)->getPrimaryWeapon()) {
            cout << players.at(i)->getPrimaryWeapon()->getName() << endl;
        } else {
            cout << "Sem arma primária!" << endl;
        }
        cout << "Arma Secundária: ";
        if (players.at(i)->getSecondaryWeapon()) {
            cout << players.at(i)->getSecondaryWeapon()->getName() << endl;
        } else {
            cout << "Sem arma secundária!" << endl;
        }
        cout << "Armadura: ";
        if (players.at(i)->getArmor()) {
            cout << players.at(i)->getArmor()->getName() << endl;
        } else {
            cout << "Sem armadura!" << endl;
        }
    }
}

void teamManeger (vector<Player*> &party)
{
    vector<Player*> choices = partyGenarator();
    cout << "Ao entrar na guilda você vê 4 membros prontos para se juntar a você em sua missão!" << endl;
    printPlayers(choices);    

    int opc;

    do {
        cout << "Quantos membros do seu grupo você deseja substituir?" << endl;
        cout << "0. Não quero substituir nenhum membro!" << endl;
        cout << "1. Gostaria de mudar 1 Membro" << endl;
        cout << "2. Quero mudar ambos os companheiros" << endl;
        cin >> opc;

        switch (opc) {
            case 0: {
                cout << "Você decidiu manter seus companheiros. Boa viajem para a próxima missão!" << endl;
                break;
            }

            case 1: {
                int troca;
                do {
                    cout << "Digite qual companheiro deseja deixar para trás" << endl;
                    cout << "1) " << party.at(1)->getName() << "ou 2) " << party.at(2)->getName() << endl;
                    cin >> troca;
                    
                    if (troca == 1 || troca == 2) {
                        delete(party.at(troca));
                        party.erase(party.begin() + troca);
                    }
                } while (troca != 1 && troca != 2);

                cout << "E qual aventureiro irá se juntar a sua jornada?" << endl;
                do {
                    cout << "1: " << choices.at(0)->getName() << endl;
                    cout << "2: " << choices.at(1)->getName() << endl;
                    cout << "3: " << choices.at(2)->getName() << endl;
                    cout << "4: " << choices.at(3)->getName() << endl;

                    cin >> troca;
                } while (troca < 1 || troca > 4);

                party.push_back(choices.at(troca - 1));

                cout << choices.at(troca - 1)->getName() << " se juntará a jornada!" << endl;
                cout << "Boa sorte em seu próximo desafio!" << endl; 
                break;
            }

            case 2: {
                int troca;
                cout << "Você decidiu dar um descanço merecido aos seus companheiros!" << endl;
                
                cout << "Qual se juntará a sua aventura?" << endl;
                do {
                    cout << "1: " << choices.at(0)->getName() << endl;
                    cout << "2: " << choices.at(1)->getName() << endl;
                    cout << "3: " << choices.at(2)->getName() << endl;
                    cout << "4: " << choices.at(3)->getName() << endl;

                    cin >> troca;
                } while (troca < 1 || troca > 4);

                delete(party.at(1));
                party.erase(party.begin() + 1);
                delete(party.at(1));
                party.erase(party.begin() + 1);

                party.push_back(choices.at(troca-1));

                delete(choices.at(troca-1));
                choices.erase(choices.begin() + troca - 1);

                cout << "E quem será seu segundo parceiro?" << endl;
                do {
                    cout << "1: " << choices.at(0)->getName() << endl;
                    cout << "2: " << choices.at(1)->getName() << endl;
                    cout << "3: " << choices.at(2)->getName() << endl;

                    cin >> troca;
                } while (troca < 1 || troca > 3);

                party.push_back(choices.at(troca-1));

                cout << party.at(1)->getName() << " e " << party.at(2)->getName() << "se juntaram a sua equipe!" << endl;
                cout << "Boa sorte na sua próxima missão!" << endl;

                break;
            }

            default:
                break;
        }

    } while (opc < 0 || opc > 2);

    choices.clear();
}

void partyAssembler (vector<Player*> &party) 
{
    vector<Player*> choices = partyGenarator();
    cout << "Ao entrar na guilda você vê 4 membros prontos para se juntar a você em sua missão!" << endl;
    printPlayers(choices);

    int troca;
    cout << "Qual se juntará a sua aventura?" << endl;
    do {
        cout << "1: " << choices.at(0)->getName() << endl;
        cout << "2: " << choices.at(1)->getName() << endl;
        cout << "3: " << choices.at(2)->getName() << endl;
        cout << "4: " << choices.at(3)->getName() << endl;
        cin >> troca;

    } while (troca < 1 || troca > 4);

    party.push_back(choices.at(troca-1));

    delete(choices.at(troca-1));
    choices.erase(choices.begin() + troca - 1);

    cout << "E quem será seu segundo parceiro?" << endl;
    do {
       cout << "1: " << choices.at(0)->getName() << endl;
       cout << "2: " << choices.at(1)->getName() << endl;
       cout << "3: " << choices.at(2)->getName() << endl;
       cin >> troca;

   } while (troca < 1 || troca > 3);

   party.push_back(choices.at(troca-1));

   choices.clear();
}