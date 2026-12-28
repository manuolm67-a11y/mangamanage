

#include <iostream>
#include <string>
#include <limits>
#include "Manga.h"
#include "Menu.h"
#include "Bibliotheque.h"

using namespace std;


 int lireId(const std::string& question) {
                    std::string saisie;
                    while (true) {
                        std::cout << question;
                        if (!std::getline(std::cin >> std::ws, saisie)) return -1;
                        if (saisie.size() < 10 &&
                            saisie.find_first_not_of("0123456789") == std::string::npos)
                            return std::stoi(saisie);
                        std::cout << "Erreur : entrez un nombre entier.\n";
                    }
                }

// Un titre doit contenir au moins une lettre
string lireTitre(const std::string& question) {
    string s;
    while (true) {
        std::cout << question;
        if (!std::getline(std::cin >> std::ws, s)) return "";
        for (unsigned char c : s)
            if (std::isalpha(c)) return s;
        std::cout << "Erreur : le titre doit contenir des lettres.\n";
    }
}

// Un score est un nombre entre 0 et 10
double lireScore(const std::string& question) {
    string s;
    while (true) {
        cout << question;
        if (!getline(std::cin >> ws, s)) return 0;
        char* fin = nullptr;
        const double score = strtod(s.c_str(), &fin);
        if (fin != s.c_str() && *fin == '\0' && score >= 0 && score <= 10)
            return score;
        cout << "Erreur : entrez un nombre entre 0 et 10 (ex : 8.5).\n";
    }
}

void parametres(Bibliotheque& b, bool& horizontal) {

    int choixParametre;

    do {
        cout << "\n------ PARAMETRES ------" << endl;
        cout << "1 : Afficher les mangas sans leurs scores" << endl;
        cout << "2 : Changer la disposition du menu" << endl;
        cout << "0 : Retour au menu principal" << endl;

        cout << "Votre choix : ";
        cin >> choixParametre;

        switch (choixParametre) {
            case 1:
                b.afficher_sans_score();
                break;
            case 2:
                horizontal = !horizontal;
                cout << "Disposition changee." << endl;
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
    bool horizontal = false;
   

    do
    {
        cout << "\n----------- MENU ----------" << endl;
        effacerEcran();
        afficherMenu(horizontal);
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
                    {
                        string title = lireTitre("Entrez le titre du manga : ");
                        b.rechercher_par_titre(title);
                        break;
                    }
                    case 2:
                    {
                        int id = lireId("Entrez l'ID du manga : ");
                        b.rechercher_par_id(id);
                        break;
                    }
                    case 0:
                        cout << "Retour au menu principal" << endl;
                        break;
                    
                    default:
                        cout << "Choix invalide" << endl;
                        break;
                    }



                }while (choixRecherche != 0);
                break;

                
            }

            case 3:
                b.afficher_top5();
                break;

            case 4:{
                int choixTri;
                do {
                    cout << "Entrez le critere de tri :" << endl;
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
                parametres(b, horizontal);
                break;
             
            case 8:
            {   
                double scoreMin= lireScore("Entrez le score minimal : ");
                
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
        if (choix != 0) pause();

    } while (choix != 0);

    return 0;
}


































































































































































