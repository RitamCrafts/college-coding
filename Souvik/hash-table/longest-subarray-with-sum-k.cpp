#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <unordered_map>
using namespace std;

// brute force approch

int longestSubArray(vector<int>&nums,int k){
    int maxLength = INT_MIN;
    for(int i = 0; i<nums.size(); i++){
        int sum = nums[i];
        for(int j = i+1; j<nums.size(); j++){
            sum+=nums[j];
            if(sum == k){
                int length = j-i+1;
                maxLength = max(maxLength,length);
            }
        }
    }

    return maxLength;
}

int longestSubArrBetter(vector<int>&nums,int k){
    int maxLength = INT_MIN;
    int prefixSum = 0;
    unordered_map<int,int>mp;
    mp.insert({0,-1});

    for(int i = 0; i<nums.size(); i++){
        int currentNum = nums[i];
        prefixSum+=currentNum;
        if(mp.find(prefixSum) == mp.end()){
            mp.insert({prefixSum,i});
        }
        auto it = mp.find(prefixSum-k);
        if(it!=mp.end()){
            int currentIndex = i;
            int length = currentIndex-it->second;
            maxLength = max(maxLength,length);
        }
    }


    return maxLength;
}

int main(){
    vector<int>nums = {10,5,2,7,1,9};
    int k = 15;

    int result = longestSubArrBetter(nums,k);
    cout<<result<<endl;
    return 0;
}