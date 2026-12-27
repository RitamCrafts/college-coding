#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <climits>
using namespace std;

// hash map approach t.c = O(n) and s.c = O(n)
int majorityElement(vector<int>&nums){
    int n = nums.size();
    if(n == 0) return -1;
    int maxFrequency = INT_MIN;
    int most_frequent_element;

    unordered_map<int,int>freq;
    for(int i:nums){
        freq[i]++;
    }

    for(auto it:freq){
        if(it.second>n/2){
            most_frequent_element = it.first;
        }
    }

    return most_frequent_element;
}

// optimal operation->s.c = O(1)

int majorityElementMoore(vector<int>&nums){
    int n = nums.size();
    if(n == 0) return -1;

    int el;
    int cnt = 0;
    for(int i = 0; i<n; i++){
        if(cnt == 0){
            el = nums[i];
            cnt = 1;
        }else if(nums[i] == el){
            cnt++;
        }else{
            cnt--;
        }
    }

    int counter = 0;
    for(int i = 0; i<n; i++){
        if(nums[i] == el){
            counter++;
        }
    }

    if(counter > n/2){
        return el;
    }

    return -1;
}

int main(){
    vector<int>nums = {1,1,1,2,1,2};
    int majorityElementNum = majorityElementMoore(nums);

    cout<<"majority Element: "<<majorityElementNum<<endl;
    return 0;
}