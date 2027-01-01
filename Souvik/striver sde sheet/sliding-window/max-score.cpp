#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <climits>
using namespace std;

int maxScore(vector<int>&nums,int k){
    int low = 0 ;
    int high = nums.size()-1;
    int maxSum = INT_MIN;
    int sum = 0;

    for(int i = 0; i<k; i++){
        sum+=nums[i];
    }

    maxSum = sum;
    low = k-1;
    high = nums.size()-1;

    while(low>=0){
        sum-=nums[low];
        sum+=nums[high];
        high--;
        low--;
        maxSum = max(maxSum,sum);
    }

    return maxSum;
}
int main(){
    vector<int>nums = {1,2,3,4,5,6};
    int k = 3;
    cout<<"Maxium Sum: "<<maxScore(nums,k)<<endl;
    return 0;
}