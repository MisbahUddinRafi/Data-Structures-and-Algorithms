
template <typename K, typename V>
class Node {
private: 
    K key; 
    V value; 
    Node<K, V>* next; 

public: 

    Node(K key, V value) {
        this->key = key; 
        this->value = value; 
        this->next = nullptr; 
    }

    Node (K key, V value, Node* next) {
        this->key = key; 
        this->value = value; 
        this->next = next;        
    }

    Node (const Node& n) {
        this->key = n.key; 
        this->value = n.value; 
        this->next = new Node(n.next);
    }

    void operator = (const Node& n) {
        this->key = n.key; 
        this->value = n.value; 
        this->next = n.next;
    }

    ~Node() {
        // delete next; 
    }
};