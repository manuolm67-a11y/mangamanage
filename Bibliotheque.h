#ifndef Bibliotheque_H
#define Bibliotheque_H
#include "Manga.h"
#include <vector>
#include <string>


using namespace std;
class Bibliotheque {

    private:

        vector<Manga> liste;
        string valeur(const string& obj, const string& cle);
        
    public :
        
        void chargermanga();   // rempli la liste
        void afficher_all_Mangas();  // affiche toute la liste des mangas

        void ajouterManga();

        void rechercher_par_titre(string title);

        void trier_par_score();
        
       

        const vector<Manga>& getListe() const; // getter : permet l'acces a la  liste sans copier ni modifier
};
#endif
