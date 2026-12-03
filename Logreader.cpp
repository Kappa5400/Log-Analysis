
// Toy logging tool
// done
// Tokenize the log input done (can be made better?)
// Save all failed password attempts to array (done)
// 
//to do:
// change array to map, map ip to attempts
// sort from ip address with most attempts to least
// more fun after ?

#include <fstream>
#include <string>
#include <iostream>
#include <vector>
#include <regex>

void checkLine(std::string lineInput, std::vector<std::string>& failedPasswordAttempt){

   

    std::regex FailedPassLogRegex(R"(Failed password for )");

    std::smatch FailedPasswordMatches;

    if (std::regex_search(lineInput, FailedPasswordMatches, FailedPassLogRegex) ){
        
        std::regex IPRegex(R"(.*from (\S+) port \d+)");

        std::smatch IPCollect;

        std::regex_search(lineInput, IPCollect, IPRegex);

        std::string capturedIP = IPCollect.str(1);

        failedPasswordAttempt.push_back(capturedIP);

        std::cout << "Hit! failed password attempt by IP: ";
        std::cout << capturedIP;
    }

    return;
}

int main () {

    std::ifstream file{"OpenSSH_2k.log"};
    
    if (!file)
    {
        std::cerr << "Error opening log";
        return 1;
    }

    std::string lineInput{};

    std::vector <std::string> failedPasswordAttempts = {};

    while (std::getline(file,lineInput)){
        
        checkLine(lineInput, failedPasswordAttempts);
    }

    std::cout<< "Program finished" << '\n';

}