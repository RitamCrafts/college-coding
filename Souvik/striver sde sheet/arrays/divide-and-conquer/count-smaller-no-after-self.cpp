#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

// brute force
vector<int>countSmaller(vector<int>&nums){
    vector<int>smaller;
    for(int i = 0; i<nums.size(); i++){
        int count = 0;
        for(int j = i+1; j<nums.size(); j++){
            if(nums[j]<nums[i]){
                count++;
            }
        }
        smaller.push_back(count);
    }

    return smaller;
}

// better approach
void mergeSort(vector<pair<int,int>>& indexArray, vector<int>& ans) {
    if(indexArray.size() <= 1) return;

    int low = 0;
    int high = indexArray.size() - 1;
    int mid = low + (high - low) / 2;

    vector<pair<int,int>> leftPairArr;
    vector<pair<int,int>> rightPairArr;

    for(int i = 0; i <= mid; i++){
        leftPairArr.push_back(indexArray[i]);
    }

    for(int i = mid + 1; i <= high; i++){
        rightPairArr.push_back(indexArray[i]);
    }

    // Recursively sort both halves
    mergeSort(leftPairArr, ans);
    mergeSort(rightPairArr, ans);

    int i = 0;
    int j = 0;
    int k = 0;

    while(i < leftPairArr.size() && j < rightPairArr.size()){

        if(leftPairArr[i].second > rightPairArr[j].second){

            // Count smaller elements
            ans[leftPairArr[i].first] += rightPairArr.size() - j;

            // Merge in descending order
            indexArray[k++] = leftPairArr[i++];

        }else{
            indexArray[k++] = rightPairArr[j++];
        }
    }

    while(i < leftPairArr.size()){
        indexArray[k++] = leftPairArr[i++];
    }

    while(j < rightPairArr.size()){
        indexArray[k++] = rightPairArr[j++];
    }
}


vector<int> countSmallerBetter(vector<int>& nums){

    vector<pair<int,int>> indexArray;
    vector<int> ans(nums.size(), 0);

    for(int i = 0; i < nums.size(); i++){
        indexArray.push_back({i, nums[i]});
    }

    mergeSort(indexArray, ans);

    return ans;
}

int main(){
    vector<int>nums = {5,2,6,1};
    vector<int>result = countSmallerBetter(nums);
    for(int i:result){
        cout<<i<<" ";
    }
    cout<<endl;
    return 0;
}