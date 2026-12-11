#include "./guild_manager.hpp"
#include "../screens/screensScenes.hpp"


void clear_screen(void)
{
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}
void wait(int milisecond)
{
    this_thread::sleep_for(chrono::milliseconds(milisecond));
}

Player* playerCreator(void)
{
    string name;
    int flag = 0;
    do {
        cout << "Escolha seu personagem para embarcar na aventura!" << endl;
        bar();
        cout << "Primeiro precisamos saber seu nome!" << endl;
        cout << "Digite o nome aqui: ";
        getline(cin, name);

        cout << name << " esta correto?" << endl;
        cout << "1. Sim, estou pronto!" << endl;
        cout << "2. Nao, quero trocar de nome!" << endl;
        cin >> flag;
        cin.ignore();

    } while (flag != 1);

    cout << "Otimo! Agora, que classe vc sera?" << endl;
    cout << "Sua classe define seus pontos de vida, de ataque iniciais e habilidades especiais!" << endl;
    wait(3000);

    Player* player;

    vector<Player*> classes;
    classes.push_back(new Murder(name, 440, 30, 4, 1, 20, nullptr, nullptr, nullptr));
    classes.push_back(new Archer(name, 500, 30, 5, 2, 10, nullptr, nullptr, nullptr));
    classes.push_back(new Knight(name, 600, 25, 10, 2, 7, nullptr, nullptr, nullptr));
    classes.push_back(new Spearman(name, 560, 27, 9, 1, 4, 10, nullptr, nullptr, nullptr));
    classes.push_back(new Warrior(name, 700, 25, 5, 3, 5, 700, nullptr, nullptr, nullptr));
    classes.push_back(new Cleric(name, 500, 23, 7, 2, 15, 1, nullptr, nullptr, nullptr));
    
    printPlayers(classes);
    cout << "Nao se preocupe, as armas voce escolhera depois" << endl;
    bar();

    int j;
    do {    
        cout << "Que classe gostaria de ser?" << endl;
        cout << "1. Assassino :: 2. Arqueiro  :: 3. Cavaleiro" << endl;
        cout << "4. Lanceiro  :: 5. Guerreiro :: 6. Clerigo" << endl;
        bar();
        cout << "Digite aqui o numero da opcao desejada: ";
        cin >> j;
        j--;


        switch (j) {
                case 0: { // Murder
                    int weight = rand() % 2 + 1;
                    player = new Murder(name, 440, 30, 4, 1, 20, nullptr, nullptr, nullptr);
                    cout << "Otimo, voce escolheu ser Assassino!" << endl;
                    break;
                }
                case 1: { // Archer
                    int weight = rand() % 3 + 1;
                    player = new Archer(name, 500, 30, 5, 2, 10, nullptr, nullptr, nullptr);
                    cout << "Otimo, voce escolheu ser Arqueiro!" << endl;
                    break;
                }
                case 2:{ // Knight
                    int weight = rand() % 2 + 1;
                    player = new Knight(name, 600, 25, 10, 2, 7, nullptr, nullptr, nullptr);
                    cout << "Otimo, voce escolheu ser Cavaleiro!" << endl;
                    break;
                }
                case 3:{ // Spearman
                    int weight = rand() % 2 + 1;
                    player = new Spearman(name, 560, 27, 9, 1, 4, 10, nullptr, nullptr, nullptr);
                    cout << "Otimo, voce escolheu ser Lanceiro!" << endl;
                    break;
                }
                case 4:{ // Warrior
                    int weight = rand() % 4 + 1;
                    player = new Warrior(name, 700, 25, 5, 3, 5, 700, nullptr, nullptr, nullptr);
                    cout << "Otimo, voce escolheu ser Guerreiro!" << endl;
                    break;
                }
                case 5:{ // Cleric
                    int weight = rand() % 3 + 1;
                    player = new Cleric(name, 500, 23, 7, 2, 15, 1, nullptr, nullptr, nullptr);
                    cout << "Otimo, voce escolheu ser Clerigo!" << endl;
                    break;
                }

                default: 
                    break;
        }
    } while ((j < 0) || (j > 5));

    wait(2000);
    classes.clear();
    return player;
}

void equipamentGiver(Player &player)
{
    cout << "Esta na hora de escolher seus primeiros equipamentos!" << endl;
    if (dynamic_cast<Cleric*>(&player)) {
        cout << "Sua classe se da muito bem como suporte, curando aliados e sendo curado" << endl;
    } else {
        cout << "Sua classe se da muito bem e tem vantagens ao usar ";
        if (dynamic_cast<Archer*>(&player)) cout << "arcos e crossbows" << endl;
        if (dynamic_cast<Murder*>(&player)) cout << "adagas" << endl;
        if (dynamic_cast<Knight*>(&player)) cout << "espadas e escudos" << endl;
        if (dynamic_cast<Spearman*>(&player)) cout << "lanças" << endl;
        if (dynamic_cast<Warrior*>(&player)) cout << "machados" << endl;
    }

    cout << "Mas nao se prenda a isso, voce pode escolher a arma e armadura que quiser. Use o que mais se adequa ao personagem que voce quer jogar!" << endl;
    wait(2000);


    vector<Equipment*> equipamento;
    equipamento.push_back(new Bow("Arco de oliveira", 35, 30, 1200, 3, 40, 100));
    equipamento.push_back(new Crossbow("Besta simples", 40, 20, 1200, 4, 40, 100));
    equipamento.push_back(new SquareShield("Escudo quadrado de madeira", 4, 60, 1000, 5, 1));
    equipamento.push_back(new Shield("Escudo de couro", 3, 50, 1000, 4, 1));
    equipamento.push_back(new LongSword("Espada de ferro", 40, 35, 1500, 2, 3));
    equipamento.push_back(new Daggers("Adaga de aco", 30, 40, 1600, 1, 2));
    equipamento.push_back(new SimpleAxe("Machado do lenhador", 40, 30, 1200, 2, 3));
    equipamento.push_back(new DoubleAxe("Machado duplo de guerra", 50, 30, 1200, 4, 4));
    equipamento.push_back(new Hammer("Martelo de guerra", 45, 30, 1200, 4, 3));
    equipamento.push_back(new Lancer("Lanca", 40, 30, 1300, 2, 6));

    printEquipament(equipamento);

    for (size_t i = 0; i < 2; i++){
        int j;
        do {    
            if (i == 0) cout << "Qual sera a sua arma principal?" << endl;
            if (i == 1) cout << "Qual sera a sua arma secundaria?" << endl;

            cout << "1. Arco de oliveira :: 2. Besta simples :: 3. Escudo quadrado de madeira" << endl;
            cout << "4. Escudo de couro :: 5. Espada de ferro :: 6. adaga de aco" << endl;
            cout << "7. Machado do lenhador :: 8. Machado duplo de guerra :: 9. Martelo de guerra" << endl;
            cout << "10. Lanca" << endl;
            bar();
            cout << "Digite aqui o numero da opcao desejada: ";
            cin >> j;
            j--;


            switch (j) {
                    case 0: { 
                        if (i == 0) player.equipPrimaryWeapon(new Bow("Arco de oliveira", 35, 30, 1200, 3, 40, 100));
                        if (i == 1) player.equipSecondaryWeapon(new Bow("Arco de oliveira", 35, 30, 1200, 3, 40, 100));
                        break;
                    }
                    case 1: { 
                        if (i == 0) player.equipPrimaryWeapon(new Crossbow("Besta simples", 40, 20, 1200, 4, 40, 100));
                        if (i == 1) player.equipSecondaryWeapon(new Crossbow("Besta simples", 40, 20, 1200, 4, 40, 100));
                        break;
                    }
                    case 2:{ 
                        if (i == 0) player.equipPrimaryWeapon(new SquareShield("Escudo quadrado de madeira", 4, 60, 1000, 5, 1));
                        if (i == 1) player.equipSecondaryWeapon(new SquareShield("Escudo quadrado de madeira", 4, 60, 1000, 5, 1));
                        break;
                    }
                    case 3:{ 
                        if (i == 0) player.equipPrimaryWeapon(new Shield("Escudo de couro", 3, 50, 1000, 4, 1));
                        if (i == 1) player.equipSecondaryWeapon(new Shield("Escudo de couro", 3, 50, 1000, 4, 1));
                        break;
                    }
                    case 4:{ 
                        if (i == 0) player.equipPrimaryWeapon(new LongSword("Espada de ferro", 40, 35, 1500, 2, 3));
                        if (i == 1) player.equipSecondaryWeapon(new LongSword("Espada de ferro", 40, 35, 1500, 2, 3));
                        break;
                    }
                    case 5:{ 
                        if (i == 0) player.equipPrimaryWeapon(new Daggers("adaga de aço", 30, 40, 1600, 1, 2));
                        if (i == 1) player.equipSecondaryWeapon(new Daggers("adaga de aço", 30, 40, 1600, 1, 2));
                        break;
                    }
                    case 6: { 
                        if (i == 0) player.equipPrimaryWeapon(new SimpleAxe("Machado do lenhador", 40, 30, 1200, 2, 3));
                        if (i == 1) player.equipSecondaryWeapon(new SimpleAxe("Machado do lenhador", 40, 30, 1200, 2, 3));
                        break;
                    }
                    case 7: { 
                        if (i == 0) player.equipPrimaryWeapon(new DoubleAxe("Machado duplo de guerra", 50, 30, 1200, 4, 4));
                        if (i == 1) player.equipSecondaryWeapon(new DoubleAxe("Machado duplo de guerra", 50, 30, 1200, 4, 4));
                        break;
                    }
                    case 8:{ 
                        if (i == 0) player.equipPrimaryWeapon(new Hammer("Martelo de guerra", 45, 30, 1200, 4, 3));
                        if (i == 1) player.equipSecondaryWeapon(new Hammer("Martelo de guerra", 45, 30, 1200, 4, 3));
                        break;
                    }
                    case 9:{ 
                        if (i == 0) player.equipPrimaryWeapon(new Lancer("Lança", 40, 30, 1300, 2, 6));
                        if (i == 1) player.equipSecondaryWeapon(new Lancer("Lança", 40, 30, 1300, 2, 6));
                        break;
                    }

                    default: 
                        break;
            }
        } while ((j < 0) || (j > 9));
    }

    cout << "Agora que esta equipado com suas armas chegou a hora de pegar a sua armadura." << endl;
    cout << "Infelizmente a unica armadura que temos eh a de couro simples ali, mas ela ja vai te proteger de muitos golpes." << endl;
    cout << "Boa sorte! E tente nao morrer!" << endl;

    equipamento.clear();

    player.equipArmor(new Armor("Armadura simples de couro", 1500, 5, 30));
}

vector<Player*> partyGenarator(void) 
{
    srand(time(NULL));

    vector<string> nomes = {"Lucas", "Matheus", "Marcos", "João", "Ademir", "Anderson", "Maurício", "Sobieranski", "Jim Lao", "Gustavo", "Legolas", "Vinte Mil", "Monaliso", "Leonardo da 10", "Imanuel Cante", "Karlos Marques", "Olivia Palito", "Augusto Curry", "Flávio, o Hipotético", "LuLAdRoiD 4000", "Se perdemo na resenha", "Alanzoka vera"};
    vector<Player*> party;
    vector<int> partyint;

    for (size_t i = 0; i < 4; i++) {
        int j = rand() % 6;
        for(size_t n = 0; n < partyint.size(); n++){
            if(partyint.at(n) == j){
                j = rand() % 6;
                n = -1;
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
        bar();
        cout << "Nome: " << players.at(i)->getName() << endl;
        cout << "Classe: ";
        if (dynamic_cast<Archer*>(players.at(i))) cout << "Arqueiro" << endl;
        if (dynamic_cast<Knight*>(players.at(i))) cout << "Cavaleiro" << endl;
        if (dynamic_cast<Murder*>(players.at(i))) cout << "Assassino" << endl;
        if (dynamic_cast<Spearman*>(players.at(i))) cout << "Lanceiro" << endl;
        if (dynamic_cast<Warrior*>(players.at(i))) cout << "Guerreiro" << endl;
        if (dynamic_cast<Cleric*>(players.at(i))) cout << "Clerigo" << endl;

        cout << "Vida: " << players.at(i)->getLife() << endl;
        cout << "Dano Base: " << players.at(i)->getBaseDamage() << endl;
        cout << "Resistencia: " << players.at(i)->getResistance() << endl;
        cout << "Peso: " << players.at(i)->getWeight() << endl;
        cout << "Moedas: " << players.at(i)->getCoins() << endl;
        cout << "Arma Primaria: ";
        if (players.at(i)->getPrimaryWeapon()) {
            cout << players.at(i)->getPrimaryWeapon()->getName() << endl;
        } else {
            cout << "Sem arma primaria!" << endl;
        }
        cout << "Arma Secundaria: ";
        if (players.at(i)->getSecondaryWeapon()) {
            cout << players.at(i)->getSecondaryWeapon()->getName() << endl;
        } else {
            cout << "Sem arma secundaria!" << endl;
        }
        cout << "Armadura: ";
        if (players.at(i)->getArmor()) {
            cout << players.at(i)->getArmor()->getName() << endl;
        } else {
            cout << "Sem armadura!" << endl;
        }
        bar();
        wait(1000);
    }
}

void printEquipament (vector<Equipment*> equipamentos) 
{
   for (size_t i = 0; i < equipamentos.size(); i++) {
        bar();
        cout << "Nome: " << equipamentos.at(i)->getName() << endl;
        cout << "Tipo: ";
        if (dynamic_cast<Bow*>(equipamentos.at(i))) cout << "Arco" << endl;
        if (dynamic_cast<Crossbow*>(equipamentos.at(i))) cout << "Crossbow" << endl;
        if (dynamic_cast<SquareShield*>(equipamentos.at(i))) cout << "Escudo quadrado" << endl;
        if (dynamic_cast<Shield*>(equipamentos.at(i))) cout << "Escudo" << endl;
        if (dynamic_cast<LongSword*>(equipamentos.at(i))) cout << "Espada Longa" << endl;
        if (dynamic_cast<Daggers*>(equipamentos.at(i))) cout << "Adagas" << endl;
        if (dynamic_cast<SimpleAxe*>(equipamentos.at(i))) cout << "Machado simples" << endl;
        if (dynamic_cast<DoubleAxe*>(equipamentos.at(i))) cout << "Machado duplo" << endl;
        if (dynamic_cast<Hammer*>(equipamentos.at(i))) cout << "Martelo" << endl;
        if (dynamic_cast<Lancer*>(equipamentos.at(i))) cout << "Lanca" << endl;

        cout << "Durabilidade: " << equipamentos.at(i)->getResistance() << endl;
        cout << "Peso: " << equipamentos.at(i)->getWeight() << endl;
        cout << "Dano extra: " << equipamentos.at(i)->getExdamage() << endl;
        cout << "Defesa extra: " << equipamentos.at(i)->getExdefense() << endl;
        cout << "alcance: " << equipamentos.at(i)->getRange() << endl;
        if (LongRange *longweapon = dynamic_cast<LongRange*>(equipamentos.at(i))) cout << "Municao: "  << longweapon->getCargo() << endl;
        bar();
        wait(1000);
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
    cout << "Ao entrar na guilda voce ve 4 membros prontos para se juntar a voce em sua missao!" << endl;
    printPlayers(choices);

    int troca;
    cout << "Qual se juntara a sua aventura?" << endl;
    do {
        cout << "1: " << choices.at(0)->getName() << endl;
        cout << "2: " << choices.at(1)->getName() << endl;
        cout << "3: " << choices.at(2)->getName() << endl;
        cout << "4: " << choices.at(3)->getName() << endl;
        cin >> troca;

    } while (troca < 1 || troca > 4);

    party.push_back(choices.at(troca-1));
    choices.erase(choices.begin() + troca - 1);

    cout << "E quem sera seu segundo parceiro?" << endl;
    do {
       cout << "1: " << choices.at(0)->getName() << endl;
       cout << "2: " << choices.at(1)->getName() << endl;
       cout << "3: " << choices.at(2)->getName() << endl;
       cin >> troca;

    } while (troca < 1 || troca > 3);

    party.push_back(choices.at(troca-1));
    choices.erase(choices.begin() + troca - 1);

    for (size_t i = 0; i < choices.size(); i++) {
        delete(choices.at(i));
    }

    choices.clear();
}

int choosehand(void)
{
    int escolha = 99;
    cout << "Com qual(is) mao(s) voce ira atacar: \n";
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
    partyy.player = true;

    wait(6000);
    clear_screen();
    cout << "Obrigado! Nobre aventureiro, eh um grande prazer te-lo aqui conosco!\n";
    cout << "Voce esta convocado para um missao no interior da floresta! Que otimo eh a sua primeira missao\n";
    cout << "\n\nAtencao para o objetivo da missao:\n";
    cout << "   Encontrar os goblins\n";
    cout << "   Exterminar os goblins\n";
    cout << "   Garantir a sobrevivencia e o bem-estar dos camponeses\n";
    cout << "Boa sorte!\n";
    wait(7000);
    clear_screen();
    bar();
    screentreesway();
    bar();
    cout << "Eh uma bela vista. Voce nota.\n";
    bar();
    wait(5000);
    clear_screen();
    bar();
    houses();
    bar();
    cout << "Voce percebe uma vila, parece vazia, deveria ter pessoas por aqui...\n";
    bar();
    wait(5000);
    clear_screen();
    bar();
    longgoblin();
    bar();
    cout << "Voce avistou seus inimigos, ataque-os!!\n";
    wait(4000);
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
        cout << "Tem " << goblins.size() << " faltando" << endl;
        
        int g = rand() % goblins.size();
        while(player.getLife() > 0 && goblins.at(g)->getLife() > 0){
            bar();
            cout << "Vida do player: " << player.getLife() << " | " << "Vida do oponente:" << goblins.at(g)->getLife() << endl;
            bar();
            int mao = choosehand();
            cout << "Ataque do player: " << player.attack(*goblins.at(g), mao) << endl;
            bar();
            cout << "Ataque do Goblin: " << goblins.at(g)->attack(player, (rand() % 2) + 1) << endl;
            bar();
            wait(2000);
            clear_screen();
        }

        if(goblins.at(g)->getLife() <= 0){  
            deadgoblin();
            wait(2000);
            clear_screen();
            delete goblins.at(g);
            goblins.erase(goblins.begin() + g);
            cout << "goblin morto" << endl;
        }

        if(player.getLife() <= 0){
            for(size_t i = 0; i < goblins.size(); i++){
                delete goblins.at(i);
            }
            goblins.clear();
        }  
    }

    if(player.getLife() <= 0){
        partyy.player = false;
        cout << "Que isso jogador, mas ja?\n";
        cout << "Infelizmente sua jornada termina aqui, os camponeses perdem a vida, e a vila...\n";
        wait(3000);
        cout << "A cidade queima pela chegada de um dragao, pois nao houve quem os salvesse.\n";
        wait(4000);
        partyy.player = false;
    }
    return partyy;
}

team mission2(vector<Player*>& players){
    team partyy;
    partyy.player = true;

    wait(5000);
    clear_screen();
    cout << "Obrigado! Nobre aventureiro, eh um grande prazer te-lo aqui conosco novamente!\n";
    cout << "Vejo que trouxe novos aventureiros!\n";
    cout << "Voces estao convocados para uma missao de resgate! Os monges do monasterio estao sendo atacados! Cuidado sao tropas inimigas!\n";
    cout << "\n\nAtencao para o objetivo da missao:\n";
    cout << "   Ir ao Monasterio\n";
    cout << "   Interceptar as tropas inimigas\n";
    cout << "   Eliminar as tropas inimigas\n";
    cout << "   Garantir a sobrevivencia e o bem-estar dos monges\n";
    cout << "Boa sorte!\n";
    wait(15000);
    clear_screen();
    bar();
    montainway();// tem que mudarr daqui pra baixo
    bar();
    cout << "Eh uma bela vista. Voce nota.\n";
    bar();
    wait(5000);
    clear_screen();
    bar();
    riverway();
    bar();
    cout << "Apenas um rio tranquilo...\n";
    bar();
    wait(4000);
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
        new Knight("Claudio", (rand() % 31) + 20, (rand() % 11) + 20, (rand() % 11) + 20, 3, (rand() % 10) + 20, new LongSword("Adaga de ferro", (rand() % 5) + 20, (rand() % 10) + 10, (rand() % 300) + 120, 2, 1), new SquareShield("Escudo de couro", 20, (rand() % 51) + 10, (rand() % 1321) + 590, 1, 1), new Armor("armadura de malha", (rand() % 2000) + 250, 1, (rand() % 50) + 50)), 
        new Murder("Gepeto", (rand() % 31) + 20, (rand() % 11) + 20, (rand() % 11) + 20, 3, (rand() % 10) + 20, new Daggers("Adaga de ferro", (rand() % 5) + 20, (rand() % 10) + 10, (rand() % 300) + 120, 2, 1), new Daggers("Adaga de pedra", 20, (rand() % 51) + 10, (rand() % 1321) + 590, 1, 1), new Armor("armadura de malha", (rand() % 2000) + 250, 1, (rand() % 50) + 50)), 
        new Warrior("Groku", (rand() % 31) + 20, (rand() % 11) + 20, (rand() % 11) + 20, 3, (rand() % 10) + 20, 35, new SimpleAxe("Machado de prata", (rand() % 10) + 20, (rand() % 10) + 10, (rand() % 300) + 120, 2, 1), new Shield("Escudo de couro", 20, (rand() % 51) + 10, (rand() % 1321) + 590, 1, 1), new Armor("armadura de malha", (rand() % 2000) + 250, 1, (rand() % 50) + 50)), 
        new Spearman("Codo", (rand() % 31) + 20, (rand() % 11) + 20, (rand() % 11) + 20, 3, 3, (rand() % 10) + 20, new Lancer("Lanca de pedra", (rand() % 5) + 20, (rand() % 10) + 10, (rand() % 300) + 120, 2, 1), nullptr, new Armor("armadura de malha", (rand() % 2000) + 250, 1, (rand() % 50) + 50)),
        new Murder("Copiloto", (rand() % 31) + 20, (rand() % 11) + 20, (rand() % 11) + 20, 3, (rand() % 10) + 20, new Daggers("Adaga de aco", (rand() % 5) + 20, (rand() % 10) + 10, (rand() % 300) + 120, 2, 1), nullptr, new Armor("armadura de malha", (rand() % 2000) + 250, 1, (rand() % 50) + 50))
    };
    while(!tropas.empty()){
        cout << "Faltam " << tropas.size() << " inimigos!" << endl;
        int g = rand() % tropas.size();
        while(players.at(0)->getLife() > 0 && tropas.at(g)->getLife() > 0){
            if (dynamic_cast<Knight*>(tropas.at(g))) esword();
            if (dynamic_cast<Murder*>(tropas.at(g))) edaggers();
            if (dynamic_cast<Warrior*>(tropas.at(g))) eaxe();
            if (dynamic_cast<Spearman*>(tropas.at(g))) espear();
            bar();
            cout << "Vida do player: " << players.at(0)->getLife() << " | " << "Vida do oponente(" << tropas.at(g)->getName() <<"): " << tropas.at(g)->getLife() << endl;
            if(players.at(1)->getLife() > 0){
                cout << "Vida do " << players.at(1)->getName() << ": " << players.at(1)->getLife() << endl;
            }

            if(players.at(2)->getLife() > 0){
                cout << "Vida do " << players.at(2)->getName() << ": " << players.at(2)->getLife() << endl;
            }

            int mao = choosehand();
            bar();
            cout << "Ataque do player: " << players.at(0)->attack(*tropas.at(g), mao) << endl;
            bar();
            cout << "Ataque do oponente: " << tropas.at(g)->attack(*players.at(0), (rand() % 3) + 1) << endl;
            bar();
            wait(1000);
            
            int teammatechoose = (rand() % 2) + 1;    
            if(players.at(teammatechoose)->getLife() > 0){
                bar();
                if (Cleric *clerigo = dynamic_cast<Cleric*>(players.at(teammatechoose))) {
                    int decision;
                    cout << "Deseja que o " << players.at(teammatechoose)->getName() << " te cure ou ataque o oponente?" << endl;
                    cout << "1) Cure :: 2) Ataque" << endl;
                    do {
                        cin >> decision;
                    } while (decision != 1 && decision != 2);

                    if (decision == 1) {
                        clerigo->healing(*players.at(0), 70);
                        cout << players.at(teammatechoose)->getName() << " te curou em 70 hp" << endl;
                    }
                    if (decision == 2 ){
                        mao = choosehand();
                        cout << "Ataque do " << players.at(teammatechoose)->getName() << ": " << players.at(teammatechoose)->attack(*tropas.at(g), mao) << endl;
                        bar();
                        cout << "Ataque do oponente: " << tropas.at(g)->attack(*players.at(teammatechoose), (rand() % 3) + 1) << endl;
                        bar();
                    }

                } else {
                    mao = choosehand();
                    cout << "Ataque do " << players.at(teammatechoose)->getName() << ": " << players.at(teammatechoose)->attack(*tropas.at(g), mao) << endl;
                    bar();
                    cout << "Ataque do oponente: " << tropas.at(g)->attack(*players.at(teammatechoose), (rand() % 3) + 1) << endl;
                    bar();
                }
            } else {
                if(teammatechoose == 1) teammatechoose = 2;
                else teammatechoose = 1;
                if(players.at(teammatechoose)->getLife() > 0){
                    bar();
                    mao = choosehand();
                    cout << "Ataque do " << players.at(teammatechoose)->getName() << ": " << players.at(teammatechoose)->attack(*tropas.at(g), mao) << endl;
                    bar();
                    cout << "Ataque do oponente: " << tropas.at(g)->attack(*players.at(teammatechoose), (rand() % 3) + 1) << endl;
                    bar();
                }
            }
            wait(1000);
            clear_screen();
        }
        if(tropas.at(g)->getLife() <= 0){  
            wait(1000);
            clear_screen();
            delete tropas.at(g);
            tropas.erase(tropas.begin() + g);
            cout << "Oponente morto!" << endl;
        }
        if(players.at(0)->getLife() <= 0){
            for(size_t i = 0; i < tropas.size(); i++){
                delete tropas.at(i);
                tropas.erase(tropas.begin() + i);}
        }
        
    }
    if(players.at(0)->getLife() <= 0){
        partyy.player = false;
        cout << "Que isso jogador, mas ja?\n";
        cout << "Infelizmente sua jornada termina aqui, os monges perdem o monasterio, e a vila...\n";
        wait(3000);
        cout << "A cidade queima pela chegada de um dragao, pois nao houve quem os salvesse.\n";
        wait(4000);
        partyy.player = false;
    }
    return partyy;
}