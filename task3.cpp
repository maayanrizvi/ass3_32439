#include <iostream>
#include <vector>
#include <string>
#include <array>
using namespace std;
bool computeOp(char o, int n1, int n2, int &r){
    switch (o){
    case '+':
        r = n1 + n2;
        return true;
    case '-':
        r = n1 - n2;
        return true;
    case '*':
        r = n1 * n2;
        return true;
    case '/':
        if (n2 == 0)
            return false;
        r = n1 / n2;
        return true;
    default:
        return false;
    }
}

void showHistory(const vector<array<int, 4>> &history){
    if (history.empty()){
        cout << "No history available." << endl;
        return;
    }
   for (const array<int, 4> &record : history){
        cout << record[0] << " "
             << static_cast<char>(record[1]) << " "
             << record[2] << " = "
             << record[3] << endl;
    }
}

void printHelp(){
    cout << "Usage:" <<endl
         << "    <operator> <num1> <num2>" << endl <<endl
         << "Operators:" << endl
         << "    +, -, *, /     Perform arithmetic" << endl << endl
         << "Commands:" << endl
         << "    history         Show all previous operations" << endl
         << "    help            Display help message" << endl
         << "    quit            Exit the program" << endl << endl;
}

bool isNumber(const string &s){
    if (s.empty()) return false;
    int i = 0;
    if (s[0] == '-' || s[0] == '+')
        i = 1;
    if (i == s.size()) 
        return false;
    for (; i < s.size(); i++)
        if (!isdigit(s[i]))
            return false;
    return true;
}

int toInt(const string &s){
    int num = 0, sign = 1, i = 0;
    if (s[0] == '-') { sign = -1; i = 1; }
    else if (s[0] == '+') { i = 1; }
    for (; i < s.size(); i++)
        num = num * 10 + (s[i] - '0');
    return num * sign;
}

bool parseInput(const string &input, char &op, int &n1, int &n2){
    string s = input;
    while (!s.empty() && s[0] == ' ')
        s.erase(s.begin());
    if (s.size() < 5)
        return false;
    op = s[0];

    int p1 = s.find(' ');
    if (p1 == string::npos) return false;

    int p2 = s.find(' ', p1 + 1);
    if (p2 == string::npos) return false;

    string a = s.substr(p1 + 1, p2 - p1 - 1);
    string b = s.substr(p2 + 1);

    if (!isNumber(a) || !isNumber(b))
        return false;

    n1 = toInt(a);
    n2 = toInt(b);
    return true;
}

int main(){
    cout << "Simple Command-Line Calculator" << endl;
    cout << "Type 'help' for a list of commands." << endl << endl;
    vector<array<int, 4>> history;
    string input;

    while (true){

        cout << "> ";
        if (!getline(cin, input))
            break;
        while (input.empty()){
            cout << "Invalid input. Try again. " << endl <<"> ";
            getline(cin, input);
        }
        if (input == "quit")
            break;
        else if (input == "help"){
            printHelp();
            continue;
        }
        else if (input == "history"){
            showHistory(history);
            continue;
        }
        char op;
        int num1, num2;

        if (!parseInput(input, op, num1, num2)){
            cout << "Error: Invalid command format." << endl;
            continue;
        }

        int result;
        if (!computeOp(op, num1, num2, result)){
            if (op == '/' && num2 == 0)
                cout << "Error: Division by zero." << endl;
            else
                cout << "Error: Unknown operator." << endl;
            continue;
        }

        cout << result << endl;
        history.push_back({num1, op, num2, result});
    }
    return 0;
}
