#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <format>

int CharToRoman(const char &a)
{
    switch (a)
    {
    case 'I':
        return 1;
    case 'V':
        return 5;
    case 'X':
        return 10;
    case 'L':
        return 50;
    case 'C':
        return 100;
    case 'D':
        return 500;
    case 'M':
        return 1000;
    default:
        return 0;
    }
}

int RomanToArabic(const std::string &roman)
{
    int arabic = 0;
    for (int i = 0; i < roman.length(); i++)
    {
        int current = CharToRoman(roman[i]);
        if (i == roman.length() - 1)
        {
            arabic += current;
            break;
        }
        int next = CharToRoman(roman[i + 1]);
        if ((current >= next))
        {
            arabic += current;
        }
        else
        {
            arabic -= current;
        }
    }
    return arabic;
}

std::vector<std::string> SeparateString(const std::string &str)
{
    std::vector<std::string> result;
    size_t first = 0;
    size_t space_index = str.find(' ');
    while (space_index != std::string::npos)
    {
        std::string word = str.substr(first, space_index - first);
        if (!word.empty())
        {
            result.push_back(word);
        }
        first = ++space_index;
        space_index = str.find(' ', first);
    }
    if (first < str.size())
    {
        result.push_back(str.substr(first));
    }
    return result;
}

int EvenSumAndSwap(std::vector<int> &arabic, std::vector<std::string> &roman)
{
    int sum = 0;
    int min = 0;
    int max = 0;
    for (int i = 0; i < arabic.size(); i++)
    {
        if (arabic[i] % 2 == 0)
        {
            sum += arabic[i];
        }
        if (arabic[i] > arabic[max])
        {
            max = i;
        }
        if (arabic[i] < arabic[min])
        {
            min = i;
        }
    }
    std::swap(arabic[min], arabic[max]);
    std::swap(roman[min], roman[max]);
    return sum;
}

std::string ModifiedString(const std::string &initial, std::vector<std::string> &roman, std::vector<int> &arabic, int &evensum)
{
    std::string modified;
    roman = SeparateString(initial);
    arabic.clear();
    for (int i = 0; i < roman.size(); i++)
    {
        arabic.push_back(RomanToArabic(roman[i]));
    }
    evensum = EvenSumAndSwap(arabic, roman);
    for (std::string element : roman)
    {
        modified += element;
        modified += " ";
    }
    modified += "| ";
    modified += std::to_string(evensum);
    return modified;
}

void Log(std::ofstream &log, const std::string &message)
{
    auto now = std::chrono::floor<std::chrono::seconds>(std::chrono::current_zone()->to_local(std::chrono::system_clock::now()));
    log << std::format("{:%d.%m.%Y %H:%M:%S} | {}\n", now, message);
}

int main()
{
    std::ofstream log("log.txt");
    std::ifstream fin("text.txt");
    Log(log, "opening input file...");
    std::ofstream fout("newtext.txt");
    Log(log, "opening output file...");
    try
    {
        if (!(fin))
        {
            throw std::runtime_error("couldn't open the input file.");
        }
        if (!(fout))
        {
            throw std::runtime_error("couldn't open the output file.");
        }
        if (!(log))
        {
            throw std::runtime_error("couldn't open the log file.");
        }
        if (fin.peek() == EOF)
        {
            throw std::runtime_error("input file is empty.");
        }
    }
    catch (const std::runtime_error &e)
    {
        std::cerr << "Error: " << e.what() << "\n";
        Log(log, "an error occured: " + std::string(e.what()));
        fin.close();
        Log(log, "input file closed");
        fout.close();
        Log(log, "output file closed");
        Log(log, "program ended with code 1.");
        log.close();
        return 1;
    }
    Log(log, "all files were opened successfully");
    std::string initial;
    std::string modified;
    std::vector<std::string> roman;
    std::vector<int> arabic;
    int sum;
    int count = 0;
    while (std::getline(fin, initial))
    {
        count++;
        Log(log, "got line \"" + initial + "\"");
        modified = ModifiedString(initial, roman, arabic, sum);
        Log(log, "line " + std::to_string(count) + " modified");
        fout << modified << "\n";
        Log(log, "line " + std::to_string(count) + " output successfully");
    }
    fin.close();
    Log(log, "input file closed");
    fout.close();
    Log(log, "output file closed");
    Log(log, "program ended with code 0.");
    log.close();
    return 0;
}