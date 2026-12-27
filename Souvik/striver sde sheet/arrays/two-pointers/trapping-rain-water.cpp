#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <climits>
using namespace std;

int trap(vector<int>&height){
    int totalWater = 0;
    for(int i = 0; i<height.size(); i++){
        int leftMax = height[i];
        int rightMax = height[i];

        for(int j = 0; j<i; j++){
            leftMax = max(height[j],leftMax);
        }

        for(int j = i; j<height.size(); j++){
            rightMax = max(height[j],rightMax);
        }

        int water = max(0,min(leftMax,rightMax)-height[i]);
        totalWater+=water;
    }

    return totalWater;
}

// optimal approach

vector<int>getPrefixMaxArr(vector<int>&height){
    vector<int>prefixMaxArr;
    int leftMax = INT_MIN;
    for(int i = 0; i<height.size(); i++){
        leftMax = max(leftMax,height[i]);
        prefixMaxArr.push_back(leftMax);
    }

    return prefixMaxArr;
}

vector<int>getSuffixMaxArr(vector<int>&height){
    vector<int>suffixMaxArr;
    int rightMax = INT_MIN;
    for(int i = height.size()-1; i>=0; i--){
        rightMax = max(rightMax,height[i]);
        suffixMaxArr.push_back(rightMax);
    }

    reverse(suffixMaxArr.begin(),suffixMaxArr.end());
    return suffixMaxArr;
}

int trapOptimal(vector<int>&height){
    vector<int>suffixArr = getSuffixMaxArr(height);
    vector<int>prefixArr = getPrefixMaxArr(height);
    int totalWater = 0;

    for(int i = 0;i<height.size(); i++){
        int water = max(0,min(suffixArr[i],prefixArr[i])-height[i]);
        totalWater+=water;
    }

    return totalWater;
}

// optimise with O(1) space

int trapSpaceOptimal(vector<int>&height){
    int low = 0;
    int high = height.size()-1;

    int leftMax = INT_MIN;
    int rightMax = INT_MIN;
    int totalWater = 0;


    while(low<high){
        leftMax = max(leftMax,height[low]);
        rightMax = max(rightMax,height[high]);

        if(leftMax <= rightMax){
            int water = max(0,min(leftMax,rightMax)-height[low]);
            totalWater+=water;
            low++;
        }else{
            int water = max(0,min(leftMax,rightMax)-height[high]);
            totalWater+=water;
            high--;
        }
    }

    return totalWater;
}

int main(){
    vector<int>heights = {4, 2, 0, 3, 2, 5};
    int result = trapSpaceOptimal(heights);
    cout << "Height size: " << heights.size() << endl;
    cout << "Prefix size: " << getPrefixMaxArr(heights).size() << endl;
    cout << "Suffix size: " << getSuffixMaxArr(heights).size() << endl;
    cout<<"Water: "<< result <<endl;
    return 0;
}