#pragma once
// v 1.0

#include "../../../Commun/IStrategyLib.h"
#include "../../../Commun/library.h"

extern "C"
{
    API_EXPORT void InitStrategy(SInfo* info);

    API_EXPORT IStrategy* StrategyFactory();
    API_EXPORT void StrategyDelete(IStrategy* obj);
}
