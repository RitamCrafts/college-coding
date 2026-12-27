#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <climits>
using namespace std;
// brute force approach
int maxSubArray(vector<int>&nums){
    int maxSum = INT_MIN;
    vector<int>subArr;
    for(int i = 0; i<nums.size(); i++){
        for(int j = i+1; j<nums.size(); j++){
            int sum = 0;
            for(int k = i; k<j; k++){
                sum+=nums[k];
            }
            if(sum>maxSum){
                maxSum = sum;
            }
        }

    }

    return maxSum;
}

// kadane's algorithm

int maxSubArrayKadane(vector<int>&nums){
    int currentSum = 0;
    int maxSum = INT_MIN;
    for(int i = 0; i<nums.size(); i++){
        currentSum+=nums[i];
        maxSum = max(currentSum,maxSum);
        if(currentSum<0){
            currentSum = 0;
        }
        
    }

    return maxSum;
}

int main(){
    vector<int>nums = {2,3,5,-2,7,-4};
    cout<<"Max Sum: "<<maxSubArrayKadane(nums)<<endl;
    return 0;
}