#include <iostream>
#include <vector>
#include <unordered_map>
#include <climits>
#include <algorithm>
using namespace std;

// brute force approach - TC = O(n cube)
int longestSubArrayWithSumKBruteForce(vector<int>&nums, int k){
    vector<vector<int>>allArrays;
    for(int i = 0; i<nums.size(); i++){
        for(int j = i; j<nums.size(); j++){
            int sum = 0;
            vector<int>arr;
            for(int m = i; m<j; m++){
                sum+=nums[m];
                arr.push_back(nums[m]);
            }
            if(sum == k){
                allArrays.push_back(arr);
            }
        }
    }

    int maxLength = INT_MIN;
    for(vector<int>i:allArrays){
        maxLength = max((int)i.size(),maxLength);
    }

    return maxLength;
    
}

// better approach - TC = O(n square)
int longestSubArrayWithSumKBetter(vector<int>&nums,int k){
    vector<vector<int>>allArrays;
    int maxLength  = INT_MIN;
    
    for(int i = 0; i<nums.size(); i++){
        int sum = 0;
        vector<int>arr;
        for(int j = i+1; j<nums.size(); j++){
            sum+=nums[j];
            arr.push_back(nums[j]);
            if(sum == k){
                allArrays.push_back(arr);
            }
        }

    }

    for(vector<int>i:allArrays){
        maxLength = max((int)i.size(),maxLength);
    }

    return maxLength;
}

// best approach
int longestSubArrayWithSumKOptimal(vector<int>&nums,int k){
    int prefixSum = 0;
    int maxLength = 0;
    
    unordered_map<int,int> preSumMap = {{0, -1}};

    for(int i = 0; i<nums.size(); i++){
        prefixSum+=nums[i];
        int target = prefixSum-k;
        if(preSumMap.find(target) != preSumMap.end()){
            int j = preSumMap[target];
            int length = i-j;
            maxLength = max(maxLength,length);
        }
        preSumMap.insert({prefixSum,i});
    }

    return maxLength;
}


int main(){
    vector<int>nums = {10,5,2,7,1,9};
    int k = 15;

    cout<<"Result: "<<longestSubArrayWithSumKOptimal(nums,k)<<endl;
    
    return 0;
}