#include <iostream>
#include <algorithm>
#include <unordered_set>
#include <vector>
#include <climits>
using namespace std;

int longestConsecutive(vector<int>& nums) {
    unordered_set<int>st;
    for(int num:nums){
        st.insert(num);
    }


    int maxLength = INT_MIN;
    for(int num:nums){
        if(st.find(num-1) == st.end()){
            int current = num;
            int length = 1;

            while (st.find(current+1) != st.end())
            {
                current++;
                length++;
            }
            
            maxLength = max(maxLength,length);
        }
        
    }


    return maxLength;
   
}

int main(){
    vector<int>nums = {100,4,200,1,3,2};
    int result = longestConsecutive(nums);
    cout<<"Count: "<<result<<endl;
    return 0;
}