#ifndef ITENS_HPP
#define ITENS_HPP

#include <iostream>
#include <string>
#include "../screens/screensWeapons.hpp"

using namespace std;

class Itens{
    protected:
        string name;
        double resistance;
        double weight;
    public:
        Itens(string name, double resistance, double weight) : name(name), resistance(resistance), weight(weight){}
    
        virtual ~Itens(){}

        const string& getName(){ 
            return name; 
        }
        const double getResistance(){ 
            return resistance; 
        }
        const double getWeight(){ 
            return weight; 
        }
        const int getId(){ 
            return 0; 
        }

        void deterioration(double deterioration_up) {
            resistance -= deterioration_up;
            if (resistance < 0) resistance = 0;
        }
        
        void toFix(double fix_up) {
            resistance += fix_up;
        }

        bool status(){ 
            return resistance > 0;
        }

};

// ___ Implementação: Amor ___
class Armor : public Itens{
    private:
        double defenseResistense;

    public:
        Armor(string name, double resistance, double weight, double defenseResistense = 0.0) 
            : Itens(name, resistance, weight), defenseResistense(defenseResistense){}
        const double getDefenseResistense(){ 
            return defenseResistense; 
        }
        const int getId(){ 
            return 1; 
        }
        bool status_armor(){ 
            return resistance > 0; 
        }

};

// ___ Implementação: Equipment ___
class Equipment : public Itens{
    protected:
        double range;
        double exdamage;
        double exdefense;
    
    public:
        Equipment(string name="\0", double exdamage=0.0, double exdefense=0.0, double resistance=0.0, double weight=0.0, double range=1)
            : Itens(name, resistance, weight), range(range), exdamage(exdamage), exdefense(exdefense){}

        const string& getName(){ 
            return name; 
        }
        const int getId(){ 
            return 2; 
        }
        const double getExdamage(){ 
            return exdamage; 
        }
        const double getResistance(){ 
            return resistance; 
        }
        const double getExdefense(){ 
            return exdefense; 
        }
        const double getRange(){ 
            return range; 
        }
        virtual const int getIdWeapon() = 0;
};

// ___ Implementação: long_range ___
class LongRange : public Equipment{
    protected:
        int cargo;

    public:
        LongRange(string name, double exdamage, double exdefense, double resistance, double weight, double range, int cargo)
            : Equipment(name, exdamage, exdefense, resistance, weight, range), cargo(cargo){}

        const double getRange(){ 
            return range; 
        }
        const int getCargo(){ 
            return cargo; 
        }
        const int getId(){ 
            return 3; 
        }
        void recharge(int cargo){
            this->cargo += cargo;
        }

        void upRange(double range){
            this->range += range;
        }

        virtual double shoot(){
            if(cargo > 0){
                cargo -= 1;
                return exdamage;
            }
            return 0;
        }
        
};

// ___ Implementação: long_range Waepons ___ 
class Bow : public LongRange{
    public:
        Bow(string name, double exdamage, double exdefense, double resistance, double weight, double range, int cargo)
            : LongRange(name, exdamage, exdefense, resistance, weight, range, cargo){}

        void img(){
            bow();
        }
        const int getIdWeapon(){ 
            return 0; 
        }
        
};

class Crossbow : public LongRange{
    public:
        Crossbow(string name, double exdamage, double exdefense, double resistance, double weight, double range, int cargo)
            : LongRange(name, exdamage, exdefense, resistance, weight, range, cargo){}

        void img(){
            crossbow();
        }
        const int getIdWeapon(){ 
            return 1; 
        }
        
};


// ___ Implementação: Short_range Waepons ___ 
//shiels:
class SquareShield : public Equipment{
    public:
        SquareShield(string name, double exdamage, double exdefense, double resistance, double weight, double range)
            : Equipment(name, exdamage, exdefense, resistance, weight, range){}
    
        void img(){
            qshield();
        }
        const int getIdWeapon(){ 
            return 2; 
        }
        
        
};

class Shield : public Equipment{
    public:
        Shield(string name, double exdamage, double exdefense, double resistance, double weight, double range)
            : Equipment(name, exdamage, exdefense, resistance, weight, range){}
    
        void img(){
            vshield();
        }
        const int getIdWeapon(){ 
            return 3; 
        }
        
        
};

//swords:
class LongSword : public Equipment{
    public:
        LongSword(string name, double exdamage, double exdefense, double resistance, double weight, double range)
            : Equipment(name, exdamage, exdefense, resistance, weight, range){}
    
        void img(){
            sdsword();
        }
        const int getIdWeapon(){ 
            return 4; 
        }
        
        
};

class Daggers : public Equipment{
    public:
        Daggers(string name, double exdamage, double exdefense, double resistance, double weight, double range)
            : Equipment(name, exdamage, exdefense, resistance, weight, range){}
    
        void img(){
            sdaggers();
        }
        const int getIdWeapon(){ 
            return 5; 
        }
        
        
};


//axes:
class SimpleAxe : public Equipment{
    public:
        SimpleAxe(string name, double exdamage, double exdefense, double resistance, double weight, double range)
            : Equipment(name, exdamage, exdefense, resistance, weight, range){}
    
        void img(){
            oneaxe();
        }
        const int getIdWeapon(){ 
            return 6; 
        }
        
        
};

class DoubleAxe : public Equipment{
    public:
        DoubleAxe(string name, double exdamage, double exdefense, double resistance, double weight, double range)
            : Equipment(name, exdamage, exdefense, resistance, weight, range){}
    
        void img(){
            daxe();
        }
        const int getIdWeapon(){ 
            return 7; 
        }

        
};

//others:
class Hammer : public Equipment{
    public:
        Hammer(string name, double exdamage, double exdefense, double resistance, double weight, double range)
            : Equipment(name, exdamage, exdefense, resistance, weight, range){}
    
        void img(){
            hammer();
        }
        const int getIdWeapon(){ 
            return 8; 
        }
        
        
};

class Lancer : public Equipment{
    public:
        Lancer(string name, double exdamage, double exdefense, double resistance, double weight, double range)
            : Equipment(name, exdamage, exdefense, resistance, weight, range){}
    
        void img(){
            slancer();
        }
        const int getIdWeapon(){ 
            return 9; 
        }
        
        
};

#endif