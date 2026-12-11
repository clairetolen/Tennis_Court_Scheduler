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
    int currMatch;
    int availableTime; ///Time court becomes avalaible 
};


void mergesort(vector <Match>& matches, int l, int r);
void merge(vector<Match>& matches, int l, int m, int r);

void FIFO( queue<Match> staging, vector<Court> &courts, vector<Match> &results);
void RoundRobin( queue<Match> matches, vector<Court> &courts, vector<Match> &results);


int nextCourt(vector <Court>& courts);
int calculatePerformance(vector<Match>& results, vector<Court>& courts);



int main(){
    
    ///   SAMPLE DATA /////
    vector<Match> matches = {{3, 87, "Mens",0 }, {8, 95, "Mens",0 }, {2, 99, "Mens", 0},  {1, 90, "Womens", 0}, {4, 100, "Womens", 0}, {9, 87, "Youth",0 },{5, 60, "Youth", 0}, {6, 90, "Womens", 0},{7, 88, "Mens",0 },{10, 70, "Youth",0 }};
    vector<Court> courts = {{1, "Womens", -1, 0},{2, "Mens", -1, 0},{3, "Youth", -1, 0},};
    int totalTime = 0; 

    for (int i = 0; i < matches.size(); i++){
        cout << matches[i].id << " " ;
    }
    cout << "\nSORTED: " ;

    mergesort(matches, 0, matches.size()-1);

    for (int i = 0; i < matches.size(); i++){
        cout<< matches[i].id << " " ;
    }

    // preserve original courts
    vector<Court> ogCourts = courts;
    


    /////   ADD ORDERED MATCHES TO QUEUE
    queue<Match> staging; 
    for (int i = 0; i < matches.size(); i++){
        staging.push(matches[i]);
    }

    //// FIFO ////

    vector<Match> FIFO_Results; ///results vector
    FIFO(staging, courts, FIFO_Results);
    
    cout << " \n\n //////////// FIFO RESULTS: //////////// \n";

    for (int i = 0; i < courts.size(); i++){
        cout << "COURT "<< courts[i].id << " | LAST MATCH: " << courts[i].currMatch << " | Finish Time: " << courts[i].availableTime << endl;
    }
    




    calculatePerformance(FIFO_Results, courts);




    ///ROUND ROBIN
    //restor original values
    courts = ogCourts;
    cout << "\n //////////// ROUND ROBIN RESULTS: //////////// \n";

}

void FIFO( queue<Match> staging, vector<Court> &courts, vector<Match> &results){
 //// EMPTY QUEUE ONTO AVALIABLE COURTS /////
    while (!staging.empty()){
        //TODO:
        /*
        find court with earliest available time -- FUNCTION: nextCourt()
        put match into court

        start time = avaliable time
        wait time = start time
        finish time = start time + duration

        NEW avaliable time = finish time
         remove match from queue (pop)
        */

       int next = nextCourt(courts);
       Match current = staging.front();

        //asssing match to court
        courts[next].currMatch = current.id;

        current.waitTime = courts[next].availableTime;
        results.push_back(current);

        courts[next].availableTime += current.duration;

        staging.pop();



    }


}
 ////////////////////////// ROUND ROBIN ////////////////////////////////////
void RoundRobin(queue<Match> matches, vector<Court> &courts, vector<Match> &results){
   
    queue<Match> womens; // (ladies first)
    queue<Match> mens;
    queue<Match> youth;

    for (int i = 0; i < matches.size(); i++){
        if (matches[i].division == "Womens"){
            womens.push_(matches[i])
        }else if (matches[i].division == "Mens"){
            mens.push_(matches[i])
        }else if (matches[i].division == "Youth"){
            youth.push_(matches[i])
        }
    }
    // 1 = womens, 2 = mens, 3 = youth
    int turn = 1;

    while (!womens.empty() || !mens.empty() || !youth.empty()){
        if (turn == 1 && !womens.empty()){
            // dequeue
            turn++;
        }else if (turn == 2 && !mens.empty()){
            turn ++;
        }else if (turn == 3 && !youth.empty()){


            turn = 1;
        }

    }


}





    ////////////////////////// HELPER FUNCTIONS ////////////////////////////////////
        
int calculatePerformance(vector<Match>& results, vector<Court>& courts){
    int totalWait = 0;
    int maxWait = 0;
    int totalTime = 0;
    int totalDuration = 0;


    //find wait times
    for (int i = 0; i < results.size(); i ++){
        totalWait += results[i].waitTime;
        if (results[i].waitTime > maxWait){
            maxWait = results[i].waitTime;
        }
        totalDuration += results[i].duration;
        
    }

    /// torunament competion time

    for (int i = 0; i < courts.size(); i++){
        if (courts[i].availableTime> totalTime){
            totalTime = courts[i].availableTime;
        }
    }
    double avgWait = (double)totalWait/results.size();
    double courtUtil = (double)totalDuration/ (courts.size() * totalTime) *100;

    cout << "\nAVERAGE WAIT TIME: " << avgWait << " mins";
    cout << "\nMAX WAIT TIME: " << maxWait << " mins";
    cout << "\nTOTAL TOURNAMENT DURATION: " << totalTime << " mins";
    cout << "\nCOURT UTILIZATION: " << courtUtil << endl;

    return 0;
}





int nextCourt(vector<Court>&courts){
        int next = 0;
        for (int i = 1; i< courts.size(); i++){
            if (courts[next].availableTime > courts[i].availableTime){
                next = i;
            }
         }
    
        /* TRACING
        
        1 2 0 3

        next = 0, i = 1
        if courts(0) > 2
        false

        next = 0  i = 2
        if courts (0) > 0 
        true (1 > 0)
        next = i = 2

        next = 2 , i = 3
        if courts (2) > 3 
        false (0 < 3)

        */
        return next;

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


