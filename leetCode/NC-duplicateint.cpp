#include <iostream>      // Needed for printing (cout)
#include <vector> // arrays not built in so import
#include <unordered_set> // import hashset 


class Solution {
public: // specify who can access code        std:: <-- standared "lastname of a function"
    // type name(info)
    bool hasDuplicate(std::vector<int>& nums) { // we are telling nums is a list -- vector<int>& nums
        std::unordered_set<int> h; // sepcify type for hash set---  std::unordered_set
        for(int i :nums){             
            if(h.count(i)){
                return true;
            }
           h.insert(i);
        }
        
        return false;
    }
};

// --- THIS IS THE PART YOU ADD TO RUN IT ---
int main() {
    Solution sol; 
    std::vector<int> testData = {1, 2, 3, 1}; // Our test case
    
    if (sol.hasDuplicate(testData)) {
        std::cout << "Duplicate found!" << std::endl;
    } else {
        std::cout << "No duplicates." << std::endl;
    }
    
    return 0;
}

// g++ -o app NC-duplicateint.cpp  p <--compile
//.\app.exe < RUN IT