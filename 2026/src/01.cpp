#include <algorithm>
#include <fstream>
#include <iostream>
#include <list>
#include <set>

struct number
{
    number(int n) : value(n), count(1) {}

    int operator<(const number &other) const
    {
        if (count == other.count)
        {
            return value < other.value;
        }
        return count < other.count;
    }

    std::ostream &operator<<(std::ostream &os) const
    {
        os << "Value: " << value << ", Count: " << count;
        return os;
    }

    int value;
    int count;
};

void sol1(std::list<int> &data)
{
    std::cout << "Sol1" << std::endl;

    std::set<number> numbers;

    for (const int &n : data)
    {
        // std::cout << "Processing number: " << n << std::endl;
        auto it = std::find_if(numbers.begin(), numbers.end(), [n](const number &num)
                               { return num.value == n; });

        if (it != numbers.end())
        {
            // std::cout << "Number already exists: " << n << ", updating count." << std::endl;
            number updated = *it;
            updated.count++;
            numbers.erase(it);
            numbers.insert(updated);
        }
        else
        {
            // std::cout << "Inserting new number: " << n << std::endl;
            numbers.insert(number(n));
        }
    }

    // std::cout << "Numbers and their counts:" << std::endl;
    // for (const auto &num : numbers)
    // {
    //     std::cout << "Value: " << num.value << ", Count: " << num.count << std::endl;
    // }

    int result = 1;
    for (int i = 0; i < 3; ++i)
    {
        auto max_it = std::max_element(numbers.begin(), numbers.end());
        result *= max_it->value;
        numbers.erase(max_it);
    }

    std::cout << "Result: " << result << std::endl;
}

void sol2(std::list<int> &data)
{
    std::cout << "Sol2" << std::endl;

    std::set<number> numbers;

    for (const int &n : data)
    {
        auto it = std::find_if(numbers.begin(), numbers.end(), [n](const number &num)
                               { return num.value == n; });

        if (it != numbers.end())
        {
            number updated = *it;
            updated.count++;
            numbers.erase(it);
            numbers.insert(updated);
        }
        else
        {
            numbers.insert(number(n));
        }
    }

    int result = 1;
    for (int i = 0; i < 3; ++i)
    {
        auto max_it = std::min_element(numbers.begin(), numbers.end());
        result *= max_it->value;
        numbers.erase(max_it);
    }

    std::cout << "Result: " << result << std::endl;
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

    std::list<int> data;

    for (std::string line; std::getline(file, line);)
    {
        try
        {
            // continue if the line is empty
            if (line.empty())
                continue;
            data.push_back(std::stoi(line));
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