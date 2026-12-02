#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
// For std::sort, std::max, std::min, std::reverse
#include <climits>
#include <cmath>
// For std::abs, std::pow
using namespace std; 


//// MATCH STRUCTURE//// 

struct Match{
    int id;
    int duration; // duration represented in minutes
    string division;
    int waitTime; //amount of time competitor waits before match begins
};


//// COURT STRUCTURE ////
struct Court{
    int id;
    string division; // for eligibility based assignment 
    bool isActive;
    int availaleTime; ///Time court becomes avalaible 
};

int main(){
    
    ///   SAMPLE DATA /////
    vector<Match> matches = {{1, 90, "Womens", 0}, {2, 99, "Mens", 0}, {3, 87, "Mens",0 }, {4, 100, "Womens", 0}, {5, 60, "Youth", 0}, {6, 90, "Womens", 0},{7, 88, "Mens",0 },{8, 95, "Mens",0 },{9, 87, "Youth",0 },{10, 70, "Youth",0 }};
    vector<Court> courts = {{1, "Womens", false, 0},{2, "Mens", false, 0},{3, "Youth", false, 0},};






}