// BE1: les sources

#include <iostream>
#include <math.h>
#include "source.h"

using namespace std;

// Classe source

source::source() {
    cout << "Entrez l'amplitude en volt (exemple : 1)" << endl;
    cin >> amplitude;
    cout << "Entrez le dephasage en ns (exemple : 0)" << endl;
    cin >> dephasage;
    dephasage = dephasage * 1e-9;
}

source::source(float a, float phi) {
    amplitude = a;
    dephasage = phi;
}

source::~source() {
}

// Constructeurs des classes filles

//1-rectangulaire:


rectangulaire::rectangulaire() {
    cout << "Entrez la duree du signal en ns (exemple : 100)" << endl;
    cin >> T;
    T = T * 1e-9;
}

rectangulaire::rectangulaire(float a, float phi, float duree) : source(a, phi) {
    T = duree;
}
//2-crenau
creneau::creneau() {
    cout << "Entrez le temps haut en ns (exemple : 50)" << endl;
    cin >> T;
    T = T * 1e-9;
    cout << "Entrez la periode en ns (exemple : 100)" << endl;
    cin >> periode;
    periode = periode * 1e-9;
}

creneau::creneau(float a, float phi, float duree, float p) : source(a, phi) {
    T = duree;
    periode = p;
}
//3-echelon
echelon::echelon() {
}

echelon::echelon(float a, float phi) : source(a, phi) {
}
//4-triangulaire
triangulaire::triangulaire() {
    cout << "Entrez la periode en ns (exemple : 100)" << endl;
    cin >> periode;
    periode = periode * 1e-9;
}

triangulaire::triangulaire(float a, float phi, float p) : source(a, phi) {
    periode = p;
}

sinusoidale::sinusoidale() {
    cout << "Entrez la periode en ns (exemple : 100)" << endl;
    cin >> periode;
    periode = periode * 1e-9;
}

sinusoidale::sinusoidale(float a, float phi, float p) : source(a, phi) {
    periode = p;
}

// methode pour chaque source


//rectangulaire

float rectangulaire::ve(float t) {

    if (t >= dephasage && t <= dephasage + T) {
        return amplitude;
    }
    return 0;
}
//creanau
float creneau::ve(float t) {
    if (t < dephasage) {
        return 0;
    }

    float t_periode = fmod(t - dephasage, periode);
    if (t_periode < T) {
        return amplitude;
    }
    return 0;
}
//echelon
float echelon::ve(float t) {
    if (t < dephasage) {
        return 0;
    }
    return amplitude;
}
//triangulaire
float triangulaire::ve(float t) {
    if (t < dephasage) {
        return 0;
    }
    float t_periode = fmod(t - dephasage, periode);
    float demi_periode = periode / 2;

    if (t_periode < demi_periode) {

        return amplitude * (t_periode / demi_periode);
    }

    return amplitude * (1 - (t_periode - demi_periode) / demi_periode);
}
//sinusoidale
float sinusoidale::ve(float t) {

    if (t < 0) {
        return 0;
    }
    return amplitude * sin((2 * M_PI / periode) * (t - dephasage));
}

// choisir la source en demandant a l utilisateur

source* choisir_source() {
    int choix;
    cout << "Choisissez une source :" << endl;
    cout << " 1 = rectangulaire" << endl;
    cout << " 2 = creneau" << endl;
    cout << " 3 = echelon" << endl;
    cout << " 4 = triangulaire" << endl;
    cout << " 5 = sinusoidale" << endl;
    cin >> choix;

    switch (choix) {
    case 1:
        return new rectangulaire;
    case 2:
        return new creneau;
    case 4:
        return new triangulaire;
    case 5:
        return new sinusoidale;
    default:
        return new echelon;
    }
}
