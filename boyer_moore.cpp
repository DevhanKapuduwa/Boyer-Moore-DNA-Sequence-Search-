#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

// Size of the alphabet (ASCII characters)
#define ALPHABET_SIZE 256 

// Preprocessing step: Fills the bad character array
void badCharHeuristic(string str, int size, int badchar[ALPHABET_SIZE]) {
    // Initialize all occurrences to -1
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        badchar[i] = -1;
    }
    // Fill the actual value of the last occurrence of a character
    for (int i = 0; i < size; i++) {
        badchar[(int)str[i]] = i;
    }
}

// Boyer-Moore Search Algorithm
void searchBM(string text, string pat) {
    int m = pat.size();
    int n = text.size();

    // Create the bad character table
    int badchar[ALPHABET_SIZE];
    badCharHeuristic(pat, m, badchar);

    int s = 0; // 's' is the shift of the pattern with respect to text
    vector<int> match_positions; // To store starting indices of matches

    while (s <= (n - m)) {
        int j = m - 1;

        // Keep reducing index j of pattern while characters match from right to left
        while (j >= 0 && pat[j] == text[s + j]) {
            j--;
        }

        // If the pattern is present at the current shift
        if (j < 0) {
            match_positions.push_back(s);
            // Shift the pattern to find the next match in the text
            s += (s + m < n) ? m - badchar[text[s + m]] : 1;
        } else {
            // Shift the pattern so that the bad character in text aligns with its last occurrence in the pattern
            s += max(1, j - badchar[text[s + j]]);
        }
    }

    // Output formatting based on assignment requirements
    if (match_positions.empty()) {
        // If no matches found
        cout << "\nSearch sequence not found\n";
    } else {
        // If matches found, replace matched sequence with dashes '-'
        string result = text;
        for (int pos : match_positions) {
            for (int i = 0; i < m; i++) {
                result[pos + i] = '-';
            }
        }
        cout << "\nMatched Sequence Output:\n";
        cout << result << "\n";
    }
}

int main() {
    // 1. Automatically load the FASTA file from the directory
    ifstream file("sequence.fa"); 
    string text = "";
    string line;

    if (!file.is_open()) {
        cout << "Error: Could not open the FASTA file. Please ensure it is named 'sequence.fa' and in the same directory.\n";
        return 1;
    }

    // 2. The first line in the file provides sequence details while the rest holds the DNA
    bool isFirstLine = true;
    while (getline(file, line)) {
        if (isFirstLine) {
            isFirstLine = false; 
            continue; // Ignore the first line
        }
        // Append the rest of the lines to form the complete DNA sequence
        text += line; 
    }
    file.close();

    // 3. The search sequence should be accepted from the user in run time
    string pattern;
    cout << "Enter the DNA sequence to search: ";
    cin >> pattern;

    // 4. Run the Boyer-Moore Algorithm
    searchBM(text, pattern);

    return 0;
}