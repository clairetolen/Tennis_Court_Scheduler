#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <climits>
#include <cmath>
#include <stdio.h>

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
void Eligibility(queue<Match> staging, vector<Court> &courts, vector<Match> &results);
void RoundRobin( queue<Match> matches, vector<Court> &courts, vector<Match> &results);


int nextCourt(vector <Court>& courts);
int nextEligibleCourt(vector <Court> &courts, string division);
int calculatePerformance(vector<Match>& results, vector<Court>& courts);



int main(int argc, char* argv[]){
	if(argc != 2){
		cout << "Argument error" << endl;
		return 1;
	}
    	
	FILE* file = fopen(argv[1], "r");
	if(file == NULL){
		cout << "Error opening file" << endl;
		return 1;
	}


    ///   SAMPLE DATA /////
    vector<Match> matches;
    vector<Court> courts;

    int numMatches;
    int numCourts;

    //Read file info
    fscanf(file," %d %d", &numMatches, &numCourts);

    //Read match info
    for(int i = 0; i < numMatches; i++){
	    Match current;
	    char division[20];

	    fscanf(file, "%d %d %10s", &current.id, &current.duration, division);
	    current.division = division;
	    current.waitTime = 0;

	    matches.push_back(current);
    }

    //Read court info
    for(int i = 0; i < numCourts; i++){
	    Court current;
	    char division[20];

	    fscanf(file, "%d %19s", &current.id, division);
	    current.division = division;
	    current.currMatch = -1;
	    current.availableTime = 0;

	    courts.push_back(current);
    }

    fclose(file);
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

    vector<Match> RoundRobin_Results;
    RoundRobin(staging, courts, RoundRobin_Results);

    cout << "\n //////////// ROUND ROBIN RESULTS: //////////// \n";

    for(int i = 0; i < courts.size(); i++){
	    cout << "COURT " << courts[i].id << " | LAST MATCH: " << courts[i].currMatch << " | Finish Time: " << courts[i].availableTime << endl;
    }
    calculatePerformance(RoundRobin_Results, courts);


    //ELIGIBILITY BASED////
    vector<Match> Eligibility_Results;
    Eligibility(staging, courts, Eligibility_Results);

    cout << "\n //////////// ELIGIBILITY-BASED RESULTS ////////// \n";

    for(int i = 0; i < courts.size(); i++){
	    cout << "COURT " << courts[i].id << " | LAST MATCH: " << courts[i].currMatch << " | Finish Time: " << courts[i].availableTime << endl;
    }

    calculatePerformance(Eligibility_Results, courts);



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

    while(!matches.empty()){
	    Match current = matches.front();

	    if(current.division == "Womens"){
		    womens.push(current);
	    }else if(current.division == "Mens"){
		    mens.push(current);
	    }else if(current.division == "Youth"){
		    youth.push(current);
	    }

	    matches.pop();
    }

    // 1 = womens, 2 = mens, 3 = youth
    int turn = 1;

    while (!womens.empty() || !mens.empty() || !youth.empty()){
	    Match current;

	    if (turn == 1 && !womens.empty()){
		    current = womens.front();
		    womens.pop();
	    }else if (turn == 2 && !mens.empty()){
		    current = mens.front();
		    mens.pop();
	    }else if (turn == 3 && !youth.empty()){
		    current = youth.front();
		    youth.pop();
	    }else{
		    turn++;

		    if(turn > 3){
			    turn = 1;
		    }
		    continue;
	    }

	    //Court Assignments:
	    int next = nextCourt(courts);

	    courts[next].currMatch = current.id;
	    current.waitTime = courts[next].availableTime;
	    results.push_back(current);
	    courts[next].availableTime += current.duration;

	    turn++;
	    if(turn > 3){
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


int nextEligibleCourt(vector<Court> &courts, string division){

	int next = -1; //Represents that no elgibile court is found yet

	for(int i = 0; i < courts.size(); i++){
		//Check if the court and the division match
		if(courts[i].division == division){
			if(next == -1 || courts[i].availableTime < courts[next].availableTime){
				next = i;
			}
		}
	}

	return next;
}


void Eligibility(queue<Match> staging, vector<Court> &courts, vector<Match> &results){
	while(!staging.empty()){
		//get the next match
		Match current = staging.front();

		//then find the earliest availible eligible court
		int next = nextEligibleCourt(courts, current.division);

		//Check if no eligible court exists
		if(next == -1){
			cout << "No eligibile court for match" << current.id << endl;
			staging.pop();
			continue;
		}


		//Assign the match to a court
		courts[next].currMatch = current.id;
		//Next calculate the match waiting time
		current.waitTime = courts[next].availableTime;
		//Store the scheduled match
		results.push_back(current);
		//Update the court availability
		courts[next].availableTime += current.duration;

		staging.pop();
	}
}

	



