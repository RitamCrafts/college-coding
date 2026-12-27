#include <iostream>
#include <vector>
#include <climits>
#include <unordered_map>
#include <algorithm>

using namespace std;

void removeDuplicates(vector<vector<int>>&arr){
    cout<<"Removing "<<endl;
    if(arr.empty()) return;

    vector<vector<int>>eliminateDuplicateArr;
    sort(arr.begin(), arr.end());

    for(int i = 0; i < arr.size() - 1; i++){
        if(arr[i] != arr[i+1]){
            eliminateDuplicateArr.push_back(arr[i]);
        }
    }

    eliminateDuplicateArr.push_back(arr.back());

    arr = eliminateDuplicateArr;
}

vector<vector<int>>threeSum(vector<int>&nums){
    sort(nums.begin(),nums.end());
    vector<vector<int>>subArrays;
    for(int i = 0; i<nums.size(); i++){
        int low = i+1;
        int high = nums.size()-1;
        
        int target = -nums[i];
        
        while(low<high){
            vector<int>subArr;
            if(nums[low]+nums[high] < target){
                low++;
            }else if(nums[low]+nums[high] > target){
                high--;
            }else{
                subArr.push_back(nums[i]);
                subArr.push_back(nums[low]);
                subArr.push_back(nums[high]);
                subArrays.push_back(subArr);
                low++;
                high--;
            }
        }
    }

    removeDuplicates(subArrays);

    return subArrays;
}

int main(){
    vector<int>nums = {2, -1, -1, 3, -1};
    vector<vector<int>>result = threeSum(nums);

    for(vector<int>i:result){
        for(int j:i){
            cout<<j<<" ";
        }
        cout<<endl;
    }
    return 0;
}