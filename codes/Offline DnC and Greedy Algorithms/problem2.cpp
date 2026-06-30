#include <iostream>
using namespace std;

int main() {
    int n, b;           // n = number of total seat, b = number of total benches
    cin >> n >> b; 

    int* seats = new int[n];        // seating arrangement
    int* copy = new int[n];         // copy of seating arrangement
    for (int i = 0; i < n; i++){
        cin >> seats[i]; 
        copy[i] = seats[i]; 

    }
    
    // number of new student: 
    int m; 
    cin >> m; 
    
    // invalid cases: 
    if (n < 0 || b <= 0 || n%b!=0 || n < b || n < m) {
        cout << "false" << endl; 
        delete[] seats; 
        delete[] copy; 
        return 0;  
    }


    int studentsPerBench = n/b; 
    int count = 0; 

    //  mark the blocked seats with -1 and count the number of valid seats: 
    for (int i = 0; i < b; i++) {
        for (int j = 0; j < studentsPerBench; j++){
            int index = studentsPerBench*i + j; 
            if (copy[index] == 1 || copy[index] == 2) {
                if (j+1 < studentsPerBench && copy[index+1] == 0) {
                    copy[index + 1] = -1;   // -1 = blocked
                }             

                if (copy[index] == 2) {
                    if (j-1 >= 0 && copy[index-1] == 0) {
                        copy[index-1] = -1;         // -1 = blocked
                        count--; 
                    }

                }
            
            } else if (copy[index] == 0) {
                count++; 
            }

        }
    }

    // print the final result: 
    cout << ((count >= m)? "true": "false") << endl; 

    delete[] seats;
    delete[] copy;  
    return 0; 
}