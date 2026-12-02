#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <climits>
#include <cmath>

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


void mergesort(vector <Match>& matches, int l, int r);
void merge(vector<Match>& matches, int l, int m, int r);


int main(){
    
    ///   SAMPLE DATA /////
    vector<Match> matches = {{3, 87, "Mens",0 }, {8, 95, "Mens",0 }, {2, 99, "Mens", 0},  {1, 90, "Womens", 0}, {4, 100, "Womens", 0}, {9, 87, "Youth",0 },{5, 60, "Youth", 0}, {6, 90, "Womens", 0},{7, 88, "Mens",0 },{10, 70, "Youth",0 }};
    vector<Court> courts = {{1, "Womens", false, 0},{2, "Mens", false, 0},{3, "Youth", false, 0},};

    for (int i = 0; i < matches.size(); i++){
        cout << matches[i].id << " " ;
    }
    cout << "\n SORTED: " ;

    mergesort(matches, 0, matches.size()-1);

    for (int i = 0; i < matches.size(); i++){
        cout<< matches[i].id << " " ;
    }

    /////   ADD ORDERED MATCHES TO QUEUE
    queue<Match> staging; 
    for (int i = 0; i < matches.size(); i++){
        staging.push(matches[i]);
    }



    //// EMPTY QUEUE ONTO AVALIABLE COURTS /////
    while (!staging.empty()){
        //TODO:



    }

}


//// sort matches by ID 
void merge(vector<Match>& matches, int l, int m, int r){

    vector<Match> temp;
    int i = l; ///pointer to left half 
    int j = m +1;   /// p to right half

    while (i <= m && j <= r){
       
            if (matches[i].id < matches[j].id){
                temp.push_back(matches[i]);
                i++;
            }else{
                temp.push_back(matches[j]);
                j++;
            }
        
    }

    while(i <= m ){
        temp.push_back(matches[i]);
        i++;
    }
     while(j <= r ){
        temp.push_back(matches[j]);
        j++;
    }


    ///copy temp back
    for (long unsigned int x = 0; x <temp.size(); x++){
        matches[l + x] = temp[x];
    }



}

void mergesort(vector <Match>& matches, int l, int r){

    if (l < r){
        int mid = l + (r - l)/2;
        mergesort(matches,l, mid);
        mergesort(matches, mid +1, r);

        merge(matches, l, mid, r );
    }
    
}


