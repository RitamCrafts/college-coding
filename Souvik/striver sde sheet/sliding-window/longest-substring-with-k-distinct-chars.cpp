#include<iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <string>
#include <unordered_map>
using namespace std;

int kDistinctChr(string &s, int k){
    int low = 0;
    int high = 0;
    int distinctCount = 0;
    int maxLength = INT_MIN;
    int length;
    unordered_map<char,int>freq;

    while(high<s.size()){
        if(freq[s[high]] == 0){
            distinctCount++;
        }
        freq[s[high]]++;

        while(distinctCount>k){
            if(freq[s[low]] == 1) distinctCount--;
            freq[s[low]]--;
            low++;
        }
        
        length = high-low+1;
        maxLength = max(maxLength,length);
        high++;
    }

    return maxLength;
}
int main(){
    string s= "aababbcaacc";
    int k = 2;
    cout<<"Result: "<<kDistinctChr(s,k)<<endl;
    return 0;
}