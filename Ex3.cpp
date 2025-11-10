#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class Observateur {
public:
    virtual void mettreAJour(float temperature, float humidite, float pression) = 0;
    virtual ~Observateur() {}
};

class StationMeteo {
private:
    vector<Observateur*> observateurs;
    float temperature;
    float humidite;
    float pression;
public:
    void ajouterObservateur(Observateur* o) {
        observateurs.push_back(o);
    }
    void supprimerObservateur(Observateur* o) {
        observateurs.erase(remove(observateurs.begin(), observateurs.end(), o), observateurs.end());
    }
    void notifier() {
        for (auto o : observateurs)
            o->mettreAJour(temperature, humidite, pression);
    }
    void setMesures(float t, float h, float p) {
        temperature = t;
        humidite = h;
        pression = p;
        notifier();
    }
};

class AffichageTemperature : public Observateur {
public:
    void mettreAJour(float temperature, float, float) override {
        cout << "Température : " << temperature << " °C" << endl;
    }
};

class AffichageHumidite : public Observateur {
public:
    void mettreAJour(float, float humidite, float) override {
        cout << "Humidité : " << humidite << " %" << endl;
    }
};

class AffichagePression : public Observateur {
public:
    void mettreAJour(float, float, float pression) override {
        cout << "Pression : " << pression << " hPa" << endl;
    }
};

int main() {
    StationMeteo station;
    AffichageTemperature temp;
    AffichageHumidite hum;
    AffichagePression pres;
    station.ajouterObservateur(&temp);
    station.ajouterObservateur(&hum);
    station.ajouterObservateur(&pres);
    station.setMesures(22.5, 65.0, 1013.2);
    cout << "--- Mise à jour ---" << endl;
    station.setMesures(23.1, 70.0, 1010.5);
    return 0;
}
