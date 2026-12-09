#include <algorithm>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <list>
#include <map>
#include <regex>
#include <stdexcept>
#include <vector>

struct Coordinate
{
    std::int64_t x;
    std::int64_t y;

    bool operator==(const Coordinate &other) const
    {
        return x == other.x && y == other.y;
    }
};

enum class Type
{
    ABSOLUTE,
    RELATIVE,
    BETWEEN
};

struct Instruction
{
    std::string target;
    Type type;

    std::int64_t x = 0;
    std::int64_t y = 0;

    std::string first;
    std::string second;
};

std::regex at_pattern(R"(^([A-Z]+) is at ([+-]?\d+),([+-]?\d+)$)");
std::regex from_pattern(R"(^([A-Z]+) is ([+-]?\d+),([+-]?\d+) from ([A-Z]+)$)");
std::regex between_pattern(R"(^([A-Z]+) is between ([A-Z]+) and ([A-Z]+)$)");

std::vector<Instruction> parse(const std::list<std::string> &data)
{
    std::vector<Instruction> instructions;

    for (const std::string &line : data)
    {
        std::smatch match;

        if (std::regex_match(line, match, at_pattern))
        {
            instructions.push_back({match[1].str(),
                                    Type::ABSOLUTE,
                                    std::stoi(match[2]),
                                    std::stoi(match[3])});
        }
        else if (std::regex_match(line, match, from_pattern))
        {
            instructions.push_back({match[1].str(),
                                    Type::RELATIVE,
                                    std::stoi(match[2]),
                                    std::stoi(match[3]),
                                    match[4].str()});
        }
        else if (std::regex_match(line, match, between_pattern))
        {
            instructions.push_back({match[1].str(),
                                    Type::BETWEEN,
                                    0,
                                    0,
                                    match[2].str(),
                                    match[3].str()});
        }
    }
    return instructions;
}

bool assignCoordinate(std::map<std::string, Coordinate> &locations, const std::string &id, Coordinate coordinate, bool &progress)
{
    auto it = locations.find(id);

    if (it != locations.end())
    {
        if (!(it->second == coordinate))
        {
            throw std::runtime_error("Conflicting coordinates for " + id);
        }

        return true;
    }

    locations[id] = coordinate;
    progress = true;

    return true;
}

void resolve(const std::vector<Instruction> &instructions, std::map<std::string, Coordinate> &locations)
{
    constexpr long double EPSILON = 1e-12L;

    // Give every identifier a column in the equation matrix
    std::map<std::string, std::size_t> ids;

    auto addId = [&](const std::string &id)
    {
        if (ids.find(id) == ids.end())
        {
            ids[id] = ids.size();
        }
    };

    for (const Instruction instruction : instructions)
    {
        addId(instruction.target);

        if (instruction.type == Type::RELATIVE)
        {
            addId(instruction.first);
        }
        if (instruction.type == Type::BETWEEN)
        {
            addId(instruction.first);
            addId(instruction.second);
        }
    }

    const std::size_t variableCount = ids.size();
    const std::size_t rhsX = variableCount;
    const std::size_t rhsY = variableCount + 1;

    // Each row contains:
    // [coefficient of each variable | x result | y result]
    std::vector<std::vector<long double>> matrix(instructions.size(), std::vector<long double>(variableCount + 2, 0.0L));

    auto addCoefficient = [&](std::size_t row, const std::string &id, long double coefficient)
    {
        matrix[row][ids.at(id)] += coefficient;
    };

    // convert instructions into linear equations
    for (std::size_t i = 0; i < instructions.size(); ++i)
    {
        const Instruction &instruction = instructions[i];

        addCoefficient(i, instruction.target, 1.0L);

        switch (instruction.type)
        {
        case Type::ABSOLUTE:
            matrix[i][rhsX] = instruction.x;
            matrix[i][rhsY] = instruction.y;
            break;

        case Type::RELATIVE:
            // target - reference = offset
            addCoefficient(i, instruction.first, -1.0L);

            matrix[i][rhsX] = instruction.x;
            matrix[i][rhsY] = instruction.y;
            break;

        case Type::BETWEEN:
            // 2 * target - first - second = 0
            addCoefficient(i, instruction.target, 1.0L);
            addCoefficient(i, instruction.first, -1.0L);
            addCoefficient(i, instruction.second, -1.0L);

            // target already recieved +1 above, so it is now +2
            break;
        }
    }

    // Gaussian elimination (Gauss-Jordan).
    // Both coordinate axes are solved using the same coefficient matrix.
    std::vector<int> pivotRow(variableCount, -1);
    std::size_t currentRow = 0;

    for (std::size_t col = 0; col < variableCount && currentRow < matrix.size(); ++col)
    {
        // Find the best pivot
        std::size_t bestRow = currentRow;

        for (std::size_t row = currentRow + 1; row < matrix.size(); ++row)
        {
            if (std::abs(matrix[row][col]) > std::abs(matrix[bestRow][col]))
            {
                bestRow = row;
            }
        }

        if (std::abs(matrix[bestRow][col]) < EPSILON)
        {
            continue;
        }

        std::swap(matrix[currentRow], matrix[bestRow]);

        // Normalize the pivot row
        const long double pivot = matrix[currentRow][col];

        for (std::size_t j = col; j < variableCount + 2; ++j)
        {
            matrix[currentRow][j] /= pivot;
        }

        // Eliminate this variable from every other row
        for (std::size_t row = 0; row < matrix.size(); ++row)
        {
            if (row == currentRow)
            {
                continue;
            }

            const long double factor = matrix[row][col];

            if (std::abs(factor) < EPSILON)
            {
                continue;
            }

            for (std::size_t j = col; j < variableCount + 2; ++j)
            {
                matrix[row][j] -= factor * matrix[currentRow][j];
            }
        }

        pivotRow[col] = static_cast<int>(currentRow);
        ++currentRow;
    }

    // Check for contradictory equations
    for (const auto &row : matrix)
    {
        bool allZero = true;

        for (std::size_t col = 0; col < variableCount; ++col)
        {
            if (std::abs(row[col]) >= EPSILON)
            {
                allZero = false;
                break;
            }
        }

        if (allZero && (std::abs(row[rhsX]) >= EPSILON || std::abs(row[rhsY]) >= EPSILON))
        {
            throw std::runtime_error("Inconsistent coordinate equations");
        }
    }

    // Extract variables that have a unique solution.
    // Free variables are allowed, as long as they do not affect
    // the variable we are trying to resolve.
    locations.clear();

    auto isInteger = [](long double value)
    {
        const long double rounded = std::round(value);

        return std::abs(value - rounded) <=
               1e-7L * std::max(1.0L, std::abs(value));
    };

    auto toInteger = [](long double value) -> std::int64_t
    {
        const long double rounded = std::round(value);

        if (rounded < static_cast<long double>(std::numeric_limits<std::int64_t>::min()) ||
            rounded > static_cast<long double>(std::numeric_limits<std::int64_t>::max()))
        {
            throw std::overflow_error("Coordinate exceeds int64_t");
        }

        return static_cast<std::int64_t>(rounded);
    };

    for (const auto &[id, col] : ids)
    {
        if (pivotRow[col] == -1)
        {
            continue; // this variable is free
        }

        const auto &row = matrix[pivotRow[col]];

        bool unique = true;

        // A pivot variable is unique only if its equation
        // does not depend on any free variable.
        for (std::size_t freeCol = 0; freeCol < variableCount; ++freeCol)
        {
            if (pivotRow[freeCol] == -1 && std::abs(row[freeCol]) >= EPSILON)
            {
                unique = false;
                break;
            }
        }

        if (!unique)
        {
            continue;
        }

        if (!isInteger(row[rhsX]) || !isInteger(row[rhsY]))
        {
            continue;
        }

        locations[id] = {toInteger(row[rhsX]), toInteger(row[rhsY])};
    }
}

Coordinate findCoordinate(std::string target, std::list<std::string> &data)
{
    std::regex pattern1("^(" + target + R"() is at (\d+),(\d+)$)");                      // _ is at _,_
    std::regex pattern2("^(" + target + R"() is ([+-]?\d+),([+-]?\d+) from ([A-Z]+)$)"); // _ is _,_ from _
    std::regex pattern3("^(" + target + R"() is between ([A-Z]+) and ([A-Z]+)$)");       // _ is between _ and _

    // std::cout << "Parsing " << target << std::endl;

    for (std::string line : data)
    {
        std::smatch match;

        if (std::regex_match(line, match, pattern1))
        {
            int x = std::stoi(match[2]);
            int y = std::stoi(match[3]);
            // std::cout << match[1] << ": " << x << "," << y << std::endl;
            return {x, y};
        }
        if (std::regex_match(line, match, pattern2))
        {
            int x = std::stoi(match[2]);
            int y = std::stoi(match[3]);

            Coordinate c = findCoordinate(match[4], data);
            // std::cout << match[1] << ": " << c.x + x << "," << c.y + y << std::endl;
            return {c.x + x, c.y + y};
        }
        if (std::regex_match(line, match, pattern3))
        {
            Coordinate c1 = findCoordinate(match[2], data);
            Coordinate c2 = findCoordinate(match[3], data);

            int vx = c2.x - c1.x;
            int vy = c2.y - c1.y;

            vx /= 2;
            vy /= 2;
            // std::cout << match[1] << ": " << c1.x + vx << "," << c1.y + vy << std::endl;
            return {c1.x + vx, c1.y + vy};
        }
    }
    return {-1, -1};
}

void sol1(std::list<std::string> &data)
{
    std::string target = "SHOVEL";
    Coordinate result = findCoordinate(target, data);

    std::cout << "Solution1: " << result.x << "," << result.y << std::endl;
}

void sol2(std::list<std::string> &data)
{
    std::string target = "X";
    std::vector<Instruction> instructions = parse(data);
    std::map<std::string, Coordinate> locations;

    resolve(instructions, locations);

    auto it = locations.find(target);

    if (it == locations.end())
    {
        throw std::runtime_error("Could not resolve " + target);
    }

    std::cout << "Solution2: " << it->second.x << "," << it->second.y << std::endl;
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

    std::list<std::string> data;

    for (std::string line; std::getline(file, line);)
    {
        data.push_back(line);
    }

    sol1(data);
    sol2(data);

    return 0;
}