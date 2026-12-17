#pragma once
#include "../Assignment 7/src/lns.hpp"
#include <map>

namespace hea {
using RNG = std::mt19937;
using Pool = std::map<Cost,Tour>;
constexpr int capacity = 20;

inline bool admit(Pool& pool, Cost score, Tour child) {
    if (pool.size()==capacity && score>=pool.rbegin()->first) return false;
    if (!pool.emplace(score,std::move(child)).second) return false;
    if (pool.size()>capacity) pool.erase(std::prev(pool.end()));
    return true;
}

inline Tour cross(const Problem& p,const Tour& a,const Tour& b,
                  bool random_fill,Basis basis,RNG& rng) {
    const int m=a.size();
    Tour index(p.size(),-1);
    for(int i=0;i<m;++i) index[b[i]]=i;
    if(!random_fill) {
        a7::Destroyed partial{};
        for(int u:a) if(index[u]>=0) partial.survivors.push_back(u);
        if(partial.survivors.empty())
            partial.survivors.push_back(a[std::uniform_int_distribution<int>(0,m-1)(rng)]);
        return a7::repair(p,partial,basis,rng);
    }
    auto shared = [&](int i){
        int x=index[a[i]], y=index[a[(i+1)%m]];
        int d=std::abs(x-y);
        return x>=0 && y>=0 && (d==1 || d==m-1);
    };
    // Cut at a nonshared edge so a block crossing index zero stays intact.
    int cut=0;
    while(cut<m && shared(cut)) ++cut;
    if(cut==m) return a;
    std::vector<Tour> blocks;
    std::vector<bool> used(p.size());
    int count=0;
    for(int k=1;k<=m;++k){
        int i=(cut+k)%m, u=a[i];
        if(index[u]<0) continue;
        if(!shared((i+m-1)%m)) blocks.emplace_back();
        blocks.back().push_back(u);
        used[u]=true;
        ++count;
    }
    Tour free;
    for(int u=0;u<p.size();++u) if(!used[u]) free.push_back(u);
    std::shuffle(free.begin(),free.end(),rng);
    for(int i=0;i<m-count;++i) blocks.push_back({free[i]});
    std::shuffle(blocks.begin(),blocks.end(),rng);
    Tour child;
    for(auto& path:blocks){
        if(std::bernoulli_distribution(.5)(rng)) std::reverse(path.begin(),path.end());
        child.insert(child.end(),path.begin(),path.end());
    }
    return child;
}
}
