#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <memory>
using namespace std;

class StrategieTri {
public:
    virtual void trier(vector<string>& donnees) = 0;
    virtual ~StrategieTri() {}
};

class TriCroissant : public StrategieTri {
public:
    void trier(vector<string>& donnees) override {
        sort(donnees.begin(), donnees.end());
    }
};

class TriDecroissant : public StrategieTri {
public:
    void trier(vector<string>& donnees) override {
        sort(donnees.begin(), donnees.end(), greater<string>());
    }
};

class TriParLongueur : public StrategieTri {
public:
    void trier(vector<string>& donnees) override {
        sort(donnees.begin(), donnees.end(),
             [](const string& a, const string& b) { return a.size() < b.size(); });
    }
};

class GestionnaireTri {
private:
    unique_ptr<StrategieTri> strategie;
public:
    void setStrategie(unique_ptr<StrategieTri> s) {
        strategie = move(s);
    }
    void trier(vector<string>& donnees) {
        if (strategie) strategie->trier(donnees);
    }
};

int main() {
    vector<string> mots = {"pomme", "banane", "kiwi", "ananas", "figue"};
    GestionnaireTri gestionnaire;
    gestionnaire.setStrategie(make_unique<TriCroissant>());
    gestionnaire.trier(mots);
    cout << "Tri croissant : ";
    for (auto& m : mots) cout << m << " ";
    cout << endl;
    gestionnaire.setStrategie(make_unique<TriDecroissant>());
    gestionnaire.trier(mots);
    cout << "Tri décroissant : ";
    for (auto& m : mots) cout << m << " ";
    cout << endl;
    gestionnaire.setStrategie(make_unique<TriParLongueur>());
    gestionnaire.trier(mots);
    cout << "Tri par longueur : ";
    for (auto& m : mots) cout << m << " ";
    cout << endl;
    return 0;
}
