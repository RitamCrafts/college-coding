#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>
using namespace std;

// brute force approach
void sortZeroOne(vector<int>&nums){
    if(nums.size() == 0) return;
    vector<int>zeroArr;
    vector<int>oneArr;
    vector<int>twoArr;

    vector<int>copiedArr;
    for(int i:nums){
        copiedArr.push_back(i);
    }

    nums.clear();
    for(int i:copiedArr){
        if(i == 0){
            zeroArr.push_back(i);
        }else if(i == 1){
            oneArr.push_back(i);
        }else{
            twoArr.push_back(i);
        }
    }

    for(int i:zeroArr){
        nums.push_back(i);
    }

    for(int i:oneArr){
        nums.push_back(i);
    }

    for(int i:twoArr){
        nums.push_back(i);
    }
}

// with sorting-tc O(nlogn)

void sortZeroOneSort(vector<int>&nums){
    sort(nums.begin(),nums.end());
}

// with two pointer approach optimal with 2 pass

void sortZeroOneTwoPointer(vector<int>&nums){
    if(nums.size() == 0) return;


    int low = 0;
    int high = nums.size()-1;


    while(low<=high){
        if(nums[low] == 0){
            low++;
        }else if(nums[high] != 0){
            high--;
        }else{
            swap(nums[low],nums[high]);
            low++;
            high--;
        }
    }

    int mid = low;
    int newHigh = nums.size()-1;

    while(mid<=newHigh){
        if(nums[mid] == 1){
            mid++;
        }else if(nums[newHigh] == 2){
            newHigh--;
        }else{
            swap(nums[mid],nums[newHigh]);
            mid++;
            newHigh--;
        }
    }

}


// dutch national flag algorithm

void sortZeroOneDNF(vector<int>&nums){
    int low = 0;
    int mid = 0;
    int high = nums.size()-1;

    if(nums.size() == 0) return;

    while(mid<=high){
        if(nums[mid] == 0){
            swap(nums[low],nums[mid]);
            low++;
            mid++;
        }else if(nums[mid] == 1){
            mid++;
        }else if(nums[mid] == 2){
            swap(nums[mid],nums[high]);
            high--;
        }
    }
}



int main(){
    vector<int>nums = {1,0,2,1,0};
    sortZeroOneDNF(nums);
    for(int i:nums){
        cout<<i<<" ";    
    }
    cout<<endl;


    return 0;
}