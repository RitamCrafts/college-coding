#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <climits>
using namespace std;


// hash map approach

vector<int>majorityElement(vector<int>&nums){
    int n = nums.size();
    if(n == 0) return {};

    unordered_map<int,int>freq;
    for(int i:nums){
        freq[i]++;
    }

    vector<int>elements;
    for(auto it:freq){
        if(it.second > n/3){
            elements.push_back(it.first);
        }
    }

    return elements;
}

// moore algo

vector<int>majorityElementMoore(vector<int>&nums){
    if(nums.size() == 0) return {};
    int candidate1;
    int candidate2;
    int cnt1 = 0;
    int cnt2 = 0;

    for(int val:nums){
        if(val == candidate1){
            cnt1++;
        }else if(val == candidate2){
            cnt2++;
        }else if(cnt1 == 0){
            candidate1 = val;
            cnt1=1;
        }else if(cnt2 == 0){
            candidate2 = val;
            cnt2 = 1;
        }else{
            cnt1--;
            cnt2--;
        }
    }

    int threshold = nums.size()/3;
    int verified1 = 0;
    int verified2 = 0;

    vector<int>els;

    for(int val:nums){
        if(val == candidate1){
            verified1++;
        }else if(val == candidate2){
            verified2++;
        }
    }

    if(verified1 > threshold){
        els.push_back(candidate1);
    }

    if(verified2 > threshold){
        els.push_back(candidate2);
    }

    return els;
}




int main(){
    vector<int>nums = {1,2,1,1,3,2};
    vector<int>result = majorityElementMoore(nums);
    for(int i:result){
        cout<<i<<" ";
    }

    cout<<endl;
    return 0;
}