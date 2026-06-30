#include <bits/stdc++.h>
using namespace std;

//      CONSTANTS
const int InitialTableSize = 13; 
const double MaxLoad = 0.5; 
const double MinLoad = 0.25; 
const int C1 = 3, C2 = 5;       // user defined 



// DECIDE THE HASH TYPE USING ENUM
enum HashType {HASH1, HASH2}; 



// HELPER FUNCTIONS
bool isPrime(int n) {
    if (n < 2) return false; 
    for (int i = 2; i*i <= n; i++) {
        if (n%i == 0) return false; 
    }
    return true; 
}

int nextPrime(int current) {        
    int n = (current%2==0) ? current+1 : current;      // n must be odd
    while (!isPrime(n)) n += 2; 
    return n; 
}

int prevPrime(int current) {
    int n = (current%2==0)? current-1 : current;        // n must be odd
    while (!isPrime(n) && n > InitialTableSize) n -= 2; 
    return max(n, InitialTableSize); 
}

string generateRandomWord(int length) {
    string word = "";
    for (int i = 0; i < length; i++) {
        char x = 'a' + rand() % 26; 
        word += x; 
    }
    return word; 
}



// HASH FUNCTIONS

// djb2 hash function
template <typename T>
int hash1(const T& key, int tableSize) {
    unsigned long hash = 5381;
    string keyString = to_string(key);       
    for (char c : keyString) hash = ((hash << 5) + hash) + c;        
    return hash % tableSize; 
}

// specialized for strings
template <>
int hash1<string>(const string& key, int tableSize) {
    unsigned long hash = 5381;

    for (char c : key)
        hash = ((hash << 5) + hash) + c;

    return hash % tableSize;
}


// sdbm hash function
template <typename T>
int hash2(const T& key, int tableSize) {
    unsigned long hash = 0;
    string keyString = to_string(key);  
    for (char c : keyString) hash = c + (hash << 6) + (hash << 16) - hash; 
    return hash % tableSize; 
}

template <>
int hash2<string>(const string& key, int tableSize) {
    unsigned long hash = 0;
    for (char c : key) hash = c + (hash << 6) + (hash << 16) - hash; 
    return hash % tableSize;
}

template <typename T>
int auxHash(const T& key, int tableSize) {
    unsigned long hash = 0;
    string keyString = to_string(key); 
    
    for (char c : keyString) {
        hash = (hash * 31) + c;
    }
    // Ensure step size is relatively prime to tableSize
    int step = (hash % (tableSize - 1)) + 1;
    // Make sure step is not 0 and not a divisor of tableSize
    if (step == 0) step = 1;
    while (tableSize % step == 0 && step < tableSize - 1) {
        step++;
    }
    return step;
}


template<>
int auxHash<string> (const string& key, int tableSize) {
    unsigned long hash = 0;    
    for (char c : key) {
        hash = (hash * 31) + c;
    }
    // Ensure step size is relatively prime to tableSize
    int step = (hash % (tableSize - 1)) + 1;
    // Make sure step is not 0 and not a divisor of tableSize
    if (step == 0) step = 1;
    while (tableSize % step == 0 && step < tableSize - 1) {
        step++;
    }
    return step;
}


/*
****************************************************
                CHAINING METHOD
****************************************************
*/
template <typename K, typename V> 
class HashTableChaining {
private: 
    int tableSize; 
    int elements; 
    int lastResizeCount;        // Elements count at last resize
    int insertsSinceLastResize;
    int deletesSinceLastResize;
    HashType hashType;
    
    void checkAndResize() {
        double loadFactor = (double)elements / tableSize;
        
        // Check for expansion
        if (loadFactor > MaxLoad && insertsSinceLastResize >= lastResizeCount/2) {
            resizeTable(nextPrime(tableSize*2));
        } 
        // Check for compaction
        else if (loadFactor < MinLoad && tableSize > InitialTableSize && 
                 deletesSinceLastResize >= lastResizeCount/2) {
            resizeTable(prevPrime(tableSize/2));
        }
    }

    void resizeTable(int newSize) {
        auto oldTable = table; 
        table.clear(); 

        table.resize(newSize); 
        tableSize = newSize; 

        lastResizeCount = elements;
        elements = 0;
        
        // Reset counters
        insertsSinceLastResize = 0;
        deletesSinceLastResize = 0;
        
        // Rehash all elements
        for (auto &bucket : oldTable) {
            for (auto& node : bucket) {
                int index = hash(node.first);
                if (!table[index].empty()) collisions++; 
                table[index].push_back({node.first, node.second});
                elements++;
            }
        }
    }

public: 
    vector<list<pair<K, V>>> table;       
    int collisions; 
    int hits; 
    int probeCount; // for average hit calculation

    HashTableChaining(HashType ht) {
        hashType = ht; 
        tableSize = InitialTableSize; 
        elements = 0; 
        lastResizeCount = 0;
        insertsSinceLastResize = 0;
        deletesSinceLastResize = 0;
        collisions = 0; 
        hits = 0;
        probeCount = 0;
        table.resize(tableSize); 
    }

    int hash(const string& key) {
        return (hashType == HASH1) ? hash1(key, tableSize) : hash2(key, tableSize); 
    }

    bool insert(K key, V value) {
        int index = hash(key); 
        
        // check if key already exists
        for (auto& node : table[index]) {
            if (node.first == key) return false;
        }
        
        // count collision only if bucket already has elements
        if (!table[index].empty()) collisions++;
        
        table[index].push_back({key, value}); 
        elements++; 
        insertsSinceLastResize++;
        checkAndResize(); 
        return true; 
    }

    V search(const K& key) {
        int index = hash(key); 
        for (auto& node : table[index]) {
            hits++;
            if (node.first == key) {
                return node.second;
            }
        }
        return V();      // return the default value
    }

    bool deleteKey(const string& key) {
        int index = hash(key);
        for (auto it = table[index].begin(); it != table[index].end(); it++) {
            if (it->first == key) {
                table[index].erase(it);
                elements--;
                deletesSinceLastResize++;
                checkAndResize();
                return true;
            }
        }
        return false;
    }
};




// DOUBLE HASHING
template<typename K, typename V>
class DoubleHashTable {
private: 
    struct Slot {
        K key;
        V value;
        bool used = false;
        bool deleted = false;
    };

    vector<Slot> table;
    int tableSize;
    int elements;
    int lastResizeCount;
    int insertsSinceLastResize;
    int deletesSinceLastResize;
    HashType hashType;

    void checkAndResize() {
        double loadFactor = (double)elements / tableSize;
        
        // Check for expansion
        if (loadFactor > MaxLoad && insertsSinceLastResize >= lastResizeCount/2) {
            resizeTable(nextPrime(tableSize*2));
        }
        // Check for compaction
        else if (loadFactor < MinLoad && tableSize > InitialTableSize && 
                 deletesSinceLastResize >= lastResizeCount/2) {
            resizeTable(prevPrime(tableSize/2));
        }
    }

    void resizeTable(int newSize) {
        auto oldTable = table; 
        table.clear(); 

        table.resize(newSize); 
        tableSize = newSize; 

        lastResizeCount = elements;
        elements = 0;
        
        // Reset counters
        insertsSinceLastResize = 0;
        deletesSinceLastResize = 0;
        
        // Rehash all active elements
        for (auto &s : oldTable) {
            if (s.used && !s.deleted) {
                int h = primaryHash(s.key);
                int step = auxHash(s.key, tableSize);
                for (int i = 0; i < tableSize; i++) {
                    int index = (h + i * step) % tableSize;
                    if (!table[index].used || table[index].deleted) {
                        table[index] = {s.key, s.value, true, false};
                        elements++;
                        break;
                    }
                    collisions++; 
                }
            }
        }
    }

public:
    int collisions;
    int hits; 

    DoubleHashTable(HashType ht) {
        hashType = ht;
        tableSize = InitialTableSize;
        elements = 0;
        
        lastResizeCount = 0;
        insertsSinceLastResize = 0;
        deletesSinceLastResize = 0;
        
        collisions = 0; 
        hits = 0; 

        table.resize(tableSize);
    }

    int primaryHash(const string& key) {
        return (hashType == HASH1) ? hash1(key, tableSize) : hash2(key, tableSize); 
    }

    void insert(const K& key, const V& value) {
        int h = primaryHash(key);
        int step = auxHash(key, tableSize);
        
        for (int i = 0; i < tableSize; i++) {
            int index = (h + i * step) % tableSize;
            if (!table[index].used || table[index].deleted) {
                table[index] = {key, value, true, false};
                elements++;
                insertsSinceLastResize++;
                checkAndResize();
                return;
            }
            collisions++; 
        }
    }

    V search(const K& key) {
        int h = primaryHash(key);
        int step = auxHash(key, tableSize);
        for (int i = 0; i < tableSize; i++) {
            int index = (h + i * step) % tableSize;
            hits++;
            if (!table[index].used) return V();     // return default value
            if (!table[index].deleted && table[index].key == key) return table[index].value;
        }
        return V();      // return default value
    }

    bool deleteKey(const string& key) {
        int h = primaryHash(key);
        int step = auxHash(key, tableSize);
        for (int i = 0; i < tableSize; i++) {
            int index = (h + i * step) % tableSize;
            if (!table[index].used) return false;
            if (!table[index].deleted && table[index].key == key) {
                table[index].deleted = true;
                elements--;
                deletesSinceLastResize++;
                checkAndResize();
                return true;
            }
        }
        return false;
    }
};




// CUSTOM HASH TABLE
template<typename K, typename V>
class CustomHashTable {
private:
    struct Slot {
        K key;
        V value;
        bool used = false;
        bool deleted = false;
    };

    vector<Slot> table;
    int tableSize;
    int elements;
    int lastResizeCount;
    int insertsSinceLastResize;
    int deletesSinceLastResize;
    HashType hashType;

    void checkAndResize() {
        double loadFactor = (double)elements / tableSize;
        
        // Check for expansion
        if (loadFactor > MaxLoad && insertsSinceLastResize >= lastResizeCount/2) {
            resizeTable(nextPrime(tableSize*2));
        }
        // Check for compaction
        else if (loadFactor < MinLoad && tableSize > InitialTableSize && 
                 deletesSinceLastResize >= lastResizeCount/2) {
            resizeTable(prevPrime(tableSize/2));
        }
    }

    void resizeTable(int newSize) {
        auto oldTable = table; 
        table.clear(); 

        table.resize(newSize); 
        tableSize = newSize; 

        lastResizeCount = elements;
        elements = 0;
        
        // Reset counters
        insertsSinceLastResize = 0;
        deletesSinceLastResize = 0;
        
        // Rehash all active elements
        for (auto &s : oldTable) {
            if (s.used && !s.deleted) {
                int h = primaryHash(s.key);
                int step = auxHash(s.key, tableSize);
                for (int i = 0; i < tableSize; i++) {
                    int index = (h + C1 * i * step + C2 * i * i) % tableSize;
                    if (!table[index].used || table[index].deleted) {
                        table[index] = {s.key, s.value, true, false};
                        elements++;
                        break;
                    }
                    collisions++; 
                }
            }
        }
    }

    int primaryHash(const K& key) {
        return (hashType == HASH1) ? hash1(key, tableSize) : hash2(key, tableSize);
    }

public:
    int collisions;
    int hits;

    CustomHashTable(HashType ht) {
        hashType = ht;
        tableSize = InitialTableSize;
        elements = 0;
        
        lastResizeCount = 0;
        insertsSinceLastResize = 0;
        deletesSinceLastResize = 0;
        
        collisions = 0;
        hits = 0;
        table.resize(tableSize);
    }

    void insert(const K& key, const V& value) {
        int h = primaryHash(key);
        int step = auxHash(key, tableSize);
        
        for (int i = 0; i < tableSize; i++) {
            int index = (h + C1 * i * step + C2 * i * i) % tableSize;
            if (!table[index].used || table[index].deleted) {
                table[index] = {key, value, true, false};
                elements++;
                insertsSinceLastResize++;
                checkAndResize();
                return;
            }
            collisions++; 
        }
    }

    V search(const K& key) {
        int h = primaryHash(key);
        int step = auxHash(key, tableSize);
        for (int i = 0; i < tableSize; i++) {
            int index = (h + C1 * i * step + C2 * i * i) % tableSize;
            hits++;
            if (!table[index].used) return V();
            if (!table[index].deleted && table[index].key == key) return table[index].value;
        }
        return V();
    }

    bool deleteKey(const K& key) {
        int h = primaryHash(key);
        int step = auxHash(key, tableSize);
        for (int i = 0; i < tableSize; i++) {
            int index = (h + C1 * i * step + C2 * i * i) % tableSize;
            if (!table[index].used) return false;
            if (!table[index].deleted && table[index].key == key) {
                table[index].deleted = true;
                elements--;
                deletesSinceLastResize++;
                checkAndResize();
                return true;
            }
        }
        return false;
    }
};



int main() {
    srand(time(0));
    const int TOTAL = 10000;
    const int SEARCH_N = 1000;
    const int WORD_LEN = 10;

    vector<string> data;
    unordered_set<string> used;

    // Generate unique words
    while (data.size() < TOTAL) {
        string w = generateRandomWord(WORD_LEN);
        if (used.insert(w).second) {
            data.push_back(w);
        }
    }
    
    // Create results table
    cout << "================================================================================\n";
    cout << "                            PERFORMANCE REPORT\n";
    cout << "================================================================================\n";
    cout << setw(20) << "Method" 
         << setw(15) << "Hash Function" 
         << setw(20) << "Collisions" 
         << setw(20) << "Avg Hits" << "\n";
    cout << "--------------------------------------------------------------------------------\n";

    // Test Hash1
    {
        HashTableChaining<string, int> chain(HASH1);
        DoubleHashTable<string, int> dbl(HASH1);
        CustomHashTable<string, int> custom(HASH1);

        // Insert all data
        for (int i = 0; i < TOTAL; i++) {
            chain.insert(data[i], i + 1);
            dbl.insert(data[i], i + 1);
            custom.insert(data[i], i + 1);
        }


        // Search for first SEARCH_N words
        for (int i = 0; i < SEARCH_N; i++) {
            chain.search(data[i]);
            dbl.search(data[i]);
            custom.search(data[i]);
        }

        // Display Hash1 results
        cout << setw(20) << "Chaining" 
             << setw(15) << "Hash1"
             << setw(20) << chain.collisions
             << setw(20) << fixed << setprecision(2) << (double)chain.hits / SEARCH_N << "\n";
        
        cout << setw(20) << "Double Hashing" 
             << setw(15) << "Hash1"
             << setw(20) << dbl.collisions
             << setw(20) << fixed << setprecision(2) << (double)dbl.hits / SEARCH_N << "\n";
        
        cout << setw(20) << "Custom Probing" 
             << setw(15) << "Hash1"
             << setw(20) << custom.collisions
             << setw(20) << fixed << setprecision(2) << (double)custom.hits / SEARCH_N << "\n";
        
        cout << "--------------------------------------------------------------------------------\n";
    }


    // Test Hash2
    {
        HashTableChaining<string, int> chain(HASH2);
        DoubleHashTable<string, int> dbl(HASH2);
        CustomHashTable<string, int> custom(HASH2);

        // Insert all data
        for (int i = 0; i < TOTAL; i++) {
            chain.insert(data[i], i + 1);
            dbl.insert(data[i], i + 1);
            custom.insert(data[i], i + 1);
        }

        // Search for first SEARCH_N words
        for (int i = 0; i < SEARCH_N; i++) {
            chain.search(data[i]);
            dbl.search(data[i]);
            custom.search(data[i]);
        }

        // Display Hash2 results
        cout << setw(20) << "Chaining" 
             << setw(15) << "Hash2"
             << setw(20) << chain.collisions
             << setw(20) << fixed << setprecision(2) << (double)chain.hits / SEARCH_N << "\n";
        
        cout << setw(20) << "Double Hashing" 
             << setw(15) << "Hash2"
             << setw(20) << dbl.collisions
             << setw(20) << fixed << setprecision(2) << (double)dbl.hits / SEARCH_N << "\n";
        
        cout << setw(20) << "Custom Probing" 
             << setw(15) << "Hash2"
             << setw(20) << custom.collisions
             << setw(20) << fixed << setprecision(2) << (double)custom.hits / SEARCH_N << "\n";
    }
    
    cout << "================================================================================\n\n";



    return 0;
}


/*


    // Create the final table as specified in the problem
    cout << "FINAL TABLE (as per problem specification):\n";
    cout << "================================================================================\n";
    cout << setw(20) << "Method" 
         << setw(25) << "Hash1" 
         << setw(25) << "Hash2" << "\n";
    cout << setw(20) << "" 
         << setw(12) << "Collisions" << setw(13) << "Avg Hits"
         << setw(12) << "Collisions" << setw(13) << "Avg Hits" << "\n";
    cout << "--------------------------------------------------------------------------------\n";


    vector<pair<int, double>> chainResults(2), dblResults(2), customResults(2);
    
    for (int phase = 0; phase < 2; phase++) {
        HashType ht = (phase == 0) ? HASH1 : HASH2;

        HashTableChaining<string, int> chain(ht);
        DoubleHashTable<string, int> dbl(ht);
        CustomHashTable<string, int> custom(ht);

        for (int i = 0; i < TOTAL; i++) {
            chain.insert(data[i], i + 1);
            dbl.insert(data[i], i + 1);
            custom.insert(data[i], i + 1);
        }

        // chain.hits = 0;
        // dbl.hits = 0;
        // custom.hits = 0;

        for (int i = 0; i < SEARCH_N; i++) {
            chain.search(data[i]);
            dbl.search(data[i]);
            custom.search(data[i]);
        }
        
        if (phase == 0) { // Hash1
            chainResults[0] = {chain.collisions, (double)chain.hits / SEARCH_N};
            dblResults[0] = {dbl.collisions, (double)dbl.hits / SEARCH_N};
            customResults[0] = {custom.collisions, (double)custom.hits / SEARCH_N};
        } else { // Hash2
            chainResults[1] = {chain.collisions, (double)chain.hits / SEARCH_N};
            dblResults[1] = {dbl.collisions, (double)dbl.hits / SEARCH_N};
            customResults[1] = {custom.collisions, (double)custom.hits / SEARCH_N};
        }
    }
    
    cout << setw(20) << "Custom Probing" 
         << setw(12) << customResults[0].first << setw(13) << fixed << setprecision(2) << customResults[0].second
         << setw(12) << customResults[1].first << setw(13) << fixed << setprecision(2) << customResults[1].second << "\n";
    
    cout << setw(20) << "Chaining Method" 
         << setw(12) << chainResults[0].first << setw(13) << fixed << setprecision(2) << chainResults[0].second
         << setw(12) << chainResults[1].first << setw(13) << fixed << setprecision(2) << chainResults[1].second << "\n";
    
    cout << setw(20) << "Double Hashing" 
         << setw(12) << dblResults[0].first << setw(13) << fixed << setprecision(2) << dblResults[0].second
         << setw(12) << dblResults[1].first << setw(13) << fixed << setprecision(2) << dblResults[1].second << "\n";
    
    cout << "================================================================================\n";
    

*/