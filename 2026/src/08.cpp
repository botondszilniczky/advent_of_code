#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <list>
#include <regex>

struct Password
{
    std::string seed;
    std::int64_t start;
    std::int64_t length;
    std::string pass;

    void propagate();
};

char getChar(const std::string &seed, std::int64_t index)
{
    const std::int64_t n = seed.size();

    while (index >= n)
    {
        // Find the block containing index
        std::int64_t low = 1;
        std::int64_t high = 1;

        auto blockEnd = [&](std::int64_t i) -> __int128_t
        {
            return n + (__int128_t)i * (i + 1) / 2;
        };

        while (blockEnd(high) <= index)
        {
            high *= 2;
        }

        while (low < high)
        {
            std::int64_t mid = low + (high - low) / 2;

            if (blockEnd(mid) > index)
            {
                high = mid;
            }
            else
            {
                low = mid + 1;
            }
        }

        std::int64_t i = low;

        // Start position of this block
        std::int64_t blockStart = n + (i - 1) * i / 2;

        // Position within the block
        std::int64_t j = index - blockStart;

        // Trace the character back to the previous string
        index = 2 * i - 2 - j;
    }

    return seed[index];
}

void Password::propagate()
{
    pass.clear();
    pass.reserve(length);

    for (std::int64_t i = 0; i < length; ++i)
    {
        pass += getChar(seed, start - 1 + i);
    }
}

void sol1(Password password)
{
    password.propagate();

    std::cout << "Solution1: " << password.pass << std::endl;
}

void sol2(Password password)
{
    std::int64_t offset = 100000000000000;
    password.start += offset;

    password.propagate();

    std::cout << "Solution2: " << password.pass << std::endl;
}

Password parse(std::string data)
{
    Password password;
    std::regex pattern(
        R"(Seed: (.+)\r?\nPassword start: (\d+)\r?\nPassword length: (\d+)\r?\n?)");

    std::smatch matches;

    if (std::regex_match(data, matches, pattern))
    {
        password.seed = matches[1].str();
        password.start = std::stoll(matches[2].str());
        password.length = std::stoll(matches[3].str());
    }
    else
    {
        throw std::runtime_error("Invalid password input");
    }

    return password;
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

    std::string data;

    for (std::string line; std::getline(file, line);)
    {
        try
        {
            // continue if the line is empty
            if (line.empty())
                continue;
            data.append(line + '\n');
        }
        catch (const std::invalid_argument &e)
        {
            std::cerr << "Invalid input: " << line << std::endl;
            return 1;
        }
    }

    Password password = parse(data);

    sol1(password);
    sol2(password);

    return 0;
}