#include <iostream>
#include <string>
using namespace std;

int main(){
    cout<<"Hello Souvik"<<endl;

    string s;
    cout<<"Enter String: ";
    cin>>s;

    int hash[26];
    // pre computing
    for(int i = 0; i<26; i++){
        hash[i] = 0;
    }

    for(int i = 0; i<s.size(); i++){
        hash[s[i]-'a']++;
    }

    int queries;
    cout<<"Enter No of Queries: ";
    cin>>queries;
    while(queries--){
        char c;
        cout<<"Enter Character: ";
        cin>>c;


        cout<<hash[c-'a']<<endl;
    }
    return 0;
}