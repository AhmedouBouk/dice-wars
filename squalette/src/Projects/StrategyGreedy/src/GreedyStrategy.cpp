#include "GreedyStrategy.h"
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <limits>
#include <cstring>

GreedyStrategy::GreedyStrategy(unsigned int id, unsigned int nbPlayer, const SMap* map) :
    Id(id),
    NbPlayer(nbPlayer),
    LastGameTurn(std::numeric_limits<unsigned int>::max())
{
    Map.cells = nullptr;
    Map.nbCells = 0;
    if (map) CopyMap(map);
}

GreedyStrategy::~GreedyStrategy()
{
    FreeMap();
}

void GreedyStrategy::CopyMap(const SMap* map)
{
    if (!map) return;
    unsigned int n = map->nbCells;
    Map.nbCells = n;
    Map.cells = new SCell[n];

    std::unordered_map<const SCell*, unsigned int> idx;
    for (unsigned int i = 0; i < n; ++i) idx[&map->cells[i]] = i;

    // First pass: copy infos and allocate neighbor arrays
    for (unsigned int i = 0; i < n; ++i)
    {
        const SCell &src = map->cells[i];
        Map.cells[i].infos = src.infos;
        Map.cells[i].nbNeighbors = src.nbNeighbors;
        if (src.nbNeighbors)
            Map.cells[i].neighbors = new pSCell[src.nbNeighbors];
        else
            Map.cells[i].neighbors = nullptr;
    }

    // Second pass: set neighbor pointers to the copied map
    for (unsigned int i = 0; i < n; ++i)
    {
        const SCell &src = map->cells[i];
        for (unsigned int j = 0; j < src.nbNeighbors; ++j)
        {
            const SCell* origNb = src.neighbors[j];
            unsigned int idxNb = idx[origNb];
            Map.cells[i].neighbors[j] = &Map.cells[idxNb];
        }
    }
}

void GreedyStrategy::FreeMap()
{
    if (!Map.cells) return;
    unsigned int n = Map.nbCells;
    for (unsigned int i = 0; i < n; ++i)
    {
        if (Map.cells[i].neighbors) delete [] Map.cells[i].neighbors;
    }
    delete [] Map.cells;
    Map.cells = nullptr;
    Map.nbCells = 0;
}

void GreedyStrategy::RecomputeMoves(const SGameState* state)
{
    PendingMoves.clear();
    if (!state) return;
    unsigned int n = state->nbCells;

    struct Candidate { STurn t; int score; };
    std::vector<Candidate> cand;
    std::vector<bool> usedSource(n, false);

    for (unsigned int i = 0; i < n; ++i)
    {
        const SCellInfo &ci = state->cells[i];
        if (ci.owner != Id) continue;
        unsigned int myDice = ci.nbDices;

        // iterate neighbors from copied Map (topology)
        if (i >= Map.nbCells) continue;
        SCell &s = Map.cells[i];
        for (unsigned int k = 0; k < s.nbNeighbors; ++k)
        {
            unsigned int nbIdx = s.neighbors[k]->infos.id;
            // find neighbor index in state array (ids should match indices)
            unsigned int j = nbIdx;
            if (j >= n) continue;
            const SCellInfo &nj = state->cells[j];
            if (nj.owner == Id) continue;
            int enemyDice = (int)nj.nbDices;
            if ((int)myDice <= enemyDice + 1) continue; // require advantage

            // score by margin and enemy value
            int score = (int)myDice - enemyDice;
            Candidate c;
            c.t.cellFrom = ci.id;
            c.t.cellTo = nj.id;
            c.score = score * 100 - (int)nj.nbDices;
            cand.push_back(c);
        }
    }

    // sort descending score
    std::sort(cand.begin(), cand.end(), [](const Candidate &a, const Candidate &b){ return a.score > b.score; });

    // avoid using same source multiple times in this simple heuristic
    std::unordered_set<unsigned int> usedSourcesIds;
    for (auto &c : cand)
    {
        if (usedSourcesIds.find(c.t.cellFrom) != usedSourcesIds.end()) continue;
        PendingMoves.push_back(c.t);
        usedSourcesIds.insert(c.t.cellFrom);
    }
}

bool GreedyStrategy::PlayTurn(unsigned int gameTurn, const SGameState *state, STurn *turn)
{
    if (!state || !turn) return false;

    if (gameTurn != LastGameTurn)
    {
        LastGameTurn = gameTurn;
        RecomputeMoves(state);
    }

    if (!PendingMoves.empty())
    {
        *turn = PendingMoves.front();
        PendingMoves.erase(PendingMoves.begin());
        return true;
    }

    return false;
}
