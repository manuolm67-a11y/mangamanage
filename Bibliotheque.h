#ifndef Bibliotheque_H
#define Bibliotheque_H
#include "Manga.h"
#include "GestionAudio.h"
#include <vector>
#include <string>



using namespace std;
class Bibliotheque {

    private:

        vector<Manga> liste;
        
        
    public :
        
        void chargermanga();   // rempli la liste

        void afficher_all_Mangas();  // affiche toute la liste des mangas

        void ajouterManga();

        void rechercher_par_titre(string title);
        
        void rechercher_par_id(int id);


        void afficher_top5();

        void consulter_details(GestionAudio& audio);

        void modifierManga();

        void supprimerManga();

        void trier_par_score();

        void trier_par_titre();

        void trier_par_id();
        
         void trier_par_chapitres();

        void afficher_sans_score();
        
       
        void filtrer_par_score(double scoreMin); 

        void voir_couverture();
        
        void voir_bande_annonce();
      ;
        

        const vector<Manga>& getListe() const; // getter : permet l'acces a la  liste sans copier ni modifier
};
#endif
