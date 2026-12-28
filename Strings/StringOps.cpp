#include "StringOps.h"
using namespace std;

// ============================ Q1 ============================
bool equalStrings(const string& s, const string& t)
{
    return false;                   // TODO: lengths, then characters
}

// ============================ Q2 ============================
bool isPrefix(const string& s, const string& t)
{
    return false;                   // TODO: the FIRST characters of t
}

bool isSuffix(const string& s, const string& t)
{
    return false;                   // TODO: the LAST characters of t
}

// ============================ Q3 ============================
int matchLength(const string& text, const string& pattern, int shift)
{
    return 0;                       // TODO: count the matching characters
}

// ============================ Q4 ============================
MatchResult naiveSearch(const string& text, const string& pattern)
{
    MatchResult result;
    result.comparisons = 0;
    // TODO: every shift from 0 to n - m, with matchLength
    return result;
}

// ============================ Q5 ============================
int longestPrefixSuffix(const string& s)
{
    return 0;                       // TODO: the longest k that fits
}

// ============================ Q6 ============================
vector<int> computeLPS(const string& pattern)
{
    int m = (int)pattern.length();
    vector<int> lps(m, 0);          // lps[0] = 0 is already right
    // TODO: len, i and the loop with the three cases
    return lps;
}

// ============================ Q7 ============================
MatchResult kmpSearch(const string& text, const string& pattern)
{
    MatchResult result;
    result.comparisons = 0;
    // TODO: lps, i, j and the loop with the three cases
    return result;
}

// ============================ given ============================
// lps[q] = longestPrefixSuffix of the first q + 1 characters
vector<int> lpsByDefinition(const string& pattern)
{
    vector<int> lps;
    for (int q = 0; q < (int)pattern.length(); q++) {
        int value = longestPrefixSuffix(pattern.substr(0, q + 1));
        lps.push_back(value);
    }
    return lps;
}
