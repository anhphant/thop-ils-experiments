#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
string typecode = "opt14-x2randsampk5";
ll typetime = 25;
ofstream f2;

int gettime(string s, string groupName) {
    int i = 0;
    for(i = 0; i < s.size(); ++i) {
        if (s[i] == '_') break;
    }
    int ans = 0;
    do {
        i++;
        if (s[i] == '_') break;
        ans = ans * 10 + (s[i] - '0');
    }
    while(1);
    if (groupName == "a280") ans *= 280, ans = (ans + 9) / 10;
    if (groupName == "dsj1000") ans *= 1000, ans = (ans + 9) / 10;
    if (groupName == "eil51") ans *= 51, ans = (ans + 9) / 10;
    if (groupName == "pr107") ans *= 107, ans = (ans + 9) / 10;
    ans = (ans * typetime) / 100;
    return ans;
}

void processGroup(string groupName) {
    //vector<int> seeds = {18089, 10333, 20063, 16981, 12589, 24091, 26953, 23131, 17683, 24659,25301, 26863, 19471, 11551, 21061, 20593, 24859, 32467, 24793, 13337,28279, 20627, 14549, 32579, 28703, 11243, 22003, 14627, 14243, 18979};
    vector<int> seeds = {18089, 10333, 20063};
    string listFile = "F:\\TranLeAnhPha\\Storage\\Areas\\PhD\\ThOP\\newTestCases\\txtFileList\\" + groupName + ".txt";
    ifstream f;
    if (fopen(listFile.c_str(), "r")) {
        f.open(listFile.c_str());
    }
    else {
        cerr << "Loi ko tim thay file";
        exit(1);
    }
    system(("mkdir F:\\TranLeAnhPha\\Storage\\Areas\\PhD\\ThOP\\results\\" + typecode + "\\" + to_string(typetime) + "\\" + groupName).c_str());

    string s;
    while(f >> s) {
        //cerr << s << '\n';
        system(("mkdir F:\\TranLeAnhPha\\Storage\\Areas\\PhD\\ThOP\\results\\" + typecode + "\\" + to_string(typetime) + "\\" + groupName + "\\" + s).c_str());
        for(int sd : seeds) {
            string outputName = s.substr(0, s.size() - 4) + to_string(sd) + ".thop";
            //cerr << outputName << '\n';
            string exeFile = "F:\\TranLeAnhPha\\Storage\\Areas\\PhD\\ThOP\\sourcecode\\" + typecode + "\\output\\ils_main.exe";
            string inputFile = "F:\\TranLeAnhPha\\Storage\\Areas\\PhD\\ThOP\\newTestCases\\" + groupName + "-thop\\" + s; // input
            string outputFile = "F:\\TranLeAnhPha\\Storage\\Areas\\PhD\\ThOP\\results\\" + typecode + "\\" + to_string(typetime) + "\\" 
                                    + groupName + "\\" + s + "\\" + outputName; // exe file => output
            int seed = sd;
            int time = gettime(s, groupName);

            //cerr << inputFile << '\n';
            string prompt = exeFile + " --inputfile " + inputFile + " --seed " 
                            + to_string(seed) + " --time " + to_string(time) + " --outputfile " + outputFile; 
            cerr << "start process : " << prompt << '\n';
            system(prompt.c_str());
            //f2 << prompt << '\n';
            cerr << "processed " << groupName << " " << s << " " << seed << " " << time << '\n'; 
            //system("echo 1 test was processed");

            //break;
        }
    }
    
    cerr << "End process " << groupName << endl;
}

void usage() {
    cout << "Loi";
    exit(0);
}

int main(int argc, char* argv[]) {
    char Str[1000];
    int check_parameters = 0;    
    for(int i = 1; i < argc; i += 2) { 
        if(strcmp(argv[i], "--algo") == 0) { sscanf(argv[i+1],"%s", Str); typecode = string(Str); check_parameters += 1; }
        else if(strcmp(argv[i], "--ptime") == 0) { sscanf(argv[i+1],"%d", &typetime); check_parameters += 1; }
        else check_parameters = -1;        
    }
    
    // if(check_parameters != 2) usage();
    f2.open("F:\\TranLeAnhPha\\Storage\\Areas\\PhD\\ThOP\\sourcecode\\instructionList.txt");

    system(("mkdir F:\\TranLeAnhPha\\Storage\\Areas\\PhD\\ThOP\\results\\" + typecode + "\\" + to_string(typetime)).c_str());
    // processGroup("a280");
    // processGroup("dsj1000");
    processGroup("eil51");
    // processGroup("pr107");
    
    f2.close();
    return 0;
}