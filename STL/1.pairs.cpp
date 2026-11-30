//cpp STL divided into 3 parts : algo, containers,funcions, iterators
// 1. Pairs : part of utility library
#include<iostream>
#include<utility>
using namespace std;
void explainPairs(){
    pair<int,int>p={1,2};
    cout<<p.first<<" "<<p.second;
    pair<int,pair<int,int>>q ={1,{2,3}};
    cout<<q.first<<" "<<q.second.first<<" "<<q.second.second;
    pair<int,int>arr[]={{1,2},{3,4},{5,6}};
    cout<<arr[1].second;
}
int main() {
 explainPairs();
    return 0;
}
