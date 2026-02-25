//***********************************************************************************
// CSCI 3333 Spring 2026
// Instructor: Dr. Andres Figueroa
// Programming Assignment 1: KMP string matching with wildcard characters
// Students Name and SID#: Daniel Perez-Rodriguez 20620585
//
//***********************************************************************************

#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

// Wildcard match helper
bool matchtext(char p, char t) {
    return (p == '?' || p == t);
}

void computeLPSArray(char* pat, int M, int* lps);

// Prints occurrences of pat[] in txt[]
int KMPSearch(char* pat, char* txt)
{
    int occ = 0;
    int M = strlen(pat);
    int N = strlen(txt);

    int lps[M];
    computeLPSArray(pat, M, lps);

    cout << "lps = [";
    for (int i = 0; i < M; i++) {
        cout << lps[i];
        if (i < M - 1) cout << ",";
    }
    cout << "]" << endl;

    int i = 0; // index for txt
    int j = 0; // index for pat

    while (i < N) {

        if (j < M && matchtext(pat[j], txt[i])) {
            i++;
            j++;
        }

        if (j == M) {
            cout << "Found pattern \"" 
                 << string(txt + i - j, M)
                 << "\" at index " << (i - j) << endl;
            occ++;
            j = lps[j - 1];
        }
        else if (i < N && j < M && !matchtext(pat[j], txt[i])) {
            if (j != 0)
                j = lps[j - 1];
            else
                i++;
        }
    }

    return occ;
}

// Fills lps[] for given pattern pat[0..M-1]

void computeLPSArray(char* pat, int M, int* lps)
{
    int len = 0;
    lps[0] = 0;

    int i = 1;
    while (i < M) {

        // STRICT matching for LPS:
        // literal == literal OR ? == ?
        if (pat[i] == pat[len] ||
            (pat[i] == '?' && pat[len] == '?')) {

            len++;
            lps[i] = len;
            i++;
        }
        else {
            if (len != 0)
                len = lps[len - 1];
            else {
                lps[i] = 0;
                i++;
            }
        }
    }
}

// Driver program
int main()
{
    ifstream book("Frankenstein.txt");
    if (!book.is_open()) {
        cerr << "Error opening the file!" << endl;
        return 1;
    }

    string text((istreambuf_iterator<char>(book)),
                 istreambuf_iterator<char>());
    book.close();

    string pattern;
    cout << "Enter the pattern to search for: ";
    cin >> pattern;

    char* pat = (char*)pattern.c_str();
    char* txt = (char*)text.c_str();

    int occ = KMPSearch(pat, txt);

    cout << "The pattern \"" << pat << "\" was found "
         << occ << " times." << endl;

    return 0;
}

// Big Theta(m) preprocessing time
// Overall running time: O(n)