#include "./guild_manager.hpp"
#include "screensScenes.hpp"


void clear_screen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}
void wait(int milisecond){
    this_thread::sleep_for(chrono::milliseconds(milisecond));
}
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
int choosehand(){
    int escolha = 99;
    cout << "Com qual(s) mao(s) voce ira atacar: \n";
    cout << "   [1] Mao direita\n";
    cout << "   [2] Mao esquerda\n";
    cout << "   [3] As duas\n";
    while (escolha < 1 || escolha > 3)
    {
        cin >> escolha;
    }
    clear_screen();
    return escolha;
}

team mission1(Player& player){
    team partyy;
    wait(500);
    clear_screen();
    cout << "Obrigado! Nobre aventureiro, eh um grande prazer te-lo aqui conosco!\n";
    cout << "Voce esta convocado para um missao no interior da floresta! Que otimo eh a sua primeira missao\n";
    cout << "\n\nAtencao para o objetivo da missao:\n";
    cout << "   Encontrar os goblins\n";
    cout << "   Exterminar os goblins\n";
    cout << "   Garantir a sobrevivencia e o bem-estar dos camponeses\n";
    cout << "Boa sorte!\n";
    wait(500);
    clear_screen();
    bar();
    screentreesway();
    bar();
    cout << "Eh uma bela vista. Voce nota.\n";
    bar();
    wait(1000);
    clear_screen();
    bar();
    houses();
    bar();
    cout << "Voce nota uma vila, parece vazio, deveria ter pessoa por ai...\n";
    bar();
    wait(1500);
    clear_screen();
    bar();
    longgoblin();
    bar();
    cout << "Voce avistou seus inimigos, ataque-os!!\n";
    wait(1000);
    clear_screen();
    bar();
    closegolbin();
    bar();
    vector<Goblin*> goblins = {
        new Goblin("Quadrado", (rand() % 31) + 20, (rand() % 11) + 20, (rand() % 11) + 20, 3, (rand() % 10) + 20, new Daggers("Adaga de ferro", (rand() % 5) + 20, (rand() % 10) + 10, (rand() % 300) + 120, 2, 1), new Shield("Escudo de couro", 20, (rand() % 51) + 10, (rand() % 1321) + 590, 1, 1), new Armor("armadura de malha", (rand() % 2000) + 250, 1, (rand() % 50) + 50)), 
        new Goblin("Bola", (rand() % 31) + 20, (rand() % 11) + 20, (rand() % 11) + 20, 3, (rand() % 10) + 20, new Daggers("Adaga de ferro", (rand() % 5) + 20, (rand() % 10) + 10, (rand() % 300) + 120, 2, 1), new SquareShield("Escudo de couro", 20, (rand() % 51) + 10, (rand() % 1321) + 590, 1, 1), new Armor("armadura de malha", (rand() % 2000) + 250, 1, (rand() % 50) + 50)), 
        new Goblin("Triangulo", (rand() % 31) + 20, (rand() % 11) + 20, (rand() % 11) + 20, 3, (rand() % 10) + 20, new Daggers("Adaga de ferro", (rand() % 5) + 20, (rand() % 10) + 10, (rand() % 300) + 120, 2, 1), new Daggers("Adaga de pedra", 20, (rand() % 51) + 10, (rand() % 1321) + 590, 1, 1), new Armor("armadura de malha", (rand() % 2000) + 250, 1, (rand() % 50) + 50)), 
        new Goblin("Paraboloide", (rand() % 31) + 20, (rand() % 11) + 20, (rand() % 11) + 20, 3, (rand() % 10) + 20, new SimpleAxe("Machado de prata", (rand() % 10) + 20, (rand() % 10) + 10, (rand() % 300) + 120, 2, 1), new Shield("Escudo de couro", 20, (rand() % 51) + 10, (rand() % 1321) + 590, 1, 1), new Armor("armadura de malha", (rand() % 2000) + 250, 1, (rand() % 50) + 50)), 
        new Goblin("Poligono", (rand() % 31) + 20, (rand() % 11) + 20, (rand() % 11) + 20, 3, (rand() % 10) + 20, new Daggers("Adaga de aco", (rand() % 5) + 20, (rand() % 10) + 10, (rand() % 300) + 120, 2, 1), nullptr, new Armor("armadura de malha", (rand() % 2000) + 250, 1, (rand() % 50) + 50))
    };
    while(!goblins.empty()){
        int g = rand() % goblins.size();
        while(player.getLife() > 0 && goblins.at(g)->getLife() > 0){
        bar();
        cout << "Vida do player: " << player.getLife() << " | " << "Vida do oponente:" << goblins.at(g)->getLife() << endl;
        bar();
        cout << "Ataque do player: " << player.attack(*goblins.at(g), choosehand()) << endl;
        bar();
        cout << "Ataque do Goblin: " << goblins.at(g)->attack(player, (rand() % 2) + 1) << endl;
        bar();
        wait(1000);
        clear_screen();
        }
        if(goblins.at(g)->getLife() < 0){  
            deadgoblin();
            wait(1000);
            clear_screen();
            delete goblins.at(g);
            goblins.erase(goblins.begin() + g);
        }
        if(player.getLife() < 0){
            for(size_t i = 0; i < goblins.size(); i++){
                delete goblins.at(i);
                goblins.erase(goblins.begin() + i);}
        }
        
    }
    if(player.getLife() < 0){
        partyy.player = false;
        cout << "Que isso jogador, mas ja?\n";
        cout << "Infelizmente sua jornada termina aqui, os camponeses perdem a vida, e a vila...\n";
        wait(500);
        cout << "A cidade queima pela chegada de um dragao, pois nao houve quem os salvesse.\n";

    }
    partyy.player = true;
    return partyy;

}


team mission2(vector<Player*>& players){
    team partyy;
    wait(500);
    clear_screen();
    cout << "Obrigado! Nobre aventureiro, eh um grande prazer te-lo aqui conosco novamente!\n";
    cout << "Vejo que trouxe novos aventureiros!\n";
    cout << "Voces estam convocados para uma missao no de resgate! Cuidado sao tropas inimigas!\n";
    cout << "\n\nAtencao para o objetivo da missao:\n";
    cout << "   Ir ao Monasterio\n";
    cout << "   Interceptar as tropas inimigas\n";
    cout << "   Eliminar as tropas inimigas\n";
    cout << "   Garantir a sobrevivencia e o bem-estar dos monges\n";
    cout << "Boa sorte!\n";
    wait(500);
    clear_screen();
    bar();
    montainway();// tem que mudarr daqui pra baixo
    bar();
    cout << "Eh uma bela vista. Voce nota.\n";
    bar();
    wait(4000);
    clear_screen();
    bar();
    riverway();
    bar();
    cout << "Apenas um rio tranquilo...\n";
    bar();
    wait(4500);
    clear_screen();
    bar();
    enemies();
    bar();
    cout << "Voce avistou seus inimigos, ataque-os!!\n";
    wait(5000);
    clear_screen();
    bar();
    vector<Player*> tropas = {
        new Knight("Gemino", (rand() % 31) + 20, (rand() % 11) + 20, (rand() % 11) + 20, 3, (rand() % 10) + 20, new LongSword("Adaga de ferro", (rand() % 5) + 20, (rand() % 10) + 10, (rand() % 300) + 120, 2, 1), new Shield("Escudo de couro", 20, (rand() % 51) + 10, (rand() % 1321) + 590, 1, 1), new Armor("armadura de malha", (rand() % 2000) + 250, 1, (rand() % 50) + 50)), 
        new Archer("Claudio", (rand() % 31) + 20, (rand() % 11) + 20, (rand() % 11) + 20, 3, (rand() % 10) + 20, new LongSword("Adaga de ferro", (rand() % 5) + 20, (rand() % 10) + 10, (rand() % 300) + 120, 2, 1), new SquareShield("Escudo de couro", 20, (rand() % 51) + 10, (rand() % 1321) + 590, 1, 1), new Armor("armadura de malha", (rand() % 2000) + 250, 1, (rand() % 50) + 50)), 
        new Murder("Gepeto", (rand() % 31) + 20, (rand() % 11) + 20, (rand() % 11) + 20, 3, (rand() % 10) + 20, new Daggers("Adaga de ferro", (rand() % 5) + 20, (rand() % 10) + 10, (rand() % 300) + 120, 2, 1), new Daggers("Adaga de pedra", 20, (rand() % 51) + 10, (rand() % 1321) + 590, 1, 1), new Armor("armadura de malha", (rand() % 2000) + 250, 1, (rand() % 50) + 50)), 
        new Knight("Groku", (rand() % 31) + 20, (rand() % 11) + 20, (rand() % 11) + 20, 3, (rand() % 10) + 20, new SimpleAxe("Machado de prata", (rand() % 10) + 20, (rand() % 10) + 10, (rand() % 300) + 120, 2, 1), new Shield("Escudo de couro", 20, (rand() % 51) + 10, (rand() % 1321) + 590, 1, 1), new Armor("armadura de malha", (rand() % 2000) + 250, 1, (rand() % 50) + 50)), 
        new Spearman("Codo", (rand() % 31) + 20, (rand() % 11) + 20, (rand() % 11) + 20, 3, (rand() % 10) + 20, new Daggers("Adaga de aco", (rand() % 5) + 20, (rand() % 10) + 10, (rand() % 300) + 120, 2, 1), nullptr, new Armor("armadura de malha", (rand() % 2000) + 250, 1, (rand() % 50) + 50)),
        new Knight("Copiloto", (rand() % 31) + 20, (rand() % 11) + 20, (rand() % 11) + 20, 3, (rand() % 10) + 20, new Daggers("Adaga de aco", (rand() % 5) + 20, (rand() % 10) + 10, (rand() % 300) + 120, 2, 1), nullptr, new Armor("armadura de malha", (rand() % 2000) + 250, 1, (rand() % 50) + 50))
    };
    while(!tropas.empty()){
        int g = rand() % tropas.size();
        while(players.at(0)->getLife() > 0 && tropas.at(g)->getLife() > 0){
        bar();
        cout << "Vida do player: " << players.at(0)->getLife() << " | " << "Vida do oponente:" << tropas.at(g)->getLife() << endl;
        if(players.at(1)->getLife() > 0){
            cout << "Vida do " << players.at(1)->getName() << ": " << players.at(1)->getLife() << endl;
        }
        if(players.at(2)->getLife() > 0){
            cout << "Vida do " << players.at(2)->getName() << ": " << players.at(2)->getLife() << endl;
        }
        bar();
        cout << "Ataque do player: " << players.at(0)->attack(*tropas.at(g), choosehand()) << endl;
        bar();
        cout << "Ataque do oponente: " << tropas.at(g)->attack(*players.at(0), (rand() % 3) + 1) << endl;
        bar();
        wait(1000);
        int teammatechoose = (rand() % 2) + 1;
        if(players.at(teammatechoose)->getLife() > 0){
            bar();
            cout << "Ataque do " << players.at(teammatechoose)->getName() << ": " << players.at(teammatechoose)->attack(*tropas.at(g), choosehand()) << endl;
            bar();
            cout << "Ataque do oponente: " << tropas.at(g)->attack(*players.at(teammatechoose), (rand() % 3) + 1) << endl;
            bar();
        }
        else{
            if(teammatechoose == 1) teammatechoose = 2;
            else teammatechoose = 1;
            if(players.at(teammatechoose)->getLife() > 0){
            bar();
            cout << "Ataque do " << players.at(teammatechoose)->getName() << ": " << players.at(teammatechoose)->attack(*tropas.at(g), choosehand()) << endl;
            bar();
            cout << "Ataque do oponente: " << tropas.at(g)->attack(*players.at(teammatechoose), (rand() % 3) + 1) << endl;
            bar();
        }
        }
        wait(1000);
        clear_screen();
        }
        if(tropas.at(g)->getLife() < 0){  
            deadgoblin();
            wait(1000);
            clear_screen();
            delete tropas.at(g);
            tropas.erase(tropas.begin() + g);
        }
        if(players.at(0)->getLife() < 0){
            for(size_t i = 0; i < tropas.size(); i++){
                delete tropas.at(i);
                tropas.erase(tropas.begin() + i);}
        }
        
    }
    if(players.at(0)->getLife() < 0){
        partyy.player = false;
        cout << "Que isso jogador, mas ja?\n";
        cout << "Infelizmente sua jornada termina aqui, os monges perdem o monasterio, e a vila...\n";
        wait(500);
        cout << "A cidade queima pela chegada de um dragao, pois nao houve quem os salvesse.\n";

    }
    partyy.player = true;
    return partyy;

}