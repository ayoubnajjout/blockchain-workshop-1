# Blockchain Implementation in C++

Implementation of a simplified blockchain from scratch including Merkle Tree, Proof of Work, and Proof of Stake.

## Files

- `ex1.cpp` - Merkle Tree implementation
- `ex2.cpp` - Proof of Work implementation
- `ex3.cpp` - Proof of Stake implementation
- `ex4.cpp` - Complete mini-blockchain

## Requirements

- C++11 or higher

## Compilation

```bash
g++ -std=c++11 ex1.cpp -o ex1 -lssl -lcrypto
g++ -std=c++11 ex2.cpp -o ex2 -lssl -lcrypto
g++ -std=c++11 ex3.cpp -o ex3 -lssl -lcrypto
g++ -std=c++11 ex4.cpp -o ex4 -lssl -lcrypto
```

## Execution

```bash
./ex1  # Merkle Tree
./ex2  # Proof of Work
./ex3  # Proof of Stake
./ex4  # Complete Blockchain
```

## Exercise 1: Merkle Tree

Implements a Merkle Tree to compute root hash from transactions.

**Features:**
- Build Merkle Tree from transaction list
- Calculate Merkle Root
- Data integrity verification

## Exercise 2: Proof of Work

Implements PoW consensus mechanism with mining.

**Features:**
- Block creation with hashing
- Mining with adjustable difficulty
- Execution time measurement per difficulty level
- Blockchain validation

**Difficulty levels tested:** 1, 2, 3, 4 leading zeros

## Exercise 3: Proof of Stake

Implements PoS consensus as faster alternative to PoW.

**Features:**
- Validator management with stakes
- Weighted random validator selection
- Block validation via PoS
- Performance comparison PoW vs PoS

## Exercise 4: Complete Mini-Blockchain

Integrates all previous concepts into functional blockchain.

**Implementation Parts:**

1. **Block Structure**
   - Index, timestamp, previous hash
   - Merkle root from transactions
   - Nonce (for PoW) or validator (for PoS)
   - Hash calculation

2. **Proof of Work**
   - `mine_block()` finds nonce with required difficulty
   - Hash must start with N zeros
   - Measures mining time

3. **Proof of Stake**
   - Weighted validator selection based on stake
   - `select_validator()` uses random selection
   - No mining required

4. **Comparative Analysis**
   - Creates 3 blocks with PoW (difficulty 4)
   - Creates 3 blocks with PoS (4 validators)
   - Compares execution times
   - Validates both chains