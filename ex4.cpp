#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <vector>
#include <map>
#include <chrono>
#include <thread>
#include <random>
#include <openssl/sha.h>

using namespace std;

// PARTIE 1: UTILITAIRES

string sha256(const string& input) {
    unsigned char hash_result[SHA256_DIGEST_LENGTH];
    SHA256(reinterpret_cast<const unsigned char*>(input.c_str()), 
           input.length(), hash_result);
    
    stringstream hash_ss;
    for(int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        hash_ss << hex << setw(2) << setfill('0') << (int)hash_result[i];
    }
    return hash_ss.str();
}

// PARTIE 2: TRANSACTION

class Transaction {
private:
    int id;
    string sender;
    string receiver;
    double amount;

public:
    Transaction(int transaction_id, string from, string to, double amt)
        : id(transaction_id), sender(from), receiver(to), amount(amt) {}

    string to_string() const {
        stringstream ss;
        ss << id << sender << receiver << fixed << setprecision(2) << amount;
        return ss.str();
    }

    void display() const {
        cout << "  Tx#" << id << ": " << sender << " -> " << receiver 
             << " : " << fixed << setprecision(2) << amount << " DH" << endl;
    }
};

// PARTIE 3: MERKLE TREE

class MerkleNode {
public:
    string hash;
    MerkleNode *left, *right;

    MerkleNode(const string& data) {
        hash = sha256(data);
        left = right = nullptr;
    }

    MerkleNode(MerkleNode* leftNode, MerkleNode* rightNode) {
        left = leftNode;
        right = rightNode;
        hash = sha256(left->hash + right->hash);
    }
};

class MerkleTree {
private:
    MerkleNode* root;

public:
    MerkleTree(const vector<Transaction>& transactions) {
        vector<MerkleNode*> nodes;
        
        if (transactions.empty()) {
            root = new MerkleNode("empty");
            return;
        }

        for (const auto& tx : transactions) {
            nodes.push_back(new MerkleNode(tx.to_string()));
        }

        while (nodes.size() > 1) {
            vector<MerkleNode*> newLevel;
            for (size_t i = 0; i < nodes.size(); i += 2) {
                if (i + 1 < nodes.size()) {
                    newLevel.push_back(new MerkleNode(nodes[i], nodes[i + 1]));
                } else {
                    newLevel.push_back(nodes[i]);
                }
            }
            nodes = newLevel;
        }
        root = nodes[0];
    }

    string getRootHash() const {
        return root->hash;
    }
};

// PARTIE 4: BLOCK

class Block {
private:
    int index;
    double timestamp;
    string previous_hash;
    string merkle_root;
    int nonce;
    string hash;
    int difficulty;
    vector<Transaction> transactions;
    string validator;
    bool is_pow

    string calculate_hash() {
        stringstream ss;
        ss << index << previous_hash << merkle_root << nonce << validator;
        return sha256(ss.str());
    }

public:

    Block(int idx, string prev_hash, vector<Transaction> txs, int diff)
        : index(idx), previous_hash(prev_hash), transactions(txs), 
          difficulty(diff), nonce(0), validator(""), is_pow(true) {
        
        auto now = chrono::system_clock::now();
        auto duration = now.time_since_epoch();
        timestamp = chrono::duration<double>(duration).count();
        
        MerkleTree tree(transactions);
        merkle_root = tree.getRootHash();
        hash = calculate_hash();
    }

    Block(int idx, string prev_hash, vector<Transaction> txs, string val)
        : index(idx), previous_hash(prev_hash), transactions(txs), 
          validator(val), difficulty(0), nonce(0), is_pow(false) {
        
        auto now = chrono::system_clock::now();
        auto duration = now.time_since_epoch();
        timestamp = chrono::duration<double>(duration).count();
        
        MerkleTree tree(transactions);
        merkle_root = tree.getRootHash();
        hash = calculate_hash();
    }

    void mine_block() {
        if (!is_pow) return;
        
        string target(difficulty, '0');
        while (hash.substr(0, difficulty) != target) {
            nonce++;
            hash = calculate_hash();
        }
    }

    string get_hash() const { return hash; }
    string get_previous_hash() const { return previous_hash; }
    int get_index() const { return index; }
    bool is_valid_hash() const {
        if (!is_pow) return true;
        string target(difficulty, '0');
        return hash.substr(0, difficulty) == target;
    }

    void display() const {
        cout << "\nBlock #" << index << "\n";
        cout << "Timestamp: " << fixed << setprecision(0) << timestamp << endl;
        cout << "Previous Hash: " << previous_hash.substr(0, 16) << "...\n";
        cout << "Merkle Root: " << merkle_root.substr(0, 16) << "...\n";
        if (is_pow) {
            cout << "Type: Proof of Work (Difficulty: " << difficulty << ")\n";
            cout << "Nonce: " << nonce << endl;
        } else {
            cout << "Type: Proof of Stake\n";
            cout << "Validator: " << validator << endl;
        }
        cout << "Hash: " << hash.substr(0, 16) << "...\n";
        cout << "Transactions (" << transactions.size() << "):\n";
        for (const auto& tx : transactions) {
            tx.display();
        }
    }
};

// PARTIE 5: BLOCKCHAIN

class Blockchain {
private:
    vector<Block> chain;
    int pow_difficulty;
    map<string, int> validators;
    Block create_genesis_block() {
        vector<Transaction> genesis_txs;
        genesis_txs.push_back(Transaction(0, "Genesis", "Network", 0.0));
        return Block(0, "0", genesis_txs, pow_difficulty);
    }

public:
    Blockchain(int diff) : pow_difficulty(diff) {
        Block genesis = create_genesis_block();
        genesis.mine_block();
        chain.push_back(genesis);
    }

    Block& get_latest_block() {
        return chain.back();
    }

    double add_block_pow(vector<Transaction> transactions) {
        Block& previous_block = get_latest_block();
        Block new_block(chain.size(), previous_block.get_hash(), 
                       transactions, pow_difficulty);
        
        cout << "\n[PoW] Mining block " << new_block.get_index() 
             << " (difficulty: " << pow_difficulty << ")..." << endl;
        
        auto start_time = chrono::high_resolution_clock::now();
        new_block.mine_block();
        auto end_time = chrono::high_resolution_clock::now();
        
        chain.push_back(new_block);
        
        chrono::duration<double> elapsed = end_time - start_time;
        double execution_time = elapsed.count();
        
        cout << "[PoW] Block " << new_block.get_index() << " mined!" << endl;
        cout << "Temps d'exécution: " << fixed << setprecision(4) 
             << execution_time << " secondes" << endl;
        
        return execution_time;
    }

    void add_validator(string name, int stake) {
        validators[name] = stake;
    }

    string select_validator() {
        int total_stake = 0;
        for (const auto& pair : validators) {
            total_stake += pair.second;
        }

        random_device rd;
        mt19937 gen(rd());
        uniform_real_distribution<> dis(0.0, total_stake);
        double choice = dis(gen);

        this_thread::sleep_for(chrono::milliseconds(5));

        double cumulative = 0;
        for (const auto& pair : validators) {
            cumulative += pair.second;
            if (cumulative >= choice) {
                return pair.first;
            }
        }
        return validators.begin()->first;
    }

    double add_block_pos(vector<Transaction> transactions) {
        if (validators.empty()) {
            cout << "[PoS] Erreur: Aucun validateur disponible!" << endl;
            return 0.0;
        }

        auto start_time = chrono::high_resolution_clock::now();
        
        string validator = select_validator();
        Block& previous_block = get_latest_block();
        Block new_block(chain.size(), previous_block.get_hash(), 
                       transactions, validator);
        
        auto end_time = chrono::high_resolution_clock::now();
        chrono::duration<double> elapsed = end_time - start_time;
        double execution_time = elapsed.count();

        chain.push_back(new_block);
        
        cout << "\n[PoS] Block " << new_block.get_index() 
             << " validated by '" << validator << "'" << endl;
        cout << "Temps d'exécution: " << fixed << setprecision(6) 
             << execution_time << " secondes" << endl;
        
        return execution_time;
    }

    bool is_chain_valid() {
        for (size_t i = 1; i < chain.size(); i++) {
            Block& current = chain[i];
            Block& previous = chain[i - 1];

            if (current.get_previous_hash() != previous.get_hash()) {
                cout << "Erreur: Le hash précédent du bloc " << i 
                     << " ne correspond pas!" << endl;
                return false;
            }

            if (!current.is_valid_hash()) {
                cout << "Erreur: Le hash du bloc " << i 
                     << " ne respecte pas la difficulté!" << endl;
                return false;
            }
        }
        return true;
    }

    void display_chain() {
        cout << "\nBLOCKCHAIN COMPLETE\n";
        for (auto& block : chain) {
            block.display();
        }
    }

    int get_chain_size() const { return chain.size(); }
};

// PARTIE 6: ANALYSE COMPARATIVE

void run_comparison_analysis() {
    cout << "\nANALYSE COMPARATIVE: PoW vs PoS\n\n";

    vector<Transaction> transactions1 = {
        Transaction(1, "Alice", "Bob", 50.0),
        Transaction(2, "Bob", "Charlie", 30.0),
        Transaction(3, "Charlie", "David", 20.0)
    };

    vector<Transaction> transactions2 = {
        Transaction(4, "David", "Eve", 40.0),
        Transaction(5, "Eve", "Frank", 25.0)
    };

    vector<Transaction> transactions3 = {
        Transaction(6, "Frank", "Alice", 15.0),
        Transaction(7, "Alice", "Charlie", 35.0),
        Transaction(8, "Bob", "David", 45.0)
    };

    cout << "TEST 1: PROOF OF WORK\n";
    
    int difficulty = 4;
    Blockchain pow_chain(difficulty);
    
    double pow_time1 = pow_chain.add_block_pow(transactions1);
    double pow_time2 = pow_chain.add_block_pow(transactions2);
    double pow_time3 = pow_chain.add_block_pow(transactions3);
    
    double total_pow_time = pow_time1 + pow_time2 + pow_time3;
    
    cout << "\nVerification de la chaine PoW: " 
         << (pow_chain.is_chain_valid() ? "VALIDE" : "INVALIDE") << endl;

    cout << "\n\nTEST 2: PROOF OF STAKE\n";
    
    Blockchain pos_chain(1);
    pos_chain.add_validator("Validator_Alice", 100);
    pos_chain.add_validator("Validator_Bob", 150);
    pos_chain.add_validator("Validator_Charlie", 200);
    pos_chain.add_validator("Validator_David", 50);
    
    double pos_time1 = pos_chain.add_block_pos(transactions1);
    double pos_time2 = pos_chain.add_block_pos(transactions2);
    double pos_time3 = pos_chain.add_block_pos(transactions3);
    
    double total_pos_time = pos_time1 + pos_time2 + pos_time3;
    
    cout << "\nVerification de la chaine PoS: " 
         << (pos_chain.is_chain_valid() ? "VALIDE" : "INVALIDE") << endl;

    cout << "\n\nRESULTATS COMPARATIFS\n";
    cout << "\nRapidite d'ajout des blocs:\n";
    cout << "PoW (3 blocs): " << fixed << setprecision(4) << total_pow_time << " secondes\n";
    cout << "PoS (3 blocs): " << fixed << setprecision(6) << total_pos_time << " secondes\n";
    cout << "PoS est " << fixed << setprecision(0) << (total_pow_time / total_pos_time) << "x plus rapide\n";

    cout << "\nConsommation de ressources:\n";
    cout << "PoW: Intensive (calculs cryptographiques)\n";
    cout << "PoS: Minimale (selection aleatoire)\n";

    cout << "\nFacilite de mise en oeuvre:\n";
    cout << "PoW: Complexe (ajustement difficulte)\n";
    cout << "PoS: Plus simple (gestion validateurs)\n";

    cout << "\nSecurite:\n";
    cout << "PoW: Tres elevee (attaque 51% couteuse)\n";
    cout << "PoS: Elevee (attaque = perte de stake)\n";
}

int main() {
    cout << "MINI-BLOCKCHAIN FROM SCRATCH\n";
    cout << "Integration: Merkle Tree + PoW + PoS\n";

    run_comparison_analysis();

    cout << "\nProgramme termine\n";

    return 0;
}