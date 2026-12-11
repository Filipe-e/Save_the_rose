#include "allIncludes.hpp"

int main()
{
    vector<Player*> players;
    team party;
    int milestone;

    clear_screen();

    if(fs::exists("./save/player/atributes.txt")) {
        int opc;
        do {
            cout << "Tem algum jogo salvo que deseja continuar?" << endl;
            cout << "1. Continuar :: 2. Comecar um novo jogo" << endl;
            cin >> opc;
        } while (opc != 1 && opc != 2);

        if (opc == 1) {
            players.push_back(loadPlayer("player"));
            players.at(0)->equipArmor(loadArmor("player"));
            players.at(0)->equipPrimaryWeapon(loadWeapon("primary_weapon", "player"));
            players.at(0)->equipSecondaryWeapon(loadWeapon("secondary_weapon", "player"));
            milestone = loadMission();
            cout << "Player carregado" << endl;

            if (2 <= milestone) {
                players.push_back(loadPlayer("teammate_1"));
                players.at(1)->equipArmor(loadArmor("teammate_1"));
                players.at(1)->equipPrimaryWeapon(loadWeapon("primary_weapon", "teammate_1"));
                players.at(1)->equipSecondaryWeapon(loadWeapon("secondary_weapon", "teammate_1"));
                cout << "teammate_1 carregado" << endl;
            }

            if (2 <= milestone) {
                players.push_back(loadPlayer("teammate_2"));
                players.at(2)->equipArmor(loadArmor("teammate_2"));
                players.at(2)->equipPrimaryWeapon(loadWeapon("primary_weapon", "teammate_2"));
                players.at(2)->equipSecondaryWeapon(loadWeapon("secondary_weapon", "teammate_2"));
                cout << "teammate_2 carregado" << endl;
            }
        }

        if (opc == 2) {
            cout << "Sua historia comeca com voce, andando calmamente pelas ruas da cidade, estava um dia lindo, sem nuvens no ceu." << endl;
            cout << "Ate que um guarda vem correndo e esbarra em voce esbaforido. Ele esta muito tenso e preocupado." << endl;
            cout << "Voce pergunta: \"Por que esta tao preocupado guarda, aconteceu alguma coisa?\"" << endl;
            cout << "Ele responde ofegante: \"O vilarejo ao sul esta sendo atacado por muitos goblins e ja nao temos mais pessoal o suficiente para enfrenta-los, voce pode nos ajudar?" << endl;
            cout << "voce aceita ajudar as pessoas do vilarejo?" << endl;
            cout << "1. Sim, eu nasci para uma aventura assim!" << endl;
            cout << "2. Nao, valeu, to legal" << endl;
            int chamado;
            do {
                cin >> chamado;
                cin.ignore();
            } while (chamado != 1 && chamado != 2);

            if (chamado == 2) {
                cout << "Voce ignora o chamado e o vilarejo e pilhado pelos goblins!" << endl;
                wait(2000);
                cout << "Tempos depois voce fica sabendo que o monasterio da regiao foi invadido e agora seu reino esta em guerra!" << endl;
                wait(2000);
                cout << "No apice da guerra, com sua cidade sendo invadida pelos inimigos do reino, voce ve uma imagem horripilante" << endl;
                wait(2000);
                cout << "Um enorme dragao aparece na sua frente. Voce nao teve tempo de fugir ou lutar." << endl;
                wait(2000);
                cout << "Assim acaba a historia do reino." << endl;
                wait(2000);
                cout << "sera que poderia ter sido difente? Ou seu destino ja estava selado?" << endl;
                wait(5000);
                return 0;
            }

            players.push_back(playerCreator());
            equipamentGiver(*players.at(0));

            party.player = true;
            party.teammate1 = false;
            party.teammate2 = false;
            milestone = 0;

            cout << "Salvando personagem" << endl;
            saveMission(milestone);
            savePlayer(*players.at(0), "player");
            saveWeapon(players.at(0)->getPrimaryWeapon(), "primary_weapon", "player");
            saveWeapon(players.at(0)->getSecondaryWeapon(), "secondary_weapon", "player");
            saveArmor(players.at(0)->getArmor(), "player");
        }
    } else {
        cout << "Sua historia comeca com voce, andando calmamente pelas ruas da cidade, estava um dia lindo, sem nuvens no ceu." << endl;
        cout << "Ate que um guarda vem correndo e esbarra em voce esbaforido. Ele esta muito tenso e preocupado." << endl;
        cout << "Voce pergunta: \"Por que esta tao preocupado guarda, aconteceu alguma coisa?\"" << endl;
        cout << "Ele responde ofegante: \"O vilarejo ao sul esta sendo atacado por muitos goblins e ja nao temos mais pessoal o suficiente para enfrenta-los, voce pode nos ajudar?" << endl;
        cout << "voce aceita ajudar as pessoas do vilarejo?" << endl;
        cout << "1. Sim, eu nasci para uma aventura assim!" << endl;
        cout << "2. Nao, valeu, to legal" << endl;
        int chamado;
        do {
            cin >> chamado;
            cin.ignore();
        } while (chamado != 1 && chamado != 2);
        if (chamado == 2) {
            cout << "Voce ignora o chamado e o vilarejo e pilhado pelos goblins!" << endl;
            wait(2000);
            cout << "Tempos depois voce fica sabendo que o monasterio da regiao foi invadido e agora seu reino esta em guerra!" << endl;
            wait(2000);
            cout << "No apice da guerra, com sua cidade sendo invadida pelos inimigos do reino, voce ve uma imagem horripilante" << endl;
            wait(2000);
            cout << "Um enorme dragao aparece na sua frente. Voce nao teve tempo de fugir ou lutar." << endl;
            wait(2000);
            cout << "Assim acaba a historia do reino." << endl;
            wait(2000);
            cout << "sera que poderia ter sido difente? Ou seu destino ja estava selado?" << endl;
            wait(5000);
            return 0;
        }
        
        players.push_back(playerCreator());
        equipamentGiver(*players.at(0));

        party.player = true;
        party.teammate1 = false;
        party.teammate2 = false;
        milestone = 0;

        cout << "Salvando personagem" << endl;
        saveMission(milestone);
        savePlayer(*players.at(0), "player");
        saveWeapon(players.at(0)->getPrimaryWeapon(), "primary_weapon", "player");
        saveWeapon(players.at(0)->getSecondaryWeapon(), "secondary_weapon", "player");
        saveArmor(players.at(0)->getArmor(), "player");
    }

    if (milestone == -1) return 1;

    if (milestone < 1) {
        party = mission1(*players.at(0));
        if (!party.player) return 0;
        milestone = 1;
        cout << "salvando progresso" << endl;
        saveMission(milestone);
        savePlayer(*players.at(0), "player");
        saveWeapon(players.at(0)->getPrimaryWeapon(), "primary_weapon", "player");
        saveWeapon(players.at(0)->getSecondaryWeapon(), "secondary_weapon", "player");
        saveArmor(players.at(0)->getArmor(), "player");
    }

    if (milestone < 2) {
        cout << "Apos derrotar os goblins voce volta para a cidade e eh recebido por um grupo de guardas." << endl;
        wait(2000);
        cout << "Muito agradecidos eles te chamam e te conduzem ate a guilda, um lugar onde bravos aventureiros se juntam para manter a paz e ajudar os necessitados." << endl;
        wait(2000);
        cout << "Voce ja ouviu falarem da guilda antes, parecia um lugar onde bravos herois eram formados." << endl;
        wait(2000);
        cout << "E agora voce foi convidado para participar de mais missoes com eles!" << endl;
        wait(2000);
        partyAssembler(players);
        wait(2000);
        milestone = 2;
        cout << "salvando progresso" << endl;
        saveMission(milestone);
        savePlayer(*players.at(0), "player");
        saveWeapon(players.at(0)->getPrimaryWeapon(), "primary_weapon", "player");
        saveWeapon(players.at(0)->getSecondaryWeapon(), "secondary_weapon", "player");
        saveArmor(players.at(0)->getArmor(), "player");
        savePlayer(*players.at(1), "teammate_1");
        saveWeapon(players.at(1)->getPrimaryWeapon(), "primary_weapon", "teammate_1");
        saveWeapon(players.at(1)->getSecondaryWeapon(), "secondary_weapon", "teammate_1");
        saveArmor(players.at(1)->getArmor(), "teammate_1");
        savePlayer(*players.at(2), "teammate_2");
        saveWeapon(players.at(2)->getPrimaryWeapon(), "primary_weapon", "teammate_2");
        saveWeapon(players.at(2)->getSecondaryWeapon(), "secondary_weapon", "teammate_2");
        saveArmor(players.at(2)->getArmor(), "teammate_2");
    }   

    if (milestone < 3) {
        cout << "Apos se juntar com novos companheiros voce sai da guilda e se depara novamente com o mesmo guarda que te chamou para a primeira missao." << endl;
        wait(2000);
        party = mission2(players);
        if (!party.player) return 0;
        milestone = 3;
        cout << "salvando progresso" << endl;
        saveMission(milestone);
        savePlayer(*players.at(0), "player");
        saveWeapon(players.at(0)->getPrimaryWeapon(), "primary_weapon", "player");
        saveWeapon(players.at(0)->getSecondaryWeapon(), "secondary_weapon", "player");
        saveArmor(players.at(0)->getArmor(), "player");
        savePlayer(*players.at(1), "teammate_1");
        saveWeapon(players.at(1)->getPrimaryWeapon(), "primary_weapon", "teammate_1");
        saveWeapon(players.at(1)->getSecondaryWeapon(), "secondary_weapon", "teammate_1");
        saveArmor(players.at(1)->getArmor(), "teammate_1");
        savePlayer(*players.at(2), "teammate_2");
        saveWeapon(players.at(2)->getPrimaryWeapon(), "primary_weapon", "teammate_2");
        saveWeapon(players.at(2)->getSecondaryWeapon(), "secondary_weapon", "teammate_2");
        saveArmor(players.at(2)->getArmor(), "teammate_2");
    }

    //epílogo:
    if (milestone == 3){
        cout << "Apos mais uma missao bem sucedida, voce e seu grupo retornam para a cidade para descancar" << endl;
        wait(2000);
        cout << "Mas no meio do caminho passando pelas montanhas voces escutam um rugido enorme!" << endl;
        wait(2000);
        cout << "Aos poucos voce ve surgindo nas montanhas, um enorme dragao, com olhos amarelos vibrantes e escamas vermelhas parecendo brasas ardentes." << endl;
        wait(2000);
        cout << "Ele esta indo em direcao a cidade! Sera que existe alguma chance de enfrentarem o dragao?" << endl;
        wait(3000);
        cout << "Ou sera que eh o fim do reino?" << endl;
        wait(4000);

        clear_screen();
        dragoneyes();
        wait(4000);
        clear_screen();
    }
    //pré missão: player volta pra guilda etc, etc...
    //teamManeger(players);

    return 0;
}