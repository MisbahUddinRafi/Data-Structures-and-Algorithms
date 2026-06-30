#include <iostream>
#include <vector>
#include "queue.h"
using namespace std;

/********************************* RANDOM ************************************/
#define LCG_MULTIPLIER (1103515245)
#define LCG_INCREMENT (12345)
#define LCG_MODULUS ((unsigned)~0 >> 1)
static unsigned int lcg_seed = 1;
void custom_srand(unsigned int seed)
{
    lcg_seed = seed;
}
int custom_rand()
{
    lcg_seed = (LCG_MULTIPLIER * lcg_seed + LCG_INCREMENT) % (LCG_MODULUS + 1);
    return lcg_seed;
}
int randomQueue(int seed = -1)
{
    static bool initialized = false;
    if (seed != -1 && !initialized)
    {
        custom_srand(seed);
        initialized = true;
        return -1;
    }
    cout << "randomQueue() called" << endl;
    return (custom_rand() % 2) + 1;
}
/*****************************************************************************/

int main()
{
    freopen("test_input_1.txt", "r", stdin); // Test Case 1             // cin function will take input from the test_input_1.txt file instead of keyboard
    // freopen("test_input_2.txt", "r", stdin); // Test Case 2
    
    freopen("output.txt", "w", stdout);         // cout function will send output to the output.txt file instead of screen
    // Initialize the random generator with a fixed seed
    // You should set the seed only once at the beginning of your program
    // NOTE: Do not modify the following lines.
    randomQueue(42);

    Queue *Q1 = new ListQueue();
    Queue *Q2 = new ListQueue();
    Queue *Q = new ArrayQueue();

    int N;
    cin >> N;

    int flag = -1;       // flag = 0 for Q, 1 for Q1 or Q2
   int *timeStamps = new int [100001]; 
    for (int i = 1; i <= N; i++)
    {
        // TODO: Edit here to add your own logic
        
        // read from the input file : 
        int choice; 
        cin >> choice;
        
        switch (choice) {
            case 1: {
            // arrival : 
                int id, timestamp; 
                cin >> id >> timestamp; 
                timeStamps[id] = timestamp;         // record the timestamp
                cout << "Operation " << i << " (Arrival " << id << " " << timestamp << "): ";  

                // we are in merged queue Q : 
                if (flag == 0) {
                    Q->enqueue(id); 
                    cout << endl; 
                } else {
                    // both are empty : 
                    if (Q1->empty() && Q2->empty()) {
                        flag = randomQueue(); 
                        if (flag == 1) Q1->enqueue(id);
                        else Q2->enqueue(id);         
                    }
                    // Q1 is empty : 
                    else if (Q1->empty()) {
                        Q1->enqueue(id);
                        cout << endl; 
                    }    
                    // Q2 is empty : 
                    else if (Q2->empty()) {
                        Q2->enqueue(id);
                        cout << endl; 
                    }
                    // both are non-empty : 
                    else {
                        // check the timestamp of the back() element : 
                        if (timeStamps[Q1->back()] < timeStamps[Q2->back()]) Q1->enqueue(id); 
                        else Q2->enqueue(id); 
                        cout << endl; 
                    }
                    flag = 1; 
                }

                break; 
            }
            
            case 2: {
            // leave : 
                int id, timestamp; 
                cin >> id >> timestamp; 
                timeStamps[id] = timestamp; 
                cout << "Operation " << i << " (Leave " << id << " " << timestamp << "): " << endl; 

                
                // process : 
                // traverse the whole queue
                // dequeue an element from the current queue
                // if id do not match, enqueue that element in the same queue
                // if id matches, do not enqueue it in that queue
            

                // we are in the Q queue : 
                if (flag == 0) {
                    int len = Q->size(); 
                    for (int j = 0; j < len; j++) {
                        int x = Q->dequeue(); 
                        if (x != id) Q->enqueue(x); 
                    }
                } else {
                    flag = -1; 
                    // search in Q1 : 
                    int len = Q1->size(); 
                    for (int j = 0; j < len; j++) {
                        int x = Q1->dequeue(); 
                        if (x != id) Q1->enqueue(x); 
                        else flag = 1;
                    }

                    // not found in Q1, so search in Q2 : 
                    if (flag == -1) {
                        len = Q2->size(); 
                        for (int j = 0; j < len; j++) {
                            int x = Q2->dequeue(); 
                            if (x != id) Q2->enqueue(x); 
                            else flag = 1; 
                        }
                    }
                }

                break;
            }
            case 3: {
            // merge :
                flag = 0; 
                cout << "Operation " << i << " (Merge): " << endl; 

                int total_patients = Q1->size() + Q2->size();
                for (int j = 0; j < total_patients; j++) {
                    if (!Q1->empty() && !Q2->empty()) {
                        if (timeStamps[Q1->front()] < timeStamps[Q2->front()]) Q->enqueue(Q1->dequeue()); 
                        else Q->enqueue(Q2->dequeue()); 
                    } else if (!Q1->empty()) {
                        Q->enqueue(Q1->dequeue()); 
                    } else {
                        Q->enqueue(Q2->dequeue()); 
                    }
                }                 

                Q1->clear(); 
                Q2->clear(); 
                break;
            }

            case 4: { 
            // split : 
                cout << "Operation " << i << " (Split): " << endl; 

                // insert the odd elements to Q1 and even elements to Q2 : 
                int current_size = Q->size(); 
                for (int j = 1; j <= current_size; j++) {
                    if (j&1) Q1->enqueue(Q->dequeue()); 
                    else Q2->enqueue(Q->dequeue()); 
                }

                // clear the array queue : 
                flag = 1; 
                Q->clear();                 

                break;
            }

            case 5: { 
            // departure : 
                cout << "Operation " << i << " (Departure): "; 
                int left = 0;       // store the id of the dequeued member

                // departure from Q : 
                if (flag == 0 && !Q->empty()) {
                    left = Q->dequeue(); 
                    cout << endl; 
                } 
                // departure from either Q1 or Q2 : 
                else if (flag != 0) {
                    if (!Q1->empty() && !Q2->empty()) {
                        // both are non-empty : 
                        int flag = randomQueue(); 
                        if (flag == 1) left = Q1->dequeue(); 
                        else left = Q2->dequeue(); 
                    }  
                    else if (!Q1->empty()) {
                        left = Q1->dequeue();     // Q1 is non-empty :
                        cout << endl; 
                    }
                    else if (!Q2->empty()) {
                        left = Q2->dequeue();     // Q2 is non-empty : 
                        cout << endl; 
                    } else {
                        cout << endl; 
                    }
                }


                // update the time stamp : 
                timeStamps[left] = -1; 
                break;
            }
            default: {  
                // cout << "unknown operation" << endl; 
            }
        }



        // print the current situation : 
        cout << "Q1: " << Q1->toString() << endl; 
        cout << "Q2: " << Q2->toString() << endl; 
        cout << "Q : " << Q->toString() << endl;


        // After each operation, we will check the queue's size and capacity
        // NOTE: Do not modify the following lines.
        int capacity = ((ArrayQueue *)Q)->getCapacity();
        if ((Q->size() < capacity / 4 && capacity > 2))
        {
            cout << "Error: Queue size is less than 25% of its capacity." << endl;
        }
        else if (capacity < 2)
        {
            cout << "Error: Queue capacity is less than 2." << endl;
        }
    }


    // deallocate the memory : 
    delete[] timeStamps; 
    delete Q1; 
    delete Q2; 
    delete Q; 

    return 0;
}