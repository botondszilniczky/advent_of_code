#include <algorithm>
#include <fstream>
#include <iostream>
#include <list>
#include <map>

static const std::map<char, int> waypoints = {
    {'r', 0},
    {'o', 1},
    {'y', 2},
    {'g', 3},
    {'b', 4},
    {'v', 5}};

char get_next_waypoint(char current)
{
    switch (current)
    {
    case 'r':
        return 'v';
        break;
    case 'o':
        return 'r';
        break;
    case 'y':
        return 'o';
        break;
    case 'g':
        return 'y';
        break;
    case 'b':
        return 'g';
        break;
    case 'v':
        return 'b';
        break;

    default:
        break;
    }
    return current;
}

void sol1(std::list<char> &data)
{
    int distance = 0;
    char pos = 'r';

    for (char &instruction : data)
    {
        int trawel_distance = waypoints.at(instruction) - waypoints.at(pos) +
                              (waypoints.at(instruction) < waypoints.at(pos) ? 6 : 0);
        distance += trawel_distance != 0 ? trawel_distance : 6;

        pos = instruction;
    }

    std::cout << "Solution 1: " << distance << std::endl;
}

void sol2(std::list<char> &data)
{
    int distance = 0;
    char pos = 'r';
    std::list<char> sorted_data;

    do
    {
        for (int i = 0; i < std::count(data.begin(), data.end(), pos); ++i)
        {
            sorted_data.push_back(pos);
        }
        pos = get_next_waypoint(pos);
    } while (pos != 'r');

    for (char &instruction : sorted_data)
    {
        int trawel_distance = waypoints.at(instruction) - waypoints.at(pos) +
                              (waypoints.at(instruction) < waypoints.at(pos) ? 6 : 0);
        distance += trawel_distance != 0 ? trawel_distance : 6;

        pos = instruction;
    }

    std::cout << "Solution 2: " << distance << std::endl;
}

int main(int argc, char *argv[])
{
    std::string input = argc > 1 ? argv[1] : "input.txt";

    std::ifstream file(input);
    if (!file)
    {
        std::cerr << "Error opening file: " << input << std::endl;
        return 1;
    }

    std::list<char> data;

    for (char c; file >> c;)
    {
        data.push_back(c);
    }

    sol1(data);
    sol2(data);

    return 0;
}