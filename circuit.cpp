//BE2 et BE3 les circuits

#include <iostream>
#include <stdio.h>
#include "circuit.h"

using namespace std;

//classe mere

circuit::circuit() {
    s = choisir_source();
}

circuit::circuit(source *src) {
    s = src;
}

circuit::~circuit() {
    delete s;
}

float circuit::f(float u, float t) {
    return 0;
}

float circuit::f_double(float u, float v, float t) {
    return 0;
}

// Methode d'Euler du sujet :
//    u(0) = 0
//    u(n+1) = u(n) + h * f(u(n), t(n))
void circuit::euler(float h, float tfin, const char *nom_fichier) {
    FILE *fichier = fopen(nom_fichier, "wt");

    int nb_pas = int(tfin / h );
    float u = 0;                                // condition initiale : vs(0) = 0

    for (int i = 0; i <= nb_pas; i++) {
        float t = i * h;

        fprintf(fichier, "%e %e %e\n", t, s->ve(t), u);
        u = u + h * f(u, t);
    }

    fclose(fichier);
    cout << "Fichier ecrit : " << nom_fichier << endl;
}


void circuit::euler_double(float h, float tfin, const char *nom_fichier) {
    FILE *fichier = fopen(nom_fichier, "wt");

    int nb_pas = int(tfin / h );
    pas = h;
    float u = 0;
    float v = 0;                               // condition initiale : vs(0) = 0
                                              // condition initiale : vs'(0) = 0

    for (int i = 0; i <= nb_pas; i++) {
        float t = i * h;


        fprintf(fichier, "%e %e %e\n", t, s->ve(t), u);
        float a = f_double(u, v, t);
        u = u + h * v;
        v = v + h * a;

    }

    fclose(fichier);
    cout << "Fichier ecrit : " << nom_fichier << endl;
}

//  CIRCUIT A :

circuit_A::circuit_A() {
    cout << "Entrez R (en ohm, exemple : 50)" << endl;
    cin >> R;
    cout << "Entrez C (en nF, exemple : 1)" << endl;
    cin >> C;
    C = C * 1e-9;
}

circuit_A::circuit_A(source *src, float r, float c) : circuit(src) {
    R = r;
    C = c;
}

// Equation du sujet : vs' = (ve - vs) / (R*C)
float circuit_A::f(float u, float t) {
    return (s->ve(t) - u) / (R * C);
}

// CIRCUIT B

circuit_B::circuit_B() {
    cout << "Entrez R1 (en ohm, exemple : 36)" << endl;
    cin >> R1;
    cout << "Entrez R2 (en ohm, exemple : 180)" << endl;
    cin >> R2;
    cout << "Entrez C (en nF, exemple : 1)" << endl;
    cin >> C;
    C = C * 1e-9;
    cout << "Entrez Vbe (en volt, exemple : 0.6)" << endl;
    cin >> Vbe;
}

circuit_B::circuit_B(source *src, float r1, float r2, float c, float vbe) : circuit(src) {
    R1 = r1;
    R2 = r2;
    C = c;
    Vbe = vbe;
}



// Equation du sujet, avec 2 cas selon l'etat de la diode
float circuit_B::f(float u, float t) {
    float v = s->ve(t);

    if (v > Vbe) {
        // diode passante : C se charge a travers R1
        return -(1 / (R1 * C) + 1 / (R2 * C)) * u + (v - Vbe) / (R1 * C);
    }
    // diode bloquee : C se decharge dans R2
    return -u / (R2 * C);
}



//-CIRCUIT C

circuit_C::circuit_C() {
    cout << "Entrez R (en ohm, exemple : 120)" << endl;
    cin >> R;
    cout << "Entrez L (en nH, exemple : 1000)" << endl;
    cin >> L;
    L = L * 1e-9;
    cout << "Entrez C (en nF, exemple : 0.1)" << endl;
    cin >> C;
    C = C * 1e-9;
}

circuit_C::circuit_C(source *src, float r, float l, float c) : circuit(src) {
    R = r;
    C = c;
    L = l;
}

// Equation du sujet : vs'' = -(R/L)*vs' + (ve - vs) / (L*C)
float circuit_C::f_double(float u, float v, float t) {
    return (-R/L)*v +(s->ve(t) - u) / (L * C);
}

//BE3

//  CIRCUIT D

circuit_D::circuit_D() {
    cout << "Entrez R (en ohm, exemple : 1.2)" << endl;
    cin >> R;
    cout << "Entrez L (en nH, exemple : 10)" << endl;
    cin >> L;
    L = L * 1e-9;
    cout << "Entrez C (en nF, exemple : 100)" << endl;
    cin >> C;
    C = C * 1e-9;
}

circuit_D::circuit_D(source *src, float r, float l, float c) : circuit(src) {
    R = r;
    C = c;
    L = l;
}

// Equation du sujet : vs'' = (ve' - vs') / (R*C) - vs / (L*C)
float circuit_D::f_double(float u, float v, float t) {
    float ve_prime = (s->ve(t) - s->ve(t - pas)) / pas;
    return (1/(R*C))*(ve_prime-v) -u/(L*C);
}
