#ifndef CLASSES_HPP
#define CLASSES_HPP

//basic includes
#include <iostream>
#include <vector>
#include <string>

//our includes
#include "../screens/screensWeapons.hpp"
#include "itens.hpp"

using namespace std;

//base class
class Player{
    protected:
        string name;
        double life;
        double baseDamage;
        double resistance;
        int weight;
        int coins;
        Equipment* PrimaryWeapon;
        Equipment* SecondaryWeapon;
        Armor* armor;
        //vector<Itens*>* itens; 

    public:
        Player(string name="\0", double life=1.0, double baseDamage=0.0, double resistance=0.0, int weight = 2, int coins = 0, 
                Equipment* PrimaryWeapon = nullptr, Equipment* SecondaryWeapon = nullptr, Armor* armor = nullptr) //, vector<Itens*>* itens = nullptr)
           : name(name), life(life), baseDamage(baseDamage), resistance(resistance), weight(weight), coins(coins), PrimaryWeapon(PrimaryWeapon), SecondaryWeapon(SecondaryWeapon), armor(armor)//, itens(itens)
        {}

        virtual ~Player(){
            delete PrimaryWeapon;
            delete SecondaryWeapon;
            delete armor;
        }

        virtual const int getId() {
            return 0;
        }

        const string& getName(){ 
            return name; 
        }
        const double getLife(){
            return life; 
        }
        const double getBaseDamage(){
            return baseDamage; 
        }
        const double getResistance(){
            return resistance;
        }
        const int getWeight(){
            return weight; 
        }
        const int getCoins(){
            return coins; 
        }
        Equipment *getPrimaryWeapon(){
            return PrimaryWeapon;
        }
        Equipment *getSecondaryWeapon(){
            return SecondaryWeapon;
        }
        Armor *getArmor(){
            return armor;
        }
        //vector<Itens*>* getItens(){
        //    return itens;
        //}

        virtual void setLife(double newlife) {
            life += newlife;
            if (life < 0) life = 0;
        }
        void setcoin(int coin){
            coins += coin;
            if(coins < 0) coins = 0;
        }
        void setDamage(double newdamage){ 
            baseDamage = newdamage; 
        }
        void setResistance(double newresistance){
            resistance = newresistance; 
        }

        void equipPrimaryWeapon(Equipment* newPrimaryWeapon){
            PrimaryWeapon = newPrimaryWeapon;
        }
        void equipSecondaryWeapon(Equipment* newSecondaryWeapon){
            SecondaryWeapon = newSecondaryWeapon;
        }
        void equipArmor(Armor* newArmor){
            armor = newArmor;
        }

        bool state(){
            return life > 0; 
        }
        
        virtual double defense(double damage_sustained) {
            damage_sustained -= resistance;
            if(damage_sustained < 0 ) return 0;
            return damage_sustained;
        }

        virtual double attack(Player& target, int hand) {
            double actual_damage = target.defense(baseDamage);
            target.setLife(-actual_damage);
            return actual_damage;
        }
};

//specialized classes
class Archer : public Player{
    private: 
        bool doubleShoot;

    public:
        Archer(string name="\0", double life=1.0, double baseDamage=0.0, double resistance=0.0, int weight = 2, int coins = 0,
                    Equipment* PrimaryWeapon = nullptr, Equipment* SecondaryWeapon = nullptr, Armor* armor = nullptr)//, vector<Itens*>* itens = nullptr) 
            : Player(name, life, baseDamage, resistance, weight, coins, PrimaryWeapon, SecondaryWeapon, armor)//, itens)
        {}

        const double getRange(){
            if(PrimaryWeapon && PrimaryWeapon->getName().find("Bow") != string::npos) return PrimaryWeapon->getRange()*1.5;
            if(SecondaryWeapon && SecondaryWeapon->getName().find("Bow") != string::npos) return SecondaryWeapon->getRange()*1.5;
            if(PrimaryWeapon && PrimaryWeapon->getName().find("Crossbow") != string::npos) return PrimaryWeapon->getRange()*1.5;
            if(SecondaryWeapon && SecondaryWeapon->getName().find("Crossbow") != string::npos) return SecondaryWeapon->getRange()*1.5;
            return 0;
        }

        const int getId() {
            return 1;
        }

        bool doubleShootting() { 
            return (rand() % 3) == 1; 
        }

        void try_doubleShootting(bool upoff){ 
            doubleShoot = upoff;
        }
        
        double defense(double damage_sustained, int weapon) {
            //try defense
            switch (weapon){
                //defende com a primaria
                case 1:
                    //verifica existencia de arma
                    if(PrimaryWeapon == nullptr) break;

                    //verifica se a arma ainda tem resistencia
                    if (PrimaryWeapon->status()) {
                        damage_sustained -= PrimaryWeapon->getExdefense();

                        //verifica maestria de armas
                        if(PrimaryWeapon->getName().find("Bow") != string::npos){ 
                            PrimaryWeapon->deterioration(PrimaryWeapon->getExdefense()/2);
                            break;
                        }else{
                            if(PrimaryWeapon->getName().find("Crossbow") != string::npos){ 
                                PrimaryWeapon->deterioration(PrimaryWeapon->getExdefense()/2);
                                break;
                            }
                        }
                        PrimaryWeapon->deterioration(PrimaryWeapon->getExdefense());
                    }
                    break;

                //defende com a secundaria
                case 2:
                    //verifica existencia de arma
                    if(SecondaryWeapon == nullptr) break;

                    //verifica se a arma ainda tem resistencia
                    if (SecondaryWeapon->status()) {
                        //verifica pose defensiva
                        damage_sustained -= SecondaryWeapon->getExdefense();

                        //verifica maestria de armas
                        if(SecondaryWeapon->getName().find("Bow") != string::npos){ 
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense()/2);
                            break;
                        }else{
                            if(SecondaryWeapon->getName().find("Crossbow") != string::npos){ 
                                SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense()/2);
                                break;
                            }
                        }
                        SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense());
                     
                    }
                    break;

                //defende com as duas armas
                case 3:
                    //verifica existencia de arma
                    if(PrimaryWeapon != nullptr){
                    
                        //verifica se a arma ainda tem resistencia
                        if (PrimaryWeapon->status()) {
                            //verifica pose defensiva
                            damage_sustained -= PrimaryWeapon->getExdefense();
                            
                            //verifica maestria de armas
                            if(PrimaryWeapon->getName().find("Bow") != string::npos){ 
                                PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage()/2);    
                            }else{
                                if(PrimaryWeapon->getName().find("Crossbow") != string::npos){ 
                                    PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage()/2);    
                                }else{
                                    PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage());
                                }
                            }
                        }
                    }
                    if(SecondaryWeapon == nullptr) break;
                    if (SecondaryWeapon->status()) {
                        damage_sustained -= SecondaryWeapon->getExdefense();
                        if(SecondaryWeapon->getName().find("Bow") != string::npos){ 
                                SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense()/2);
                                break;
                            }
                            else{
                                if(SecondaryWeapon->getName().find("Crossbow") != string::npos){ 
                                    SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense()/2);
                                    break;
                                }
                            }
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense());
                    }
                    break;

                default:
                    break;
            }
            // Armor actions
            if(armor != nullptr){
                if (damage_sustained > 0 && armor->status_armor()) {
                    damage_sustained -= armor->getResistance();
                    armor->deterioration(armor->getResistance());
                }
            }
            // Base Resistence
            if (damage_sustained > 0) {
                damage_sustained -= resistance;
                if (damage_sustained > 0) return damage_sustained;
            }
            return 0;
        }

        double attack(Player& target, int weapon) {
            double damage = baseDamage;
            
            switch (weapon){
                case 1:
                    if(PrimaryWeapon == nullptr) break;
                    if (PrimaryWeapon->status()) {
                        PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage()); 
                        if(LongRange *longweapon = dynamic_cast<LongRange*>(PrimaryWeapon)){ 
                            damage += longweapon->shoot();
                            if(doubleShoot) damage += longweapon->shoot();
                            break;
                        }
                        damage += PrimaryWeapon->getExdamage();
                    }
                    break;
                case 2:
                    if(SecondaryWeapon == nullptr) break;
                    if (SecondaryWeapon->status()) {
                        SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage()); 
                        if(LongRange *longweapon = dynamic_cast<LongRange*>(SecondaryWeapon)){ 
                            damage += longweapon->shoot();
                            if(doubleShoot) damage += longweapon->shoot();
                            break;
                        }
                        damage += SecondaryWeapon->getExdamage();
                    }
                    break;
                case 3:
                    if(PrimaryWeapon != nullptr){
                        if (PrimaryWeapon->status()) {
                            PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage());
                            if(LongRange *longweapon = dynamic_cast<LongRange*>(PrimaryWeapon)){ 
                                damage += longweapon->shoot();
                                if(doubleShoot) damage += longweapon->shoot();
                            }
                            else{
                                damage += PrimaryWeapon->getExdamage();
                            }
                        }
                    }
                    if(SecondaryWeapon == nullptr) break;
                    if (SecondaryWeapon->status()) {
                        SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage());
                        if(LongRange *longweapon = dynamic_cast<LongRange*>(SecondaryWeapon)){ 
                            damage += longweapon->shoot();
                            if(doubleShoot) damage += longweapon->shoot();
                            break;
                        }
                        damage += SecondaryWeapon->getExdamage();
                    }
                    break;
                default:
                    break;
            }
            damage = target.defense(damage);
            target.setLife(-damage);
            return damage;
        }
};

class Knight : public Player{
    private:
        bool defesenveStance;

    public:
        Knight(string name="\0", double life=1.0, double baseDamage=0.0, double resistance=0.0, int weight = 2, int coins = 0,
                    Equipment* PrimaryWeapon = nullptr, Equipment* SecondaryWeapon = nullptr, Armor* armor = nullptr)//, vector<Itens*>* itens = nullptr) 
            : Player(name, life, baseDamage, resistance, weight, coins, PrimaryWeapon, SecondaryWeapon, armor)//, itens)
        {}

        const int getId() {
            return 2;
        }

        bool defesenve_stance() { 
            return (rand() % 3) == 1; 
        }
        void turn_defesenve_stance(bool upoff){ 
            defesenveStance = upoff;
        }

        double defense(double damage_sustained, int weapon) {
            //try defense
            switch (weapon){
                //defende com a primaria
                case 1:
                    //verifica existencia de arma
                    if(PrimaryWeapon == nullptr) break;

                    //verifica se a arma ainda tem resistencia
                    if (PrimaryWeapon->status()) {
                        //verifica pose defensiva
                        if(defesenveStance && defesenve_stance()) damage_sustained -= (2 * PrimaryWeapon->getExdefense());
                        else damage_sustained -= PrimaryWeapon->getExdefense();

                        //verifica maestria de armas
                        if(PrimaryWeapon->getName().find("Sword") != string::npos){ 
                            PrimaryWeapon->deterioration(PrimaryWeapon->getExdefense()/2);
                            break;
                        }else{
                            if(PrimaryWeapon->getName().find("Shield") != string::npos){ 
                                PrimaryWeapon->deterioration(PrimaryWeapon->getExdefense()/2);
                                break;
                            }
                        }
                        PrimaryWeapon->deterioration(PrimaryWeapon->getExdefense());
                    }
                    break;

                //defende com a secundaria
                case 2:
                    //verifica existencia de arma
                    if(SecondaryWeapon == nullptr) break;

                    //verifica se a arma ainda tem resistencia
                    if (SecondaryWeapon->status()) {
                        //verifica pose defensiva
                        if(defesenveStance && defesenve_stance()) damage_sustained -= (2 * SecondaryWeapon->getExdefense());
                        else damage_sustained -= SecondaryWeapon->getExdefense();

                        //verifica maestria de armas
                        if(SecondaryWeapon->getName().find("Sword") != string::npos){ 
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense()/2);
                            break;
                        }else{
                            if(SecondaryWeapon->getName().find("Shield") != string::npos){ 
                                SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense()/2);
                                break;
                            }
                        }
                        SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense());
                     
                    }
                    break;

                //defende com as duas armas
                case 3:
                    //verifica existencia de arma
                    if(PrimaryWeapon != nullptr){
                    
                    //verifica se a arma ainda tem resistencia
                    if (PrimaryWeapon->status()) {
                        //verifica pose defensiva
                        if(defesenveStance && defesenve_stance()) damage_sustained -= (2 * PrimaryWeapon->getExdefense());
                        else damage_sustained -= PrimaryWeapon->getExdefense();
                        
                        //verifica maestria de armas
                        if(PrimaryWeapon->getName().find("Sword") != string::npos){ 
                                    PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage()/2);
                                    
                                }
                                else{
                                    if(PrimaryWeapon->getName().find("Shield") != string::npos){ 
                                        PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage()/2);
                                        
                                    }
                                    else{
                                        PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage());
                                    }
                                }
                        }
                    }
                    if(SecondaryWeapon == nullptr) break;
                    if (SecondaryWeapon->status()) {
                        if(defesenveStance && defesenve_stance()) damage_sustained -= (2 * SecondaryWeapon->getExdefense());
                        else damage_sustained -= SecondaryWeapon->getExdefense();
                        if(SecondaryWeapon->getName().find("Sword") != string::npos){ 
                                SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense()/2);
                                break;
                            }
                            else{
                                if(SecondaryWeapon->getName().find("Shield") != string::npos){ 
                                    SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense()/2);
                                    break;
                                }
                            }
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense());
                    }
                    break;
                default:
                    break;
            }
            // Armor actions
            if(armor != nullptr){
                if (damage_sustained > 0 && armor->status_armor()) {
                    damage_sustained -= armor->getResistance();
                    armor->deterioration(armor->getResistance());
                }
            }
            // Base Resistence
            if (damage_sustained > 0) {
                damage_sustained -= resistance;
                if (damage_sustained > 0) return damage_sustained;
            }
            return 0;
        }

        double attack(Player& target, int weapon) {
            double damage = baseDamage;
            
            switch (weapon){
                case 1:
                    if(PrimaryWeapon == nullptr) break;
                    if (PrimaryWeapon->status()) {
                        if(LongRange *longweapon = dynamic_cast<LongRange*>(PrimaryWeapon)){ 
                            damage += longweapon->shoot();
                            PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage());
                            break;
                        }
                        damage += PrimaryWeapon->getExdamage(); 
                        if(defesenveStance){
                            if (defesenve_stance()) damage /= 2;
                        }
                        if(PrimaryWeapon->getName().find("Sword") != string::npos || PrimaryWeapon->getName().find("Shield") != string::npos){ 
                            PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage()/2);
                            break;
                        }
                        PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage());
                    }
                    break;
                case 2:
                    if(SecondaryWeapon == nullptr) break;
                    if (SecondaryWeapon->status()) {
                        if(LongRange *longweapon = dynamic_cast<LongRange*>(SecondaryWeapon)){ 
                            damage += longweapon->shoot();
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage());
                            break;
                        }
                        damage += SecondaryWeapon->getExdamage(); 
                        if(defesenveStance){
                            if (defesenve_stance()) damage /= 2;
                        }
                        if(SecondaryWeapon->getName().find("Sword") != string::npos || SecondaryWeapon->getName().find("Shield") != string::npos){ 
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage()/2);
                            break;
                        }
                        SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage());
                    }
                    break;
                case 3:
                    if(PrimaryWeapon != nullptr){
                        if (PrimaryWeapon->status()) {
                            if(LongRange *longweapon = dynamic_cast<LongRange*>(PrimaryWeapon)){ 
                                damage += longweapon->shoot();
                                PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage());
                            }
                            else {
                                damage += PrimaryWeapon->getExdamage(); 
                                if(defesenveStance){
                                    if (defesenve_stance()) damage /= 2;
                                }
                                if(PrimaryWeapon->getName().find("Sword") != string::npos || PrimaryWeapon->getName().find("Shield") != string::npos){ 
                                    PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage()/2);   
                                }
                                else{
                                    PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage());
                                }
                            }
                        }
                    }
                    if(SecondaryWeapon == nullptr) break;
                    if (SecondaryWeapon->status()) {
                        if(LongRange *longweapon = dynamic_cast<LongRange*>(SecondaryWeapon)){ 
                            damage += longweapon->shoot();
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage());
                            break;
                        }
                        damage += SecondaryWeapon->getExdamage(); 
                        if(defesenveStance){
                            if (defesenve_stance()) damage /= 2;
                        }
                        if(SecondaryWeapon->getName().find("Sword") != string::npos || SecondaryWeapon->getName().find("Shield") != string::npos){ 
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage()/2);
                            break;
                        }
                        SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage());
                    }
                    break;
                default:
                    break;
            }
            damage = target.defense(damage);
            target.setLife(-damage);
            return damage;
        }
};

class Murder : public Player{
    private:
        bool furtive;

    public:
        Murder(string name="\0", double life=1.0, double baseDamage=0.0, double resistance=0.0, int weight = 2, int coins = 0, 
                    Equipment* PrimaryWeapon = nullptr, Equipment* SecondaryWeapon = nullptr, Armor* armor = nullptr)//, vector<Itens*>* itens = nullptr) 
            : Player(name, life, baseDamage, resistance, weight, coins, PrimaryWeapon, SecondaryWeapon, armor)//, itens)
        {}

        const int getId() {
            return 3;
        }

        bool defesenve_futive(int w) { 
            return (rand() % w) < 2; 
        }
        void turn_futive(bool upoff){ 
            furtive = upoff;
        }

        double defense(double damage_sustained, int weapon) {
            // try defense
            if(furtive && defesenve_futive(weight)) return 0;
            damage_sustained *= 2;
            switch (weapon){
                case 1:
                    if(PrimaryWeapon == nullptr) break;
                    if (PrimaryWeapon->status()) {
                        damage_sustained -= PrimaryWeapon->getExdefense();
                        if(PrimaryWeapon->getName().find("daggers") != string::npos){ 
                                PrimaryWeapon->deterioration(PrimaryWeapon->getExdefense()/1.4);
                                break;
                            }
                            PrimaryWeapon->deterioration(PrimaryWeapon->getExdefense());
                    }
                    break;
                case 2:
                    if(SecondaryWeapon == nullptr) break;
                    if (SecondaryWeapon->status()) {
                    damage_sustained -= SecondaryWeapon->getExdefense();
                    if(SecondaryWeapon->getName().find("daggers") != string::npos){ 
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense()/1.4);
                            break;
                        }
                        SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense());
                    }
                    break;
                case 3:
                    if(PrimaryWeapon != nullptr){
                    if (PrimaryWeapon->status()) {
                        damage_sustained -= PrimaryWeapon->getExdefense();
                            if(PrimaryWeapon->getName().find("daggers") != string::npos){ 
                                PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage()/2);    
                            }
                            else{
                                PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage());
                            }
                        }
                    }
                    if(SecondaryWeapon == nullptr) break;
                    if (SecondaryWeapon->status()) {
                        damage_sustained -= SecondaryWeapon->getExdefense();
                        if(SecondaryWeapon->getName().find("daggers") != string::npos){ 
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense()/1.4);
                            break;
                        }
                        SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense());
                    }
                    break;
                default:
                    break;
            }
            // Armor actions
            if(armor != nullptr){
                if (damage_sustained > 0 && armor->status_armor()) {
                    damage_sustained -= armor->getResistance();
                    armor->deterioration(armor->getResistance());
                }
            }
            // Base Resistence
            if (damage_sustained > 0) {
                damage_sustained -= resistance;
                if (damage_sustained > 0) return damage_sustained;
            }
            return 0;
        }

        double attack(Player& target, int weapon) {
            double damage = baseDamage;
            
            switch (weapon){
                case 1:
                    if(PrimaryWeapon == nullptr) break;
                    if (PrimaryWeapon->status()) {
                        if(LongRange *longweapon = dynamic_cast<LongRange*>(PrimaryWeapon)){ 
                            damage += longweapon->shoot();
                            PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage());
                            break;
                        }
                        damage += PrimaryWeapon->getExdamage(); 
                        if(defesenve_futive(weight) && furtive) damage *= 2;
                        
                        if(PrimaryWeapon->getName().find("daggers") != string::npos){ 
                            PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage()/2);
                            break;
                        }
                        PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage());
                 
                    }
                    break;
                case 2:
                    if(SecondaryWeapon == nullptr) break;
                    if (SecondaryWeapon->status()) {
                        if(LongRange *longweapon = dynamic_cast<LongRange*>(SecondaryWeapon)){ 
                            damage += longweapon->shoot();
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage());
                            break;
                        }
                        damage += SecondaryWeapon->getExdamage(); 
                        if(defesenve_futive(weight) && furtive) damage *= 2;
                        if(SecondaryWeapon->getName().find("daggers") != string::npos){ 
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage()/2);
                            break;
                        }
                        SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage());
                 
                    }
                    break;
                case 3:
                    if(PrimaryWeapon != nullptr){
                        if (PrimaryWeapon->status()) {
                            if(LongRange *longweapon = dynamic_cast<LongRange*>(PrimaryWeapon)){ 
                                damage += longweapon->shoot();
                                PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage());
                            }
                            else {
                                damage += PrimaryWeapon->getExdamage(); 
                                if(defesenve_futive(weight) && furtive) damage *= 2;
                                if(PrimaryWeapon->getName().find("daggers") != string::npos){ 
                                    PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage()/2);
                                    
                                }
                                else{
                                    PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage());
                                }
                            }
                        }
                    }
                    if(SecondaryWeapon == nullptr) break;
                    if (SecondaryWeapon->status()) {
                        if(LongRange *longweapon = dynamic_cast<LongRange*>(SecondaryWeapon)){ 
                            damage += longweapon->shoot();
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage());
                            break;
                        }
                        damage += SecondaryWeapon->getExdamage(); 
                        if(defesenve_futive(weight) && furtive) damage *= 1.2;
                        if(SecondaryWeapon->getName().find("daggers") != string::npos){ 
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage()/2);
                            break;
                        }
                        SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage());
                    }
                    break;
                default:
                    break;
            }
            damage = target.defense(damage);
            target.setLife(-damage);
            return damage;
        }
};

class Spearman : public Player{
    private:
        double acceleration;

    public:
        Spearman(string name="\0", double life=1.0, double baseDamage=0.0, double resistance=0.0, int weight = 2, double acceleration = 1, int coins = 0,
                    Equipment* PrimaryWeapon = nullptr, Equipment* SecondaryWeapon = nullptr, Armor* armor = nullptr)//, vector<Itens*>* itens = nullptr) 
            : Player(name, life, baseDamage, resistance, weight, coins, PrimaryWeapon, SecondaryWeapon, armor)//, itens)
        , acceleration(acceleration){}

        const int getId() {
            return 4;
        }

        double getAcceleration(){
            return acceleration;
        }
        void rest() { 
            acceleration++; 
        }
        double impulse(){ 
            if(acceleration > 0 && (rand() % 3) == 1) return acceleration;
            return 1;
        }

        double defense(double damage_sustained, int weapon) {
            // try defense
            switch (weapon){
                case 1:
                    if(PrimaryWeapon == nullptr) break;
                    if (PrimaryWeapon->status()) {
                        damage_sustained -= PrimaryWeapon->getExdefense();
                        if(PrimaryWeapon->getName().find("lancer") != string::npos){ 
                                PrimaryWeapon->deterioration(PrimaryWeapon->getExdefense()/1.4);
                                break;
                            }
                            PrimaryWeapon->deterioration(PrimaryWeapon->getExdefense());
                    }
                    break;
                case 2:
                    if(SecondaryWeapon == nullptr) break;
                    if (SecondaryWeapon->status()) {
                        damage_sustained -= SecondaryWeapon->getExdefense();
                        if(SecondaryWeapon->getName().find("lancer") != string::npos){ 
                                SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense()/1.4);
                                break;
                            }
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense());
                     
                    }
                    break;
                case 3:
                    if(PrimaryWeapon != nullptr){
                        if (PrimaryWeapon->status()) {
                            damage_sustained -= PrimaryWeapon->getExdefense();
                            if(PrimaryWeapon->getName().find("lancer") != string::npos){ 
                                PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage()/2);
                            }
                            else{
                                PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage());
                            }   
                        }
                    }
                    if(SecondaryWeapon == nullptr) break;
                        if(SecondaryWeapon->status()){
                            damage_sustained -= SecondaryWeapon->getExdefense();
                            if(SecondaryWeapon->getName().find("lancer") != string::npos){ 
                                    SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense()/1.4);
                                    break;
                            }
                                SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense());
                    }
                    break;
                default:
                    break;
            }
            // Armor actions
            if(armor != nullptr){
                if (damage_sustained > 0 && armor->status_armor()) {
                    damage_sustained -= armor->getResistance();
                    armor->deterioration(armor->getResistance());
                }
            }
            // Base Resistence
            if (damage_sustained > 0) {
                damage_sustained -= resistance;
                if (damage_sustained > 0) return damage_sustained;
            }
            return 0;
        }

        double attack(Player& target, int weapon) {
            double damage = baseDamage;
            
            switch (weapon){
                case 1:
                    if(PrimaryWeapon == nullptr) break;
                    if (PrimaryWeapon->status()) {
                        if(LongRange *longweapon = dynamic_cast<LongRange*>(PrimaryWeapon)){ 
                            damage += longweapon->shoot();
                            PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage());
                            break;
                        }
                        damage += PrimaryWeapon->getExdamage(); 
                        damage *= impulse();
                        acceleration--;
                        if(acceleration < 1) acceleration = 1;
                        if(PrimaryWeapon->getName().find("lancer") != string::npos){ 
                            PrimaryWeapon->deterioration(PrimaryWeapon->getExdefense()/2);
                            break;
                        }
                        PrimaryWeapon->deterioration(PrimaryWeapon->getExdefense());
                    }
                    break;
                case 2:
                    if(SecondaryWeapon == nullptr) break;
                    if (SecondaryWeapon->status()) {
                        if(LongRange *longweapon = dynamic_cast<LongRange*>(SecondaryWeapon)){ 
                            damage += longweapon->shoot();
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage());
                            break;
                        }
                        damage += SecondaryWeapon->getExdamage(); 
                        damage *= impulse();
                        acceleration--;
                        if(acceleration < 1) acceleration = 1;
                        if(SecondaryWeapon->getName().find("lancer") != string::npos){ 
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense()/2);
                            break;
                        }
                        SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage());
                    }
                    break;
                case 3:
                    if(PrimaryWeapon != nullptr){
                        if (PrimaryWeapon->status()) {
                            if(LongRange *longweapon = dynamic_cast<LongRange*>(PrimaryWeapon)){ 
                                damage += longweapon->shoot();
                                PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage());
                            }
                            else {
                                damage += PrimaryWeapon->getExdamage(); 
                                damage *= impulse();
                                acceleration--;
                                if(acceleration < 1) acceleration = 1;
                                if(PrimaryWeapon->getName().find("lancer") != string::npos){ 
                                    PrimaryWeapon->deterioration(PrimaryWeapon->getExdefense()/2);
                                }
                                else {
                                    PrimaryWeapon->deterioration(PrimaryWeapon->getExdefense());
                                }
                            }
                        }
                    }
                    if(SecondaryWeapon == nullptr) break;
                    if (SecondaryWeapon->status()) {
                        if(LongRange *longweapon = dynamic_cast<LongRange*>(SecondaryWeapon)){ 
                            damage += longweapon->shoot();
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage());
                            break;
                        }
                        damage += SecondaryWeapon->getExdamage(); 
                        damage *= impulse();
                        acceleration--;
                        if(acceleration < 1) acceleration = 1;
                        if(SecondaryWeapon->getName().find("lancer") != string::npos){ 
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense()/2);
                            break;
                        }
                        SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage());
                    }
                    break;
                default:
                    break;
            }
            damage = target.defense(damage);
            target.setLife(-damage);
            return damage;
        }
};

class Warrior : public Player{
    private:
        double lifeRef;
    public:
        Warrior(string name="\0", double life=1.0, double baseDamage=0.0, double resistance=0.0, int weight = 2, int coins = 0, double lifeRef = 1, 
                    Equipment* PrimaryWeapon = nullptr, Equipment* SecondaryWeapon = nullptr, Armor* armor = nullptr)//, vector<Itens*>* itens = nullptr) 
            : Player(name, life, baseDamage, resistance, weight, coins, PrimaryWeapon, SecondaryWeapon, armor)//, itens)
            , lifeRef(life){}

        const int getId() {
            return 5;
        }

        const double getLifeRef(){
            return lifeRef;
        }

        void setLife(double newlife) override {
            if(life < (life+newlife)) lifeRef = life+newlife;
            life += newlife;
            if (life < 0) life = 0;
        }
        int berserker(){ 
            if(life < (lifeRef/3)) return 5;
            return 1;
        }

        double defense(double damage_sustained, int weapon) {
            // try defense
            if(berserker() == 1){
                switch (weapon){
                    case 1:
                        if(PrimaryWeapon == nullptr) break;
                        if (PrimaryWeapon->status()) {
                            damage_sustained -= PrimaryWeapon->getExdefense();
                            if(PrimaryWeapon->getName().find("Axe") != string::npos){ 
                                    PrimaryWeapon->deterioration(PrimaryWeapon->getExdefense()/1.4);
                                    break;
                                }
                                PrimaryWeapon->deterioration(PrimaryWeapon->getExdefense());
                        }
                        break;
                    case 2:
                        if(SecondaryWeapon == nullptr) break;
                        if (SecondaryWeapon->status()) {
                            damage_sustained -= SecondaryWeapon->getExdefense();
                            if(SecondaryWeapon->getName().find("Axe") != string::npos){ 
                                    SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense()/1.4);
                                    break;
                                }
                                SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense());
                            
                        }
                        break;
                    case 3:
                        if(PrimaryWeapon != nullptr){
                            if (PrimaryWeapon->status()) {
                                damage_sustained -= PrimaryWeapon->getExdefense();
                                if(PrimaryWeapon->getName().find("Axe") != string::npos){ 
                                    PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage()/2);
                                }
                                else{
                                    PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage());
                                }   
                            }
                        }
                        if(SecondaryWeapon == nullptr) break;
                            if(SecondaryWeapon->status()){
                                damage_sustained -= SecondaryWeapon->getExdefense();
                                if(SecondaryWeapon->getName().find("Axe") != string::npos){ 
                                        SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense()/1.4);
                                        break;
                                }
                                    SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense());
                        }
                        break;
                    default:
                        break;
                }
            }
            // Armor actions
            if(armor != nullptr){
                if (damage_sustained > 0 && armor->status_armor()) {
                    damage_sustained -= armor->getResistance();
                    armor->deterioration(armor->getResistance());
                }
            }
            // Base Resistence
            if (damage_sustained > 0) {
                damage_sustained -= resistance;
                if (damage_sustained > 0) return damage_sustained;
            }
            return 0;
        }

        double attack(Player& target, int weapon) {
            double damage = baseDamage;
            
            switch (weapon){
                case 1:
                    if(PrimaryWeapon == nullptr) break;
                    if (PrimaryWeapon->status()) {
                        if(LongRange *longweapon = dynamic_cast<LongRange*>(PrimaryWeapon)){ 
                            damage += longweapon->shoot();
                            PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage());
                            break;
                        }
                        damage += PrimaryWeapon->getExdamage(); 
                        damage *= berserker();
                        if(PrimaryWeapon->getName().find("Axe") != string::npos){ 
                            PrimaryWeapon->deterioration(PrimaryWeapon->getExdefense()/2);
                            break;
                        }
                        PrimaryWeapon->deterioration(PrimaryWeapon->getExdefense());
                    }
                    break;
                case 2:
                    if(SecondaryWeapon == nullptr) break;
                    if (SecondaryWeapon->status()) {
                        if(LongRange *longweapon = dynamic_cast<LongRange*>(SecondaryWeapon)){ 
                            damage += longweapon->shoot();
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage());
                            break;
                        }
                        damage += SecondaryWeapon->getExdamage(); 
                        damage *= berserker();
                        if(SecondaryWeapon->getName().find("Axe") != string::npos){ 
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense()/2);
                            break;
                        }
                        SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage());
                    }
                    break;
                case 3:
                    if(PrimaryWeapon != nullptr){
                        if (PrimaryWeapon->status()) {
                            if(LongRange *longweapon = dynamic_cast<LongRange*>(PrimaryWeapon)){ 
                                damage += longweapon->shoot();
                                PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage());
                            }
                            else {
                                damage += PrimaryWeapon->getExdamage(); 
                                damage *= berserker();
                                if(PrimaryWeapon->getName().find("Axe") != string::npos){ 
                                    PrimaryWeapon->deterioration(PrimaryWeapon->getExdefense()/2);
                                }
                                else{
                                    PrimaryWeapon->deterioration(PrimaryWeapon->getExdefense());
                                }
                            }
                        }
                    }
                    if(SecondaryWeapon == nullptr) break;
                    if (SecondaryWeapon->status()) {
                        if(LongRange *longweapon = dynamic_cast<LongRange*>(SecondaryWeapon)){ 
                            damage += longweapon->shoot();
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage());
                            break;
                        }
                        damage += SecondaryWeapon->getExdamage(); 
                        damage *= berserker();
                        if(SecondaryWeapon->getName().find("Axe") != string::npos){ 
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense()/2);
                            break;
                        }
                        SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage());
                    }
                default:
                    break;
            }
            damage = target.defense(damage);
            target.setLife(-damage);
            return damage;
        }
};

class Cleric : public Player{
    private:
        double faith;
    public:
        Cleric(string name="\0", double life=1.0, double baseDamage=0.0, double resistance=0.0, int weight = 2,  int coins = 0, double faith = 1,
                    Equipment* PrimaryWeapon = nullptr, Equipment* SecondaryWeapon = nullptr, Armor* armor = nullptr)//, vector<Itens*>* itens = nullptr) 
            : Player(name, life, baseDamage, resistance, weight, coins, PrimaryWeapon, SecondaryWeapon, armor)//, itens)
            , faith(faith){}


        const int getId() {
            return 6;
        }

        const double getFaith() {
            return faith;
        }

        void setLife(double newlife) override {
            if(newlife > 0) newlife *= 2;
            life += newlife;
            if (life < 0) life = 0;
        }
        void healing(Player& target, int heal){ 
            target.setLife(heal);
        }

        double defense(double damage_sustained, int weapon) {
            // try defense
            switch (weapon){
                case 1:
                    if(PrimaryWeapon == nullptr) break;
                    if (PrimaryWeapon->status()) {
                        damage_sustained -= PrimaryWeapon->getExdefense();    
                        PrimaryWeapon->deterioration(PrimaryWeapon->getExdefense());
                    }
                    break;
                case 2:
                    if(SecondaryWeapon == nullptr) break;
                    if (SecondaryWeapon->status()) {
                        damage_sustained -= SecondaryWeapon->getExdefense();
                        SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense());
                        
                    }
                    break;
                case 3:
                    if(PrimaryWeapon != nullptr){
                        if (PrimaryWeapon->status()) {
                            damage_sustained -= PrimaryWeapon->getExdefense();
                            PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage());   
                        }
                    }
                    if(SecondaryWeapon == nullptr) break;
                        if(SecondaryWeapon->status()){
                            damage_sustained -= SecondaryWeapon->getExdefense();
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense());
                    }
                    break;
                default:
                    break;
            }
            
            // Armor actions
            if(armor != nullptr){
                if (damage_sustained > 0 && armor->status_armor()) {
                    damage_sustained -= armor->getResistance();
                    armor->deterioration(armor->getResistance());
                }
            }
            // Base Resistence
            if (damage_sustained > 0) {
                damage_sustained -= resistance;
                if (damage_sustained > 0) return damage_sustained;
            }
            return 0;
        }

        double attack(Player& target, int weapon) {
            double damage = baseDamage;
            
            switch (weapon){
                case 1:
                    if(PrimaryWeapon == nullptr) break;
                    if (PrimaryWeapon->status()) {
                        if(LongRange *longweapon = dynamic_cast<LongRange*>(PrimaryWeapon)){ 
                            damage += longweapon->shoot();
                            PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage());
                            break;
                        }
                        damage += PrimaryWeapon->getExdamage(); 
                        PrimaryWeapon->deterioration(PrimaryWeapon->getExdefense());
                    }
                    break;
                case 2:
                    if(SecondaryWeapon == nullptr) break;
                    if (SecondaryWeapon->status()) {
                        if(LongRange *longweapon = dynamic_cast<LongRange*>(SecondaryWeapon)){ 
                            damage += longweapon->shoot();
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage());
                            break;
                        }
                        damage += SecondaryWeapon->getExdamage(); 
                        SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage());
                    }
                    break;
                case 3:
                    if(PrimaryWeapon != nullptr){
                        if (PrimaryWeapon->status()) {
                            if(LongRange *longweapon = dynamic_cast<LongRange*>(PrimaryWeapon)){ 
                                damage += longweapon->shoot();
                                PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage());
                            }
                            else {
                                damage += PrimaryWeapon->getExdamage(); 
                                PrimaryWeapon->deterioration(PrimaryWeapon->getExdefense());
                            }
                        }
                    }
                    if(SecondaryWeapon == nullptr) break;
                    if (SecondaryWeapon->status()) {
                        if(LongRange *longweapon = dynamic_cast<LongRange*>(SecondaryWeapon)){ 
                            damage += longweapon->shoot();
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage());
                            break;
                        }
                        damage += SecondaryWeapon->getExdamage(); 
                        SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense());
                    }
                default:
                    break;
            }
            damage = target.defense(damage);
            target.setLife(-damage);
            return damage;
        }
};


class Goblin : public Player{
    private:
        double liferef;
    public:
        Goblin(string name="\0", double life=1.0, double baseDamage=0.0, double resistance=0.0, int weight = 2,  int coins = 0,
                    Equipment* PrimaryWeapon = nullptr, Equipment* SecondaryWeapon = nullptr, Armor* armor = nullptr)//, vector<Itens*>* itens = nullptr) 
            : Player(name, life, baseDamage, resistance, weight, coins, PrimaryWeapon, SecondaryWeapon, armor)//, itens)
            , liferef(life){}


        

        void steal(Player& target){ 
            int coin = target.getCoins() / 4;
            target.setLife(-coin);
        }
        bool runAway(){ 
            if(life < (liferef/2)) return ((rand() % 10) == 1);
            return false;
        }

        double defense(double damage_sustained, int weapon) {
            // try defense
            switch (weapon){
                case 1:
                    if(PrimaryWeapon == nullptr) break;
                    if (PrimaryWeapon->status()) {
                        damage_sustained -= PrimaryWeapon->getExdefense();    
                        PrimaryWeapon->deterioration(PrimaryWeapon->getExdefense());
                    }
                    break;
                case 2:
                    if(SecondaryWeapon == nullptr) break;
                    if (SecondaryWeapon->status()) {
                        damage_sustained -= SecondaryWeapon->getExdefense();
                        SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense());
                        
                    }
                    break;
                case 3:
                    if(PrimaryWeapon != nullptr){
                        if (PrimaryWeapon->status()) {
                            damage_sustained -= PrimaryWeapon->getExdefense();
                            PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage());   
                        }
                    }
                    if(SecondaryWeapon == nullptr) break;
                        if(SecondaryWeapon->status()){
                            damage_sustained -= SecondaryWeapon->getExdefense();
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense());
                    }
                    break;
                default:
                    break;
            }
            
            // Armor actions
            if(armor != nullptr){
                if (damage_sustained > 0 && armor->status_armor()) {
                    damage_sustained -= armor->getResistance();
                    armor->deterioration(armor->getResistance());
                }
            }
            // Base Resistence
            if (damage_sustained > 0) {
                damage_sustained -= resistance;
                if (damage_sustained > 0) return damage_sustained;
            }
            return 0;
        }

        double attack(Player& target, int weapon) {
            double damage = baseDamage;
            
            switch (weapon){
                case 1:
                    if(PrimaryWeapon == nullptr) break;
                    if (PrimaryWeapon->status()) {
                        if(LongRange *longweapon = dynamic_cast<LongRange*>(PrimaryWeapon)){ 
                            damage += longweapon->shoot();
                            PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage());
                            break;
                        }
                        damage += PrimaryWeapon->getExdamage(); 
                        PrimaryWeapon->deterioration(PrimaryWeapon->getExdefense());
                    }
                    break;
                case 2:
                    if(SecondaryWeapon == nullptr) break;
                    if (SecondaryWeapon->status()) {
                        if(LongRange *longweapon = dynamic_cast<LongRange*>(SecondaryWeapon)){ 
                            damage += longweapon->shoot();
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage());
                            break;
                        }
                        damage += SecondaryWeapon->getExdamage(); 
                        SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage());
                    }
                    break;
                case 3:
                    if(PrimaryWeapon != nullptr){
                        if (PrimaryWeapon->status()) {
                            if(LongRange *longweapon = dynamic_cast<LongRange*>(PrimaryWeapon)){ 
                                damage += longweapon->shoot();
                                PrimaryWeapon->deterioration(PrimaryWeapon->getExdamage());
                            }
                            else {
                                damage += PrimaryWeapon->getExdamage(); 
                                PrimaryWeapon->deterioration(PrimaryWeapon->getExdefense());
                            }
                        }
                    }
                    if(SecondaryWeapon == nullptr) break;
                    if (SecondaryWeapon->status()) {
                        if(LongRange *longweapon = dynamic_cast<LongRange*>(SecondaryWeapon)){ 
                            damage += longweapon->shoot();
                            SecondaryWeapon->deterioration(SecondaryWeapon->getExdamage());
                            break;
                        }
                        damage += SecondaryWeapon->getExdamage(); 
                        SecondaryWeapon->deterioration(SecondaryWeapon->getExdefense());
                    }
                default:
                    break;
            }
            damage = target.defense(damage);
            target.setLife(-damage);
            return damage;
        }
};


class Dagron{
    private:
        string name;
        double life;
        double baseDamage;
        double firepower;
        double resistance;
        int weight;
        int coins;
    public:
        Dagron(string name="\0", double life=1.0, double baseDamage=0.0, double resistance=0.0, int weight = 2) 
            : name(name), life(life), baseDamage(baseDamage), resistance(resistance), weight(weight){}

        double defense(double damage_sustained) {
            // Base Resistence
            if (damage_sustained > 0) {
                damage_sustained -= resistance;
                if (damage_sustained > 0) return damage_sustained;
            }
            return 0;
        }

        double attack(Player& target) {
            double damage = baseDamage;
            damage = target.defense(damage);
            target.setLife(-damage);
            return damage;
        }

        double fireball(){
            if((rand() % 2) == 1) return firepower;
        }
};





#endif