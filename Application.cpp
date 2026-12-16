
#include <iostream>
#include <string>
#include <limits>
#include "Manga.h"
#include "Bibliotheque.h"

using namespace std;

int main() {

    Bibliotheque b;

    b.chargermanga();

    int choix;

    do {

        cout << "----------- MENU ----------" << endl;

        cout << "0 : Afficher tous les mangas " << endl;
        cout << "1 : Ajouter un manga " << endl;
        cout << "2 : Rechercher un manga via son titre " << endl;
        cout << "3 : Trier par score " << endl;
        cout << "4 : Quitter " << endl;

        cout << "Entrer votre choix : ";

        cin >> choix;

        switch (choix) {

            case 0:
                b.afficher_all_Mangas();
                break;

            case 1:
                b.ajouterManga();
                b.afficher_all_Mangas();
                break;

            case 2: {
                string title;

                cout << "Entrez le titre du manga à rechercher : ";

                cin.ignore(); // Ignore le caractère du retour à la ligne restant dans le flux d'entrée

                getline(cin, title);

                b.rechercher_par_titre(title);
                break;
            }

            case 3:
                b.trier_par_score();
                b.afficher_all_Mangas();
                break;

            case 4:
                cout << "Vous avez choisi de quitter le menu !" << endl;
                break;

            default:
                cout << "Choix invalide" << endl;
        }

    } while (choix != 4);

    return 0;
}








































































































































































































































