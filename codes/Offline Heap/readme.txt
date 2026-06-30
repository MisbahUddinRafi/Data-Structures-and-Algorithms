1. numbers vectors: 
    = store only one integer
    = stores the input numbers from the numbers.txt file
    =

2. priority queue pq: 
    = stores only one integer
    = the input numbers from numbers vector are inserted into the pq
    = the time required to insert the numbers into pq is calculated and printed 






Output format:
    1. cout << "Inserting " << pq.size() << " numbers in priority queue takes "<< float(clock() - time_of_insertion_in_pq) / CLOCKS_PER_SEC << " seconds\n";
    2. cout << "Inserting " << h.size() << " numbers in my heap takes "<< float(clock() - time_of_insertion_in_my_heap) / CLOCKS_PER_SEC << " seconds\n";
    3. top of the priority queue pq
    4. top of the heap 
    5. cout << "Deleting " << numbers.size() << " numbers from priority queue takes "<< float(clock() - time_of_deletion_in_pq) / CLOCKS_PER_SEC << " seconds\n";
    6. cout << "Deleting " << numbers.size() << " numbers from my heap takes "<< float(clock() - time_of_deletion_in_my_heap) / CLOCKS_PER_SEC << " seconds\n";

