#include <fstream>
#include <iostream>
#include <list>
#include <numeric>
#include <vector>

void sol1(std::vector<std::vector<char>> &data)
{
    // for all lines,                           done
    // L from 0 to N,                           done
    // if line[i] != ?                          done
    // -> i%L -> if store[i%L] not empty        done
    // and store [i%L] != line[i]               done
    // -> not valid,                            done
    // else if store[i%L] empty                 done
    // -> store[i%L] = line[i]                  done
    // else if store[i%L] == line[i]            done
    // -> valid -> continue                     done

    size_t count = 0;
    // size_t validity_counter = 0;
    for (std::vector<char> &line : data)
    {
        // ++validity_counter;
        size_t N = line.size();
        for (size_t l = 1; l <= N; ++l)
        {
            std::vector<char> store(l, '-');
            bool valid = true;

            for (size_t i = 0; i < N; ++i)
            {
                if (line[i] != '?')
                {
                    size_t store_index = i % l;
                    if (store[store_index] != '-' && store[store_index] != line[i])
                    {
                        valid = false;
                        break;
                    }
                    else if (store[store_index] == '-')
                    {
                        store[store_index] = line[i];
                    }
                    else if (store[store_index] == line[i])
                    {
                        continue;
                    }
                }
            }

            if (valid)
            {
                // std::cout << l << std::endl;
                count += l;
                break;
            }
        }
    }

    std::cout << "Solution 1: " << count << std::endl;
    // std::cout << "Validity counter: " << validity_counter << std::endl;
}

void sol2(std::vector<std::vector<char>> &data)
{
    size_t count = 0;
    size_t N = std::accumulate(data.begin(), data.end(), 0, [](size_t sum, const std::vector<char> &line)
                               { return sum + line.size(); });
    // std::cout << "Total characters: " << N << std::endl;
    for (size_t l = 1; l <= N; ++l)
    {
        // std::cout << "Trying length: " << l << std::endl;
        std::vector<char> store(l, '-');
        size_t line_index = 0;
        bool valid = true;
        for (std::vector<char> &line : data)
        {
            for (size_t i = 0; i < line.size(); ++i)
            {
                size_t flat_index = line_index + i;
                if (line[i] != '?')
                {
                    size_t store_index = flat_index % l;
                    if (store[store_index] != '-' && store[store_index] != line[i])
                    {
                        valid = false;
                        break;
                    }
                    else if (store[store_index] == '-')
                    {
                        store[store_index] = line[i];
                    }
                    else if (store[store_index] == line[i])
                    {
                        continue;
                    }
                }
            }

            line_index += line.size();

            if (!valid)
            {
                break;
            }
        }

        if (valid)
        {
            std::cout << "Solution 2: " << l << std::endl;
            return;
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