#include "allIncludes.hpp"

int main()
{
    vector<Player*> players;
    team party;
    int milestone;

    if(fs::exists("./save/player/atributes.txt")) {
        int opc;
        do {
            cout << "Tem algum jogo salvo que deseja continuar?" << endl;
            cout << "1. Continuar :: 2. Começar um novo jogo" << endl;
        } while (opc != 1 || opc != 2);

        if (opc == 1) {
            players.push_back(loadPlayer("player"));
            players.push_back(loadPlayer("teammate_1"));
            players.push_back(loadPlayer("teammate_2"));

            players.at(0)->equipArmor(loadArmor("player"));
            players.at(0)->equipPrimaryWeapon(loadWeapon("primary_weapon", "player"));
            players.at(0)->equipSecondaryWeapon(loadWeapon("secondary_weapon", "player"));

            players.at(1)->equipArmor(loadArmor("teammate_1"));
            players.at(1)->equipPrimaryWeapon(loadWeapon("primary_weapon", "teammate_1"));
            players.at(1)->equipSecondaryWeapon(loadWeapon("secondary_weapon", "teammate_1"));

            players.at(2)->equipArmor(loadArmor("teammate_2"));
            players.at(2)->equipPrimaryWeapon(loadWeapon("primary_weapon", "teammate_2"));
            players.at(2)->equipSecondaryWeapon(loadWeapon("secondary_weapon", "teammate_2"));

            milestone = loadMission();
        }

        if (opc == 2) {
            players.push_back(playerCreator());
            equipamentGiver(*players.at(0));

            party.player = true;
            party.teammate1 = false;
            party.teammate2 = false;
            milestone = 0;

            cout << "Salvando personagem" << endl;

            saveMission(milestone);
            savePlayer(*players.at(0), "player");
        }
    } else {
        players.push_back(playerCreator());
        equipamentGiver(*players.at(0));

        party.player = true;
        party.teammate1 = false;
        party.teammate2 = false;
        milestone = 0;

        cout << "Salvando personagem" << endl;
    }

    if (milestone == -1) return 1;

    

    if(milestone < 1) {
        party = mission1(*players.at(0));
    }

    cout << "salvando progresso" << endl;




    return 0;
}