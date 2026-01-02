## Table des matières
- [Prérequis (WSL/Linux)](#prérequis-wsllinux)
- [Compilation (WSL/Linux)](#compilation-wsllinux)
- [Configuration initiale (première fois seulement)](#configuration-initiale-première-fois-seulement)
- [Exécution (WSL/Linux)](#exécution-wsllinux)
- [Options de la commande `dicewars`](#options-de-la-commande-dicewars)
- [Recompiler après modifications](#recompiler-après-modifications)
- [Chemins WSL](#chemins-wsl)
- [Commande rapide (tout-en-un)](#commande-rapide-tout-en-un)
- [Dépannage](#dépannage) 

##  Prérequis (WSL/Linux)

Avant de commencer, assurez-vous d'avoir installé les outils suivants dans WSL :

```bash
sudo apt update
sudo apt install cmake ninja-build g++
```

---

##  Compilation (WSL/Linux)

### Étape 1 : Naviguer vers le dossier du projet

```bash
cd squalette
```

### Étape 2 : Configurer le projet avec CMake

Cette commande génère les fichiers de build pour Linux en mode Debug :

```bash
cmake --preset linux-debug
```

### Étape 3 : Compiler le projet

```bash
cmake --build out/build/linux-debug
```

Les fichiers compilés seront générés dans : `squalette/bin/Linux/Debug/`

---

##  Configuration initiale (première fois seulement)

Ces étapes sont nécessaires car le projet ne contient pas le code source du moteur de jeu, seulement les binaires pré-compilés.

### Étape 1 : Copier le moteur de jeu

Depuis la racine du projet (`mini-projet-cpp`), copiez les fichiers manquants (`dicewars`, `gui.so`, `referee.so`, `strategy.so`, `guistats.so`) vers votre dossier de travail :

```bash
cp binaires/bin/Linux/Debug/{dicewars,gui.so,referee.so,strategy.so,guistats.so} squalette/bin/Linux/Debug/
```

### Étape 2 : Lier les fichiers Web

Créez un lien pour que le jeu trouve l'interface web (sinon erreur 404) :

```bash
cd squalette/bin/Linux/Debug
ln -sf ../../../data data
```

---

##  Exécution (WSL/Linux)

### Étape 1 : Naviguer vers le dossier des binaires

Depuis la racine du projet :

```bash
cd squalette/bin/Linux/Debug/
```

### Étape 2 : Lancer le jeu
# Exemple de test avec la nouvelle strategie

```bash
./dicewars \
  -s ./strategyheuristic.so \
  -s ./strategyDummy.so \
  -g ./gui.so \
  -r ./referee.so \
  -m ./genmap.so \
  --mapsize 25,25
```

>  **Note** : Ici, on utilise `strategy.so` pour les deux joueurs (stratégie de base). Vous pouvez remplacer par `./strategydummy.so` (ne fait rien) ou `./strategyheuristic.so` .

### Exemple : Tester votre stratégie heuristique

Pour tester la stratégie heuristique contre la stratégie dummy :

```bash
./dicewars \
  -s ./strategyheuristic.so \
  -s ./strategydummy.so \
  -g ./gui.so \
  -r ./referee.so \
  -m ./genmap.so \
  --mapsize 25,25
```

### Variantes d'affichage et de test

#### Utiliser les statistiques (`guistats.so`)

Pour afficher uniquement les statistiques sans interface graphique complète :

```bash
./dicewars \
  -s ./strategy.so \
  -s ./strategyheuristic.so \
  -g ./guistats.so \
  -r ./referee.so \
  -m ./genmap.so \
  --mapsize 25,25
```

#### Tester le générateur de carte (`maptester`)

Le `maptester` permet de visualiser les cartes générées sans lancer de partie :

```bash
./maptester -m ./genmap.so --mapsize 25,25
```

### Étape 3 : Ouvrir l'interface graphique

Ouvrez votre navigateur et allez sur : **http://localhost:5678**

---

##  Options de la commande `dicewars`

-------------------------------------------------------------------------------------
| Option           | Description                                                      |
| ---------------- | ---------------------------------------------------------------- |
| `-s, --strategy` | Librairie de stratégie d'un joueur (minimum 2 requis)            |
| `-g, --gui`      | Librairie d'affichage graphique                                  |
| `-r, --referee`  | Librairie de l'arbitre du jeu                                    |
| `-m, --map`      | Librairie de génération de carte                                 |
| `--mapsize`      | Dimensions de la carte au format `lignes,colonnes` (ex: `25,25`) |
------------------------------------------------------------------------------------- 

---

##  Recompiler après modifications

Après avoir modifié le code source de votre stratégie, recompilez avec :

```bash
cd squalette
cmake --build out/build/linux-debug
```

Puis relancez le jeu depuis `squalette/bin/Linux/Debug/`.

---



### Chemins WSL

Dans WSL, les chemins Windows sont accessibles via `/mnt/c/...`. Par exemple :
- `C:\Users\HP\Desktop` → `/mnt/c/Users/HP/Desktop`

---

##  Commande rapide (tout-en-un)

Pour compiler et lancer rapidement après des modifications :

```bash
cd squalette && \
cmake --build out/build/linux-debug && \
cd bin/Linux/Debug && \
./dicewars -s ./strategydummy.so -s ./strategydummy.so -g ./gui.so -r ./referee.so -m ./genmap.so --mapsize 25,25
```

## Dépannage
(Quelques problèmes précédemment rencontrés)
- **Erreurs d'inclusion (e.g., "dlfcn.h" introuvable)** : Assurez-vous que votre environnement WSL est configuré avec les bons chemins d'inclusion. Si vous utilisez VS Code, mettez à jour `.vscode/c_cpp_properties.json` avec les chemins vers MinGW ou votre compilateur.
- **Fichiers manquants après compilation** : Vérifiez que les binaires pré-compilés ont été copiés correctement depuis `binaires/bin/Linux/Debug/`.
- **Erreur 404 dans le navigateur** : Confirmez que le lien symbolique `data` a été créé dans `squalette/bin/Linux/Debug/`.
- **Problèmes de compilation** : Relancez `cmake --preset linux-debug` si les fichiers de build sont corrompus.


