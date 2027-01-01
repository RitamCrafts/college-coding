#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <climits>

using namespace std;

string minWindows(string &s, string &t){
    int low = 0;
    int high = 0;

    unordered_map<char,int>freq;
    int count = 0;
    int minLength = INT_MIN;
    for(char i:t){
        freq[i]++;
    }

    int length;
    
    while(high<s.size()){
        freq[s[high]]--;
        count+=1;
        while(count == t.size()){

        }
    }
}

int main(){
    return 0;
}