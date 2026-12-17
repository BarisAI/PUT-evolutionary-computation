#include "hea.hpp"
#include <iostream>
#include <iomanip>
using namespace hea;

int main(int argc,char** argv){
    if(argc!=5) throw std::invalid_argument("instance method trial milliseconds");
    std::string name=argv[1];
    int method=std::stoi(argv[2]), trial=std::stoi(argv[3]);
    double ms=std::stod(argv[4]);
    if((name!="TSPA" && name!="TSPB") || method<1 || method>3 ||
        trial<0 || trial>=20 || !(ms>0 && std::isfinite(ms))) throw std::invalid_argument("arguments");
    auto p=make_problem(read_nodes("../Assignment 1/data/"+name+".csv"));
    Basis basis=name=="TSPA"?Basis::GreedyCycle:Basis::NearestAllPositions;
    unsigned seed=902000+(name=="TSPB"?100:0)+trial;
    RNG rng(seed);
    Pool pool;
    int init=0, iterations=0, accepted=0, duplicates=0;
    auto improve=[&](Tour t){
        return local_search(p,std::move(t),LocalStrategy::Steepest,IntraMove::TwoOpt,rng).tour;
    };
    auto start=a7::Clock::now();
    while(pool.size()<capacity){
        if(++init>10000) throw std::runtime_error("insufficient diversity");
        Tour t=improve(random_solution(p,rng));
        Cost score=evaluate(p,t);
        admit(pool,score,std::move(t));
    }
    Cost initial=pool.begin()->first;
    while(a7::elapsed(start)<ms){
        int i=std::uniform_int_distribution<int>(0,capacity-1)(rng);
        int j=std::uniform_int_distribution<int>(0,capacity-2)(rng);
        if(j>=i) ++j;
        Tour t=cross(p,std::next(pool.begin(),i)->second,std::next(pool.begin(),j)->second,
                     method==1,basis,rng);
        if(method!=3) t=improve(std::move(t));
        Cost score=evaluate(p,t);
        duplicates+=pool.count(score);
        accepted+=admit(pool,score,std::move(t));
        ++iterations;
    }
    double elapsed=a7::elapsed(start);
    std::cout<<std::setprecision(12)<<name<<','<<method<<','<<trial<<','<<seed<<','<<ms<<','
             <<elapsed<<','<<init<<','<<initial<<','<<iterations<<','<<accepted<<','
             <<duplicates<<','<<pool.begin()->first<<',';
    for(int u:pool.begin()->second) std::cout<<u<<' ';
    std::cout<<'\n';
}
