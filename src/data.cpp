#include <iostream>
#include <sstream>
#include <fstream>
#include <vector>
#include <stack>
#include <set>
#include <utility>
#include <functional>
#include <queue>

#include "data.h"
#include "loadFiles.h"

using namespace std;

struct Node {
    int value;
    int cost;
    string type;
    Node* parent;
    Node* next;
};

struct NodeCmp{
    bool operator()(Node* a, Node* b){
        return a->cost > b->cost;
    }
};

Node* createNode(int value){
    Node* newNode = new Node();
    newNode->value = value;
    newNode->next = nullptr;
    newNode->parent = nullptr;
    newNode->cost = 0;
    newNode ->type = "people";
    return newNode;
}

priority_queue<Node*, vector<Node*>, NodeCmp> stars_id;

set<pair<int, int>> alr_found;

int fetchPeopleId(string name){
    if (people_to_id.find(name) != people_to_id.end()) return people_to_id[name];
    return -1;
}

string fetchPeopleName(int id){
    if (id_to_people.find(id) != id_to_people.end()) return id_to_people[id];
    return "Error: cannot find person.";
}

string fetchMovieName(int id){
    if (id_to_movies.find(id) != id_to_movies.end()) return id_to_movies[id];
    return "Error: cannot fetch movie data.";
}

bool found = false;

void fetchData(Node* id, int goal_id){
    if (id->type == "people"){
        for (int &mov_id: people_to_movies[id->value]){       //gets all the movies that the person acted in
            if (id->value == goal_id){
                found = true;
                return;
            }
            if (alr_found.find({id->value, mov_id}) == alr_found.end()){
                id->next = createNode(mov_id);
                id->next->cost = id->cost +1;
                id->next ->parent = id;
                id->next->type = "movies";
                stars_id.push(id->next);
                alr_found.insert({id->value, mov_id});
            }
        }
    }
    else if (id->type == "movies"){
        for (int &actor_id: movies_to_people[id->value]){       //gets all the people who acted in that movie
            if (alr_found.find({actor_id, id->value}) == alr_found.end()){
            id->next = createNode(actor_id);
            id->next->cost = id->cost +1;
            id->next ->parent = id;
            id->next ->type = "people";

            stars_id.push(id->next);
            alr_found.insert({actor_id, id->value});
            }
        }
    }      
}

void run(int start_id, int goal_id){
    cout <<start_id<<" "<<goal_id<<endl;

    Node* root = createNode(start_id);
    
    stars_id.push(root);
   
    vector<pair<int, string>> path;
    Node* n = nullptr;

    while (!stars_id.empty()){
        Node* s = stars_id.top();
        stars_id.pop();
        fetchData(s, goal_id);
        if (found) {
            n = s;
            break;
        }
    }

    while (n != nullptr){
        path.push_back({n->value, n->type});
        n = n->parent;   
    }
    reverse(path.begin(), path.end());

    int degrees=0;

    for (int i=0; i<path.size(); i++){
        if (path[i].second=="movies" && i > 0 && i<path.size()-1){
            string person1 = fetchPeopleName(path[i-1].first);
            string person2 = fetchPeopleName(path[i+1].first);
            string movie_name = fetchMovieName(path[i].first);
            cout <<person1<<" and "<<person2<<" acted in "<<movie_name<<endl;
            degrees++;
        }
    }
    cout <<degrees<<" degrees of seperation.";
}

