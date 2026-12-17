/**
 * 
 *  Travail à faire :
 *    1- affichage par ID
 *    2- affichage par Chap
 *    3- affichage par Score
 *    4- Créer un ménu d'affichage pour les 3 premiers cas
 *    5- Passer d'un programme procédurale à un programme OOP
 * 
 * 
 * */



#include <iostream>
#include <iomanip>  // permet de contrôler la présentation des nombres et des textes.
#include <string>  //  sert à stocker et manipuler des textes
#include <vector>  // permet de créer des tableaux dont la taille peut changer
#include <fstream> // permet de travailler avec des fichiers (créer un fichier, enregistrer des informations ou lire son contenu)
#include <sstream>  // permet de traiter une chaîne de caractères comme un flux de données

using namespace std;

struct Manga {
	int id;
	string titre;
	int chapitres;
	double score;
};

// Extraction d'une valeur JSON simple
string valeur(const string& obj, const string& cle) {  //  const :permet de  ne pas modifier et & permet de gagner en vitesse et evite de surcharger la memoire 
	string motif = "\"" + cle + "\":";  // recupere cle (les attributs)  et met " au debut et : a la fin
	size_t p = obj.find(motif);  // rechercher motif  et on affecte sa position a p

	if (p == string::npos) // si le motif n'a pas été trouvé dans le texte
		return "";

	p += motif.size();  // p devient un curseur

	while (p < obj.size() && isspace(
	            static_cast<unsigned char>(obj[p]))) {  //  Tant qu'on n'a pas atteint la fin et que y'a un espace on continue d'avancer
		p++;
	}

	if (p >= obj.size())  // vérifie qu'on n'est pas sorti de la fin du texte (car on compte à partir de 0)
		return "";

	// Chaîne de caractères
	if (obj[p] == '"') {   // cherche le guillemets d'ouverture
		size_t fin = obj.find('"', p + 1);   // cherche le guillemets de fermeture et affecte sa position a fin 

		if (fin == string::npos)  // si on trouve rien a la fin  on laisse tomber (LT)
			return "";

		return obj.substr(p + 1, fin - p - 1);  // decoupe et renvoie le texte entre les deux guillemets (sans les guillemets)
    }
	

	// Nombre ou null
	size_t fin = obj.find_first_of(",}", p);  // rechercher la , et } de fermeture 

	if (fin == string::npos)  // si on ne trouve ni , ni }  on LT
		return "";

	return obj.substr(p, fin - p);  // decoupe  et renvoi  depuis le debut (p) jusqu'a la fin (, })
}

int main() {

	vector<Manga> liste;

	// Ouverture du fichier JSON
	ifstream fichier("mangas.json");

	if (!fichier.is_open()) {   // verifie si on peut ouvrir mangas.json
		cerr << "Erreur : impossible d'ouvrir mangas.json"
		     << endl;
		return 1;
	}

	// Lecture complète du fichier
	stringstream buffer;
	buffer << fichier.rdbuf();   // Copie tout le contenu du fichier

	string REPONSE = buffer.str();  // convertie buffer en une chaine de caractere et le stock dans REPONSE


	fichier.close();  

	// Recherche du tableau data
	size_t pos = REPONSE.find("\"data\"");  // cherche le mot data dans Reponse et affecte sa position dans pos

	if (pos == string::npos) {  // si on trouve pas data
		cerr << "Erreur : tableau data introuvable."
		     << endl;
		return 1;
	}

	pos = REPONSE.find('[', pos);   // part de la position pos (data)  jusqu'a [ indiquant le debut du tableau

	if (pos == string::npos) {  // si on trouve pas l'acolade d'ouverture 
		cerr << "Erreur : tableau JSON invalide."
		     << endl;
		return 1;
	}

	// Lecture des mangas
	while ((pos = REPONSE.find('{', pos)) != string::npos) {  //  Cherche { a  partir de pos  et continue tant qu'on en trouve une

		size_t fin = REPONSE.find('}', pos);   // part de la position pos {  jusqu'a }  et affecte sa position a fin 

		if (fin == string::npos) {  // si on rouve pas } 
			cerr << "Erreur : objet JSON invalide."
			     << endl;
			return 1;
		}

		string obj = REPONSE.substr(pos, fin - pos + 1); // decoupe les acolades de REPONSE  et affecte le texte  dans obj

		try {
			Manga m;

			m.id = stoi(valeur(obj, "mal_id"));  // Extrait l'ID et le convertit en entie
			m.titre = valeur(obj, "title");    // Extrait le titre ( ça reste du texte)

			string ch = valeur(obj, "chapters");  // Extrait les chapitres 
            
			m.chapitres = (ch == "null" || ch.empty()) // Extrait les chapitres : met -1 si null ou vide sinon convertit en entier
			              ? -1
			              : stoi(ch);

			m.score = stod(valeur(obj, "score"));   // Extrait les scores et les converties en double

			liste.push_back(m); 
		}
		catch (const exception& e) { // Attrape l'erreur stockée dans e si stoi ou stod a planté dans le bloc try
			cerr << "Erreur de lecture d'un manga : "
			     << e.what() << endl; // recupere le message texte expliquant pourquoi ça a planté
		}

		pos = fin + 1;
	}
    // trier par ID
	for (int i = 0; i < liste.size(); i++) { 
		for (int j = i + 1; j < liste.size(); j++) {
			if (liste[i].id > liste[j].id) {
				swap(liste[i], liste[j]);
			}
		}
	}

	// Affichage du tableau
	cout << left  // force le texte à s'aligner sur le bord gauche de chaque colonne
	     << setw(8) << "ID" // reserve  des caractères d'espace entre chaque colones
	     << setw(38) << "Titre"
	     << setw(10) << "Chap."
	     << "Score\n";

	cout << string(66, '-') << "\n";  // genere une chaine de 66 tirets 

	for (const auto& m : liste) {  // parcourt chaque manga m contenu dans liste sans le copier

		string titreAffiche = (m.titre.size() > 35)  // verifie si le titre depasse 35 characteres  si oui:  ça garde les 32 premiers characteres et ajoute 3 points de suspension
		                      ? m.titre.substr(0, 32) + "..."
		                      : m.titre;

		cout << left
		     << setw(8) << m.id
		     << setw(38) << titreAffiche
		     << setw(10) << (m.chapitres < 0    // si m.chapitres est negatif  le code affiche ? si nn convertie le nombre en texte pour l'afficher
		                     ? string("?")
		                     : to_string(m.chapitres))
		     << fixed << setprecision(2)    //  force l' affiche du  score  a deux chiffres apres la virgule 
		     << m.score << "\n";
	}

	cout << "\nTotal charge : "
	     << liste.size()    // affiche le nombre total de mangas
	     << " mangas.\n";

	return 0;
}
