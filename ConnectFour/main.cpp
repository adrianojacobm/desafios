#include <iostream>
#include <vector>
#include <fstream>
#include "game.cpp"
using namespace std;

int main(int argc, char* argv[]) 
{
    bool fileNameNotPassed = argc < 2;

    if (fileNameNotPassed) {
        cerr<< "Usage: " << argv[0] << " <filename>\n";
        return 1;
    }

    ifstream inputFile(argv[1]);
    list<string> dataList;
    string line;

    if (!inputFile) {
        cerr << "Error opening file: " << argv[1] << endl;
        return 1;
    }

    while (getline(inputFile, line)) {     
        if (!line.empty() && line.front() == '"' && line.back() == '"') {
            line = line.substr(1, line.length() - 2);
        }
        dataList.push_back(line);
    }

    inputFile.close();

    Game game;
    game.Play(dataList);

    return 0;
}