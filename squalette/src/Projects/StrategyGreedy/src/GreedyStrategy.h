#pragma once

#include "../../../Commun/IStrategyLib.h"
#include <vector>

class GreedyStrategy
{
public:
    GreedyStrategy(unsigned int id, unsigned int nbPlayer, const SMap* map);
    GreedyStrategy(const GreedyStrategy &obj) = delete;
    GreedyStrategy(GreedyStrategy &&obj) = delete;
    virtual ~GreedyStrategy();
    GreedyStrategy& operator=(const GreedyStrategy &obj) = delete;
    GreedyStrategy& operator=(GreedyStrategy &&obj) = delete;

public:
    bool PlayTurn(unsigned int gameTurn, const SGameState *state, STurn *turn);

protected:
    void CopyMap(const SMap* map);
    void FreeMap();
    void RecomputeMoves(const SGameState* state);

protected:
    const unsigned int Id;
    const unsigned int NbPlayer;
    SMap Map;

    unsigned int LastGameTurn;
    std::vector<STurn> PendingMoves;
};
