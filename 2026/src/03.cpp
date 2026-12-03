#include <fstream>
#include <iostream>
#include <vector>

void sol1(std::vector<std::vector<char>> &data)
{
    size_t max_size = data.size();
    int count = 0;

    for (size_t size = 1; size <= max_size; ++size)
    {
        for (size_t y = 0; y < data.size() - size; ++y)
        {
            // std::cout << data[y].size() << " " << size << std::endl;
            for (size_t x = 0; x < data[y].size() - size; ++x)
            {
                if (data[y][x] == '#' && data[y][x + size] == '#' && data[y + size][x] == '#' && data[y + size][x + size] == '#')
                {
                    ++count;
                }
            }
        }
    }

    std::cout << "Solution 1: " << count << std::endl;
}

void sol2(std::vector<std::vector<char>> &data)
{
    size_t count = 0;

    for (size_t y = 0; y < data.size(); ++y)
    {
        for (size_t x = 0; x < data[y].size(); ++x)
        {
            if (data[y][x] == '#')
            {
                for (size_t wy = y; wy < data.size(); ++wy)
                {
                    for (size_t wx = x + 1; wx < data[wy].size(); ++wx)
                    {
                        if (wx == x && wy == y)
                        {
                            continue;
                        }
                        if (data[wy][wx] == '#')
                        {
                            std::pair<size_t, size_t> A = {x, y};
                            std::pair<size_t, size_t> B = {wx, wy};

                            std::pair<size_t, size_t> v = {wx - x, wy - y};

                            std::pair<size_t, size_t> C = {B.first - v.second, B.second + v.first};
                            std::pair<size_t, size_t> D = {A.first - v.second, A.second + v.first};

                            if (C.first < data[0].size() && C.second < data.size() && D.first < data[0].size() && D.second < data.size())
                            {
                                if (data[C.second][C.first] == '#' && data[D.second][D.first] == '#')
                                {
                                    ++count;

                                    std::cout << "Found square: A(" << A.first << ", " << A.second << "), B(" << B.first << ", " << B.second << "), C(" << C.first << ", " << C.second << "), D(" << D.first << ", " << D.second << ")" << std::endl;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    std::cout << "Solution 2: " << count << std::endl;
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

    std::vector<std::vector<char>> data;

    for (std::string line; std::getline(file, line);)
    {
        std::vector<char> row;
        for (char c : line)
        {
            row.push_back(c);
        }
        data.push_back(row);
    }

    sol1(data);
    sol2(data);

    return 0;
}