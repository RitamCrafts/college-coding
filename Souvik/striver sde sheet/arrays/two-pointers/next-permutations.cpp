#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>
using namespace std;

// with builtin method
void nextPermutations(vector<int>&nums){
    if(nums.size() == 0) return;
    
    next_permutation(nums.begin(),nums.end());
}

// by mine method

void nextPermutationsMine(vector<int>&nums){
    if(nums.size() == 0) return;
    int breakPointIndex = -1;

    bool descFlag = true;
    for(int i = 0; i<nums.size()-1; i++){
        if(nums[i]<nums[i+1]){
            descFlag = false;
            break;
        }
    }

    if(descFlag == true){
        reverse(nums.begin(),nums.end());
        return;
    }
    for(int i = nums.size()-1; i>0; i--){
        if(nums[i]>nums[i-1]){
            breakPointIndex = i-1;
            break;
        }
    }

    
    for(int i = nums.size()-1; i>0; i--){
        if(nums[i]>nums[breakPointIndex]){
            swap(nums[i],nums[breakPointIndex]);
            break;
        }
    }

    int low = breakPointIndex+1;
    int high = nums.size()-1;
    while(low<high){
        swap(nums[low],nums[high]);
        low++;
        high--;
    }

    
}

int main(){
    vector<int>nums = {3,2,1};
    nextPermutationsMine(nums);
    for(int i:nums){
        cout<<i<<" ";

    }
    cout<<endl;
    return 0;
}