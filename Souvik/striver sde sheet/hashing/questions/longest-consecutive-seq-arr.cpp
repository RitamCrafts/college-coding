#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <climits>
#include <unordered_set>
using namespace std;

// brute force approach
int longestConsecutive(vector<int>&nums){
    sort(nums.begin(),nums.end());
    int maxCount = INT_MIN;
    int count= 0;
    for(int i = 0; i<nums.size()-1; i++){
        if(nums[i] == nums[i+1]-1){
            count++;
            maxCount = max(count,maxCount);
        }
    }

    return maxCount;
}

// hashset based approach - i will try it later



int main(){
    vector<int>nums = {1,0,1,2};
    // cout<<"Answer through brute force approach: "<<endl;
    // cout<<longestConsecutive(nums)<<endl;

    // int result = latgestSequenceHashSet(nums);
    // cout<<"Result: "<<result<<endl;

    return 0;
}