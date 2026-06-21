#include <iostream>
#include <fstream>
#include <string>
#include <map>
using namespace std;

string extractIp(string linija){ //izvlaci ip iz linije unosa
    std::size_t pos = linija.find("from ");

    if (pos != string::npos) {
        std::size_t start = pos + 5;
        std::size_t end = linija.find(" port ", start);

        return linija.substr(start, end - start);
    }

    return "";
}

int main(){
    ifstream file;
    file.open("sample_logs/auth.log");
    if (!file.is_open()){
        cout << "Error opening file";
        return 1;
    }

    map<string, int> failedAttempts;
    string linija; 

    while(getline(file,linija)){
        bool FailedLogin = false; // Detektira neuspjesnu prijavu.
        if (linija.find("Failed password") != string::npos) FailedLogin = true;
        if (linija.find("authentication failure") != string::npos) FailedLogin = true;

        if (FailedLogin){
            string ip = extractIp(linija);

            if (ip != ""){ //broji napade po IP-u
                failedAttempts[ip] = failedAttempts[ip]+1; 
            }
        }
        
    }
    cout << "\nSOC REPORT\n" << endl; //ispis reporta
    for (auto i : failedAttempts) {
        string ip = i.first;
        int count = i.second;

        string severity = "LOW"; // Osnovna severity logika.
        if (count >= 10)
            severity = "HIGH";
        else if (count >= 5)
            severity = "MEDIUM";
        cout << "IP: " << ip << " | Attempts: " << count << " | Severity: " << severity;
        if (count >= 5) {
            cout << " | Possible brute-force activity";
        }
        cout << endl;
    }
    return 0;
}
