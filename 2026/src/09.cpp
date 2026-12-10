#include <algorithm>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

std::unordered_map<std::int64_t, char> tiles = {
    {10, '|'},
    {20, '-'},
    {12, 'F'},
    {24, '7'},
    {6, 'L'},
    {18, 'J'}};

std::unordered_map<char, std::int64_t> printTimes = {
    {'|', 2},
    {'-', 3},
    {'F', 5},
    {'7', 7},
    {'L', 11},
    {'J', 13}};

std::int64_t calculateTileId(std::int64_t i, std::int64_t j, std::vector<std::vector<char>> &data)
{
    std::pair<std::int64_t, std::int64_t> up = {i - 1, j};
    std::pair<std::int64_t, std::int64_t> right = {i, j + 1};
    std::pair<std::int64_t, std::int64_t> down = {i + 1, j};
    std::pair<std::int64_t, std::int64_t> left = {i, j - 1};

    std::int64_t tileId = 0;

    bool b[] = {false, false, false, false};

    // UP
    if (up.first >= 0 &&
        (data[up.first][up.second] == '|' ||
         data[up.first][up.second] == 'F' ||
         data[up.first][up.second] == '7' ||
         data[up.first][up.second] == '.'))
    {
        tileId += 2;

        b[0] = data[up.first][up.second] != '.';
    }

    // RIGHT
    if (right.second < data[i].size() &&
        (data[right.first][right.second] == '-' ||
         data[right.first][right.second] == '7' ||
         data[right.first][right.second] == 'J' ||
         data[right.first][right.second] == '.'))
    {
        tileId += 4;

        b[1] = data[right.first][right.second] != '.';
    }

    // DOWN
    if (down.first < data.size() &&
        (data[down.first][down.second] == '|' ||
         data[down.first][down.second] == 'L' ||
         data[down.first][down.second] == 'J' ||
         data[down.first][down.second] == '.'))
    {
        tileId += 8;

        b[2] = data[down.first][down.second] != '.';
    }

    // LEFT
    if (left.second >= 0 &&
        (data[left.first][left.second] == '-' ||
         data[left.first][left.second] == 'F' ||
         data[left.first][left.second] == 'L' ||
         data[left.first][left.second] == '.'))
    {
        tileId += 16;

        b[3] = data[left.first][left.second] != '.';
    }

    if (std::count(std::begin(b), std::end(b), true) == 2)
    {
        std::int64_t consistency = 0;
        for (int k = 0; k < 4; ++k)
        {
            if (b[k])
                consistency += (1LL << (k + 1));
        }

        tileId = consistency;
    }

    // std::cout << "Progressing: {" << i << ", " << j << "} -> " << data[i][j] << ": " << tileId << std::endl;

    return tileId;
}

void sol1(std::vector<std::vector<char>> &data)
{
    bool progress = true;
    while (progress)
    {
        progress = false;
        for (std::int64_t i = 0; i < data.size(); ++i)
        {
            for (std::int64_t j = 0; j < data[i].size(); ++j)
            {
                char current = data[i][j];
                if (current == '.')
                {
                    std::int64_t tileId = calculateTileId(i, j, data);

                    // std::cout << "Progressing: {" << i << ", " << j << "} -> " << current << ": " << tileId << std::endl;

                    if (tiles.find(tileId) != tiles.end())
                    {
                        data[i][j] = tiles.at(tileId);
                        progress = true;
                    }
                }
            }
        }
    }

    std::int64_t printTime = 0;

    for (std::int64_t i = 0; i < data.size(); ++i)
    {
        for (std::int64_t j = 0; j < data[i].size(); j++)
        {
            if (printTimes.find(data[i][j]) != printTimes.end())
            {
                std::int64_t positionFactor = 1;
                positionFactor += i;
                positionFactor += (j * 1000);

                printTime += (positionFactor * printTimes.at(data[i][j]));
            }
            // std::cout << data[i][j];
        }
        // std::cout << std::endl;
    }

    std::cout << "Solution1: " << printTime << std::endl;
}

const std::int64_t tileIds[] = {
    10, 20, 12, 24, 6, 18};

const std::int64_t directions[] = {
    2, 4, 8, 16};

const std::int64_t opposite[] = {
    8, 16, 2, 4};

const int dr[] = {-1, 0, 1, 0};
const int dc[] = {0, 1, 0, -1};

constexpr std::uint8_t ALL_TILES = 0b111111;

int getTileIndex(char c)
{
    for (int i = 0; i < 6; ++i)
    {
        if (tiles.at(tileIds[i]) == c)
            return i;
    }

    return -1;
}

int getNeighbor(
    int i,
    int j,
    int d,
    const std::vector<std::vector<char>> &data)
{
    int ni = i + dr[d];
    int nj = j + dc[d];

    if (ni < 0 || ni >= data.size() ||
        nj < 0 || nj >= data[ni].size())
        return -1;

    if (data[ni][nj] == '#')
        return -1;

    return ni * data[0].size() + nj;
}

bool hasConnection(int tileIndex, int direction)
{
    return (tileIds[tileIndex] & directions[direction]) != 0;
}

int countCandidates(std::uint8_t candidates)
{
    return __builtin_popcount(candidates);
}

std::int64_t getPossibleConnections(std::uint8_t candidates)
{
    std::int64_t result = 0;

    for (int t = 0; t < 6; ++t)
    {
        if (candidates & (1 << t))
            result |= tileIds[t];
    }

    return result;
}

std::int64_t getForcedConnections(std::uint8_t candidates)
{
    std::int64_t result = 30;

    for (int t = 0; t < 6; ++t)
    {
        if (candidates & (1 << t))
            result &= tileIds[t];
    }

    return result;
}

bool propagate(
    const std::vector<std::vector<char>> &data,
    std::vector<std::uint8_t> &candidates)
{
    int height = data.size();
    int width = data[0].size();

    bool changed = true;

    while (changed)
    {
        changed = false;

        for (int i = 0; i < height; ++i)
        {
            for (int j = 0; j < width; ++j)
            {
                int id = i * width + j;

                if (data[i][j] == '#')
                    continue;

                std::uint8_t current = candidates[id];
                std::uint8_t updated = current;

                for (int t = 0; t < 6; ++t)
                {
                    if (!(current & (1 << t)))
                        continue;

                    bool valid = true;

                    for (int d = 0; d < 4; ++d)
                    {
                        int neighbor = getNeighbor(i, j, d, data);

                        bool connects = hasConnection(t, d);

                        if (neighbor == -1)
                        {
                            if (connects)
                            {
                                valid = false;
                                break;
                            }

                            continue;
                        }

                        bool supported = false;

                        for (int n = 0; n < 6; ++n)
                        {
                            if (!(candidates[neighbor] & (1 << n)))
                                continue;

                            bool neighborConnects =
                                (tileIds[n] & opposite[d]) != 0;

                            if (connects == neighborConnects)
                            {
                                supported = true;
                                break;
                            }
                        }

                        if (!supported)
                        {
                            valid = false;
                            break;
                        }
                    }

                    if (!valid)
                        updated &= ~(1 << t);
                }

                if (updated == 0)
                    return false;

                if (updated != current)
                {
                    candidates[id] = updated;
                    changed = true;
                }
            }
        }
    }

    return true;
}

bool checkGlobalConstraints(
    const std::vector<std::vector<char>> &data,
    const std::vector<std::uint8_t> &candidates)
{
    int height = data.size();
    int width = data[0].size();
    int size = height * width;

    int activeCells = 0;

    std::vector<std::int64_t> possible(size, 0);
    std::vector<std::int64_t> forced(size, 0);

    for (int i = 0; i < height; ++i)
    {
        for (int j = 0; j < width; ++j)
        {
            int id = i * width + j;

            if (data[i][j] == '#')
                continue;

            ++activeCells;

            if (candidates[id] == 0)
                return false;

            possible[id] =
                getPossibleConnections(candidates[id]);

            forced[id] =
                getForcedConnections(candidates[id]);
        }
    }

    // ----------------------------------
    // 1. Check possible connectivity.
    // ----------------------------------

    std::vector<bool> visited(size, false);
    std::vector<int> queue;

    int start = -1;

    for (int id = 0; id < size; ++id)
    {
        if (candidates[id] != 0)
        {
            start = id;
            break;
        }
    }

    if (start == -1)
        return false;

    queue.push_back(start);
    visited[start] = true;

    int reached = 0;

    for (std::size_t q = 0; q < queue.size(); ++q)
    {
        int id = queue[q];
        int i = id / width;
        int j = id % width;

        ++reached;

        for (int d = 0; d < 4; ++d)
        {
            int neighbor = getNeighbor(i, j, d, data);

            if (neighbor == -1 || visited[neighbor])
                continue;

            bool canConnect =
                (possible[id] & directions[d]) &&
                (possible[neighbor] & opposite[d]);

            if (canConnect)
            {
                visited[neighbor] = true;
                queue.push_back(neighbor);
            }
        }
    }

    if (reached != activeCells)
        return false;

    // ----------------------------------
    // 2. Calculate forced degrees.
    // ----------------------------------

    std::vector<int> forcedDegree(size, 0);

    for (int id = 0; id < size; ++id)
    {
        if (candidates[id] == 0)
            continue;

        int i = id / width;
        int j = id % width;

        for (int d = 0; d < 4; ++d)
        {
            int neighbor = getNeighbor(i, j, d, data);

            if (neighbor == -1)
                continue;

            if ((forced[id] & directions[d]) &&
                (forced[neighbor] & opposite[d]))
            {
                ++forcedDegree[id];
            }
        }

        if (forcedDegree[id] > 2)
            return false;
    }

    // ----------------------------------
    // 3. Reject premature closed loops.
    // ----------------------------------

    std::fill(visited.begin(), visited.end(), false);

    for (int id = 0; id < size; ++id)
    {
        if (candidates[id] == 0 || visited[id])
            continue;

        queue.clear();
        queue.push_back(id);
        visited[id] = true;

        bool closed = true;
        int componentSize = 0;

        for (std::size_t q = 0; q < queue.size(); ++q)
        {
            int current = queue[q];
            int i = current / width;
            int j = current % width;

            ++componentSize;

            if (forcedDegree[current] != 2)
                closed = false;

            for (int d = 0; d < 4; ++d)
            {
                int neighbor = getNeighbor(i, j, d, data);

                if (neighbor == -1 || visited[neighbor])
                    continue;

                bool connected =
                    (forced[current] & directions[d]) &&
                    (forced[neighbor] & opposite[d]);

                if (connected)
                {
                    visited[neighbor] = true;
                    queue.push_back(neighbor);
                }
            }
        }

        if (closed && componentSize < activeCells)
            return false;
    }

    return true;
}

int findBestCell(
    const std::vector<std::uint8_t> &candidates)
{
    int best = -1;
    int minimum = 7;

    for (int id = 0; id < candidates.size(); ++id)
    {
        int count = countCandidates(candidates[id]);

        if (count > 1 && count < minimum)
        {
            minimum = count;
            best = id;
        }
    }

    return best;
}

bool solve(
    const std::vector<std::vector<char>> &data,
    std::vector<std::uint8_t> &candidates)
{
    // First eliminate all locally impossible candidates.
    if (!propagate(data, candidates))
        return false;

    // Then check global constraints.
    if (!checkGlobalConstraints(data, candidates))
        return false;

    // Find an unresolved cell.
    int cell = findBestCell(candidates);

    // Every cell has exactly one possible tile.
    if (cell == -1)
        return true;

    std::uint8_t current = candidates[cell];

    // Try every remaining candidate.
    for (int t = 0; t < 6; ++t)
    {
        if (!(current & (1 << t)))
            continue;

        // Create a separate branch.
        std::vector<std::uint8_t> next = candidates;

        // Assume this cell contains tile t.
        next[cell] = (1 << t);

        if (solve(data, next))
        {
            candidates = std::move(next);
            return true;
        }
    }

    return false;
}

void sol2(std::vector<std::vector<char>> &data)
{
    int height = data.size();
    int width = data[0].size();

    std::vector<std::uint8_t> candidates(height * width, 0);

    // Initialize candidates.
    for (int i = 0; i < height; ++i)
    {
        for (int j = 0; j < width; ++j)
        {
            int id = i * width + j;

            if (data[i][j] == '#')
                continue;

            if (data[i][j] == '.')
            {
                // All six tile configurations are possible.
                candidates[id] = ALL_TILES;
            }
            else
            {
                // Existing traces are fixed.
                int tileIndex = getTileIndex(data[i][j]);

                if (tileIndex == -1)
                {
                    std::cerr << "Invalid tile at {"
                              << i << ", " << j << "}\n";
                    return;
                }

                candidates[id] = (1 << tileIndex);
            }
        }
    }

    std::cout << "Solving Part 2...\n";

    if (!solve(data, candidates))
    {
        std::cout << "No valid solution found.\n";
        return;
    }

    // Write the solved tiles back to your original board.
    for (int i = 0; i < height; ++i)
    {
        for (int j = 0; j < width; ++j)
        {
            int id = i * width + j;

            if (data[i][j] == '#')
                continue;

            for (int t = 0; t < 6; ++t)
            {
                if (candidates[id] & (1 << t))
                {
                    data[i][j] = tiles.at(tileIds[t]);
                    break;
                }
            }
        }
    }

    // Calculate printing time.
    std::int64_t printTime = 0;

    for (int i = 0; i < height; ++i)
    {
        for (int j = 0; j < width; ++j)
        {
            if (printTimes.find(data[i][j]) == printTimes.end())
                continue;

            std::int64_t positionFactor =
                1 + i + (j * 1000LL);

            printTime +=
                positionFactor * printTimes.at(data[i][j]);
        }
    }

    // Print the resulting board.
    for (const auto &row : data)
    {
        for (char c : row)
            std::cout << c;

        std::cout << '\n';
    }

    std::cout << "Solution2: "
              << printTime
              << " microseconds\n";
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
        try
        {
            // continue if the line is empty
            if (line.empty())
                continue;

            std::vector<char> v;
            for (char c : line)
            {
                v.push_back(c);
            }
            data.push_back(v);
        }
        catch (const std::invalid_argument &e)
        {
            std::cerr << "Invalid input: " << line << std::endl;
            return 1;
        }
    }

    sol1(data);
    sol2(data);

    return 0;
}