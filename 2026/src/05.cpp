#include <algorithm>
#include <fstream>
#include <iostream>
#include <numeric>
#include <regex>
#include <set>
#include <sstream>
#include <vector>

struct button
{
    std::string label;
};

std::ostream &operator<<(std::ostream &os, const button &b)
{
    os << "[" << b.label << "]";
    return os;
}

void generate(const std::vector<button> &items,
              std::vector<button> &current,
              std::vector<std::vector<button>> &result,
              int length)
{
    if (current.size() == length)
    {
        result.push_back(current);
        return;
    }

    for (const button &item : items)
    {
        current.push_back(item);
        generate(items, current, result, length);
        current.pop_back();
    }
}

void resolveButton(const button &b, int &result)
{
    if (b.label == "bksp")
    {
        result /= 10;
        return;
    }
    if (b.label == "oct")
    {
        std::stringstream ss;
        ss << std::oct << result;
        result = std::stoi(ss.str());
        return;
    }
    if (b.label.size() == 1)
    {
        result *= 10;
        result += std::stoi(b.label);
        return;
    }
    if (b.label.at(0) == '/')
    {
        result /= (b.label.at(1) - '0');
        return;
    }
    if (b.label.at(0) == '*')
    {
        result *= (b.label.at(1) - '0');
        return;
    }
    if (b.label.substr(1, 2) == "->")
    {
        std::string s = std::to_string(result);
        std::replace(s.begin(), s.end(), b.label.at(0), b.label.at(3));
        result = std::stoi(s);
        return;
    }
}

int calculateCombinationResult(std::vector<button> combination)
{
    int result = 0;

    for (button b : combination)
    {
        resolveButton(b, result);
    }

    return result;
}

void sol1(std::vector<button> &data)
{
    std::set<int> unique_results;

    std::vector<std::vector<button>> combinations;
    std::vector<button> current;
    generate(data, current, combinations, 3);

    for (const auto &combination : combinations)
    {
        unique_results.insert(calculateCombinationResult(combination));
    }

    int result = std::accumulate(unique_results.begin(), unique_results.end(), 0);

    std::cout << "Solution1: " << result << std::endl;
}

void generate(const std::vector<button> &items, int &current_result, std::set<int> &result)
{
    for (const button &item : items)
    {
        int new_result = current_result;
        resolveButton(item, new_result);
        if (std::to_string(new_result).size() <= 4)
        {
            if (!(result.find(new_result) != result.end()))
            {
                int old_result = current_result;
                current_result = new_result;
                result.insert(current_result);
                generate(items, current_result, result);
                current_result = old_result;
            }
        }
    }
}

void sol2(std::vector<button> &data)
{
    std::set<int> result;
    int current = 0;
    generate(data, current, result);

    std::cout << "Solution2: " << std::accumulate(result.begin(), result.end(), 0) << std::endl;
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

    std::vector<button> data;
    std::regex button_regex(R"(\[(.*?)\])");

    for (std::string line; std::getline(file, line);)
    {
        std::smatch match;
        while (std::regex_search(line, match, button_regex))
        {
            data.push_back({match[1].str()});
            line = match.suffix().str();
        }
    }

    sol1(data);
    sol2(data);

    return 0;
}