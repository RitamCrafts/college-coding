#include <iostream>
#include <vector>
#include <unordered_map>
#include <climits>
#include <algorithm>
using namespace std;

// using extra space and time O(nlogn)
void merge(vector<int>&nums1, int m, vector<int>&nums2, int n){
    vector<int>filterFirstArray;
    for(int i = 0; i<m; i++){
        filterFirstArray.push_back(nums1[i]);
    }

    for(int i = 0; i<nums2.size(); i++){
        filterFirstArray.push_back(nums2[i]);
    }

    nums1.clear();
    for(int i:filterFirstArray){
        nums1.push_back(i);
    }

    sort(nums1.begin(),nums1.end());
}

// follow up solution with tc O(m+n) and without using extra space
void mergeOptimal(vector<int>&nums1, int m, vector<int>&nums2, int n){
    int i = m-1;
    int j = n-1;
    int k = m+n-1;

    while(i>=0 && j>=0){
        if(nums1[i]>nums2[j]){
            nums1[k] = nums1[i];
            i--;
            k--;
        }else{
            nums1[k] = nums2[j];
            j--;
            k--;
        }
    }


    while(j>=0){
        nums1[k] = nums2[j];
        j--;
        k--;
    }
    
}
    

int main(){
    vector<int>nums1 = {-5, -2, 4, 5, 0, 0, 0};
    vector<int>nums2 = {-3,1,8};

    mergeOptimal(nums1,4,nums2,3);
    for(int i:nums1){
        cout<<i<<" ";
    }

    cout<<endl;
    return 0;
}