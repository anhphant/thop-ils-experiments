#include <bits/stdc++.h>
using namespace std;   
typedef long long ll;

void processGroup(string groupName) {
    string listFile = "F:\\TranLeAnhPha\\Storage\\Areas\\PhD\\ThOP\\newTestCases\\txtFileList\\" + groupName + ".txt";
    ifstream f;
    if (fopen(listFile.c_str(), "r")) {
        f.open(listFile.c_str());
    }
    else {
        cerr << "Loi ko tim thay file";
        exit(1);
    }
    vector<int> seeds = {18089, 10333, 20063};
    vector<int> times = {25, 50, 75, 100, 125};

    string File;
    while(f >> File) {
        vector<double> v1, v2, d1, d2;
        for(auto tm : times) {
            vector<ll> v;
            for(auto sd : seeds) {
                ifstream ff;
                ff.open("F:\\TranLeAnhPha\\Storage\\Areas\\PhD\\ThOP\\results\\samplecode\\" + to_string(tm) + "\\" + groupName + "\\" + File + "\\" + File.substr(0, File.size() - 4) + to_string(sd) + ".thop.log");
                cerr << "F:\\TranLeAnhPha\\Storage\\Areas\\PhD\\ThOP\\results\\samplecode\\" + to_string(tm) + "\\" + groupName + "\\" + File + "\\" + File.substr(0, File.size() - 4) + to_string(sd) + ".thop.log" << '\n';
                ll k;
                ff >> k;
                v.push_back(k);
            }
            v1.push_back(double(accumulate(v.begin(), v.end(), 0.0)) / double(v.size()));
            double z;
            for(auto i : v) {
                z += double(i - v1.back()) * double(i - v1.back());
            }
            z = sqrt(z / double(v.size()));
            d1.push_back(z);
            for(auto i : v) cerr << i << " "; cerr << '\n';
        }
        for(auto tm : times) {
            vector<ll> v;
            for(auto sd : seeds) {
                ifstream ff;
                ff.open("F:\\TranLeAnhPha\\Storage\\Areas\\PhD\\ThOP\\results\\opt14-x2randsampk5\\" + to_string(tm) + "\\" + groupName + "\\" + File + "\\" + File.substr(0, File.size() - 4) + to_string(sd) + ".thop.log");
                cerr << "F:\\TranLeAnhPha\\Storage\\Areas\\PhD\\ThOP\\results\\opt14-x2randsampk5\\" + to_string(tm) + "\\" + groupName + "\\" + File + "\\" + File.substr(0, File.size() - 4) + to_string(sd) + ".thop.log" << '\n';

                ll k;
                ff >> k;
                v.push_back(k);
            }
            v2.push_back(double(accumulate(v.begin(), v.end(), 0.0)) / double(v.size()));
            double z;
            for(auto i : v) {
                z += double(i - v2.back()) * double(i - v2.back());
            }
            z = sqrt(z / double(v.size()));
            d2.push_back(z);
            for(auto i : v) cerr << i << " "; cerr << '\n';
        }
        string inp = "F:\\TranLeAnhPha\\Storage\\Areas\\PhD\\ThOP\\consdata\\" + groupName + "\\" + File + ".out";
        ofstream g;
        g.open(inp.c_str());
        for(auto i : v1) {
            g << i << ",";
        }
        g << endl;
        for(auto i : d1) {
            g << i << ",";
        }
        g << endl;
        for(auto i : v2) {
            g << i << ",";
        }
        g << endl;
        for(auto i : d2) {
            g << i << ",";
        }
        g << endl;
        g.close();
        string out = "F:\\TranLeAnhPha\\Storage\\Areas\\PhD\\ThOP\\pictures\\" + groupName + "\\" + File + ".out";
        system(("python graphCons.py --title " + File + " --inp " + inp).c_str());
        cerr << "processed " << groupName << " " << File << endl;
    }
}

int main() {
    ios_base :: sync_with_stdio(false);
    cin.tie(0); cout.tie(0); cerr.tie(0);

    processGroup("a280");
    processGroup("dsj1000");
    processGroup("eil51");
    processGroup("pr107");
    cerr << "EVERYTHING IS OK" << endl;
}