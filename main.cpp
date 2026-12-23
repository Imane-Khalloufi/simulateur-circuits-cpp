// Programme de test du BE (parties 1, 2 et 3)

#include <iostream>
#include <stdio.h>
#include "circuit.h"   // circuit.h inclut deja source.h

using namespace std;

// Partie 1 : ecrit la source choisie dans le fichier ve (a tracer avec trace_ve.m)
void test_TP1() {
    source *a = choisir_source();

    float duree = 400e-9;

    FILE *fichier = fopen("ve", "wt");
    int nb_points = 10000;
    for (int i = 0; i <= nb_points; i++) {
        float t = i * duree / nb_points;
        fprintf(fichier, "%e %e\n", t, a->ve(t));  // a->ve : polymorphisme
    }
    fclose(fichier);

    delete a;
    cout << "Fichier ecrit : ve. Dans MATLAB, lancez trace_ve.m" << endl;
}

// Parties 2 et 3 : circuit et source au choix, valeurs du sujet (a tracer avec trace_vs.m)
void test_valeurs_sujet() {
    circuit *c;
    source *s;
    int choix;
    int choix_source;

    cout << "Choisissez un circuit \n 1 = A : RC passe-bas \n 2 = B : detecteur de crete a diode \n 3 = C : RLC passe-bas \n 4 = D : RLC passe-bande" << endl;
    cin >> choix;
    cout << "Choisissez une source \n 1 = rectangulaire \n 2 = creneau \n 3 = echelon \n 4 = triangulaire \n 5 = sinusoidale" << endl;
    cin >> choix_source;

    switch (choix_source){
    case 1:
        s = new rectangulaire(1, 50e-9, 100e-9);
        break;
    case 2:
        s = new creneau(1, 0, 50e-9, 100e-9);
        break;
    case 3:
        s = new echelon(1, 0);
        break;
    case 4:
        s = new triangulaire(1, 0, 100e-9);
        break;
    case 5:
        s = new sinusoidale(1, 0, 100e-9);
        break;
    default :
        cout << "Choix invalide" << endl;
        return;}

    switch (choix){
    case 1:
        c = new circuit_A(s, 50, 1e-9);
        break;
    case 2:
        c = new circuit_B(s, 36, 180, 1e-9, 0.6);
        break;
    case 3:
        c = new circuit_C(s, 120, 1e-6, 0.1e-9);
        break;
    case 4:
        c = new circuit_D(s, 1.2, 10e-9, 0.1e-6);
        break;
    default :
        cout << "Choix invalide" << endl;
        delete s;
        return;}

    float h = 0.1e-9;
    float tfin = 500e-9;
    if (choix == 1||choix == 2){
    c -> euler(h, tfin, "vs");
    }
    else if(choix ==3 ||choix ==4){
    c -> euler_double(h, tfin, "vs");
    }

    delete c;
    cout << "Dans MATLAB, lancez trace_vs.m" << endl;
}

// Parties 2 et 3 : constructeurs interactifs, tout est entre au clavier (a tracer avec trace_vs.m)
void test_clavier() {
    circuit *c;
    int choix;

    cout << "Choisissez un circuit \n 1 = A : RC passe-bas \n 2 = B : detecteur de crete a diode \n 3 = C : RLC passe-bas \n 4 = D : RLC passe-bande" << endl;
    cin >> choix;
    switch (choix){
    case 1:
        c = new circuit_A;
        break;
    case 2:
        c = new circuit_B;
        break;
    case 3:
        c = new circuit_C;
        break;
    case 4:
        c = new circuit_D;
        break;
    default :
        cout << "Choix invalide" << endl;
        return;}

    float h = 0.1e-9;
    float tfin = 500e-9;
    if (choix == 1||choix == 2){
    c -> euler(h, tfin, "vs");
    }
    else {
    c -> euler_double(h, tfin, "vs");
    }

    delete c;
    cout << "Dans MATLAB, lancez trace_vs.m" << endl;
}

int main() {
    int mode;
    cout << "Attention : pour les nombres, utilisez un point (0.5) et pas une virgule" << endl;
    cout << "1- tester une source" << endl;
    cout << "2- circuit et source au choix, valeurs du sujet" << endl;
    cout << "3- circuit au clavier (constructeurs interactifs)" << endl;
    cin >> mode;

    if (mode == 1) {
        test_TP1();
    } else if (mode == 2) {
        test_valeurs_sujet();
    } else if (mode == 3) {
        test_clavier();
    } else {
        cout << "Choix invalide" << endl;
    }

    return 0;
}
