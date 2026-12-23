// TP1 : declaration des classes de sources de tension

// Ces 2 lignes (et le #endif a la fin) evitent que le fichier soit inclus 2 fois
#ifndef SOURCE_H
#define SOURCE_H

// Classe mere : ce qui est commun a TOUTES les sources.
// Elle est ABSTRAITE (a cause du "=0" sur ve) : on ne peut pas creer un objet "source",
// seulement un objet d'une classe fille (echelon, creneau...).
class source {

protected :            // protected : accessible par les classes filles, pas par le reste du programme
    float amplitude;   // V0 sur les schemas du sujet
    float dephasage;   // phi sur les schemas du sujet

public :
    source();                    // constructeur interactif : pose les questions au clavier
    source(float a, float phi);  // constructeur parametre : recoit les valeurs directement
    virtual ~source();           // virtual : pour que "delete" detruise bien la classe fille

    // virtuelle pure : chaque classe fille DOIT ecrire sa propre version.
    // C'est le polymorphisme : s->ve(t) appelle la version du vrai type de la source.
    virtual float ve(float t)=0;
};

// ": public source" = heritage : rectangulaire recupere amplitude et dephasage.
class rectangulaire : public source {
protected :
    float T;           // duree de l'impulsion
public :
    rectangulaire();
    rectangulaire(float a, float phi, float duree);
    float ve(float t);
};

class creneau : public source {
protected :
    float T;           // temps haut
    float periode;
public :
    creneau();
    creneau(float a, float phi, float duree, float p);
    float ve(float t);
};

class echelon : public source {
public :
    echelon();
    echelon(float a, float phi);
    float ve(float t);
};

class triangulaire : public source {
protected :
    float periode;
public :
    triangulaire();
    triangulaire(float a, float phi, float p);
    float ve(float t);
};

class sinusoidale : public source {
protected :
    float periode;
public :
    sinusoidale();
    sinusoidale(float a, float phi, float p);
    float ve(float t);
};

// Fonction hors classe : affiche un menu et cree la source choisie
source* choisir_source();

#endif
