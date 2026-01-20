#include <string>
#include <unordered_map>
#include <iostream>

class Solution {
public:
    bool isAnagram(std::string s, std::string t) {
        // 1. If lengths aren't equal, they can't be anagrams
        if (s.length() != t.length()) {
            return false;
        }

        // 2. Declare hash maps (Key: char, Value: int)
        std::unordered_map<char, int> hm1;
        std::unordered_map<char, int> hm2;

        // 3. Loop through and count
        for (int i = 0; i < s.length(); i++) {
            // C++ magic: if s[i] isn't in the map, it creates it as 0 
            // and then ++ makes it 1. No getOrDefault needed!
            hm1[s[i]]++; 
            hm2[t[i]]++;
        }

        // 4. In C++, == compares the actual contents of the maps
        return hm1 == hm2;
    }
};


int main() {
    Solution sol;
    std::string s = "anagram";
    std::string t = "nagaram";
    
    if (sol.isAnagram(s, t)) {
        std::cout << "True" << std::endl;
    } else {
        std::cout << "False" << std::endl;
    }
    return 0;
}