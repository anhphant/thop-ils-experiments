#include <iostream>
#include <fstream>
#include <string>
#include <regex>
#include <bits/stdc++.h>
using namespace std;

void processGroup(string groupName) {
    string folder = "F:\\TranLeAnhPha\\Storage\\Areas\\PhD\\ThOP\\newTestCases\\" + groupName + "-thop";
    ofstream f;
    f.open((groupName + "raw.txt").c_str());
    try {
        for (const auto& entry : filesystem::directory_iterator(folder)) {
            f << entry.path() << "\n"; // In ra đường dẫn của tệp/thư mục
            //string file = string(entry.path());
            //cerr << file << '\n';
        
        }
    } catch (const filesystem::filesystem_error& e) {
        std::cerr << "Error: " << e.what() << '\n';
    }

    f.close(); // Finish create raw list

    std::string input_file = groupName + "raw.txt";  // Thay bằng tên file của bạn
    std::string output_file = groupName + ".txt";

    std::ifstream infile(input_file.c_str());
    std::ofstream outfile(output_file.c_str());

    if (!infile) {
        std::cerr << "Can't open input file!" << std::endl;
        return;
    }
    if (!outfile) {
        std::cerr << "Can't create output file" << std::endl;
        return;
    }

    std::string line;
    std::regex pattern(R"([\\/](\w+\.thop))");  // Regex tìm tên file .thop

    while (std::getline(infile, line)) {
        std::smatch match;
        if (std::regex_search(line, match, pattern)) {
            outfile << match[1] << std::endl;  // Ghi tên file vào finalist.txt
        }
    }

    infile.close();
    outfile.close();

    std::cout << "Extract successed! Results saved at " << output_file << std::endl;
}

int main() {
    processGroup("a280");
    processGroup("dsj1000");
    processGroup("eil51");
    processGroup("pr107");
    return 0;
}