// #include <iostream>
// #include <fstream>
// #include <vector>
// #include <string>
// using namespace std;

// // very simple file read/write (no JSON library, just text-based for beginners)
// class FileHandler {
// public:
//     static void saveToFile(string filename, vector<string> lines) {
//         ofstream file(filename);
//         for (string line : lines) {
//             file << line << endl;
//         }
//         file.close();
//     }

//     static vector<string> readFromFile(string filename) {
//         ifstream file(filename);
//         vector<string> lines;
//         string line;
//         while (getline(file, line)) {
//             lines.push_back(line);
//         }
//         file.close();
//         return lines;
//     }
// };


#include "FileHandler.h"

void FileHandler::saveToFile(const string &filename, const vector<string> &lines) {
    ofstream file(filename);
    if (!file) {
        cerr << "⚠️ Error opening file for writing: " << filename << endl;
        return;
    }

    for (const string &line : lines) {
        file << line << endl;
    }
    file.close();
}

vector<string> FileHandler::readFromFile(const string &filename) {
    ifstream file(filename);
    vector<string> lines;

    if (!file) {
        cerr << "⚠️ Error opening file for reading: " << filename << endl;
        return lines;
    }

    string line;
    while (getline(file, line)) {
        lines.push_back(line);
    }
    file.close();
    return lines;
}

