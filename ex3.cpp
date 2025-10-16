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

std::string sha256(const std::string& input) {
    unsigned char hash_result[SHA256_DIGEST_LENGTH];
    SHA256(reinterpret_cast<const unsigned char*>(input.c_str()), 
           input.length(), hash_result);
    
    std::stringstream hash_ss;
    for(int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        hash_ss << std::hex << std::setw(2) << std::setfill('0') << (int)hash_result[i];
    }
    return hash_ss.str();
}

class PoWBlock {
private:
    int index;
    double timestamp;
    std::string data;
    std::string previous_hash;
    int difficulty;
    int nonce;
    std::string hash;

    std::string calculate_hash() {
        std::stringstream ss;
        ss << index << previous_hash << std::fixed << std::setprecision(6) 
           << timestamp << data << nonce;
        return sha256(ss.str());
    }

public:
    PoWBlock(int idx, std::string prev_hash, std::string block_data, int diff) 
        : index(idx), previous_hash(prev_hash), data(block_data), 
          difficulty(diff), nonce(0) {
        auto now = std::chrono::system_clock::now();
        auto duration = now.time_since_epoch();
        timestamp = std::chrono::duration<double>(duration).count();
        hash = calculate_hash();
    }

    void mine_block() {
        std::string target(difficulty, '0');
        while (hash.substr(0, difficulty) != target) {
            nonce++;
            hash = calculate_hash();
        }
    }

    std::string get_hash() const { return hash; }
    int get_index() const { return index; }
};

class PoWBlockchain {
private:
    std::vector<PoWBlock> chain;
    int difficulty;

    PoWBlock create_genesis_block() {
        return PoWBlock(0, "0", "Genesis Block", difficulty);
    }

public:
    PoWBlockchain(int diff) : difficulty(diff) {
        chain.push_back(create_genesis_block());
    }

    PoWBlock& get_latest_block() {
        return chain.back();
    }

    double add_block(std::string new_data) {
        PoWBlock& previous_block = get_latest_block();
        PoWBlock new_block(chain.size(), previous_block.get_hash(), new_data, difficulty);
        
        std::cout << "\nMining PoW block " << new_block.get_index() 
                  << " avec la difficulté " << difficulty << "..." << std::endl;
        
        auto start_time = std::chrono::high_resolution_clock::now();
        new_block.mine_block();
        auto end_time = std::chrono::high_resolution_clock::now();
        
        chain.push_back(new_block);
        
        std::chrono::duration<double> elapsed = end_time - start_time;
        double execution_time = elapsed.count();
        
        std::cout << "PoW Block " << new_block.get_index() 
                  << " mined: " << new_block.get_hash() << std::endl;
        std::cout << "Temps d'exécution (PoW) : " << std::fixed 
                  << std::setprecision(2) << execution_time << " secondes" << std::endl;
        
        return execution_time;
    }
};

class PoSBlock {
private:
    int index;
    std::string transactions;
    std::string previous_hash;
    std::string validator;
    int difficulty;
    double timestamp;
    std::string hash;

    std::string calculate_hash() {
        std::stringstream ss;
        ss << index << transactions << previous_hash << validator;
        return sha256(ss.str());
    }

public:
    PoSBlock(int idx, std::string trans, std::string prev_hash, 
             std::string val, int diff) 
        : index(idx), transactions(trans), previous_hash(prev_hash), 
          validator(val), difficulty(diff) {
        auto now = std::chrono::system_clock::now();
        auto duration = now.time_since_epoch();
        timestamp = std::chrono::duration<double>(duration).count();
        hash = calculate_hash();
    }

    std::string get_hash() const { return hash; }
    int get_index() const { return index; }
    std::string get_validator() const { return validator; }
};

class PoSBlockchain {
private:
    std::vector<PoSBlock> chain;
    std::map<std::string, int> validators;

    PoSBlock create_genesis_block() {
        return PoSBlock(0, "Genesis Block", "0", "Network", 1);
    }

public:
    PoSBlockchain() {
        chain.push_back(create_genesis_block());
    }

    void add_validator(std::string name, int stake) {
        validators[name] = stake;
    }

    std::string select_validator() {
        int total_stake = 0;
        for (const auto& pair : validators) {
            total_stake += pair.second;
        }

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<> dis(0.0, total_stake);
        double choice = dis(gen);

        std::this_thread::sleep_for(std::chrono::milliseconds(10));

        double cumulative = 0;
        for (const auto& pair : validators) {
            cumulative += pair.second;
            if (cumulative >= choice) {
                return pair.first;
            }
        }
        return "";
    }

    double add_block(std::string transactions) {
        auto start_time = std::chrono::high_resolution_clock::now();
        
        std::string validator = select_validator();
        std::string previous_hash = chain.back().get_hash();
        PoSBlock new_block(chain.size(), transactions, previous_hash, validator, 1);
        
        auto end_time = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed = end_time - start_time;
        double execution_time = elapsed.count();

        chain.push_back(new_block);
        
        std::cout << "PoS Block " << new_block.get_index() 
                  << " added by validator '" << validator << "'" << std::endl;
        std::cout << "Temps d'exécution (PoS) : " << std::fixed 
                  << std::setprecision(4) << execution_time << " secondes" << std::endl;
        
        return execution_time;
    }
};

int main() {

    int pow_difficulty = 4;
    PoWBlockchain pow_blockchain(pow_difficulty);
    double pow_execution_time = pow_blockchain.add_block("Transaction data for PoW");

    std::cout << "\n" << std::endl;


    PoSBlockchain pos_blockchain;
    pos_blockchain.add_validator("Lubna", 100);
    pos_blockchain.add_validator("hhhh", 50);
    pos_blockchain.add_validator("luna", 150);
    double pos_execution_time = pos_blockchain.add_block("Transaction data for PoS");

    return 0;
}