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
    Jugador(string nom, int id, int edat, int dorsal)
        : nom(nom), id(id), edat(edat), dorsal(dorsal) {
    }

    string getNom() const {
        return nom;
    }

    //Getters

    int getId() const {
        return id;
    }

    int getEdat() const {
        return edat;
    }

    int getDorsal() const {
        return dorsal;
    }

    //Setters

    void setNom(string nouNom) {
        nom = nouNom;
    }

    void setEdat(int novaEdat) {
        if (novaEdat > 0) {
            edat = novaEdat;
        }
    }

    void setDorsal(int nouDorsal) {
        if (nouDorsal > 0) {
            dorsal = nouDorsal;
        }
    }

    virtual bool esPorter() const = 0;

    virtual void ferPassada(const Jugador& receptor) const = 0;

    //Metode virtual pur per calcular el rendiment

    virtual double calcularRendiment() const = 0;

    virtual ~Jugador() = default;
};


// CLASSE PORTER

class Porter : public Jugador {
private:
    int reflexos;
    int aturades;
    int precisioServei;

public:
    Porter(string nom, int id, int edat, int dorsal,
        int reflexos, int aturades, int precisioServei)
        : Jugador(nom, id, edat, dorsal),
        reflexos(reflexos),
        aturades(aturades),
        precisioServei(precisioServei) {
    }

    bool esPorter() const override {
        return true;
    }

    void ferPassada(const Jugador& receptor) const override {

        if (receptor.esPorter()) {

            cout << "El porter nomes pot passar als jugadors de camp." << endl;

        }
        else {

            cout << getNom() << " passa la pilota a "
                << receptor.getNom() << endl;
        }
    }

    //Calcular la mitjana de les habilitats del porter

    double calcularRendiment() const override {
        return (reflexos + aturades + precisioServei) / 3.0;
    }
};


// CLASSE JUGADOR DE CAMP

class JugadorCamp : public Jugador {
private:
    int velocitat;
    int llancament;
    int passada;
    int defensa;

public:
    JugadorCamp(string nom, int id, int edat, int dorsal,
        int velocitat, int llancament,
        int passada, int defensa)
        : Jugador(nom, id, edat, dorsal),
        velocitat(velocitat),
        llancament(llancament),
        passada(passada),
        defensa(defensa) {
    }

    bool esPorter() const override {
        return false;
    }

    void ferPassada(const Jugador& receptor) const override {

        if (receptor.esPorter()) {

            cout << "No es pot passar la pilota al porter." << endl;

        }
        else if (getId() == receptor.getId()) {

            cout << "No et pots passar la pilota a tu mateix." << endl;

        }
        else {

            cout << getNom() << " passa la pilota a "
                << receptor.getNom() << endl;
        }
    }

    //Calcular la mitjana de les habilitats del jugador

    double calcularRendiment() const override {
        return (velocitat + llancament + passada + defensa) / 4.0;
    }
};


// CLASSE ENTRENADOR

class Entrenador {
private:
    string nom;
    int edat;

public:
    Entrenador(string nom, int edat)
        : nom(nom), edat(edat) {
    }

    string getNom() const {
        return nom;
    }
};


// CLASSE EQUIP

class Equip {
private:
    int id;
    string nom;
    bool esNpc;
    vector<reference_wrapper<Jugador>> plantell;
    Entrenador& entrenador;

public:
    Equip(int id, string nom, bool esNpc,
        Entrenador& entrenador)
        : id(id), nom(nom), esNpc(esNpc),
        entrenador(entrenador) {
    }

    string getNom() const {
        return nom;
    }

    bool afegirJugadors(Jugador& jugador) {

        int porters = 0;
        int jugadorsCamp = 0;

        if (jugador.getNom().empty() || jugador.getId() <= 0 ||
            jugador.getEdat() <= 0 || jugador.getDorsal() <= 0) {

            cout << "Dades incorrectes." << endl;
            return false;
        }

        for (const Jugador& altre : plantell) {

            if (altre.getId() == jugador.getId() ||
                altre.getDorsal() == jugador.getDorsal()) {

                cout << "ID o dorsal duplicat." << endl;
                return false;
            }

            if (altre.esPorter()) {
                porters++;
            }
            else {
                jugadorsCamp++;
            }
        }

        if (jugador.esPorter() && porters >= 1) {

            cout << "Ja hi ha un porter." << endl;
            return false;
        }

        if (!jugador.esPorter() && jugadorsCamp >= 6) {

            cout << "Ja hi ha sis jugadors de camp." << endl;
            return false;
        }

        plantell.push_back(jugador);

        return true;
    }

    bool tePlantillaCompleta() const {

        return plantell.size() == 7;
    }

    bool cercarJugador(int idJugador) const {

        for (const Jugador& jugador : plantell) {

            if (jugador.getId() == idJugador) {

                cout << "Nom: " << jugador.getNom() << endl;
                cout << "ID: " << jugador.getId() << endl;
                cout << "Edat: " << jugador.getEdat() << endl;
                cout << "Dorsal: " << jugador.getDorsal() << endl;
                cout << "Equip: " << nom << endl;
                cout << "Rendiment: " << jugador.calcularRendiment() << endl;

                return true;
            }
        }

        return false;
    }

    bool modificarJugador(int idJugador, string nouNom,
        int novaEdat, int nouDorsal) {

        for (Jugador& jugador : plantell) {

            if (jugador.getId() == idJugador) {

                if (nouNom.empty() || novaEdat <= 0 || nouDorsal <= 0) {

                    cout << "Dades incorrectes." << endl;
                    return true;
                }

                for (const Jugador& altre : plantell) {

                    if (altre.getId() != idJugador &&
                        altre.getDorsal() == nouDorsal) {

                        cout << "Aquest dorsal ja esta ocupat." << endl;
                        return true;
                    }
                }

                jugador.setNom(nouNom);
                jugador.setEdat(novaEdat);
                jugador.setDorsal(nouDorsal);

                cout << "Jugador modificat correctament." << endl;

                return true;
            }
        }

        return false;
    }

    bool teJugadors() const {
        return !plantell.empty();
    }

    bool eliminarJugador(int idJugador,
        vector<reference_wrapper<Jugador>>& disponibles) {

        int posicio = 0;

        for (Jugador& jugador : plantell) {

            if (jugador.getId() == idJugador) {

                if (plantell.size() == 1) {

                    cout << "L'equip no pot quedar buit." << endl;
                    return true;
                }

                disponibles.push_back(jugador);

                plantell.erase(plantell.begin() + posicio);

                cout << "Jugador eliminat de la plantilla." << endl;

                return true;
            }

            posicio++;
        }

        return false;
    }

    double calcularRendimentEquip() const {

        if (plantell.empty()) {
            return 0;
        }

        double rendimentTotal = 0;

        for (const Jugador& jugador : plantell) {
            rendimentTotal += jugador.calcularRendiment();
        }

        return rendimentTotal / plantell.size();
    }

    void mostrarPlantilla() const {
        cout << "Equip: " << nom << endl;
        cout << "Entrenador: " << entrenador.getNom() << endl;

        cout << "Jugadors:" << endl;

        for (const Jugador& jugador : plantell) {

            cout << jugador.getId() << " - "
                << jugador.getNom();

            if (jugador.esPorter()) {
                cout << " | Porter";
            }
            else {
                cout << " | Jugador de camp";
            }

            cout << " | Dorsal: " << jugador.getDorsal() << endl;
        }



        cout << "Rendiment de l'equip: "
            << calcularRendimentEquip() << endl;
    }

    int getId() const {
        return id;
    }

    void ferPassada(int idOrigen, int idReceptor) const {

        for (const Jugador& origen : plantell) {

            if (origen.getId() == idOrigen) {

                for (const Jugador& receptor : plantell) {

                    if (receptor.getId() == idReceptor) {

                        origen.ferPassada(receptor);

                        return;
                    }
                }
            }
        }

        cout << "Els dos jugadors han de pertanyer al mateix equip." << endl;
    }
};


// CLASSE PARTIT

class Partit {
private:



    Equip& local;
    Equip& visitant;

    int golsLocal = 0;
    int golsVisitants = 0;

public:



    Partit(Equip& local, Equip& visitant)
        : local(local), visitant(visitant) {
    }



    void simularPartit() {

        double rendimentLocal = local.calcularRendimentEquip();
        double rendimentVisitant = visitant.calcularRendimentEquip();

        golsLocal = static_cast<int>(rendimentLocal / 3);
        golsVisitants = static_cast<int>(rendimentVisitant / 3);
    }



    void mostrarResultat() const {
        cout << local.getNom() << " "
            << golsLocal << " - "
            << golsVisitants << " "
            << visitant.getNom() << endl;
    }

    const Equip& getLocal() const {
        return local;
    }

    const Equip& getVisitant() const {
        return visitant;
    }

    int getGolsLocal() const {
        return golsLocal;
    }

    int getGolsVisitants() const {
        return golsVisitants;
    }
};


// CLASSE LLIGA

class Lliga {
private:
    string nom;
    vector<reference_wrapper<Equip>> equips;
    vector<Partit> partits;

public:



    Lliga(string nom) : nom(nom) {
    }



    string getNom() const {
        return nom;
    }



    void afegirEquip(Equip& equip) {
        equips.push_back(equip);
    }

    // Mostrar els equips de la lliga

    void mostrarEquips() const {

        cout << "Lliga: " << nom << endl;

        for (const Equip& equip : equips) {
            cout << equip.getNom() << endl;
        }
    }

   

    void crearPartit(Equip& local, Equip& visitant) {

        Partit partit(local, visitant);

        partit.simularPartit();

        partits.push_back(partit);
    }

   

    void mostrarClassificacio() const {

        struct Classificacio {
            string nom;
            int victories = 0;
            int empats = 0;
            int derrotes = 0;
            int punts = 0;
        };

        vector<Classificacio> classificacio;

        int total = 0;

        for (const Equip& equip : equips) {

            Classificacio dades;
            dades.nom = equip.getNom();

            for (const Partit& partit : partits) {

                int golsFavor = 0;
                int golsContra = 0;
                bool participa = false;

                if (partit.getLocal().getId() == equip.getId()) {

                    golsFavor = partit.getGolsLocal();
                    golsContra = partit.getGolsVisitants();
                    participa = true;

                }
                else if (partit.getVisitant().getId() == equip.getId()) {

                    golsFavor = partit.getGolsVisitants();
                    golsContra = partit.getGolsLocal();
                    participa = true;
                }

                if (participa) {

                    if (golsFavor > golsContra) {
                        dades.victories++;
                        dades.punts += 2;

                    }
                    else if (golsFavor == golsContra) {
                        dades.empats++;
                        dades.punts++;

                    }
                    else {
                        dades.derrotes++;
                    }
                }
            }

            classificacio.push_back(dades);
            total++;
        }

        // Ordenar els equips segons els punts

        for (int i = 0; i < total; i++) {

            for (int j = i + 1; j < total; j++) {

                if (classificacio[j].punts > classificacio[i].punts) {

                    Classificacio auxiliar = classificacio[i];

                    classificacio[i] = classificacio[j];

                    classificacio[j] = auxiliar;
                }
            }
        }

        // Mostrar la classificacio

        cout << "CLASSIFICACIO DE LA LLIGA" << endl;

        for (int i = 0; i < total; i++) {

            cout << i + 1 << ". "
                << classificacio[i].nom
                << " | Victories: " << classificacio[i].victories
                << " | Empats: " << classificacio[i].empats
                << " | Derrotes: " << classificacio[i].derrotes
                << " | Punts: " << classificacio[i].punts
                << endl;
        }
    }



    void mostrarPartits() const {

        cout << "Resultats de la lliga:" << endl;

        for (const Partit& partit : partits) {

            partit.mostrarResultat();

        }
    }

    bool generarPartits() {

        if (!partits.empty()) {
            return true;
        }

        for (const Equip& equip : equips) {

            if (!equip.tePlantillaCompleta()) {

                cout << equip.getNom()
                    << " te una plantilla incompleta." << endl;

                return false;
            }
        }

        for (Equip& local : equips) {

            for (Equip& visitant : equips) {

                if (local.getId() < visitant.getId()) {

                    crearPartit(local, visitant);
                }
            }
        }

        return true;
    }
};


// CLASSE TEMPORADA

class Temporada {

private:

private:

    int any;
    vector<Equip> equips;
    vector<Lliga> lligues;
    vector<reference_wrapper<Jugador>> disponibles;

    bool llegirEnter(int& numero) {

        while (!(cin >> numero)) {

            if (cin.eof()) {
                return false;
            }

            cin.clear();
            cin.ignore(10000, '\n');

            cout << "Introdueix un numero valid: ";
        }

        cin.ignore(10000, '\n');

        return true;
    }

public:

    Temporada(int any) : any(any) {
    }

    void afegirEquip(const Equip& equip) {

        if (!lligues.empty() || !equip.tePlantillaCompleta() ||
            equip.getId() <= 0 || equip.getNom().empty()) {

            cout << "No es pot afegir aquest equip." << endl;
            return;
        }

        for (const Equip& altre : equips) {

            if (altre.getId() == equip.getId()) {

                cout << "ID d'equip duplicat." << endl;
                return;
            }
        }

        equips.push_back(equip);
    }

    void mostrarEquips() const {

        for (const Equip& equip : equips) {

            cout << equip.getId() << ". "
                << equip.getNom() << endl;
        }
    }

    void mostrarPlantilla(int idEquip) const {

        for (const Equip& equip : equips) {

            if (equip.getId() == idEquip) {

                equip.mostrarPlantilla();
                return;
            }
        }

        cout << "Equip no trobat." << endl;
    }

    void cercarJugador(int idJugador) const {

        for (const Equip& equip : equips) {

            if (equip.cercarJugador(idJugador)) {
                return;
            }
        }

        cout << "No s'ha trobat cap jugador." << endl;
    }

    void modificarJugador(int idJugador, string nouNom,
        int novaEdat, int nouDorsal) {

        for (Equip& equip : equips) {

            if (equip.modificarJugador(idJugador,
                nouNom, novaEdat, nouDorsal)) {

                return;
            }
        }

        cout << "No s'ha trobat cap jugador." << endl;
    }

    void eliminarJugador(int idJugador) {

        for (Equip& equip : equips) {

            if (equip.eliminarJugador(idJugador, disponibles)) {

                return;
            }
        }

        cout << "No s'ha trobat cap jugador." << endl;
    }

    bool mostrarDisponibles() const {

        if (disponibles.empty()) {

            cout << "No hi ha jugadors disponibles." << endl;
            return false;
        }

        cout << "Jugadors disponibles:" << endl;

        for (const Jugador& jugador : disponibles) {

            cout << jugador.getId() << ". "
                << jugador.getNom()
                << " | Dorsal: " << jugador.getDorsal() << endl;
        }

        return true;
    }

    void reincorporarJugador(int idJugador, int idEquip) {

        int posicio = 0;

        for (Jugador& jugador : disponibles) {

            if (jugador.getId() == idJugador) {

                for (Equip& equip : equips) {

                    if (equip.getId() == idEquip) {

                        if (equip.afegirJugadors(jugador)) {

                            disponibles.erase(
                                disponibles.begin() + posicio);

                            cout << "Jugador reincorporat correctament." << endl;
                        }

                        return;
                    }
                }

                cout << "Equip no trobat." << endl;
                return;
            }

            posicio++;
        }

        cout << "Jugador no disponible." << endl;
    }

    void crearLliga(string nomLliga) {

        if (nomLliga.empty() || equips.size() < 2) {

            cout << "Lliga " << nomLliga
                << " creada correctament." << endl;
            return;
        }

        for (const Lliga& lliga : lligues) {

            if (lliga.getNom() == nomLliga) {

                cout << "La lliga ja existeix." << endl;
                return;
            }
        }

        Lliga lliga(nomLliga);

        for (Equip& equip : equips) {

            lliga.afegirEquip(equip);
        }

        lligues.push_back(lliga);

        cout << "Lliga creada correctament." << endl;
    }

    void iniciarTemporada() {

        if (lligues.empty()) {

            cout << "Primer has de crear una lliga." << endl;
            return;
        }

        cout << "Temporada " << any << endl;

        for (Lliga& lliga : lligues) {

            cout << endl;
            cout << "LLIGA: " << lliga.getNom() << endl;
            cout << "------------------------" << endl;

            if (lliga.generarPartits()) {

                lliga.mostrarPartits();
                lliga.mostrarClassificacio();
            }
        }
    }

    void mostrarClassificacions() const {

        if (lligues.empty()) {

            cout << "No hi ha cap lliga." << endl;
            return;
        }

        for (const Lliga& lliga : lligues) {

            cout << "Lliga: " << lliga.getNom() << endl;

            lliga.mostrarClassificacio();
        }
    }

    void ferPassada(int idEquip, int idOrigen,
        int idReceptor) const {

        for (const Equip& equip : equips) {

            if (equip.getId() == idEquip) {

                equip.ferPassada(idOrigen, idReceptor);

                return;
            }
        }

        cout << "Equip no trobat." << endl;
    }

    void mostrarMenu() {

        int opcio = 0;
        int id = 0;
        int edat = 0;
        int dorsal = 0;

        string nom;

        do {

            cout << endl;
            cout << "GESTIO LLIGA D'HANDBOL" << endl;
            cout << "1. Mostrar equips" << endl;
            cout << "2. Mostrar plantilla" << endl;
            cout << "3. Cercar jugador" << endl;
            cout << "4. Modificar jugador" << endl;
            cout << "5. Eliminar jugador de la plantilla" << endl;
            cout << "6. Crear lliga" << endl;
            cout << "7. Simular lligues" << endl;
            cout << "8. Mostrar classificacions" << endl;
            cout << "9. Fer una passada" << endl;
            cout << "10. Reincorporar jugador" << endl;
            cout << "0. Sortir" << endl;
            cout << "Opcio: ";

            if (!llegirEnter(opcio)) {
                return;
            }

            switch (opcio) {

            case 1:

                mostrarEquips();
                break;

            case 2:

                cout << "ID de l'equip: ";

                if (!llegirEnter(id)) return;

                mostrarPlantilla(id);
                break;

            case 3:

                cout << "ID del jugador: ";

                if (!llegirEnter(id)) return;

                cercarJugador(id);
                break;

            case 4:

                cout << "ID del jugador: ";

                if (!llegirEnter(id)) return;

                cout << "Nou nom: ";

                if (!getline(cin, nom)) return;

                cout << "Nova edat: ";

                if (!llegirEnter(edat)) return;

                cout << "Nou dorsal: ";

                if (!llegirEnter(dorsal)) return;

                modificarJugador(id, nom, edat, dorsal);
                break;

            case 5:

                cout << "ID del jugador: ";

                if (!llegirEnter(id)) return;

                eliminarJugador(id);
                break;

            case 6:

                cout << "Nom de la lliga: ";

                if (!getline(cin, nom)) return;

                crearLliga(nom);
                break;

            case 7:

                iniciarTemporada();
                break;

            case 8:

                mostrarClassificacions();
                break;

            case 9: {

                int idEquip;
                int idOrigen;
                int idReceptor;

                cout << "ID de l'equip: ";
                if (!llegirEnter(idEquip)) return;

                cout << "ID del jugador que passa: ";
                if (!llegirEnter(idOrigen)) return;

                cout << "ID del jugador que rep: ";
                if (!llegirEnter(idReceptor)) return;

                ferPassada(idEquip, idOrigen, idReceptor);

                break;
            }

            case 10: {

                int idEquip;

                if (!mostrarDisponibles()) break;

                cout << "ID del jugador: ";
                if (!llegirEnter(id)) return;

                cout << "ID de l'equip: ";
                if (!llegirEnter(idEquip)) return;

                reincorporarJugador(id, idEquip);

                break;
            }

            case 0:

                cout << "Fi del programa." << endl;
                break;

            default:

                cout << "Opcio incorrecta." << endl;
            }

        } while (opcio != 0);
    }
};


// MAIN

int main() {

    Porter porter("Marc", 1, 22, 1, 80, 85, 75);

    JugadorCamp jugador1("Pol", 2, 21, 10,
        90, 80, 85, 70);

    JugadorCamp jugador2("Pau", 3, 20, 7,
        85, 90, 75, 80);

    Entrenador entrenador("Jordi", 45);

    Equip equip(1, "Barcelona", false, entrenador);

    equip.afegirJugadors(porter);
    equip.afegirJugadors(jugador1);
    equip.afegirJugadors(jugador2);



    Entrenador entrenador2("Pere", 50);

    Equip equip2(2, "Terrassa", true, entrenador2);

    Porter porter2("Arnau", 4, 23, 1, 70, 75, 65);

    JugadorCamp jugador3("Oriol", 5, 24, 8,
        75, 80, 70, 65);

    JugadorCamp jugador4("Gerard", 6, 22, 9,
        70, 75, 80, 75);

    equip2.afegirJugadors(porter2);
    equip2.afegirJugadors(jugador3);
    equip2.afegirJugadors(jugador4);



    Entrenador entrenador3("Anna", 42);

    Equip equip3(3, "Sabadell", true, entrenador3);

    Porter porter3("Jan", 7, 23, 1, 70, 75, 65);

    JugadorCamp jugador5("Nil", 8, 24, 8,
        75, 80, 70, 65);

    JugadorCamp jugador6("Marti", 9, 22, 9,
        70, 75, 80, 75);

    equip3.afegirJugadors(porter3);
    equip3.afegirJugadors(jugador5);
    equip3.afegirJugadors(jugador6);


    JugadorCamp jugador7("Eric", 10, 22, 2, 80, 85, 75, 80);
    JugadorCamp jugador8("Hugo", 11, 23, 3, 85, 80, 80, 75);
    JugadorCamp jugador9("Lluis", 12, 21, 4, 80, 75, 85, 80);
    JugadorCamp jugador10("Roger", 13, 24, 5, 75, 85, 80, 80);

    equip.afegirJugadors(jugador7);
    equip.afegirJugadors(jugador8);
    equip.afegirJugadors(jugador9);
    equip.afegirJugadors(jugador10);



    JugadorCamp jugador11("Joel", 14, 22, 2, 70, 75, 80, 70);
    JugadorCamp jugador12("Ivan", 15, 23, 3, 75, 80, 75, 70);
    JugadorCamp jugador13("Adria", 16, 21, 4, 80, 75, 70, 75);
    JugadorCamp jugador14("David", 17, 24, 5, 75, 70, 80, 75);

    equip2.afegirJugadors(jugador11);
    equip2.afegirJugadors(jugador12);
    equip2.afegirJugadors(jugador13);
    equip2.afegirJugadors(jugador14);

   

    JugadorCamp jugador15("Max", 18, 22, 2, 75, 80, 75, 75);
    JugadorCamp jugador16("Biel", 19, 23, 3, 80, 75, 80, 75);
    JugadorCamp jugador17("Dani", 20, 21, 4, 75, 80, 70, 75);
    JugadorCamp jugador18("Jofre", 21, 24, 5, 70, 75, 80, 80);

    equip3.afegirJugadors(jugador15);
    equip3.afegirJugadors(jugador16);
    equip3.afegirJugadors(jugador17);
    equip3.afegirJugadors(jugador18);

    // Crear la temporada
    Temporada temporada(2026);

    temporada.afegirEquip(equip);
    temporada.afegirEquip(equip2);
    temporada.afegirEquip(equip3);

    temporada.crearLliga("Lliga Catalana");

    temporada.mostrarMenu();

    return 0;
}