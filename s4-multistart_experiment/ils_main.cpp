#include <bits/stdc++.h>
using namespace std;

void usage() {
    cerr << "Usage ./ilsthop --inputfile <input_file_name> --seed <seed_rnd_numbers> --time <runtime_secs> --outputfile <output_file_name>" << endl;
    exit(0);
}

int main(int argc, char* argv[]) {
    
    string instanceFile;
    string solutionFile;
    int rngSeed, runtime;
    
    char parameterStr[1000];
    
    int check_parameters = 0;    
    for(int i = 1; i < argc; i += 2) { 
        if(strcmp(argv[i], "--inputfile") == 0) { sscanf(argv[i+1],"%s", parameterStr); instanceFile = string(parameterStr); check_parameters += 1;}
        else if(strcmp(argv[i], "--seed") == 0) { sscanf(argv[i+1],"%d", &rngSeed); check_parameters += 1;}
        else if(strcmp(argv[i], "--time") == 0) { sscanf(argv[i+1],"%d", &runtime); check_parameters += 1;}
        else if(strcmp(argv[i], "--outputfile") == 0) { sscanf(argv[i+1],"%s", parameterStr); solutionFile = string(parameterStr); check_parameters += 1; } 
        else check_parameters = -123;        
    }
    
    if(check_parameters != 4) usage();

    int ans = 1e9;
    for(int i = 1; i <= 4; ++i) {
        system(("F:\\TranLeAnhPha\\Storage\\Areas\\PhD\\ThOP\\sourcecode\\s4-multistart_experiment\\output\\ils_main_2.exe --inputfile " + instanceFile + " --seed " + to_string(rngSeed) + " --time " + to_string(runtime / 4) + " --outputfile " + solutionFile).c_str());
        ifstream f(solutionFile.c_str());
        int k = 0;
        f >> k;
        f.close();  
        if(k < ans) {
            ans = k;
        }
    }

    ofstream fout(solutionFile.c_str());
    fout << ans << endl;
    fout.close();
}
