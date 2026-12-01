
#include <iostream>
#include <string>
#include <vector>
#include <functional>

using namespace std;


// CLASSE JUGADOR

class Jugador {
private:
    string nom;
    int id;
    int edat;
    int dorsal;

public:
    string getNom() {
        return nom;
    }

    virtual void ferPassada() = 0;

    virtual ~Jugador() = default;
};


// CLASSE PORTER

class Porter : public Jugador {
private:
    int reflexos;
    int aturades;
    int precisioServei;

public:
    void ferPassada() override {

    }
};


// CLASSE JUGADOR DE CAMP

class JugadorCamp : public Jugador {
private:
    int velocitat;
    int llançament;
    int passada;
    int defensa;

public:
    void ferPassada() override {

    }
};


// CLASSE EQUIP

class Equip {
private:
    int id;
    string nom;
    bool esNpc;
    vector < reference_wrapper<Jugador>> plantell;

public:
    void afegirJugadors() {

    }

    void mostrarPlantilla() {

    }
};


// CLASSE PARTIT

class Partit {
private:
    Equip* local;
    Equip* visitant ;
    int golsLocal = 0;
    int golsVisitants = 0;

public:
    void simularPartit() {

    }

    void mostrarResultat() {

    }
};


// CLASSE LLIGA

class Lliga {
private:
    string nom;
    vector<reference_wrapper<Equip>> equips;
    vector<Partit> partits;

public:
    void afegirEquip() {

    }

    void crearPartit() {

    }

    void mostrarClassificacio() {

    }
};


// CLASSE TEMPORADA

class Temporada {
private:
    int any;
    vector<Lliga> lligues;
    vector<Equip> equips;
    vector<Partit*> partits;

public:
    void crearLliga() {

    }

    void iniciarTemporada() {

    }
};


// PROGRAMA PRINCIPAL

int main() {

    Temporada temporada;

    return 0;
}
