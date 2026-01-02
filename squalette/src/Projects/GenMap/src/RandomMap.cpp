#include "RandomMap.h"
#include <random>
#include <algorithm>
#include <queue>

void LoadRandomMap(Regions& regions, unsigned int nbRegions, unsigned int rows, unsigned int cols)
{
	regions.clear();
	
	// Grille: -1 = cellule pas encore assignee
	std::vector<std::vector<int>> grille(rows, std::vector<int>(cols, -1));
	
	// Generateur aleatoire
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> distRow(0, rows - 1);
	std::uniform_int_distribution<> distCol(0, cols - 1);
	
	// Placer les graines de chaque region
	std::vector<std::pair<unsigned int, unsigned int>> graines;
	for (unsigned int i = 0; i < nbRegions; ++i)
	{
		unsigned int r, c;
		int essais = 0;
		do {
			r = distRow(gen);
			c = distCol(gen);
			essais++;
		} while (grille[r][c] != -1 && essais < 100);
		
		if (grille[r][c] == -1)
		{
			grille[r][c] = i;
			graines.push_back({r, c});
		}
	}
	
	// Directions voisins (4 directions)
	const int dr[] = {-1, 0, 0, 1};
	const int dc[] = {0, -1, 1, 0};
	
	// Files pour la croissance de chaque region
	std::vector<std::queue<std::pair<unsigned int, unsigned int>>> files(graines.size());
	for (unsigned int i = 0; i < graines.size(); ++i)
		files[i].push(graines[i]);
	
	// Faire grandir les regions jusqu'a remplir la grille
	bool change = true;
	while (change)
	{
		change = false;
		
		// Ordre aleatoire pour une croissance equilibree
		std::vector<unsigned int> ordre(graines.size());
		for (unsigned int i = 0; i < graines.size(); ++i) ordre[i] = i;
		std::shuffle(ordre.begin(), ordre.end(), gen);
		
		for (unsigned int idx : ordre)
		{
			if (files[idx].empty()) continue;
			
			auto [r, c] = files[idx].front();
			files[idx].pop();
			
			// Etendre vers les voisins libres
			for (int d = 0; d < 4; ++d)
			{
				int nr = r + dr[d];
				int nc = c + dc[d];
				
				if (nr >= 0 && nr < (int)rows && nc >= 0 && nc < (int)cols)
				{
					if (grille[nr][nc] == -1)
					{
						grille[nr][nc] = idx;
						files[idx].push({(unsigned int)nr, (unsigned int)nc});
						change = true;
					}
				}
			}
			
			// Remettre si encore des voisins libres
			for (int d = 0; d < 4; ++d)
			{
				int nr = r + dr[d];
				int nc = c + dc[d];
				if (nr >= 0 && nr < (int)rows && nc >= 0 && nc < (int)cols && grille[nr][nc] == -1)
				{
					files[idx].push({r, c});
					break;
				}
			}
		}
	}
	
	// Construire les regions
	regions.resize(graines.size());
	for (unsigned int r = 0; r < rows; ++r)
	{
		for (unsigned int c = 0; c < cols; ++c)
		{
			int regionId = grille[r][c];
			if (regionId >= 0 && regionId < (int)graines.size())
				regions[regionId].push_back({r, c});
		}
	}
	
	// Supprimer les regions vides
	regions.erase(
		std::remove_if(regions.begin(), regions.end(),
			[](const auto& r) { return r.empty(); }),
		regions.end());
}
