#pragma once

#include "MapLoader.h"

// Charge une carte aleatoire
// nbRegions = nombre de regions (cellules jouables)
// rows, cols = taille de la grille
void LoadRandomMap(Regions& regions, unsigned int nbRegions, unsigned int rows, unsigned int cols);
