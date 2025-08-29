#pragma once

#include <string>

void run(int start_person_name, int goal_person_name);
int fetchPeopleId(std::string goal);
std::string fetchPeopleName(int id);
void loadPeopleFile();
void loadMoviesFile();
void loadStarsFile();