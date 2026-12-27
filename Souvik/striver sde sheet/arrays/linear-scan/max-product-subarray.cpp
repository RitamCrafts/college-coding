#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

// brute force approach
int maxProductSubArray(vector<int>&nums){
    int maxProduct = INT_MIN;

    if(nums.size() == 0) return -1;

    for(int i = 0; i<nums.size(); i++){
        int product = 1;
        for(int j = i; j<nums.size(); j++){
            product *= nums[j];
            maxProduct = max(maxProduct,product);
        }
    }

    return maxProduct;
}

// optimal approach
int maxProductSubArrayOptimal(vector<int>&nums){
    int prefProd = 1;
    int suffProd = 1;

    int maxProd = INT_MIN;

    for(int i = 0; i<nums.size(); i++){
        prefProd*=nums[i];
        suffProd*=nums[nums.size()-i-1];

        maxProd = max(maxProd,max(prefProd,suffProd));
        
    }

    return maxProd;
}
int main(){
    vector<int>nums = {4,5,3,7,1,2};
    cout<<"Max Product: "<<maxProductSubArrayOptimal(nums)<<endl;
    return 0;
}