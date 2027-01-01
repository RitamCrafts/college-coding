#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>
using namespace std;

// with two-pointer approach

vector<vector<int>>twoSumPointer(vector<int>nums,int target){
    if(nums.size() == 0) return {};
    // sort(nums.begin(),nums.end());
    int low = 0;
    int high = nums.size()-1;

    vector<vector<int>>results;

    while(low<high){
        vector<int>result;
        if(nums[low]+nums[high]<target){
            low++;
        }else if(nums[low]+nums[high]>target){
            high--;
        }else{
            result.push_back(low);
            result.push_back(high);
            low++;
            high--;
            results.push_back(result);
        }
    }

    return results;
}


// with hashmap approach
vector<int>twoSumHashMap(vector<int>&nums,int target){
    if(nums.size() == 0) return {};
    unordered_map<int,int>myMap;
    vector<int>result;
    for(int i = 0; i<nums.size(); i++){
        int complement = target-nums[i];
        if(myMap.find(complement) != myMap.end()){
            result.push_back(i);
            result.push_back(myMap[complement]);
            break;
        }
        myMap.insert({nums[i],i});
    }

    sort(result.begin(),result.end());
    return result;
}

int main(){
    vector<int>nums = {3,2,4};
    int target = 6;
    vector<int>result = twoSumHashMap(nums,target);
    for(int i:result){
        cout<<i<<" ";
    }
    cout<<endl;
    return 0;
}