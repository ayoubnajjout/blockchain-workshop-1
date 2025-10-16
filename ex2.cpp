#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <vector>
#include <chrono>
#include <openssl/sha.h>

class Block {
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
        ss << index << previous_hash << std::fixed << std::setprecision(6) << timestamp << data << nonce;
        std::string block_content = ss.str();
        
        unsigned char hash_result[SHA256_DIGEST_LENGTH];
        SHA256(reinterpret_cast<const unsigned char*>(block_content.c_str()), 
               block_content.length(), hash_result);
        
        std::stringstream hash_ss;
        for(int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
            hash_ss << std::hex << std::setw(2) << std::setfill('0') << (int)hash_result[i];
        }
        return hash_ss.str();
    }

public:
    Block(int idx, std::string prev_hash, std::string block_data, int diff) 
        : index(idx), previous_hash(prev_hash), data(block_data), difficulty(diff), nonce(0) {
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

class Blockchain {
private:
    std::vector<Block> chain;
    int difficulty;

    Block create_genesis_block() {
        return Block(0, "0", "Genesis Block", difficulty);
    }

public:
    Blockchain(int diff) : difficulty(diff) {
        chain.push_back(create_genesis_block());
    }

    Block& get_latest_block() {
        return chain.back();
    }

    void add_block(std::string new_data) {
        Block& previous_block = get_latest_block();
        Block new_block(chain.size(), previous_block.get_hash(), new_data, difficulty);
        
        std::cout << "Mining block " << new_block.get_index() 
                  << " avec la difficulte " << difficulty << "..." << std::endl;
        
        auto start_time = std::chrono::high_resolution_clock::now();
        new_block.mine_block();
        auto end_time = std::chrono::high_resolution_clock::now();
        
        chain.push_back(new_block);
        
        std::cout << "Block " << new_block.get_index() 
                  << " mined: " << new_block.get_hash() << std::endl;
        
        std::chrono::duration<double> elapsed = end_time - start_time;
        std::cout << "Le temps ecoule : " << std::fixed << std::setprecision(2) 
                  << elapsed.count() << " secondes\n" << std::endl;
    }
};

int main() {
    for (int difficulty = 1; difficulty < 5; difficulty++) {
        Blockchain blockchain(difficulty);
        std::string block_data = "Block data pour la difficulte : " + std::to_string(difficulty);
        blockchain.add_block(block_data);
    }
    
    return 0;
}