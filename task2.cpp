#include <iostream>
#include <vector>
#include <string>
#include <cstddef>
#include <iomanip>
using namespace std;
bool valid_submission(int labNumber, int erp, const vector<string> &files, bool verbose = false){

    if (files.size() == 0){

        if (verbose){
            cout << "No Zip file found";
        }

        return false;
    }
    if (files.size() == 1){

        if (verbose){
            cout << "Zip file is empty";
        }

        return false;
    }

    string checkerror = "Valid Submission";
    int validcount = files.size();
    vector<bool> result;
    string zipfile = files[0];

    for (char i : zipfile){

        if ((i >= 'A' && i <= 'Z') || (i >= 'a' && i <= 'z') || (i >= '0' && i <= '9') || (i == '_') || (i == '.')){
            continue;
        }

        else{
            checkerror = "Special Character in Zip File Name";
            validcount--;
            result.push_back(false);
            break;
        }
    }
    if (checkerror != "Special Character in Zip File Name"){

        if (zipfile.substr(0, 3) != "lab" ||
            zipfile.substr(3, to_string(labNumber).size()) != to_string(labNumber) ||
            zipfile.substr(3 + to_string(labNumber).size(), 1) != "_" ||
            zipfile.substr(4 + to_string(labNumber).size(), to_string(erp).size()) != to_string(erp) ||
            zipfile.substr(4 + to_string(labNumber).size() + to_string(erp).size(), 4) != ".zip" ||
            (3 + to_string(labNumber).size() + 1 + to_string(erp).size() + 4) != zipfile.length())
            {
            validcount--;
            checkerror = "Invalid Zip Name";
            result.push_back(false);
        }
        else
            result.push_back(true);
    }

    for (int i = 1; i < files.size(); i++){

        for (char i : files[i]){

            if ((i >= 'A' && i <= 'Z') || (i >= 'a' && i <= 'z') || (i >= '0' && i <= '9') || (i == '.')){
                continue;
            }
            else{
                
                if (checkerror == "Valid Submission"){

                    checkerror = "Special Character in Task Name";
                }
                validcount--;
                result.push_back(false);
                break;
            }
        }

        if (checkerror != "Special Character in Task Name" && result.size() == i){

            if (files[i].substr(0, 4) != "task" ||
                files[i].substr(4, to_string(i).size()) != to_string(i) ||
                files[i].substr(4 + to_string(i).size(), 4) != ".cpp" ||
                (8 + to_string(i).size()) != files[i].size())
            {
                validcount--;
                if (checkerror == "Valid Submission")
                    checkerror = "Invalid Task Name";
                result.push_back(false);

            }
            else
                result.push_back(true);
        }
    }

    for (bool i : result){

        if (!verbose){
             cout << left
                     << "- "
                     << setw(46) << checkerror
                     << setw(12) << (validcount == files.size() ? "pass" : "fail") 
                     << endl;
            return validcount != files.size() ? false: true;
         }

        else{
            cout << "Validating submission : " + files[0] << endl;
            for (int i = 0; i < files.size(); i++)
            {
                cout << left
                     << "- "
                     << setw(46) << files[i]
                     << setw(12) << (result[i] ? "pass" : "fail") 
                     << endl;
            }
            cout << "Summary for " << files[0] << ": " << validcount << "/" << files.size() << " passed" << endl
                 << endl;
            return validcount == files.size() ? true : false;
        }

    }

    return true;
}

int main(){
    cout << "Verbose Mode:" << endl;

    valid_submission(8, 32439, {"lab8_32439.zip", "task1.cpp", "task2.cpp", "task3.cpp"}, true);
    valid_submission(8, 32439, {"lab08_32439.zip", "task1.cpp", "task2.cpp"}, true);
    valid_submission(8, 32439, {"lab8_32439.zip", "task01.cpp", "task2.cpp"}, true);
    valid_submission(8, 32439, {"lab08_32439.zip", "task1!.cpp", "task2.cpp"}, true);

    cout << "Non-Verbose Mode:" << endl;

    valid_submission(8, 32439, {"lab8_32439.zip", "task1.cpp", "task2.cpp", "task3.cpp"});
    valid_submission(8, 32439, {"lab08_32439.zip", "task1.cpp", "task2.cpp"});
    valid_submission(8, 32439, {"lab8_32439.zip", "task01.cpp", "task2.cpp"});
    valid_submission(8, 32439, {"lab08_32439.zip", "task_1.cpp", "task2.cpp"});

    return 0;
}