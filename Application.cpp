
#include <iostream>
#include <string>
#include <limits>
#include "Manga.h"
#include "Bibliotheque.h"

using namespace std;



void parametres(Bibliotheque& b) {

    int choixParametre;

    do {

        cout << "\n------ PARAMETRES ------" << endl;
        cout << "1 : Afficher les mangas sans leurs scores" << endl;
        cout << "2 : Afficher les titres par ordre alphabetique" << endl;
        cout << "0 : Retour au menu principal" << endl;

        cout << "Votre choix : ";
        cin >> choixParametre;

        switch (choixParametre) {

            case 1:
                b.afficher_sans_score();
                break;

            case 2:
                b.trier_par_titre();
                break;

            case 0:
                cout << "Retour au menu principal" << endl;
                break;

            default:
                cout << "Choix invalide" << endl;
        }

    } while (choixParametre != 0);
}


int main()
{
    Bibliotheque b;

    b.chargermanga();

    int choix;
   

    do
    {
        cout << "\n----------- MENU ----------" << endl;

        cout << "1 : Afficher tous les mangas" << endl;
        cout << "2 : Rechercher un manga" << endl;
        cout << "3 : Top 5 des mangas" << endl;
        cout << "4 : Trier par Score " << endl;
        cout << "5 : Consulter les details" << endl;
        cout << "6 : Ajouter / Modifier / Supprimer" << endl;
        cout << "7 : Parametres" << endl;
        cout << "0 : Quitter" << endl;

        cout << "Entrer votre choix : ";
        cin >> choix;

        switch (choix)
        {
            case 1:
                b.afficher_all_Mangas();
                break;

            case 2:
            {
                string title;

                cout << "Entrez le titre du manga : ";

                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin, title);

                b.rechercher_par_titre(title);
                break;
            }

            case 3:
                b.afficher_top5();
                break;

            case 4:
                b.trier_par_score();
                b.afficher_all_Mangas();
                break;

            case 5:
                b.consulter_details();
                break;

            // SOUS-MENU GESTION DES MANGAS
            case 6:
            {
                int GestionMangas;

                do
                {
                    cout << "\n------ GESTION DES MANGAS ------" << endl;
                    cout << "1 : Ajouter un manga" << endl;
                    cout << "2 : Modifier un manga" << endl;
                    cout << "3 : Supprimer un manga" << endl;
                    cout << "0 : Retour au menu principal" << endl;

                    cout << "Votre choix : ";
                    cin >> GestionMangas;

                    switch (GestionMangas)
                    {
                        case 1:
                            b.ajouterManga();
                            break;

                        case 2:
                            b.modifierManga();
                            break;

                        case 3:
                            b.supprimerManga();
                            break;

                        case 0:
                            cout << "Retour au menu principal" << endl;
                            break;

                        default:
                            cout << "Choix invalide " << endl;
                            break;
                    }

                } while (GestionMangas != 0);

                break;
            }

            case 7:
                parametres(b);
                break;

            case 0:
                cout << "Vous avez choisi de quitter le menu " << endl;
                break;

            default:
                cout << "Choix invalide " << endl;
                break;
        }

    } while (choix != 0);

    return 0;
}


































































































































































