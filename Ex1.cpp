#include <iostream>
#include <string>
using namespace std;

class Configuration {
private:
    string cheminFichier;
    string utilisateur;
    string motDePasse;
    static Configuration* instance;
    Configuration() : cheminFichier("config.txt"), utilisateur("admin"), motDePasse("1234") {}
    Configuration(const Configuration&) = delete;
    Configuration& operator=(const Configuration&) = delete;
public:
    static Configuration* getInstance() {
        if (!instance)
            instance = new Configuration();
        return instance;
    }
    void afficherParametres() const {
        cout << "Chemin fichier : " << cheminFichier << endl;
        cout << "Utilisateur : " << utilisateur << endl;
        cout << "Mot de passe : " << motDePasse << endl;
    }
};

Configuration* Configuration::instance = nullptr;

int main() {
    Configuration* c1 = Configuration::getInstance();
    Configuration* c2 = Configuration::getInstance();
    c1->afficherParametres();
    cout << "Même instance ? " << (c1 == c2 ? "Oui" : "Non") << endl;
    return 0;
}
