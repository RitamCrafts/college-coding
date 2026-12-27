#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <climits>

using namespace std;

// brute-force approach TC = O(n square)
long long int countInversions(vector<int>&nums){
    if(nums.size() == 0) return 0;
    int count = 0;  
    for(int i = 0; i<nums.size(); i++){
        for(int j = i+1; j<nums.size(); j++){
            if(i<j && nums[i]>nums[j]){
                count++;
            }
        }
    }

    return count;
    
}

// optimal approach - Divide And Conquer

long long int countInversionOptimal(vector<int>&nums){
    if(nums.size() <= 1) return 0;
    vector<int>leftArr;
    vector<int>rightArr;
    int low = 0;
    int high = nums.size()-1;

    int mid = low + (high - low) / 2;

    for(int i = 0;i<=mid; i++){
        leftArr.push_back(nums[i]);
    }

    for(int i = mid+1; i<=high; i++){
        rightArr.push_back(nums[i]);
    }

    long long count = 0;

    count+=countInversionOptimal(leftArr);
    count+=countInversionOptimal(rightArr);


    int i = 0;
    int j = 0;
    int k = 0;

    while(i<leftArr.size() && j<rightArr.size()){
        if(leftArr[i]<=rightArr[j]){
            nums[k] = leftArr[i];
            i++;
            k++;
        }else if(leftArr[i]>=rightArr[j]){
            count+=leftArr.size()-i;
            nums[k] = rightArr[j];
            j++;
            k++;
        }
    }

    while(i<leftArr.size()){
        nums[k] = leftArr[i];
        i++;
        k++;
    }
    while(j<rightArr.size()){
        nums[k] = rightArr[j];
        j++;
        k++;
    }

    return count;
}
int main(){
    vector<int>nums = {2,3,7,1,3,5};
    int result = countInversions(nums);
    cout<<"Result: "<<result<<endl;
    return 0;
}