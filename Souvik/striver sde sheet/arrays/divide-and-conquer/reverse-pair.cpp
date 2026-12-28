#include <iostream>
#include <algorithm>
#include <vector>
#include <climits>
using namespace std;

// brute force approach
int reversePairs(vector<int>&nums){
    int count = 0;
    for(int i = 0; i<nums.size(); i++){
        for(int j = i+1; j<nums.size(); j++){
            if(nums[i]>2*nums[j]){
                count++;
            }
        }
    }

    return count;
}

// optimal approach

void mergeSort(vector<int>&nums){
    if(nums.size() <= 1) return;
    vector<int>leftArr;
    vector<int>rightArr;

    int low = 0;
    int high = nums.size()-1;
    int mid = low+(high-low)/2;


    for(int i = 0; i<=mid; i++){
        leftArr.push_back(nums[i]);
    }

    for(int i = mid+1; i<nums.size(); i++){
        rightArr.push_back(nums[i]);
    }

    mergeSort(leftArr);
    mergeSort(rightArr);


    int i = 0;
    int j = 0;
    int k = 0;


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
}

int reversePairOptimal(vector<int>&nums){
    if(nums.size()<=1) return 0;
    int count = 0;
    vector<int>leftArr;
    vector<int>rightArr;

    int low = 0;
    int high = nums.size()-1;
    int mid = low+(high-low)/2;

    for(int i = 0; i<=mid; i++){
        leftArr.push_back(nums[i]);
    }

    for(int i = mid+1; i<nums.size(); i++){
        rightArr.push_back(nums[i]);
    }

    count+=reversePairOptimal(leftArr);
    count+=reversePairOptimal(rightArr);


    int i = 0;
    int j = 0;
    int k = 0;

    while(i<leftArr.size() && j<rightArr.size()){
        if(leftArr[i] > 2LL*rightArr[j]){
            j++;
        }else{
            count+=j;
            i++;
        }
    }

    while(i < leftArr.size()){
        count += j;
        i++;
    }

    i = 0;
    j = 0;
    k = 0;

    while(i<leftArr.size() && j<rightArr.size()){
        if(leftArr[i]<rightArr[j]){
            nums[k++] = leftArr[i++];
        }else{
            nums[k++] = rightArr[j++];
        }
    }

    while(i<leftArr.size()){
        nums[k++] = leftArr[i++];
    }

    while(j<rightArr.size()){
        nums[k++] = rightArr[j++];
    }

    return count;

}

int main(){
    vector<int>nums = {6,4,1,2,7};

    cout<<"Reverse pairs: "<<reversePairOptimal(nums)<<endl;
    
    return 0;
}