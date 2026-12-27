#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <climits>
using namespace std;

vector<vector<int>>fourSum(vector<int>&nums,int target){
    sort(nums.begin(),nums.end());
    if(nums.size() == 0) return {};
    vector<vector<int>>allArr;
    for(int i = 0; i<nums.size(); i++){
        int firstTarget = target-nums[i];
        for(int j = i+1; j<nums.size(); j++){
            int newTarget = firstTarget-nums[j];

            vector<int>arr;
            int low = j+1;
            int high = nums.size()-1;
            while(low<high){
                if(nums[low]+nums[high] < newTarget){
                    low++;
                }else if(nums[low]+nums[high] > newTarget){
                    high--;
                }else{
                    arr.push_back(nums[i]);
                    arr.push_back(nums[j]);
                    arr.push_back(nums[low]);
                    arr.push_back(nums[high]);
                    sort(arr.begin(),arr.end());
                    allArr.push_back(arr);

                    low++;
                    high--;
                }
            }
        }

    }

    return allArr;
}

int main(){
    vector<int>nums = {7, -7, 1, 2, 14, 3};
    int target = 9;

    vector<vector<int>>result = fourSum(nums,target);
    for(vector<int>i:result){
        for(int j:i){
            cout<<j<<" ";
        }

        cout<<endl;
    }
    return 0;
}