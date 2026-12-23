// TP2 : declaration des classes de circuits

#ifndef CIRCUIT_H
#define CIRCUIT_H

#include "source.h"   // un circuit contient une source : il faut connaitre cette classe

// Classe mere : ce qui est commun a TOUS les circuits.
// Elle est abstraite : on ne cree que des circuit_A ou des circuit_B.
class circuit {

protected :
    // Pointeur obligatoire : "source s;" est impossible car source est abstraite.
    // s pointe vers la vraie source (echelon, creneau...).
    source *s;
    float pas;

public :
    circuit();                // constructeur interactif : demande la source au clavier
    circuit(source *src);     // constructeur parametre : recoit une source deja creee
    virtual ~circuit();       // detruit aussi la source du circuit

    // Equation du circuit : vs'(t) = f(u, t), avec u = vs(t).
    // Virtuelle pure : c'est la seule chose qui change d'un circuit a l'autre.
    virtual float f(float u, float t);
    virtual float f_double(float u,float v,float t);

    // Methode d'Euler : ecrite une seule fois ici, elle marche pour tous les circuits.
    // Elle ecrit t, ve(t) et vs(t) dans le fichier, a chaque pas.
    void euler(float h, float tfin, const char *nom_fichier);
    void euler_double(float h, float tfin, const char *nom_fichier);


};

// Pour ajouter un circuit : creer une classe fille et ecrire sa methode f.
class circuit_A : public circuit {
protected :
    float R;
    float C;
public :
    circuit_A();
    circuit_A(source *src, float r, float c);
    float f(float u, float t);
};

class circuit_B : public circuit {
protected :
    float R1;
    float R2;
    float C;
    float Vbe;
public :
    circuit_B();
    circuit_B(source *src, float r1, float r2, float c, float vbe);
    float f(float u, float t);
};

class circuit_C : public circuit {
protected :
    float R;
    float L;
    float C;
public :
    circuit_C();
    circuit_C(source *src, float r, float l, float c);
    float f_double(float u,float v,float t);
};

class circuit_D : public circuit {
protected :
    float R;
    float L;
    float C;
public :
    circuit_D();
    circuit_D(source *src, float r, float l, float c);
    float f_double(float u,float v,float t);
};

#endif
