# Simulateur de circuits en C++

Simulation de la réponse de quatre circuits électroniques à cinq types de sources, en programmation orientée objet. Le programme résout l'équation différentielle de chaque circuit avec la méthode d'Euler, et les courbes sont tracées dans MATLAB.

![Réponse des 4 circuits à un créneau](figures/circuits_creneau.png)

*Réponse des quatre circuits au même créneau de 1 V, de période 100 ns. En bleu l'entrée ve, en rouge la sortie vs.*

## Description du projet

Une source est rattachée à un circuit, et n'importe quelle source peut être combinée avec n'importe quel circuit, soit 20 combinaisons.

**Les sources** : rectangulaire, créneau, échelon, triangulaire, sinusoïdale.

![Les 5 sources](figures/sources.png)

**Les circuits**, avec les valeurs utilisées par défaut :

| Circuit | Type | Équation | Valeurs |
|---|---|---|---|
| A | RC passe-bas | vs' = (ve - vs) / (RC) | R = 50 Ω, C = 1 nF |
| B | Détecteur de crête à diode | diode passante si ve > Vbe : C se charge à travers R1 ; sinon C se décharge dans R2 | R1 = 36 Ω, R2 = 180 Ω, C = 1 nF, Vbe = 0,6 V |
| C | RLC passe-bas | vs'' = -(R/L) vs' + (ve - vs) / (LC) | R = 120 Ω, L = 1 µH, C = 0,1 nF |
| D | RLC passe-bande | vs'' = (ve' - vs') / (RC) - vs / (LC) | R = 1,2 Ω, L = 10 nH, C = 0,1 µF |

## Organisation des classes

```mermaid
classDiagram
    class source {
        <<abstraite>>
        #float amplitude
        #float dephasage
        +ve(t) float
    }
    class circuit {
        #source* s
        #float pas
        +f(u, t) float
        +f_double(u, v, t) float
        +euler(h, tfin, fichier)
        +euler_double(h, tfin, fichier)
    }
    source <|-- rectangulaire
    source <|-- creneau
    source <|-- echelon
    source <|-- triangulaire
    source <|-- sinusoidale
    circuit <|-- circuit_A
    circuit <|-- circuit_B
    circuit <|-- circuit_C
    circuit <|-- circuit_D
    circuit o-- source
```

- **Héritage** : tout ce qui est commun est écrit une seule fois dans les classes mères `source` et `circuit`.
- **Polymorphisme** : `ve`, `f` et `f_double` sont virtuelles. La méthode d'Euler appelle la bonne équation sans savoir de quel circuit il s'agit.
- **Pour ajouter un circuit**, il suffit de créer une classe fille et d'y écrire son équation. Le solveur ne change pas.

Les circuits A et B sont du premier ordre et passent par `euler`. Les circuits C et D sont du second ordre : `euler_double` calcule vs et sa dérivée à chaque pas.

## Vérification

Avec un échelon de 1 V et un pas de 0,1 ns, les résultats ont été comparés aux solutions exactes :

| Circuit | Résultat attendu | Écart avec la simulation |
|---|---|---|
| A | charge exponentielle, constante de temps 50 ns | moins de 1 mV |
| B | tension finale 0,333 V | moins de 1 mV |
| C | dépassement à 1,095 V (amortissement 0,6) | 3,2 mV au maximum |
| D | oscillation amortie à 5 MHz, maximum 0,218 V | 1,2 mV au maximum |

![Réponse des 4 circuits à un échelon](figures/circuits_echelon.png)

## Structure du dépôt

- `main.cpp` : menu et programme de test.
- `source.h`, `source.cpp` : classe `source` et ses cinq classes filles.
- `circuit.h`, `circuit.cpp` : classe `circuit`, méthode d'Euler et les quatre circuits.
- `trace_ve.m`, `trace_vs.m` : tracé des résultats dans MATLAB.
- `projet.cbp` : projet Code::Blocks.
- `figures/` : courbes obtenues dans MATLAB.

## Utilisation

1. Ouvrir `projet.cbp` dans Code::Blocks et lancer avec `F9`, ou compiler à la main :

   ```bash
   g++ -Wall -O2 main.cpp source.cpp circuit.cpp -o simulateur
   ```

2. Choisir un mode dans le menu :
   - **1** : tester une source seule (fichier `ve`) ;
   - **2** : choisir un circuit et une source avec les valeurs par défaut (fichier `vs`) ;
   - **3** : entrer soi-même les valeurs des composants et de la source (fichier `vs`).

3. Dans MATLAB, lancer `trace_ve.m` ou `trace_vs.m` depuis le même dossier.

Exemple avec le détecteur de crête (circuit B) et une source sinusoïdale :

![Capture MATLAB du circuit B](figures/circuit_B_sinusoide_capture_matlab.png)

---
*Bureau d'études de programmation orientée objet, département 3EA, ENSEEIHT, 2026.*
