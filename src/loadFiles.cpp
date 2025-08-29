#include <iostream>
#include <sstream>
#include <fstream>
#include <vector>
#include <stack>
#include <set>
#include <utility>
#include <functional>
#include <queue>

#include "loadFiles.h"

using namespace std;

string people_file = "C:\\Users\\annie\\Documents\\CppProjects\\DegreeSeperation\\data\\large\\people.csv";
string movies_file = "C:\\Users\\annie\\Documents\\CppProjects\\DegreeSeperation\\data\\large\\movies.csv";
string stars_file = "C:\\Users\\annie\\Documents\\CppProjects\\DegreeSeperation\\data\\large\\stars.csv";

unordered_map<int, vector<int>> people_to_movies;
unordered_map<int, vector<int>> movies_to_people;
unordered_map<string, int> people_to_id;
unordered_map<int, string> id_to_people;
unordered_map<int, string> id_to_movies;

void loadStarsFile(){
    cout <<"loading stars file..."<<endl;
    ifstream infile(stars_file);
    if (!infile.is_open()){
        cerr << "File did not open!"; 
        return;
    }
    string line, actor_id, mov_id;

    getline(infile, line);      //remove header;

    while (getline(infile, line)){
        std::stringstream ss(line); 

        getline(ss, actor_id, ',');
        getline(ss, mov_id, ',');

        int a = stoi(actor_id);
        int m = stoi(mov_id);

        people_to_movies[a].push_back(m);
        movies_to_people[m].push_back(a);
    }
}

void loadPeopleFile(){
    cout <<"loading people file..."<<endl;
    ifstream infile(people_file);
    if (!infile.is_open()){
        cerr << "File did not open!"; 
        return;
    }
    string line, id, name, year;

    getline(infile, line);      //remove header;

    while (getline(infile, line)){
        std::stringstream ss(line); 

        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, year, ',');

        if (!name.empty()&& name.front() == '"') name.erase(0,1);
        if (!name.empty()&& name.back() =='"') name.pop_back();

        int i = stoi(id);

        people_to_id[name] = i;
        id_to_people[i] = name;
    }
}

void loadMoviesFile(){
    cout <<"loading movies file..."<<endl;
    ifstream infile(movies_file);
    if (!infile.is_open()){
        cerr << "File did not open!"; 
        return;
    }
    string line, mov_id, title, year;

    getline(infile, line);      //remove header;

    while (getline(infile, line)){
        std::stringstream ss(line); 

        getline(ss, mov_id, ',');
        getline(ss, title, ',');
        getline(ss, year, ',');

        if (!title.empty()&& title.front() == '"') title.erase(0,1);
        if (!title.empty()&& title.back() =='"') title.pop_back();
        
        int i = stoi(mov_id);

        id_to_movies[i] = title;
    }
}
