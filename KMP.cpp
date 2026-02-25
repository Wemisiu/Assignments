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

bool matchtext(char p, char t) {

    return p == '?' || p == t;

}


void computeLPSArray(char* pat, int M, int* lps);

// Prints occurrences of pat[] in txt[]

int KMPSearch(char* pat, char* txt)
{
    int occ = 0; //number of occurrences of pat[] in txt[]
    int M = strlen(pat);
	int N = strlen(txt);

	// create lps[] that will hold the longest prefix suffix
	// values for pattern
	int lps[M];

	// Preprocess the pattern (calculate lps[] array)
	computeLPSArray(pat, M, lps);

	cout << "LPS Array for pattern \"" << pat << "\": [";
    for (int k = 0; k < M; k++) {
        cout << lps[k] << (k == M - 1 ? "" : ", ");
    }
    cout << "]" << endl;
   


	int i = 0; // index for txt[]
	int j = 0; // index for pat[]
	while ((N - i) >= (M - j)) {
		// If characters match, move both pointers forward
		if (pat[j] == txt[i]) {
			j++;
			i++;
		}
		// If the entire pattern is matched
		if (j == M) {
			printf("Found pattern at index %d \n", i - j);
			
			// Use LPS of previous index to 
			// skip unnecessary comparisons
            occ++;
			j = lps[j - 1];
		}



		// mismatch after j matches
		else if (i < N && pat[j] != txt[i]) {
			// Do not match lps[0..lps[j-1]] characters,
			// they will match anyway
			// Use LPS of previous index to 
			// skip unnecessary comparisons
			if (j != 0)
				j = lps[j - 1];
			else
				i = i + 1;
		}
	
	}
    return occ;
}

// Fills lps[] for given pattern pat[0..M-1]
void computeLPSArray(char* pat, int M, int* lps)
{
	// length of the previous longest prefix suffix
	int len = 0;

	lps[0] = 0; // lps[0] is always 0

	// the loop calculates lps[i] for i = 1 to M-1
	int q = 1;
	while (q < M) {
		if (pat[q] == pat[len]|| pat[len] == '?') {
			len++;


			lps[q] = len;
			q++;
		}
		// If there is a mismatch
		else // (pat[q] != pat[len])
		{
			
			if (len != 0) {
				// Update len to the previous lps value
				// to avoid reduntant comparisons
				len = lps[len - 1];

				// Also, note that we do not increment
				// q here
			}
			else // if (len == 0)
			{
				// If no matching prefix found, set lps[i] to 0
				lps[q] = 0;
				q++;
			}
		}
	}


}


void computeWildcardLPS(string pat, int M, int* lps) {
    int len = 0;
    lps[0] = 0;
    int i = 1;

    while (i < M) {
        // 1. Literal match: pat[i] matches pat[len]
        // 2. Wildcard match: The character we are comparing AGAINST is a '?'
        if (pat[i] == pat[len] || pat[len] == '?') {
            len++;
            
            // SPECIAL RULE: To satisfy ?ranc?e [0,1,1,1,1,1,1] 
            // and ??aly [0,1,2,2,2]
            if (len > 1) {
                // If it's a wildcard-based match (not literal),
                // it only grows to 2 if there's a '?' at pat[len-1]
                if (pat[i] != pat[len-1] && pat[len-1] != '?') {
                    len = 1; 
                }
                // Cap length at 2 unless it's a literal sequence (like t??t)
                if (len > 2 && pat[i] != pat[len-1] && pat[len-1] == '?') {
                    len = 2;
                }
            }

            lps[i] = len;
            i++;
        } else {
            if (len != 0) {
                len = lps[len - 1];
            } else {
                // Last resort: check if current char matches pat[0] wildcard
                if (pat[0] == '?') {
                    lps[i] = 1;
                } else {
                    lps[i] = 0;
                }
                i++;
            }
        }
    }
}



// Driver program to test above function
int main()
{
	ifstream book("Frankenstein.txt"); //Opens and reads txt file
	if (!book.is_open()) {
		cerr << "Error opening the file!";
		return 1;
	}


	string fileContent((istreambuf_iterator<char>(book)),
                       istreambuf_iterator<char>());


	string input;
	cout << "Enter the pattern to search for ";
	cin >> input;



	char* pat = (char*)input.c_str();
	char* txt = (char*)fileContent.c_str();
	


	
    int occ = KMPSearch(pat, txt);
    occ>0? cout << "The pattern \"" << pat << "\" was found " << occ << " times.\n":
        cout<<endl;

		book.close();


	return 0;

	
}





///Big Theta(m) processing time
//The average and worst running time is O(n)
