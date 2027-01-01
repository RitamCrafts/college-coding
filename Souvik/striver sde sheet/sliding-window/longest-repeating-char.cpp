#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <unordered_map>
#include <climits>
using namespace std;

int charReplacement(string &s, int k){
    int low = 0;
    int high = 0;
    int maxLength = INT_MIN;
    int length;
    int maxFreq = INT_MIN;
    unordered_map<char,int>freq;

    while(high<s.size()){
        freq[s[high]]++;
        maxFreq = max(maxFreq,freq[s[high]]);
        length = high-low+1;
        int replacement = length-maxFreq;
        while(replacement > k){
            freq[s[low]]--;
            low++;
            length = high-low+1;
            replacement = length-maxFreq;
        }
        maxLength = max(length,maxLength);

        high++;
    }

    return maxLength;
}

int main(){
    string s = "BAABAABBBAAA";
    int k = 2;
    cout<<"Result: "<<charReplacement(s,k)<<endl;
    return 0;
}