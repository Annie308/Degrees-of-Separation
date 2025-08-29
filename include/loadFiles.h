#include <iostream>
#include <vector>
#include <utility>
#include <functional>
#include <string>

#pragma once

extern std::unordered_map<int, std::vector<int>> people_to_movies;
extern std::unordered_map<int, std::vector<int>> movies_to_people;
extern std::unordered_map<std::string, int> people_to_id;
extern std::unordered_map<int, std::string> id_to_people;
extern std::unordered_map<int, std::string> id_to_movies;

void loadPeopleFile();
void loadStarsFile();
void loadMoviesFile();