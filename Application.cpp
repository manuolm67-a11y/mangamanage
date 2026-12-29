#include <iostream>
#include <string>
#include <limits>
#include "Manga.h"
#include "Menu.h"
#include "Bibliotheque.h"
#include "Crud.h"
#include "GestionAudio.h"   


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

void parametres(Bibliotheque& b, bool& horizontal, GestionAudio& audio) {

    int choixParametre;

    do {
        cout << "\n------ PARAMETRES ------" << endl;
        cout << "1 : Afficher les mangas sans leurs scores" << endl;
        cout << "2 : Changer la disposition du menu" << endl;
        cout << "3 : Regler le volume global (actuel : " << audio.getVolumeGlobal() << "%)" << endl;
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
            case 3: {   // etape 8
                int volume = lireId("Volume global (0 a 100) : ");
                audio.reglerVolumeGlobal(volume);
                break;
            }
            case 0:
                cout << "Retour au menu principal" << endl;
                break;
            default:
                cout << "Choix invalide" << endl;
        }
    } while (choixParametre != 0);
}




string en_minuscul(string texte);

// Etape 9 : liste des personnages d'un manga, fiche et recherche globale
void menuPersonnages(const Bibliotheque& b) {
    int choix;
    do {
        cout << "\n------ PERSONNAGES ------" << endl;
        cout << "1:Personnages d'un manga  2:Rechercher un personnage  0:Retour" << endl;
        choix = lireId("Votre choix : ");

        if (choix == 1) {
            const int idManga = lireId("ID du manga : ");
            bool trouve = false;
            for (const Manga& manga : b.getListe()) {
                if (manga.getID() != idManga) continue;
                trouve = true;
                const vector<Personnage> persos = manga.getPersonnages();
                if (persos.empty()) { cout << "Aucun personnage disponible." << endl; break; }

                cout << "Personnages de " << manga.getTitre() << " :" << endl;
                for (const Personnage& p : persos) cout << "  " << p.id << ". " << p.nom << endl;

                const int idPerso = lireId("ID du personnage (0 = retour) : ");
                bool affiche = false;
                for (const Personnage& p : persos)
                    if (p.id == idPerso) { p.afficherFiche(); affiche = true; }
                if (!affiche && idPerso != 0) cout << "Personnage introuvable." << endl;
            }
            if (!trouve) cout << "Manga introuvable." << endl;
        }
        else if (choix == 2) {
            const string nom = en_minuscul(lireTitre("Nom (ou une partie) : "));
            bool trouve = false;
            for (const Manga& manga : b.getListe())
                for (const Personnage& p : manga.getPersonnages())
                    if (en_minuscul(p.nom).find(nom) != string::npos) {
                        p.afficherFiche();
                        cout << "Manga       : " << manga.getTitre() << endl;
                        trouve = true;
                    }
            if (!trouve) cout << "Aucun personnage trouve." << endl;
        }
    } while (choix > 0);
}

int main()
{
    Bibliotheque b;

    GestionAudio audio;                  // etape 8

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
                b.consulter_details(audio);
                break;

            // SOUS-MENU GESTION DES MANGAS
            case 6:
                menuCrud("mangas.json");
                break;

            case 7:
                parametres(b, horizontal, audio);
                break;
             
            case 8:
            {   
                double scoreMin= lireScore("Entrez le score minimal : ");
                
                b.filtrer_par_score(scoreMin);
                break;
            }  
            case 9:
                menuPersonnages(b);
                break;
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