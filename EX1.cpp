#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// Classe Telechargeable (pour l'héritage multiple)
class Telechargeable {
public:
    virtual void telecharger() {
        cout << "Téléchargement en cours..." << endl;
    }
    
    void afficherMessage() {
        cout << "Cette ressource est téléchargeable." << endl;
    }
};

// Classe de base Ressource
class Ressource {
protected:
    int id;
    string titre;
    string auteur;
    int annee;
    
public:
    Ressource(int i, string t, string a, int an) 
        : id(i), titre(t), auteur(a), annee(an) {}
    
    virtual ~Ressource() {}
    
    virtual void afficherInfos() const {
        cout << "ID: " << id << endl;
        cout << "Titre: " << titre << endl;
        cout << "Auteur: " << auteur << endl;
        cout << "Année: " << annee << endl;
    }
    
    virtual void telecharger() {
        cout << "Téléchargement de la ressource: " << titre << endl;
    }
    
    // Surcharge de l'opérateur ==
    bool operator==(const Ressource& autre) const {
        return this->id == autre.id;
    }
    
    // Getters pour la recherche
    int getId() const { return id; }
    string getTitre() const { return titre; }
    string getAuteur() const { return auteur; }
    int getAnnee() const { return annee; }
};

// Classe Livre (héritage multiple)
class Livre : public Ressource, public Telechargeable {
private:
    int nombrePages;
    
public:
    Livre(int i, string t, string a, int an, int pages)
        : Ressource(i, t, a, an), nombrePages(pages) {}
    
    void afficherInfos() const override {
        cout << "\n=== LIVRE ===" << endl;
        Ressource::afficherInfos();
        cout << "Nombre de pages: " << nombrePages << endl;
    }
    
    void telecharger() override {
        cout << "Téléchargement du livre '" << titre << "' (format PDF)..." << endl;
    }
};

// Classe Magazine (héritage multiple)
class Magazine : public Ressource, public Telechargeable {
private:
    int numeroEdition;
    
public:
    Magazine(int i, string t, string a, int an, int num)
        : Ressource(i, t, a, an), numeroEdition(num) {}
    
    void afficherInfos() const override {
        cout << "\n=== MAGAZINE ===" << endl;
        Ressource::afficherInfos();
        cout << "Numéro d'édition: " << numeroEdition << endl;
    }
    
    void telecharger() override {
        cout << "Téléchargement du magazine '" << titre << "' (format digital)..." << endl;
    }
};

// Classe Video (héritage multiple)
class Video : public Ressource, public Telechargeable {
private:
    int dureeMinutes;
    
public:
    Video(int i, string t, string a, int an, int duree)
        : Ressource(i, t, a, an), dureeMinutes(duree) {}
    
    void afficherInfos() const override {
        cout << "\n=== VIDEO ===" << endl;
        Ressource::afficherInfos();
        cout << "Durée: " << dureeMinutes << " minutes" << endl;
    }
    
    void telecharger() override {
        cout << "Téléchargement de la vidéo '" << titre << "' (format MP4)..." << endl;
    }
};

// Classe Mediatheque
class Mediatheque {
private:
    vector<Ressource*> ressources;
    
public:
    ~Mediatheque() {
        for (auto r : ressources) {
            delete r;
        }
    }
    
    void ajouter(Ressource* r) {
        ressources.push_back(r);
        cout << "Ressource ajoutée: " << r->getTitre() << endl;
    }
    
    void afficherTout() const {
        cout << "\n========================================" << endl;
        cout << "CATALOGUE DE LA MÉDIATHÈQUE" << endl;
        cout << "========================================" << endl;
        for (const auto& r : ressources) {
            r->afficherInfos();
        }
    }
    
    // Surcharge 1: Recherche par titre
    Ressource* rechercher(const string& titre) const {
        for (auto r : ressources) {
            if (r->getTitre() == titre) {
                return r;
            }
        }
        return nullptr;
    }
    
    // Surcharge 2: Recherche par année
    vector<Ressource*> rechercher(int annee) const {
        vector<Ressource*> resultats;
        for (auto r : ressources) {
            if (r->getAnnee() == annee) {
                resultats.push_back(r);
            }
        }
        return resultats;
    }
    
    // Surcharge 3: Recherche par auteur et année
    vector<Ressource*> rechercher(const string& auteur, int annee) const {
        vector<Ressource*> resultats;
        for (auto r : ressources) {
            if (r->getAuteur() == auteur && r->getAnnee() == annee) {
                resultats.push_back(r);
            }
        }
        return resultats;
    }
};

int main() {
    cout << "=== SYSTÈME DE GESTION DE MÉDIATHÈQUE ===" << endl;
    
    // Création de la médiathèque
    Mediatheque mediatheque;
    
    // Ajout de ressources
    cout << "\n--- Ajout de ressources ---" << endl;
    mediatheque.ajouter(new Livre(1, "Les Misérables", "Victor Hugo", 1862, 1500));
    mediatheque.ajouter(new Livre(2, "1984", "George Orwell", 1949, 328));
    mediatheque.ajouter(new Magazine(3, "National Geographic", "Collectif", 2023, 245));
    mediatheque.ajouter(new Video(4, "Inception", "Christopher Nolan", 2010, 148));
    mediatheque.ajouter(new Livre(5, "Le Petit Prince", "Antoine de Saint-Exupéry", 1943, 96));
    
    // Affichage de toutes les ressources
    mediatheque.afficherTout();
    
    // Test de recherche par titre
    cout << "\n--- Recherche par titre: '1984' ---" << endl;
    Ressource* r1 = mediatheque.rechercher("1984");
    if (r1) {
        r1->afficherInfos();
    } else {
        cout << "Ressource non trouvée." << endl;
    }
    
    // Test de recherche par année
    cout << "\n--- Recherche par année: 2023 ---" << endl;
    vector<Ressource*> r2 = mediatheque.rechercher(2023);
    cout << "Nombre de ressources trouvées: " << r2.size() << endl;
    for (auto r : r2) {
        r->afficherInfos();
    }
    
    // Test de recherche par auteur et année
    cout << "\n--- Recherche par auteur et année: 'George Orwell', 1949 ---" << endl;
    vector<Ressource*> r3 = mediatheque.rechercher("George Orwell", 1949);
    cout << "Nombre de ressources trouvées: " << r3.size() << endl;
    for (auto r : r3) {
        r->afficherInfos();
    }
    
    // Test de téléchargement avec qualification de classe
    cout << "\n--- Test de téléchargement ---" << endl;
    Livre* livre = new Livre(6, "C++ Programming", "Bjarne Stroustrup", 2013, 1376);
    
    cout << "\nTéléchargement via Ressource:" << endl;
    livre->Ressource::telecharger();
    
    cout << "\nTéléchargement via Telechargeable:" << endl;
    livre->Telechargeable::telecharger();
    
    cout << "\nTéléchargement via Livre (méthode redéfinie):" << endl;
    livre->telecharger();
    
    cout << "\nMessage de Telechargeable:" << endl;
    livre->afficherMessage();
    
    // Test de comparaison avec l'opérateur ==
    cout << "\n--- Test de l'opérateur == ---" << endl;
    Livre livre1(10, "Test1", "Auteur1", 2020, 200);
    Livre livre2(10, "Test2", "Auteur2", 2021, 300);
    Livre livre3(11, "Test3", "Auteur3", 2022, 400);
    
    if (livre1 == livre2) {
        cout << "livre1 et livre2 ont le même ID (10)" << endl;
    } else {
        cout << "livre1 et livre2 ont des IDs différents" << endl;
    }
    
    if (livre1 == livre3) {
        cout << "livre1 et livre3 ont le même ID" << endl;
    } else {
        cout << "livre1 et livre3 ont des IDs différents (10 vs 11)" << endl;
    }
    
    delete livre;
    
    cout << "\n=== FIN DU PROGRAMME ===" << endl;
    
    return 0;
}