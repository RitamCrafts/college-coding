#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <string>
#include <unordered_map>
using namespace std;



int longestnonRepeatingSubString(string &s){
    int low = 0;
    int high = 0;
    int maxLength = INT_MIN;
    int length;
    unordered_map<char,int>freq;

    

    while(high<s.size()){
        freq[s[high]]++;
        while(freq[s[high]] > 1){
            freq[s[low]]--;
            low++;
        }

        length = high-low+1;
        high++;

        maxLength = max(maxLength,length);
    }

    if(maxLength == INT_MIN) return 0;
    return maxLength;
}

int main(){
    string s = "abcddabac";
    cout<<"Longest Substring Length: "<<longestnonRepeatingSubString(s)<<endl;
    return 0;
}