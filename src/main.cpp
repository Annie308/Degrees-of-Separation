#include <iostream>
#include "data.h"

#include <iostream>
#include <string>

using namespace std;

int main(){
    string start_name, goal_name;
    int start_id, goal_id;
    cout <<"Loading files... be patient."<<endl;

    loadPeopleFile();
    loadStarsFile();
    loadMoviesFile();

    cout <<"Welcome to 6 Degrees of Seperation!\n";

    do{ 
        cout <<"Enter the first name: ";
        getline(cin, start_name);
        start_id = fetchPeopleId(start_name);
    } 
    while (start_id == -1);

    do {
        cout <<"Enter the second name: ";
        getline(cin, goal_name);
        goal_id= fetchPeopleId(goal_name);
    }
    while (goal_id == -1);

    run(start_id, goal_id);
    return 0;
}