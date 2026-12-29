#ifndef GESTIONAUDIO_H
#define GESTIONAUDIO_H

#include <SFML/Audio.hpp>
#include <string>

using namespace std;

class GestionAudio {

private:

    sf::Music musique;

    bool audioActive = true;

    float volumeGlobal = 100;   // volume de toute l'application
    float volumePiste = 70;     // volume propre a la piste

    void appliquerVolume();

public:

    void lire(string cheminAudio);

    void arreter();

    void mettreEnPause();

    void reprendre();

    void reglerVolume(float volume);

    void activerAudio(bool etat);

    GestionAudio();             // relit le volume global enregistre

    void reglerVolumeGlobal(float volume);

    float getVolumeGlobal() const;
};

#endif