#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;
// brute force approach

int subArraySum(vector<int>&nums,int k){
    int count = 0;
    for(int i = 0; i<nums.size(); i++){
        int sum = 0;
        for(int j = i; j<nums.size(); j++){
            sum+=nums[j];

            if(sum == k){
                count++;
            }
        }
    }

    return count;
}

// optimal approach
int subArraysSumOptimal(vector<int>&nums,int k){
    unordered_map<int,int>prefixCount = {{0,1}};
    int count = 0;
    int prefixSum = 0;
    for(int i = 0; i<nums.size(); i++){
        prefixSum+=nums[i];
        int complement = prefixSum-k;

        if(prefixCount.find(complement) != prefixCount.end()){
            
        }
    }

}

int main(){
    vector<int>nums = {1, 1,1};
    int target = 2;
    cout<<"Brute force: "<<endl;
    int result = subArraySum(nums,target);
    cout<<"Result: "<<result<<endl;


    cout << "Optimal: "<<endl;
    cout<<"Result: "<<subArraysSumOptimal(nums,target)<<endl;

    return 0;
}