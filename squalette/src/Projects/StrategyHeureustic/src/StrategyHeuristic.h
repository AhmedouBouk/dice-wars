#pragma once

#include "../../../Commun/IStrategyLib.h"
#include <vector>

// Structure pour representer une attaque possible
struct Attaque {
    unsigned int depuis;        // Cellule d'ou on attaque
    unsigned int vers;          // Cellule cible
    double probaVictoire;       // Probabilite de gagner le combat
};

class StrategyHeuristic
{
public:
    StrategyHeuristic(unsigned int id, unsigned int nbPlayer, const SMap* map);
    StrategyHeuristic(const StrategyHeuristic& obj) = delete;
    StrategyHeuristic(StrategyHeuristic&& obj) = delete;
    virtual ~StrategyHeuristic();
    StrategyHeuristic& operator=(const StrategyHeuristic& obj) = delete;
    StrategyHeuristic& operator=(StrategyHeuristic&& obj) = delete;

public:
    bool PlayTurn(unsigned int gameTurn, const SGameState* state, STurn* turn);

protected:
    // Copie la carte en profondeur
    void copierCarte(const SMap* map);
    
    // Trouve toutes les attaques possibles
    std::vector<Attaque> trouverAttaquesPossibles(const SGameState* state) const;
    
    // Calcule la probabilite de gagner un combat
    double calculerProbaVictoire(unsigned int nosDes, unsigned int desAdverses) const;

protected:
    const unsigned int Id;
    const unsigned int NbPlayer;
    SMap Map;
    
    // Table des probabilites de victoire
    double tableProba[9][9];
    
    // Seuil minimum pour attaquer
    static constexpr double PROBA_MINIMUM = 0.5;
};