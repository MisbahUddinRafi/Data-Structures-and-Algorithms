#ifndef ADJACENCY_MATRIX_GRAPH_H
#define ADJACENCY_MATRIX_GRAPH_H

#include "GraphADT.h"

class AdjacencyMatrixGraph : public GraphADT
{
private:
    //TODO: Consider necessary private members as per your discretion

    bool** adjMatrix; 
    bool* nodes; 
    int capacity; 


    void resizeMatrix(int new_capacity) 
    {
        //TODO: you need to resize your matrix when you will less data or more data

        bool* newNodes = new bool [new_capacity]; 
        bool** newMatrix = new bool* [new_capacity]; 

        for (int i = 0; i < new_capacity; i++) {
            if (i < capacity) {
                newNodes[i] = nodes[i]; 
                newMatrix[i] = new bool[new_capacity];
                for (int j = 0; j < new_capacity; j++) {
                    if (j < capacity) newMatrix[i][j] = adjMatrix[i][j]; 
                    else newMatrix[i][j] = false; 
                }
                delete[] adjMatrix[i];  
            } else {
                newNodes[i] = false; 
                newMatrix[i] = new bool[new_capacity];
                for (int j = 0; j < new_capacity; j++) {
                    newMatrix[i][j] = false; 
                } 
            }
        }

        // delete the old data: 
        delete[] nodes;
        delete[] adjMatrix; 
        

        // point to the new data: 
        nodes = newNodes; 
        adjMatrix = newMatrix; 
        capacity = new_capacity; 
    }



public:

    // constructor: 
    AdjacencyMatrixGraph (int capacity = 10) {
        this->capacity = capacity; 
        nodes = new bool [capacity]; 
        adjMatrix = new bool*[capacity]; 
        
        for (int i = 0; i < capacity; i++) {
            nodes[i] = false; 
            adjMatrix[i] = new bool[capacity];
            for (int j = 0; j < capacity; j++) {
                adjMatrix[i][j] = false;
            } 
        }
    }



    // destructor: 
    ~AdjacencyMatrixGraph () {
        delete[] nodes; 
        for (int i = 0; i < capacity; i++) {
            delete[] adjMatrix[i]; 
        }
        delete[] adjMatrix; 
    }



    void AddNode(int v) override
    {
        //TODO: Add a new node v and resize the matrix if your current matrix is almost going to be full.
        
        if (v < 0) return; 
        if (v >= capacity) resizeMatrix(v+1); 
        else if (nodes[v]) return;          // v already exists

        nodes[v] = true;         
    }



    void AddEdge(int u, int v) override
    {
        //TODO: Add a new edge between the nodes u and v

        AddNode(u); 
        AddNode(v); 

        if (nodes[u] && nodes[v]) {
            adjMatrix[u][v] = true; 
            adjMatrix[v][u] = true; 
        }
    }


    bool CheckEdge(int u, int v) const override
    {
        //TODO: Check whether there is an edge between two nodes u and v
        
        if (u < 0 || u >= capacity || !nodes[u]) return false;
        if (v < 0 || v >= capacity || !nodes[v]) return false; 

        return adjMatrix[u][v]; 
    }


    void RemoveNode(int v) override
    {
        //TODO: Remove a node.

        if (v < 0 || v >= capacity || !nodes[v]) return; 

        nodes[v] = false; 
        for (int i = 0; i < capacity; i++) {
            adjMatrix[v][i] = false;
            adjMatrix[i][v] = false; 
        }

    }


    void RemoveEdge(int u, int v) override
    {
        //TODO: remove an edge

        if (u < 0 || u >= capacity || !nodes[u]) return;
        if (v < 0 || v >= capacity || !nodes[v]) return; 

        adjMatrix[u][v] = false; 
        adjMatrix[v][u] = false; 
    }



    bool CheckPath(int u, int v) const override
    {
        //TODO: Return true if there is a path between nodes u and v. Otherwise return false 

        if (u < 0 || u >= capacity || !nodes[u]) return false;
        if (v < 0 || v >= capacity || !nodes[v]) return false; 

        // apply BFS to find the path (shortest path): 
        ListQueue* q = new ListQueue;       // the visiting nodes will be stored in the queue 
        int* parent = new int[capacity]; 
        for (int i = 0; i < capacity; i++) {
            parent[i] = -1;             // -1 means that node is not visited yet
        }

        // insert u to the queue: 
        q->enqueue(u); 
        parent[u] = -2; 

        bool found = false; 
        while (!q->empty()) {
            int visiting = q->dequeue();        // check the adjacency matrix for  

            for (int i = 0; i < capacity; i++) {
                if (adjMatrix[visiting][i]) {
                    int current = i; 
                    
                    if (parent[current] == -1) {
                        parent[current] = visiting; 
                        q->enqueue(current); 

                        if (current == v) {
                            found = true;
                            break; 
                        }
                    }
                }
            }

            if (found) break; 
        }


        delete[] parent; 
        delete q; 
        return found; 
    }


    void FindShortestPath(int u, int v) const override
    {
        //TODO: Find the shortest path between the nodes u and v and print it.
        
        if (u < 0 || u >= capacity || !nodes[u]) return;
        if (v < 0 || v >= capacity || !nodes[v]) return; 

        // apply BFS to find the path (shortest path): 
        ListQueue* q = new ListQueue;       // the visiting nodes will be stored in the queue 
        int* parent = new int[capacity]; 
        for (int i = 0; i < capacity; i++) {
            parent[i] = -1;             // -1 means that node is not visited yet
        }

        // insert u to the queue: 
        q->enqueue(u); 
        parent[u] = -2; 

        bool found = false; 
        while (!q->empty()) {
            int visiting = q->dequeue();        // check the adjacency matrix for  

            for (int i = 0; i < capacity; i++) {
                if (adjMatrix[visiting][i]) {
                    int current = i; 
                    
                    if (parent[current] == -1) {
                        parent[current] = visiting; 
                        q->enqueue(current); 

                        if (current == v) {
                            found = true;
                            break; 
                        }
                    }
                }
            }

            if (found) break; 
        }

        if (found) {
            LinkedList* shortestPath = new LinkedList; 
            int current = v; 
            while (current != u) {
                shortestPath->insertAtHead(current); 
                current = parent[current]; 
            }
            shortestPath->insertAtHead(u);
            
            cout << "Shortest path: ";  
            shortestPath->print(); 
            cout << endl; 
            delete shortestPath; 
        }

        delete[] parent; 
        delete q; 
        
    }


    int FindShortestPathLength(int u, int v) const override
    {
        //TODO: Return the shortest path length between nodes u and v if any such path exists. Otherwise return -1.
    
                
        if (u < 0 || u >= capacity || !nodes[u]) return -1;
        if (v < 0 || v >= capacity || !nodes[v]) return -1; 

        // apply BFS to find the path (shortest path): 
        ListQueue* q = new ListQueue;       // the visiting nodes will be stored in the queue 
        int* parent = new int[capacity]; 
        for (int i = 0; i < capacity; i++) {
            parent[i] = -1;             // -1 means that node is not visited yet
        }

        // insert u to the queue: 
        q->enqueue(u); 
        parent[u] = -2; 

        bool found = false; 
        while (!q->empty()) {
            int visiting = q->dequeue();        // check the adjacency matrix for  

            for (int i = 0; i < capacity; i++) {
                if (adjMatrix[visiting][i]) {
                    int current = i; 
                    
                    if (parent[current] == -1) {
                        parent[current] = visiting; 
                        q->enqueue(current); 

                        if (current == v) {
                            found = true;
                            break; 
                        }
                    }
                }
            }

            if (found) break; 
        }

        int pathLength = -1; 
        if (found) {
            pathLength = 0; 
            int current = v; 
            while (current != u) {
                pathLength++; 
                current = parent[current]; 
            }
        }

        delete[] parent; 
        delete q; 
        return pathLength;        
    }
    
    
    LinkedList GetNeighbors(int u) const override
    {
        //TODO return a list of neighbors of node u
        LinkedList neighbors; 

        if (u < 0 || u >= capacity || !nodes[u]) return neighbors; 

        for (int i = 0; i < capacity; i++) {
            if (adjMatrix[u][i]) neighbors.append(i); 
        }

        return neighbors; 
    }


    // print the adjacency matrix: 
    void print() const {
        cout << "adjacency matrix: " << endl; 

        for (int i = 0; i < capacity; i++) {        // rows
            if (i == 0) {
                cout << "node" << " "; 
                for (int j = 0; j < capacity; j++) {
                    if (nodes[j]) {
                        if (j < 10) cout << " " << j; 
                        else cout << j;
                        cout << "  "; 
                    } 
                }
                cout << endl; 
            }

            else {
                if (nodes[i]) {
                    if (i < 10) cout << " " << i; 
                    else cout << i;
                    cout << "    "; 
                    for (int j = 1; j < capacity; j++) {
                        if (adjMatrix[i][j]) cout << 1 << "   "; 
                        else cout << 0 << "   "; 
                    } 
                    cout << endl; 
                }

            }
        }
    }
};

#endif // ADJACENCY_MATRIX_GRAPH_H
