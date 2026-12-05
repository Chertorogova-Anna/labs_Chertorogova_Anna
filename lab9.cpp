#include <iostream>
#include <clocale>
#include <fstream>
#include <string>
#include <sstream>
using namespace std;

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    ofstream outfile("f1.txt");
    outfile << "Hello world" << endl;
    outfile << "Today I went to school" << endl;
    outfile << "It was fun" << endl;
    outfile << "We played with friends" << endl;
    outfile << "I'm hungry" << endl;
    outfile << "We playing in brawl stars" << endl;
    outfile << "Today" << endl;
    outfile << "I'm at home" << endl;
    outfile << "It was so boring" << endl;
    outfile << "People" << endl;
    outfile.close();


    ifstream infile("f1.txt");
    ofstream in2file("f2.txt");
    
    if (!infile.is_open() || !in2file.is_open()) {
        cout << "File error!" << endl;
        return 1;
    }
    string s;
    string vowels = "aeiouyAEIOUY";
    while(getline(infile, s)) { 
        int k = 1;
        if (s.length() == 0) k = 0;
        for (int i = 0; i < s.length(); i++) {
            if (s[i] == ' ') {
                k++;
            }
        }
        if (k >= 2) {
            in2file << s << endl;
        }
        stringstream ss(s);
        string word;
        string best_word = "";
        int max_gl = 0;
        while (ss >> word) { 
            int c = 0; 
            for (int i = 0; i < word.length(); i++) {
                if (vowels.find(word[i]) != string::npos) {
                    c++;   
                }
            }
            if (c > max_gl) {
                max_gl = c;
                best_word = word;
            }
        } 
        if (best_word != "") {
            cout  << s << "\" -> Most vowel word: \"" << best_word << "\" (vowels: " << max_gl << ")" << endl;
        }
    }
    infile.close();
    in2file.close();
    cout << "\n--- Content of f2.txt: ---" << endl;
    ifstream checkfile("f2.txt");
    while (getline(checkfile, s)) {
        cout << s << endl;
    }
    checkfile.close();
    return 0;
}
