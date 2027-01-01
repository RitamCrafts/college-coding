#include <iostream>
#include <vector>
using namespace std;

// brute force frequency counting
int countFreq(vector<int>&nums,int target){
    int count = 0;
    for(int i:nums){
        if(i == target){
            count++;
        }
    }

    return count;
}

// hashing->prestore something and fetching
void hashCompute(int n,int hashArr[],int hashSize){
    int arr[n];
    for(int i = 0; i<n; i++){
        cout<<"Enter Number "<<i+1<<": ";
        cin>>arr[i];
    }

    //  precomputing
    for(int i = 0; i<hashSize; i++){
        hashArr[i] = 0;
    }

    for(int i = 0; i<n; i++){
        if(arr[i] >= 0 && arr[i] < hashSize){
            hashArr[arr[i]]++;
        }
    }

    // taking no of queries
    int q;
    cout<<"Enter no of queries: ";
    cin>>q;
    int number;
    while(q--){
        cout<<"Enter Number: ";
        cin>>number;
        // fetching
        if(number >= 0 && number<hashSize){
            cout<<hashArr[number]<<" ";
        }else{
            cout<<0<<" ";
        }
    }

    cout<<endl;
    
}

int main(){
    // vector<int>nums = {1,2,2,3,2};
    // int target = 2;
    // cout<<"Frequency of target: "<<countFreq(nums,target)<<endl;

    int hashSize;
    cout<<"Enter Hash Array Size: ";
    cin>>hashSize;
    int hashArr[hashSize];

    hashCompute(5,hashArr,hashSize);


    return 0;
}