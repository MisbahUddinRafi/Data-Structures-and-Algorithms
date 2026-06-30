#ifndef ADJACENCY_LIST_GRAPH_H
#define ADJACENCY_LIST_GRAPH_H

#include "GraphADT.h"


class AdjacencyListGraph : public GraphADT
{
private:
    // TODO: Take necessary private members
    int capacity; 
    LinkedList** adjList; 
    bool* nodes; 



    // private method to resize the arrays: 
    void resize(int new_capacity) {
        // allocate new memory: 
        bool* newNodes = new bool[new_capacity]; 
        LinkedList** newList = new LinkedList*[new_capacity]; 

        for (int i = 0; i < new_capacity; i++) {
            if (i < capacity) {           
                newNodes[i] = nodes[i]; 
                if (adjList[i]) {
                    newList[i] = new LinkedList (*adjList[i]);      // deep copy using copy constructor
                    delete adjList[i]; 
                } else {
                    newList[i] = NULL;
                } 
            } else {
                newNodes[i] = false; 
                newList[i] = NULL; 
            }
        }


        // delete the old data: 
        delete[] nodes; 
        delete[] adjList; 


        // point to the new data: 
        nodes = newNodes; 
        adjList = newList; 
        capacity = new_capacity; 

    }




public:

    // constructor: 
    AdjacencyListGraph (int capacity = 10) {        // initial capacity is 10
        this->capacity = capacity;    
        adjList = new LinkedList*[capacity]; 
        nodes = new bool[capacity];   

        for (int i = 0; i < capacity; i++) {
            adjList[i] = NULL; 
            nodes[i] = false; 
        }
    }



    // destructor: 
    ~AdjacencyListGraph () {
        for (int i = 0; i < capacity; i++) {
            delete adjList[i]; 
        }
        delete[] adjList; 
        delete[] nodes; 
    }



    void AddNode(int v) override
    {
        //TODO: Add a new node v and resize the matrix if your current matrix is almost going to be full.
        
        // no negative node allowed: 
        if (v < 0) return;  

        // resize if necessary: 
        if (v >= capacity) resize (v+1); 

        // the node already exists:
        else if (nodes[v]) return; 

        // add the node: 
        nodes[v] = true; 
        adjList[v] = new LinkedList; 
    }


    void AddEdge(int u, int v) override
    {
        //TODO: Add a new edge between the nodes u and v

        AddNode (u); 
        AddNode (v); 
        
        if (!adjList[u]->isPresent(v)) {
            adjList[u]->append(v); 
            adjList[v]->append(u);
        } 
    }

    bool CheckEdge(int u, int v) const override
    {
        //TODO: Check whether there is an edge between two nodes u and v

        // out of range: 
        if (u < 0 || u >= capacity || !nodes[u]) return false;
        if (v < 0 || v >= capacity || !nodes[v]) return false; 

        return adjList[u]->isPresent(v); 
    }



    void RemoveNode(int v) override
    {
        //TODO: Remove a node.

        if (v < 0 || v >= capacity || !nodes[v]) return; 
        nodes[v] = false; 

        // remove all edges incident to the node: 
        for (int i = 0; i < capacity; i++) {
            if (adjList[i]) adjList[i]->remove(v);          
        }

    }


    void RemoveEdge(int u, int v) override
    {
        //TODO: remove an edge

        // out of range: 
        if (u < 0 || u >= capacity || !nodes[u]) return;
        if (v < 0 || v >= capacity || !nodes[v]) return; 

        adjList[u]->remove(v); 
        adjList[v]->remove(u); 

    }



    bool CheckPath(int u, int v) const override
    {
        //TODO: Return true if there is a path between nodes u and v. Otherwise return false

        // out of range: 
        if (u < 0 || u >= capacity || !nodes[u]) return false;
        if (v < 0 || v >= capacity || !nodes[v]) return false; 

        // use BFS to search the node v: 
        int *parent = new int [capacity];       // store the parent of each visited node
        ListQueue *q = new ListQueue;           // queue to store the visiting nodes

        // mark all nodes as white: (not visited)
        for (int i = 0; i < capacity; i++) {
            parent[i] = -1;         // -1 means the node is never visited before
        }

        // mark the starting node grey: 
        parent[u] = -2;         // starting node's parent = -2
        q->enqueue (u); 
        

        bool found = false; 
        while (!q->empty()) {
            int visiting = q->dequeue();        // visiting is that node, whose adjacency list will be checked in this run
            adjList[visiting]->gotoHead();      // go to the head node of the linked list (adjacency list)
            
            // put all the neighbors of the visiting node into the queue (if not present): 
            while (adjList[visiting]->getData() != -1) {
                int current = adjList[visiting]->getData();     // get all the data from the adjacency list one by one

                if (parent[current] == -1) {        // -1 means the node was never visited before
                    parent[current] = visiting;     // current is a member of visiting node's adjacency list
                    q->enqueue (current);  

                    if (current == v) {             // if the desired node v is found, then path is present
                        found = true; 
                        break; 
                    }
                }
                adjList[visiting]->gotoNext(); 
            }

            adjList[visiting]->gotoHead();   
            if (found) break; 
        }



        delete q; 
        delete[] parent; 
        return found; 

    }



    void FindShortestPath(int u, int v) const override
    {
        //TODO: Find the shortest path between the nodes u and v and print it.
        // apply BFS
        // mark the parents
        // if a path is found, it is the shortest path
        // print the path using the parent chain
    
        // out of range: 
        if (u < 0 || u >= capacity || !nodes[u]) return;
        if (v < 0 || v >= capacity || !nodes[v]) return; 


        // use BFS to search the node v: 
        int *parent = new int [capacity];       // store the parent of each visited node
        ListQueue *q = new ListQueue;           // queue to store the visiting nodes

        // mark all nodes as white: (not visited)
        for (int i = 0; i < capacity; i++) {
            parent[i] = -1;         // -1 means the node is never visited before
        }

        // mark the starting node grey: 
        parent[u] = -2;         // starting node's parent = -2
        q->enqueue (u); 
        

        bool found = false; 
        while (!q->empty()) {
            int visiting = q->dequeue();        // visiting is that node, whose adjacency list will be checked in this run
            adjList[visiting]->gotoHead();      // go to the head node of the linked list (adjacency list)
            
            // put all the neighbors of the visiting node into the queue (if not present): 
            while (adjList[visiting]->getData() != -1) {
                int current = adjList[visiting]->getData();     // get all the data from the adjacency list one by one


                if (parent[current] == -1) {        // -1 means the node was never visited before
                    parent[current] = visiting;
                    q->enqueue (current);  

                    if (current == v) {             // if the desired node v is found, then path is present
                        found = true; 
                        break; 
                    }
                }
                adjList[visiting]->gotoNext(); 
            }

            adjList[visiting]->gotoHead();   
            if (found) break; 
        }



        // calculate the path length if found: 
        if (found) {
            LinkedList *shortestPath = new LinkedList; 
            int current = v; 
            while (current != u) {
                shortestPath->insertAtHead (current); 
                current = parent[current]; 
            }
            shortestPath->insertAtHead (u); 
            
            cout << "Shortest path: "; 
            shortestPath->print(); 
            cout << endl; 
            delete shortestPath; 
        }

        
        delete q; 
        delete[] parent; 

    }

    int FindShortestPathLength(int u, int v) const override
    {   
        
        //TODO: Return the shortest path length between nodes u and v if any such path exists. Otherwise return -1.
        // apply BFS
        // mark the parents
        // if a path is found, it is the shortest path
        // calculate the length of the path by using the parent chain
    
        
        // out of range: 
        if (u < 0 || u >= capacity || !nodes[u]) return -1;
        if (v < 0 || v >= capacity || !nodes[v]) return -1; 

        // use BFS to search the node v: 
        int *parent = new int [capacity];       // store the parent of each visited node
        ListQueue *q = new ListQueue;           // queue to store the visiting nodes

        // mark all nodes as white: (not visited)
        for (int i = 0; i < capacity; i++) {
            parent[i] = -1;         // -1 means the node is never visited before
        }

        // mark the starting node grey: 
        parent[u] = -2;         // starting node's parent = -2
        q->enqueue (u); 
        

        bool found = false; 
        while (!q->empty()) {
            int visiting = q->dequeue();        // visiting is that node, whose adjacency list will be checked in this run
            adjList[visiting]->gotoHead();      // go to the head node of the linked list (adjacency list)
            
            // put all the neighbors of the visiting node into the queue (if not present): 
            while (adjList[visiting]->getData() != -1) {
                int current = adjList[visiting]->getData();     // get all the data from the adjacency list one by one


                if (parent[current] == -1) {        // -1 means the node was never visited before
                    parent[current] = visiting;
                    q->enqueue (current);  

                    if (current == v) {             // if the desired node v is found, then path is present
                        found = true; 
                        break; 
                    }
                }
                adjList[visiting]->gotoNext(); 
            }

            adjList[visiting]->gotoHead();   
            if (found) break; 
        }



        // calculate the path length if found: 
        int pathLength = -1; 
        if (found) {
            pathLength = 0; 
            int current = v; 
            while (current != u) {
                pathLength++; 
                current = parent[current]; 
            }
        }

        
        delete q; 
        delete[] parent; 
        return pathLength; 
    }




    LinkedList GetNeighbors(int u) const override
    {
        //TODO: Return the list of neighbors.
        LinkedList neighbors; 

        if (u < 0 || u >= capacity || !nodes[u]) return neighbors; 

        adjList[u]->gotoHead(); 
        while (adjList[u]->getData() != -1) {
            neighbors.append(adjList[u]->getData()); 
            adjList[u]->gotoNext(); 
        }

        return neighbors; 
    }




    void print() const {
        cout << "adjacency list of the graph: " << endl; 
        for (int i = 0; i < capacity; i++) {
            if (nodes[i]) {
                if (i < 10) cout << " " << i << ": "; 
                else cout << i << ": "; 
                adjList[i]->print(); 
                cout << endl; 
            }
        }
    }

};

#endif // ADJACENCY_LIST_GRAPH_H