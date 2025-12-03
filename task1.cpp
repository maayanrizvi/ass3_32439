#include <iostream>
#include <string>
#include <cctype>
using namespace std;

string sort_string(const string& str, int n = -1) {
    string result = str;   

    if (n < 0 || n > result.length())
        n = result.length();

    //selectio sort

    for (int i = 0; i < n - 1; i++) {

        int minIndex = i;

        for (int j = i + 1; j < n; j++) {

            if (tolower(result[j]) < tolower(result[minIndex])) {

                minIndex = j;
            }
        }

        swap(result[i], result[minIndex]);
    }

    return result;
}

void sort_string_inplace(string& str, int n = -1) {
    int length = str.length();

    if (n < 0 || n > length)
        n = length;

    // Same sorting logic, but here we are not copying the oiriginal string rather we are sorting the original one 

    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;

        for (int j = i + 1; j < n; j++) {

            if (tolower(str[j]) < tolower(str[minIndex])) {

                minIndex = j;

            }

        }

        swap(str[i], str[minIndex]);
    }
}

int main() {
    string str;
    int n;
    cout << "Enter a string: ";
    while (!(getline(cin, str)) || str == "")
    {
        cout << "Invalid input! Please enter a valid string: ";
        cin.clear();
    }

    cout << "Enter number of characters to sort (negative for all): ";

    while (!(cin >> n) || cin.fail())
    {
        cout << "Invalid size.Enter an integer." << endl;
        cin.clear();
        cin.ignore(1000, '\n');
    }
    string sortedStr = sort_string(str, n);

    sort_string_inplace(str, n);
    cout << "Sorted string (new): \t\t" << sortedStr << endl;
    cout << "Sorted string (in place): \t" << str << endl;
    return 0;
}
