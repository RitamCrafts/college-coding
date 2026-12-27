#include <iostream>
#include <unordered_map>
#include <vector>
#include <algorithm>
using namespace std;

void mergeSort(vector<int>&nums){
    if(nums.size()<=1) return;
    int low = 0;
    int high = nums.size()-1;
    int mid = low+(high-low)/2;

    vector<int>leftArr;
    vector<int>rightArr;
    for(int i = 0; i<=mid; i++){
        leftArr.push_back(nums[i]);
    }

    for(int i = mid+1; i<nums.size(); i++){
        rightArr.push_back(nums[i]);
    }

    int i = 0;
    int j = 0;
    int k = 0;
    mergeSort(leftArr);
    mergeSort(rightArr);
    while(i<leftArr.size() && j<rightArr.size()){
        if(leftArr[i]<=rightArr[j]){
            nums[k] = leftArr[i];
            i++;
            k++;
        }else{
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

//     cout<<"Left Arr: "<<endl;
//     for(int i:leftArr){
//         cout<<i<<" ";
//     }
//     cout<<endl;
//     cout<<"Right Arr: "<<endl;
//     for(int i:rightArr){
//         cout<<i<<" ";
//     }
//     cout<<endl;
}

int main(){
    vector<int>nums = {5,3,2,4,1};
    mergeSort(nums);
    for(int i:nums){
        cout<<i<<" ";
    }

    cout<<endl;
    return 0;
}