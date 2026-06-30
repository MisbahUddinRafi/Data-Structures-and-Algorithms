#include <iostream>
using namespace std;

// function to find the maximum among all elements in an array: 
long long int findArrayMax(const long long int* a, int n) {
    long long int max = a[0]; 
    for (int i = 1; i < n; i++) {
        if (a[i] > max) {
            max = a[i]; 
        }
    }

    return max; 
}


// function to calculate the sum of all elements in an array: 
long long int findArraySum (const long long int* a, int n) {
    long long int sum = 0; 

    for (int i = 0; i < n; i++) {
        sum += a[i]; 
    }

    return sum; 
}



// function to check if we can distribute all works to the given number of employees 
// while ensuring that we do not give more than maxLoad amount of work load to each employee:  
bool canDecreaseMaxLoad(const long long int* a, const int n, const int k, const long long int maxLoad) {
    int employeeCount = 1; 
    long long int totalLoadOfThisEmployee = 0; 
    
    for (int i = 0; i < n; i++) {
        if (a[i] > maxLoad) return false;           // we have to increase per employee max load, otherwise this i'th work can't be distributed to any employee
        
        if (totalLoadOfThisEmployee + a[i] <= maxLoad) {
            totalLoadOfThisEmployee += a[i];            // we can give more workload to the current employee
        } else {
            employeeCount++;                            // we can't give more workload to the current employee, so we need a new employee
            totalLoadOfThisEmployee = a[i];             // total load counting for the new employee starts
        }
    }
    
    return (employeeCount <= k); 
}



// function to calculate the minimum possible value of the maximum workload per employee: 
long long int minimizeMaxWorkLoad(long long int*a, int n, int k) {
    long long int maximumPossibleLoad = findArraySum(a, n);        // when k = 1, all works will be done by one employee
    long long int minimumPossibleLoad = findArrayMax(a, n);        // when k = n, each employee will get exactly 1 work

    long long int result = maximumPossibleLoad; 

    // search for the minimum possible maximum load per employee in this range (using binary search): 
    while (minimumPossibleLoad <= maximumPossibleLoad) {
        long long int perEmployeeMaxLoad = (maximumPossibleLoad + minimumPossibleLoad)/2; 
        bool update = canDecreaseMaxLoad(a, n, k, perEmployeeMaxLoad);          // check if an employee is given this amount of work, do we need any extra employee? if yes, then we have to increase the work load per employee, otherwise, we can decrease the work load per employee
        
        if (update) {
            // we can decrease the max load per employee and check again: 
            result = perEmployeeMaxLoad;                        // already got a valid answer, store it
            maximumPossibleLoad = perEmployeeMaxLoad - 1;       // try to decrease the max load per employee and find a better result 
        } else {
            // we have to increase the max load per employee:
            minimumPossibleLoad = perEmployeeMaxLoad + 1; 
        }

    }

    return result; 
}


int main() {
    int n, k;       // n = number of total tasks, k = number of total employees
    cin >> n >> k; 

    if (n < 0) {
        cout << "invalid input" << endl; 
        return 0; 
    }


    // array to store the load of each work: 
    long long int *a = new long long int[n];        
    for (int i = 0; i < n; i++) {
        cin >> a[i]; 
    }

    
    // invalid cases: 
    if (n < k || k <= 0) {
        cout << -1 << endl; 
        return 0; 
    }


    // print the output: 
    cout << minimizeMaxWorkLoad(a, n, k) << endl;

    delete[] a; 
    return 0; 

}