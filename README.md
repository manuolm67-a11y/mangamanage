# Manga Manager

Application console en C++ pour consulter et gérer des mangas.

## Membres du groupe
- Marwa Omar Said
- Marjan Farhan Abdi
- Roda Mouktar Imen

## Prérequis
- Windows, MSYS2 (terminal UCRT64) et g++ compatible C++17
- SFML 3.1.0 (paquet `mingw-w64-ucrt-x86_64-sfml`)
- nlohmann/json (inclus dans le dossier `nlohmann/`)
- Ajouter `C:\msys64\ucrt64\bin` au Path

## Installation
    pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-sfml
    git clone https://github.com/manuolm67-a11y/mangamanage.git

## Compilation et exécution
    g++ -std=c++17 Application.cpp Bibliotheque.cpp Manga.cpp Personnage.cpp GestionAudio.cpp -o Application -lsfml-audio -lsfml-system
    .\Application

Lancer le programme depuis le dossier du projet.
Ne pas compiler `main.cpp` avec ces fichiers (il contient un second `main`).

## Médias
- Couvertures : `assets/images/`, ouvertes avec un logiciel externe.
- Bandes-annonces : navigateur et Internet nécessaires.
- Audio : fichiers MP3 dans `assets/audio/`, contrôlés depuis l'option 5 (Détails).
  Les chansons protégées ne sont pas publiées sur GitHub.

## Sauvegarde
L'option 6 écrit dans `mangas.json` et garde l'ancienne version dans `mangas.json.bak`.
Les changements apparaissent dans les autres options au redémarrage.

## Plein écran (étape 10)
F11 active et désactive le plein écran de VS Code. La touche Échap n'est pas gérée
par l'application : dans les sous-menus, on revient en arrière avec l'option 0.


## Outils et aides utilisés
- VS Code, Git, GitHub
- Données : MyAnimeList ; 
Les musiques d'ambiance: télécharger dépuis Pixabay
On associer 80 mangas avec des musiques d'ambiance classer selon leurs genre  parce qu' on a pas pu mettre les opening   et 20 mangas sont sans musique
## Interface graphique (Qt 6)
Paquet : mingw-w64-ucrt-x86_64-qt6-base

    C:/msys64/ucrt64/share/qt6/bin/uic.exe fenetre.ui -o ui_fenetre.h
    g++ fenetre2.cpp Bibliotheque.cpp Manga.cpp Personnage.cpp GestionAudio.cpp -o MangaManager -I C:/msys64/ucrt64/include/qt6 -lQt6Widgets -lQt6Gui -lQt6Core -lsfml-audio -lsfml-system
    .\MangaManager
