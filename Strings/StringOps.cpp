#include "StringOps.h"
using namespace std;

// ============================ Q1 ============================
bool equalStrings(const string& s, const string& t)
{
    if (s.length() != t.length())
        return false;               // different lengths: never equal
    for (int i = 0; i < (int)s.length(); i++)
        if (s[i] != t[i])
            return false;           // the first difference decides
    return true;
}

// ============================ Q2 ============================
bool isPrefix(const string& s, const string& t)
{
    int k = (int)s.length();
    if (k > (int)t.length())
        return false;               // s is longer than t
    for (int i = 0; i < k; i++)
        if (s[i] != t[i])           // the FIRST k characters of t
            return false;
    return true;                    // also for the empty string
}

bool isSuffix(const string& s, const string& t)
{
    int k = (int)s.length();
    int n = (int)t.length();
    if (k > n)
        return false;
    for (int i = 0; i < k; i++)
        if (s[i] != t[n - k + i])   // the LAST k characters of t
            return false;
    return true;
}

// ============================ Q3 ============================
int matchLength(const string& text, const string& pattern, int shift)
{
    int n = (int)text.length();
    int m = (int)pattern.length();
    if (shift < 0)
        return 0;
    int j = 0;                      // characters that matched so far
    while (j < m && shift + j < n && text[shift + j] == pattern[j])
        j++;
    return j;                       // j == m: the pattern occurs here
}

// ============================ Q4 ============================
MatchResult naiveSearch(const string& text, const string& pattern)
{
    MatchResult result;
    result.comparisons = 0;
    int n = (int)text.length();
    int m = (int)pattern.length();
    if (m == 0)
        return result;              // nothing to search for
    for (int s = 0; s <= n - m; s++) {          // every possible shift
        int j = matchLength(text, pattern, s);
        if (j == m) {
            result.shifts.push_back(s);         // all m characters match
            result.comparisons += m;
        }
        else {
            result.comparisons += j + 1;        // j matches, 1 mismatch
        }
    }
    return result;
}

// ============================ Q5 ============================
int longestPrefixSuffix(const string& s)
{
    int length = (int)s.length();
    for (int k = length - 1; k >= 1; k--)       // the longest one first
        if (isSuffix(s.substr(0, k), s))        // the prefix of length k
            return k;
    return 0;                       // only the empty string fits
}

// ============================ Q6 ============================
vector<int> computeLPS(const string& pattern)
{
    int m = (int)pattern.length();
    vector<int> lps(m, 0);          // lps[0] = 0 is already right
    int len = 0;                    // length of the prefix that matches
    int i = 1;
    while (i < m) {
        if (pattern[i] == pattern[len]) {
            len++;                  // the matching prefix grows by one
            lps[i] = len;
            i++;
        }
        else if (len > 0) {
            len = lps[len - 1];     // the next shorter prefix; i stays
        }
        else {
            lps[i] = 0;             // nothing fits at position i
            i++;
        }
    }
    return lps;
}

// ============================ Q7 ============================
MatchResult kmpSearch(const string& text, const string& pattern)
{
    MatchResult result;
    result.comparisons = 0;
    int n = (int)text.length();
    int m = (int)pattern.length();
    if (m == 0)
        return result;              // nothing to search for
    vector<int> lps = computeLPS(pattern);
    int i = 0;                      // index in the text: never goes back
    int j = 0;                      // index in the pattern
    while (i < n) {
        result.comparisons++;
        if (text[i] == pattern[j]) {
            i++;
            j++;
            if (j == m) {
                result.shifts.push_back(i - m); // a complete match
                j = lps[m - 1];     // go on: matches may overlap
            }
        }
        else if (j > 0) {
            j = lps[j - 1];         // fall back in the pattern; i stays
        }
        else {
            i++;                    // not even the first character fits
        }
    }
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
