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
    int duration;
    string division;
    int waitTime;
};


//// COURT STRUCTURE ////
struct Court{
    int id;
    string division;
    bool isActive;
    int avaliableTime; ///to determine which which court became avalaible first
};

int main(){
    return 0;
}