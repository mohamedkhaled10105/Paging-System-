#include <iostream>
#include <fstream>
using namespace std;

// This function simulates the Aging page replacement algorithm
int simulateAging(int pages[], int totalPages, int frameCount) {

    int frames[50];      
    int counter[50];     
    int refBit[50];      

    // initialize frames and counters
    for (int i = 0; i < frameCount; i++) {
        frames[i] = -1;      
        counter[i] = 0;      
        refBit[i] = 0;       
    }

    int faults = 0; 

    // go through all page references
    for (int i = 0; i < totalPages; i++) {

        int page = pages[i];
        bool found = false;

        // check if page is already in memory
        for (int j = 0; j < frameCount; j++) {
            if (frames[j] == page) {
                refBit[j] = 1;   
                found = true;
                break;
            }
        }

        
        if (!found) {
            faults++;

            int replaceIndex = -1;

            // first check if there is an empty frame
            for (int j = 0; j < frameCount; j++) {
                if (frames[j] == -1) {
                    replaceIndex = j;
                    break;
                }
            }

            // if memory is full, choose the page with smallest counter
            if (replaceIndex == -1) {
                int min = counter[0];
                replaceIndex = 0;

                for (int j = 1; j < frameCount; j++) {
                    if (counter[j] < min) {
                        min = counter[j];
                        replaceIndex = j;
                    }
                }
            }

            // replace page
            frames[replaceIndex] = page;
            counter[replaceIndex] = 0;
            refBit[replaceIndex] = 1;
        }

        // aging step: shift counters and update using reference bit
        for (int j = 0; j < frameCount; j++) {
            counter[j] = counter[j] >> 1;   

            if (refBit[j] == 1)
                counter[j] = counter[j] | 128; 

            refBit[j] = 0;  
        }
    }

    return faults;
}

int main() {

    ifstream file("input.txt"); 

    if (!file) {
        cout << "File not found!" << endl;
        return 0;
    }

    int pages[10000];
    int total = 0;

    // read all numbers from file
    while (file >> pages[total]) {
        total++;
    }

    cout << "Frames\tFaults per 1000 references\n";

    
    for (int f = 1; f <= 10; f++) {

        int faults = simulateAging(pages, total, f);
        double result = (double)faults / total * 1000;

        cout << f << "\t" << result << endl;
    }

    return 0;
}