#include "GestionAudio.h"
#include <iostream>
#include <fstream>

using namespace std;

void GestionAudio::lire(string cheminAudio)
{
    // Vérifier si l'audio est activé
    if (audioActive == false)
    {

    cout << "L'audio est desactive !" << endl;
    return;
    }
    // Cas 1 : le fichier est absent
    ifstream test(cheminAudio);
    if (!test.is_open())
    {
        musique.stop();
        cout << "Fichier audio absent : " << cheminAudio << endl;
        return;
    }
    test.close();

    // Cas 2 : le fichier existe mais il est illisible
    if (!musique.openFromFile(cheminAudio))
    {
        cout << "Fichier audio illisible (format invalide ou fichier abime)." << endl;
        return;
    }

    // Lancer la lecture
    musique.play();

    cout << "Lecture audio en cours..." << endl;
}

void GestionAudio::arreter()
{
    musique.stop();

    cout << "Lecture audio arretee." << endl;
}
void GestionAudio::mettreEnPause()
{
    musique.pause();

    cout << "Lecture audio mise en pause." << endl;
}

void GestionAudio::reprendre()
{
    musique.play();

    cout << "Reprise de la lecture audio..." << endl;
}

void GestionAudio::reglerVolume(float volume)
{
    // Vérifier que le volume reste entre 0 et 100
    if (volume < 0)
    {
        volume = 0;
    }
    else if (volume > 100)
    {
        volume = 100;
    }

    volumePiste = volume;
    appliquerVolume();

    cout << "Volume de la piste : " << volume << "%" << endl;
}

GestionAudio::GestionAudio()
{
    ifstream fichier("volume_global.txt");
    float volume;

    if (fichier >> volume && volume >= 0 && volume <= 100)
    {
        volumeGlobal = volume;
    }
}

// Volume entendu = volume de la piste x volume global
void GestionAudio::appliquerVolume()
{
    musique.setVolume(volumePiste * volumeGlobal / 100);
}

void GestionAudio::reglerVolumeGlobal(float volume)
{
    if (volume < 0 || volume > 100)
    {
        cout << "Volume invalide !" << endl;
        return;
    }

    volumeGlobal = volume;
    appliquerVolume();

    ofstream fichier("volume_global.txt");
    fichier << volumeGlobal;

    cout << "Volume global : " << volumeGlobal << "%" << endl;
}

float GestionAudio::getVolumeGlobal() const
{
    return volumeGlobal;
}

void GestionAudio::activerAudio(bool etat)
{
    audioActive = etat;

    if (audioActive == false)
    {
        musique.stop();
        cout << "Audio desactive." << endl;
    }
    else
    {
        cout << "Audio active." << endl;
    }
}