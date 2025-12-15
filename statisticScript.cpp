#include <iostream>
#include <fstream>
#include <string>
#include <regex>
#include <bits/stdc++.h>
typedef long long ll;
using namespace std;

string algo = "opt14-x2randsampk5";
const ll typetime = 125;
ofstream statisticFile;

void processOutputFile(string fileName, string groupName) {
    if (fileName.substr(fileName.size() - 3) != "log") return; // Process only .log files
    string name = fileName.substr(fileName.find_last_of("/\\") + 1);
    string type = groupName;
    int seed = 0;
    for(size_t i = fileName.size() - 14; i <= fileName.size() - 10; ++i) {
        seed += fileName[i] - '0';
        seed *= 10;
    }

    ifstream f; f.open(fileName);
    string k; f >> k;

    statisticFile << name<< "," << groupName << "," << seed << "," << k << endl;
}

void processGroup(string groupName) {
    string folder1 = "F:\\TranLeAnhPha\\Storage\\Areas\\PhD\\ThOP\\results\\" + algo + "\\" + to_string(typetime) + "\\" + groupName;
    try {
        for (const auto& entry : std::filesystem::directory_iterator(folder1)) {
            //string file = string(entry.path());
            cerr << entry.path().string() << '\n';
            string folder2 = entry.path().string();

            try {
                for(const auto& output : filesystem::directory_iterator(folder2)) {
                    cerr << output.path().string() << '\n';
                    processOutputFile(output.path().string(), groupName);
                }
            }
            catch (const filesystem::filesystem_error& e) {
                std::cerr << "Error: " << e.what() << '\n';
            }

        }
    } catch (const filesystem::filesystem_error& e) {
        std::cerr << "Error: " << e.what() << '\n';
    }
}

void usage() {
    cout << "Loi";
    exit(0);
}

int main(int argc, char* argv[]) {
    char Str[1000];
    int check_parameters = 0;    
    for(int i = 1; i < argc; i += 2) { 
        if(strcmp(argv[i], "--algo") == 0) { sscanf(argv[i+1],"%s", Str); algo = string(Str); check_parameters += 1; }
        else if(strcmp(argv[i], "--ptime") == 0) { sscanf(argv[i+1],"%d", &typetime); check_parameters += 1; }
        else check_parameters = -1;        
    }
    
    if(check_parameters != 2) usage();

    statisticFile.open("F:\\TranLeAnhPha\\Storage\\Areas\\PhD\\ThOP\\statistic\\" + algo + "_" + to_string(typetime) + ".csv");
    statisticFile << "Name,Group,Seed,Best" << endl; 
    processGroup("a280");
    processGroup("dsj1000");
    processGroup("eil51");
    processGroup("pr107");
    return 0;
}