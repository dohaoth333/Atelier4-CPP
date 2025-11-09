#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

// Déclarations anticipées
class CompteBancaire;
class AgentBancaire;
class Banque;

// ==================== CLASSE CLIENT ====================
class Client {
private:
    string nom;
    string CIN;
    int idClient;
    
    // Permet à AgentBancaire et Banque d'accéder aux données privées
    friend class AgentBancaire;
    friend class Banque;
    
public:
    Client(string n, string cin, int id) 
        : nom(n), CIN(cin), idClient(id) {
        cout << "[+] Client créé: " << nom << " (ID: " << idClient << ")" << endl;
    }
    
    // Accesseur public minimal
    string getNom() const { return nom; }
    int getIdClient() const { return idClient; }
    
    void afficherInfoPubliques() const {
        cout << "Client: " << nom << " (ID: " << idClient << ")" << endl;
    }
};

// ==================== CLASSE COMPTE BANCAIRE ====================
class CompteBancaire {
private:
    string numeroCompte;
    double solde;
    string codeSecret;  // Information hautement confidentielle
    Client* proprietaire;
    
    // Permet l'accès aux données privées uniquement à ces classes
    friend class AgentBancaire;
    friend class Banque;
    
public:
    CompteBancaire(string numero, double soldeInitial, string code, Client* client)
        : numeroCompte(numero), solde(soldeInitial), codeSecret(code), proprietaire(client) {
        cout << "[+] Compte créé: " << numeroCompte 
             << " pour " << client->getNom() 
             << " (Solde: " << soldeInitial << " MAD)" << endl;
    }
    
    // Accesseurs publics limités (pas d'accès au code secret)
    string getNumeroCompte() const { return numeroCompte; }
    Client* getProprietaire() const { return proprietaire; }
    
    // Affichage public (sans données sensibles)
    void afficherInfoPubliques() const {
        cout << "Compte N°: " << numeroCompte << endl;
        cout << "Propriétaire: " << proprietaire->getNom() << endl;
        cout << "Solde disponible: " << fixed << setprecision(2) << solde << " MAD" << endl;
    }
    
    // Opérations bancaires basiques (accessibles publiquement)
    bool deposer(double montant) {
        if (montant <= 0) {
            cout << "[ERREUR] Montant invalide pour le dépôt." << endl;
            return false;
        }
        solde += montant;
        cout << "[OK] Dépôt de " << montant << " MAD effectué. Nouveau solde: " 
             << solde << " MAD" << endl;
        return true;
    }
    
    bool retirer(double montant) {
        if (montant <= 0) {
            cout << "[ERREUR] Montant invalide pour le retrait." << endl;
            return false;
        }
        if (solde < montant) {
            cout << "[ERREUR] Solde insuffisant." << endl;
            return false;
        }
        solde -= montant;
        cout << "[OK] Retrait de " << montant << " MAD effectué. Nouveau solde: " 
             << solde << " MAD" << endl;
        return true;
    }
};

// ==================== CLASSE AGENT BANCAIRE ====================
class AgentBancaire {
private:
    string nomAgent;
    int matricule;
    string niveauAcces; // "Standard", "Senior", "Manager"
    
public:
    AgentBancaire(string nom, int mat, string niveau)
        : nomAgent(nom), matricule(mat), niveauAcces(niveau) {
        cout << "[+] Agent bancaire créé: " << nom 
             << " (Matricule: " << mat << ", Niveau: " << niveau << ")" << endl;
    }
    
    // Consultation du code secret (opération confidentielle)
    bool verifierCodeSecret(CompteBancaire* compte, const string& codeEntree) {
        cout << "\n[AGENT " << matricule << "] Vérification du code secret..." << endl;
        
        // Accès direct au code secret grâce à friend
        if (compte->codeSecret == codeEntree) {
            cout << "[OK] Code secret vérifié avec succès pour le compte " 
                 << compte->numeroCompte << endl;
            return true;
        } else {
            cout << "[ERREUR] Code secret incorrect!" << endl;
            return false;
        }
    }
    
    // Consultation des informations confidentielles
    void consulterInfosConfidentielles(CompteBancaire* compte) {
        cout << "\n[AGENT " << matricule << "] Consultation confidentielle:" << endl;
        cout << "  Compte N°: " << compte->numeroCompte << endl;
        cout << "  Propriétaire: " << compte->proprietaire->nom 
             << " (CIN: " << compte->proprietaire->CIN << ")" << endl;
        cout << "  Solde: " << fixed << setprecision(2) << compte->solde << " MAD" << endl;
        cout << "  Code secret: [MASQUÉ - " << compte->codeSecret.length() << " caractères]" << endl;
    }
    
    // Transfert entre comptes (opération privilégiée)
    bool transfererFonds(CompteBancaire* source, CompteBancaire* destination, double montant) {
        cout << "\n[AGENT " << matricule << "] Initiation d'un transfert..." << endl;
        cout << "  De: " << source->numeroCompte << " (" << source->proprietaire->nom << ")" << endl;
        cout << "  Vers: " << destination->numeroCompte << " (" << destination->proprietaire->nom << ")" << endl;
        cout << "  Montant: " << montant << " MAD" << endl;
        
        // Accès direct aux soldes grâce à friend
        if (source->solde < montant) {
            cout << "[ERREUR] Solde insuffisant sur le compte source." << endl;
            return false;
        }
        
        source->solde -= montant;
        destination->solde += montant;
        
        cout << "[OK] Transfert effectué avec succès!" << endl;
        cout << "  Nouveau solde source: " << source->solde << " MAD" << endl;
        cout << "  Nouveau solde destination: " << destination->solde << " MAD" << endl;
        
        return true;
    }
    
    // Modification du code secret (opération ultra-confidentielle)
    bool modifierCodeSecret(CompteBancaire* compte, const string& ancienCode, const string& nouveauCode) {
        cout << "\n[AGENT " << matricule << "] Demande de modification du code secret..." << endl;
        
        if (compte->codeSecret != ancienCode) {
            cout << "[ERREUR] Ancien code secret incorrect!" << endl;
            return false;
        }
        
        compte->codeSecret = nouveauCode;
        cout << "[OK] Code secret modifié avec succès pour le compte " 
             << compte->numeroCompte << endl;
        return true;
    }
};

// ==================== CLASSE BANQUE ====================
class Banque {
private:
    string nomBanque;
    vector<Client*> clients;
    vector<CompteBancaire*> comptes;
    
public:
    Banque(string nom) : nomBanque(nom) {
        cout << "\n========================================" << endl;
        cout << "  BANQUE: " << nom << endl;
        cout << "========================================\n" << endl;
    }
    
    ~Banque() {
        for (auto c : comptes) delete c;
        for (auto cl : clients) delete cl;
    }
    
    void ajouterClient(Client* client) {
        clients.push_back(client);
    }
    
    void ajouterCompte(CompteBancaire* compte) {
        comptes.push_back(compte);
    }
    
    // Recherche de compte
    CompteBancaire* rechercherCompte(const string& numeroCompte) {
        for (auto compte : comptes) {
            if (compte->numeroCompte == numeroCompte) {
                return compte;
            }
        }
        return nullptr;
    }
    
    // Affichage public des comptes
    void afficherTousLesComptes() const {
        cout << "\n========================================" << endl;
        cout << "  LISTE DES COMPTES" << endl;
        cout << "========================================" << endl;
        
        for (size_t i = 0; i < comptes.size(); i++) {
            cout << "\nCompte #" << (i+1) << ":" << endl;
            comptes[i]->afficherInfoPubliques();
        }
    }
    
    // Rapport d'audit interne (accès aux données confidentielles)
    void genererRapportAudit() const {
        cout << "\n========================================" << endl;
        cout << "  RAPPORT D'AUDIT INTERNE - " << nomBanque << endl;
        cout << "  [CONFIDENTIEL - USAGE INTERNE UNIQUEMENT]" << endl;
        cout << "========================================" << endl;
        
        cout << "\n--- CLIENTS ENREGISTRÉS ---" << endl;
        for (size_t i = 0; i < clients.size(); i++) {
            // Accès aux données privées grâce à friend
            cout << (i+1) << ". " << clients[i]->nom 
                 << " | CIN: " << clients[i]->CIN 
                 << " | ID: " << clients[i]->idClient << endl;
        }
        
        cout << "\n--- COMPTES BANCAIRES (DÉTAILS COMPLETS) ---" << endl;
        double soldeTotal = 0;
        for (size_t i = 0; i < comptes.size(); i++) {
            CompteBancaire* c = comptes[i];
            // Accès direct aux données privées grâce à friend
            cout << "\nCompte #" << (i+1) << ":" << endl;
            cout << "  Numéro: " << c->numeroCompte << endl;
            cout << "  Propriétaire: " << c->proprietaire->nom 
                 << " (CIN: " << c->proprietaire->CIN << ")" << endl;
            cout << "  Solde: " << fixed << setprecision(2) << c->solde << " MAD" << endl;
            cout << "  Code secret: ****" << c->codeSecret.substr(c->codeSecret.length()-2) 
                 << " (derniers 2 chiffres)" << endl;
            
            soldeTotal += c->solde;
        }
        
        cout << "\n--- STATISTIQUES ---" << endl;
        cout << "Nombre total de clients: " << clients.size() << endl;
        cout << "Nombre total de comptes: " << comptes.size() << endl;
        cout << "Solde total en banque: " << fixed << setprecision(2) << soldeTotal << " MAD" << endl;
        cout << "========================================\n" << endl;
    }
};

// ==================== PROGRAMME PRINCIPAL ====================
int main() {
    // Création de la banque
    Banque* banquePopulaire = new Banque("BANQUE POPULAIRE DU MAROC");
    
    // Création des clients
    cout << "--- CRÉATION DES CLIENTS ---\n" << endl;
    Client* client1 = new Client("Ahmed Bennani", "AB123456", 1001);
    Client* client2 = new Client("Fatima El Amrani", "FA789012", 1002);
    Client* client3 = new Client("Youssef Alaoui", "YA345678", 1003);
    
    banquePopulaire->ajouterClient(client1);
    banquePopulaire->ajouterClient(client2);
    banquePopulaire->ajouterClient(client3);
    
    // Création des comptes bancaires
    cout << "\n--- CRÉATION DES COMPTES ---\n" << endl;
    CompteBancaire* compte1 = new CompteBancaire("CPT-2025-001", 15000.00, "1234", client1);
    CompteBancaire* compte2 = new CompteBancaire("CPT-2025-002", 25000.00, "5678", client2);
    CompteBancaire* compte3 = new CompteBancaire("CPT-2025-003", 8000.00, "9012", client3);
    
    banquePopulaire->ajouterCompte(compte1);
    banquePopulaire->ajouterCompte(compte2);
    banquePopulaire->ajouterCompte(compte3);
    
    // Création d'un agent bancaire
    cout << "\n--- CRÉATION D'UN AGENT BANCAIRE ---\n" << endl;
    AgentBancaire* agent = new AgentBancaire("Mohammed Idrissi", 5001, "Senior");
    
    // Affichage des comptes (vue publique)
    banquePopulaire->afficherTousLesComptes();
    
    // Opérations bancaires standards
    cout << "\n\n========================================" << endl;
    cout << "  OPÉRATIONS BANCAIRES STANDARDS" << endl;
    cout << "========================================\n" << endl;
    
    cout << "--- Dépôt sur le compte de Ahmed ---" << endl;
    compte1->deposer(5000.00);
    
    cout << "\n--- Retrait du compte de Fatima ---" << endl;
    compte2->retirer(3000.00);
    
    cout << "\n--- Tentative de retrait avec solde insuffisant ---" << endl;
    compte3->retirer(10000.00);
    
    // Opérations privilégiées de l'agent
    cout << "\n\n========================================" << endl;
    cout << "  OPÉRATIONS PRIVILÉGIÉES (AGENT)" << endl;
    cout << "========================================" << endl;
    
    agent->consulterInfosConfidentielles(compte1);
    
    agent->verifierCodeSecret(compte2, "5678");
    agent->verifierCodeSecret(compte2, "0000"); // Code incorrect
    
    agent->transfererFonds(compte1, compte3, 2000.00);
    
    agent->modifierCodeSecret(compte1, "1234", "9999");
    agent->verifierCodeSecret(compte1, "9999"); // Vérification avec le nouveau code
    
    // Rapport d'audit
    banquePopulaire->genererRapportAudit();
    
    // Test de transfert supplémentaire
    cout << "\n--- TRANSFERT ENTRE FATIMA ET YOUSSEF ---" << endl;
    agent->transfererFonds(compte2, compte3, 5000.00);
    
    // Rapport final
    banquePopulaire->genererRapportAudit();
    
    // Nettoyage
    delete agent;
    delete banquePopulaire; // Libère aussi les clients et comptes
    
    cout << "\n=== FIN DU PROGRAMME ===" << endl;
    
    return 0;
}