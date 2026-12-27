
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
        cout << "0 : Retour au menu principal" << endl;

        cout << "Votre choix : ";
        cin >> choixParametre;

        switch (choixParametre) {

            case 1:
                b.afficher_sans_score();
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

        cout << "1  : Afficher tous les mangas" << endl;
        cout << "2  : Rechercher un manga" << endl;
        cout << "3  : Top 5 des mangas" << endl;
        cout << "4  : Trier les mangas" << endl;
        cout << "5  : Consulter les details" << endl;
        cout << "6  : Ajouter / Modifier / Supprimer" << endl;
        cout << "7  : Parametres" << endl;
        cout << "8  : Filtrer par score" << endl;
        cout << "9  : Consulter les personnages" << endl;
        cout << "10 : Voir la couverture" << endl;
        cout << "11 : Voir la bande-annonce" << endl;
        cout << "0  : Quitter" << endl;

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
                int id;
                int choixRecherche;
                do{
                    cout << "Rechercher par : " << endl;
                    cout << "1 : Titre" << endl;
                    cout << "2 : ID" << endl;   
                    cout << "0 : Retour au menu principal" << endl;
                    cout << "Votre choix : ";   
                    cin >> choixRecherche;
                    switch (choixRecherche)
                    {
                    case 1:
                        cout << "Entrez le titre du manga : ";
                        cin.ignore();
                        getline(cin, title);
                        b.rechercher_par_titre(title);
                        break;
                    case 2:
                        cout << "Entrez l'ID du manga : ";
                        cin >> id;
                        b.rechercher_par_id(id);
                        break;
                    case 0:
                        cout << "Retour au menu principal" << endl;
                        break;
                    
                    default:
                        cout << "Choix invalide" << endl;
                        break;
                    }



                }while (choixRecherche != 0);

                
            }

            case 3:
                b.afficher_top5();
                break;

            case 4:{
                int choixTri;
                do {
                    cout << "Entrez le critère de tri :" << endl;
                    cout << "1 : Par score" << endl;
                    cout << "2 : Par ID" << endl;
                    cout << "3 : Par nombre de chapitres" << endl;
                    cout << "4 : Par titre" << endl;
                    cout << "0 : Retour au menu principal" << endl;
                    cin >> choixTri;

                    switch (choixTri) {
                        case 1:
                            b.trier_par_score();
                            break;
                        case 2:
                            b.trier_par_id();
                            break;
                        case 3:
                            b.trier_par_chapitres();
                            break;
                        case 4:
                            b.trier_par_titre();
                            break;
                        case 0:
                            cout << "Retour au menu principal" << endl;
                            break;    
                        default:
                            cout << "Choix invalide" << endl;
                            break;
                    }
                }while (choixTri != 0);
                break;
            }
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
             
            case 8:
            {
                double scoreMin;
                cout << "Entrez le score minimal : ";
                cin >> scoreMin;
                b.filtrer_par_score(scoreMin);
                break;
            }  
            case 9:
            {
                cout << "\n------ PERSONNAGES ------" << endl;
                for (const Manga& manga : b.getListe())
                {
                    cout << "\nManga : " << manga.getTitre() << endl;
                    const vector<Personnage>& personnages = manga.getPersonnages();

                    if (personnages.empty())
                    {
                        cout << "Aucun personnage disponible." << endl;
                    }
                    else
                    {
                        for (const Personnage& personnage : personnages)
                        {
                            cout << "- " << personnage.nom;
                            if (!personnage.role.empty())
                                cout << " (" << personnage.role << ")";
                            cout << endl;
                        }
                    }
                }
                break;
            }
            case 10:
                b.voir_couverture();
                break; 
            
            case 11:
                b.voir_bande_annonce();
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


































































































































































