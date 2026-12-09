#include <iostream>
#include <fstream>
#include "nlohmann/json.hpp"

using namespace std;
using json = nlohmann::json;

int main()
{
    // 1. Ouvrir le fichier JSON
    ifstream fichier("mangas.json");

    if (!fichier.is_open())
    {
        cout << "Erreur d'ouverture du fichier !" << endl;
        return 1;
    }

    // 2. Lire et analyser le JSON
    json document = json::parse(fichier);

    // 3. Vérifier le contenu
    cout << document.dump(4) << endl;

    return 0;
}