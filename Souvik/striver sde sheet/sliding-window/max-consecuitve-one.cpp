#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <unordered_map>
using namespace std;

bool checkZero(int num){
    if(num == 0) return true;

    return false;
}

int longestOnes(vector<int>&nums,int k){
    int low = 0;
    int high = 0;
    int maxLength = INT_MIN;
    int zeroCount = 0;
    int length;

    while(high<nums.size()){
        if(checkZero(nums[high]) == true) zeroCount++;

        if(zeroCount>k){
            if(checkZero(nums[low]) == true) {
                zeroCount--;
            }

            low++;
        }

        length = high-low+1;
        maxLength = max(maxLength,length);
        high++;
    }

    return maxLength;
}

int main(){
    vector<int>nums = {0, 0, 1, 1, 1, 0, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1};
    int k = 3;
    cout<<"Result: "<<longestOnes(nums,k)<<endl;
    return 0;
}