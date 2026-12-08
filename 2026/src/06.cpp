#include <climits>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <optional>
#include <queue>
#include <regex>
#include <set>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <vector>

void sol1(std::unordered_map<int, std::unordered_set<int>> graph)
{

    // size_t size = graph.size();

    while (graph.size() > 1)
    {
        std::vector<int> to_remove;
        for (auto node : graph)
        {
            if (node.second.size() < 4)
            {
                to_remove.push_back(node.first);
            }
        }

        for (int node : to_remove)
        {
            for (int neighbour : graph[node])
            {
                graph[neighbour].erase(node);
            }

            graph.erase(node);
        }

        // size = graph.size();
    }

    for (auto node : graph)
    {
        std::cout << "Solution1: " << node.first << std::endl;
    }
}

std::unordered_map<int, int> bfsAll(int start, std::unordered_map<int, std::unordered_set<int>> &graph)
{
    std::queue<int> queue;
    std::unordered_map<int, int> distance;

    queue.push(start);
    distance[start] = 0;

    while (!queue.empty())
    {
        int current = queue.front();
        queue.pop();

        for (int neighbour : graph.at(current))
        {
            if (distance.find(neighbour) == distance.end())
            {
                distance[neighbour] = distance[current] + 1;
                queue.push(neighbour);
            }
        }
    }

    return distance;
}

struct Point
{
    int x;
    int y;
};

int manhattenDistance(Point A, Point B)
{
    return abs(A.x - B.x) + abs(A.y - B.y);
}

std::vector<Point> findPoint(Point A, Point B, Point C,
                             int rA, int rB, int rC)
{
    std::vector<Point> results;
    for (int x = A.x - rA; x <= A.x + rA; ++x)
    {
        for (int y = A.y - rA; y <= A.y + rA; ++y)
        {
            Point D{x, y};

            if (manhattenDistance(A, D) == rA && manhattenDistance(B, D) == rB && manhattenDistance(C, D) == rC)
            {
                results.push_back(D);
            }
        }
    }

    return results;
}

void sol2(std::unordered_map<int, std::unordered_set<int>> &graph)
{
    // find the 4 corners
    std::vector<int> corners;

    for (const auto &[node, neighbours] : graph)
    {
        if (neighbours.size() == 2)
        {
            corners.push_back(node);
        }
    }

    if (corners.size() != 4)
    {
        std::cout << "Invalid number of corners!\n";
        return;
    }

    // find 2 adjacent corners
    int cornerA = -1;
    int cornerB = -1;
    int L = INT_MAX;

    for (int i = 0; i < 4; ++i)
    {
        auto distance = bfsAll(corners[i], graph);

        for (int j = i + 1; j < 4; ++j)
        {
            int d = distance.at(corners[j]);

            if (d < L)
            {
                L = d;
                cornerA = corners[i];
                cornerB = corners[j];
            }
        }
    }

    // calculate distance from both corners
    auto distA = bfsAll(cornerA, graph);
    auto distB = bfsAll(cornerB, graph);

    // calculate temperary coordinates for every node
    std::unordered_map<int, Point> coordinates;

    for (const auto &[node, neighbours] : graph)
    {
        int a = distA.at(node);
        int b = distB.at(node);

        int x = (L + a - b) / 2;
        int y = (a + b - L) / 2;

        coordinates[node] = {x, y};
    }

    // find the transformation matching the three anchors
    Point anchors[] = {
        {47, 30},
        {29, 59},
        {56, 35}};

    Point p1 = coordinates.at(1);
    Point p2 = coordinates.at(2);
    Point p3 = coordinates.at(3);

    Point target = coordinates.at(2026);

    for (int swap = 0; swap < 2; ++swap)
    {
        for (int sx : {-1, 1})
        {
            for (int sy : {-1, 1})
            {
                auto transform = [&](Point p) -> Point
                {
                    int u = swap ? p.y : p.x;
                    int v = swap ? p.x : p.y;

                    return {sx * u, sy * v};
                };

                Point t1 = transform(p1);
                Point t2 = transform(p2);
                Point t3 = transform(p3);

                int tx = anchors[0].x - t1.x;
                int ty = anchors[0].y - t1.y;

                if (t2.x + tx == anchors[1].x &&
                    t2.y + ty == anchors[1].y &&
                    t3.x + tx == anchors[2].x &&
                    t3.y + ty == anchors[2].y)
                {
                    Point result = transform(target);

                    result.x += tx;
                    result.y += ty;

                    std::cout << "Solution2: " << result.x << "," << result.y << std::endl;

                    return;
                }
            }
        }
    }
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

    std::unordered_map<int, std::unordered_set<int>> graph;

    for (std::string line; std::getline(file, line);)
    {
        std::stringstream ss(line);

        int node;
        char separator;

        ss >> node >> separator;

        std::string neighbour;

        while (std::getline(ss, neighbour, ','))
        {
            int neighbour_id = std::stoi(neighbour);

            graph[node].insert(neighbour_id);
            graph[neighbour_id].insert(node);
        }
    }

    sol1(graph);
    sol2(graph);

    return 0;
}