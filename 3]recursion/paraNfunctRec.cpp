// 1. PARAMETERIZED: Accumulates 'ans' on the way DOWN
// 2. FUNCTIONAL: Multiplies return values on the way UP 
#include<iostream>
using namespace std;
// int sum(int n){
//     if(n==0)return 0;
//     int sm=sum(n-1)+n;
//     return sm;
// }
// int main(){
//     int n;
//     cin>>n;
//     int cnt=sum(n);
//     return 0;
// }
// int fact(int n){
//     if(n<=1)return 1;
//     int ans=fact(n-1)*n;
//     return ans;
// }
// int main(){
//     int n;cin>>n;
//     int ans=fact(n);
//     return ans;
// }
// void fact(int& i,int& n){
//     if(i==0)i=1;
//     while(i<=n){
//         i*=fact(i-1,n);
//         i++;
//     }
//     cout<<i<<endl;
// }
// int main(){
//     int i=0;
//     int n;cin>>n;
//     fact(i,n);
//     return 0;
// }