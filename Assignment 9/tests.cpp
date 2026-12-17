#include "hea.hpp"
#include <cassert>
#include <set>
using namespace hea;
int main(){
    Pool pool;
    for(int i=1;i<=20;i++) assert(admit(pool,i,{i}));
    assert(!admit(pool,3,{99}) && !admit(pool,21,{21}));
    assert(admit(pool,0,{0}) && pool.size()==20 && pool.rbegin()->first==19);
    RNG rng(5);
    auto p=make_problem(read_nodes("../Assignment 1/data/TSPA.csv"));
    auto edge=[](const Tour& t,int u,int v){
        int d=std::abs(std::find(t.begin(),t.end(),u)-std::find(t.begin(),t.end(),v));
        return d==1 || d==99;
    };
    Tour a(100),b(100);
    std::iota(a.begin(),a.end(),0);
    for(int r=0;r<100;++r){
        b=random_solution(p,rng);
        if(r==0) b=a;
        if(r==1) std::iota(b.begin(),b.end(),100);
        if(r==2){ b=a; b[50]=160; std::reverse(b.begin(),b.end()); }
        for(bool random:{true,false}){
            Tour c=cross(p,a,b,random,r%2?Basis::GreedyCycle:Basis::NearestAllPositions,rng);
            assert(c.size()==100 && std::set<int>(c.begin(),c.end()).size()==100);
            Tour common;
            for(int u:a) if(std::find(b.begin(),b.end(),u)!=b.end()){
                common.push_back(u);
                assert(std::find(c.begin(),c.end(),u)!=c.end());
                int v=(u+1)%100;
                if(random && edge(b,u,v) && std::find(b.begin(),b.end(),v)!=b.end())
                    assert(edge(c,u,v));
            }
            if(!random && !common.empty()){
                auto pos=std::find(c.begin(),c.end(),common.front());
                std::rotate(c.begin(),pos,c.end());
                auto it=c.begin();
                for(int u:common){it=std::find(it,c.end(),u);assert(it!=c.end());}
            }
        }
    }
}
