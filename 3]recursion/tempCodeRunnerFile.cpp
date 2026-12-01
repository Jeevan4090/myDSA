#include<iostream>
using namespace std;
int sum(int n){
    if(n==0)return 0;
    int sm=sum(n-1)+n;
    return sm;
}
int main(){
    int n;
    cin>>n;
    int cnt=sum(n);
    return 0;
}