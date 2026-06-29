#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

using std::cend;
using std::cout;
using std::ifstream;
using std::string;
using std::string_view;
using std::stringstream;

void runFile(string_view path);
void runPrompt();
void run(string source);

int main(int argc, char *argv[])
{
    if (argc > 2)
    {
        cout << "Usage: lang [script]";
        exit(64);
    }
    else if (argc == 2)
    {
        runFile(argv[1]);
    }
    else
    {
        runPrompt();
    }

    return 0;
}

void runFile(string_view path)
{
    ifstream f{string(path)};

    if (!f.is_open())
    {
        cout << "File open failed";
        exit(66);
    }

    stringstream ss;
    ss << f.rdbuf();

    string contents = ss.str();

    cout << contents;
}

void runPrompt()
{
    cout << "run prompt";
}

void run(string source)
{
}