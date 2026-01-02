#include "StrategyHeuristic.h"
#include <algorithm>

StrategyHeuristic::StrategyHeuristic(unsigned int id, unsigned int nbPlayer, const SMap* map) :
    Id(id),
    NbPlayer(nbPlayer)
{
    // Copie de la carte
    copierCarte(map);

    // Table des probabilites precalculee basée sur des simulations de combats
    static const double probas[9][9] = {
        {0.000, 0.000, 0.000, 0.000, 0.000, 0.000, 0.000, 0.000, 0.000},
        {0.000, 0.417, 0.106, 0.027, 0.007, 0.002, 0.000, 0.000, 0.000},
        {0.000, 0.838, 0.445, 0.171, 0.065, 0.025, 0.010, 0.004, 0.002},
        {0.000, 0.973, 0.773, 0.454, 0.206, 0.091, 0.040, 0.018, 0.008},
        {0.000, 0.996, 0.939, 0.741, 0.464, 0.233, 0.111, 0.052, 0.025},
        {0.000, 0.999, 0.987, 0.909, 0.723, 0.464, 0.240, 0.118, 0.057},
        {0.000, 1.000, 0.997, 0.974, 0.890, 0.699, 0.453, 0.241, 0.121},
        {0.000, 1.000, 1.000, 0.994, 0.963, 0.861, 0.667, 0.423, 0.225},
        {0.000, 1.000, 1.000, 0.999, 0.990, 0.947, 0.834, 0.621, 0.398}
    };

    for (int a = 0; a <= 8; ++a)
        for (int d = 0; d <= 8; ++d)
            tableProba[a][d] = probas[a][d];
}

StrategyHeuristic::~StrategyHeuristic()
{
    if (Map.cells != nullptr)
    {
        for (unsigned int i = 0; i < Map.nbCells; ++i)
            delete[] Map.cells[i].neighbors;
        delete[] Map.cells;
    }
}

void StrategyHeuristic::copierCarte(const SMap* map)
{
    if (map == nullptr || map->cells == nullptr)
    {
        Map.cells = nullptr;
        Map.nbCells = 0;
        return;
    }

    Map.nbCells = map->nbCells;
    Map.cells = new SCell[Map.nbCells];

    // Copie des cellules
    for (unsigned int i = 0; i < Map.nbCells; ++i)
    {
        Map.cells[i].infos = map->cells[i].infos;
        Map.cells[i].nbNeighbors = map->cells[i].nbNeighbors;
        Map.cells[i].neighbors = new pSCell[Map.cells[i].nbNeighbors];
    }

    // Rebranchement des pointeurs voisins
    for (unsigned int i = 0; i < Map.nbCells; ++i)
    {
        for (unsigned int j = 0; j < Map.cells[i].nbNeighbors; ++j)
        {
            unsigned int idVoisin = map->cells[i].neighbors[j]->infos.id;
            Map.cells[i].neighbors[j] = &Map.cells[idVoisin];
        }
    }
}

bool StrategyHeuristic::PlayTurn(unsigned int /*gameTurn*/, const SGameState* state, STurn* turn)
{
    // Trouver toutes les attaques possibles
    std::vector<Attaque> attaques = trouverAttaquesPossibles(state);

    if (attaques.empty())
        return false;

    // Trier par probabilite de victoire (meilleure en premier)
    std::sort(attaques.begin(), attaques.end(),
        [](const Attaque& a, const Attaque& b) { return a.probaVictoire > b.probaVictoire; });

    // Prendre la meilleure attaque si elle est assez sure
    if (attaques[0].probaVictoire >= PROBA_MINIMUM)
    {
        turn->cellFrom = attaques[0].depuis;
        turn->cellTo = attaques[0].vers;
        return true;
    }

    return false;
}

std::vector<Attaque> StrategyHeuristic::trouverAttaquesPossibles(const SGameState* state) const
{
    std::vector<Attaque> attaques;
    
    for (unsigned int i = 0; i < Map.nbCells; ++i)
    {
        // On peut attaquer seulement depuis nos cellules avec 2+ des
        if (state->cells[i].owner != Id || state->cells[i].nbDices <= 1)
            continue;
        
        // Regarder les voisins
        for (unsigned int j = 0; j < Map.cells[i].nbNeighbors; ++j)
        {
            unsigned int idVoisin = Map.cells[i].neighbors[j]->infos.id;
            
            // Attaquer seulement les ennemis
            if (state->cells[idVoisin].owner != Id)
            {
                Attaque att;
                att.depuis = i;
                att.vers = idVoisin;
                att.probaVictoire = calculerProbaVictoire(
                    state->cells[i].nbDices,
                    state->cells[idVoisin].nbDices);
                attaques.push_back(att);
            }
        }
    }
    
    return attaques;
}

double StrategyHeuristic::calculerProbaVictoire(unsigned int nosDes, unsigned int desAdverses) const
{
    unsigned int a = std::min(nosDes, 8u);
    unsigned int d = std::min(desAdverses, 8u);
    return tableProba[a][d];
}