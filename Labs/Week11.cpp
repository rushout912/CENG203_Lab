#include "Labs.h"
#include "../Strings/StringOps.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
using namespace std;

// Prints a list of numbers, or "none" for an empty list
void w11List(const vector<int>& values)
{
    if (values.empty())
        cout << " none";
    for (int x : values)
        cout << " " << x;
}

// One line per search: where the pattern occurs, and the work
void w11Search(const char* label, const MatchResult& r)
{
    cout << label << " shifts:";
    w11List(r.shifts);
    cout << "   comparisons: " << r.comparisons << endl;
}

// One row of the table of Q7: the same search with both algorithms
void w11Compare(const char* label, const string& text,
    const string& pattern)
{
    MatchResult naive = naiveSearch(text, pattern);
    MatchResult kmp = kmpSearch(text, pattern);
    bool same = (naive.shifts == kmp.shifts);
    cout << "[Q7] " << label << setw(7) << naive.comparisons << setw(7)
        << kmp.comparisons << "   same shifts: " << same << endl;
}

void runWeek11()
{
    cout << "--- Week 11: String Processing and Searching ---" << endl;
    cout << boolalpha;

    // ---------- Q1: strings in C++ ----------
    string s = "Data Structures";
    int size = (int)s.length();
    cout << "[Q1] s = [" << s << "]  length " << size << "  first "
        << s[0] << "  last " << s[size - 1] << endl;
    string longer = s + " Lab";
    string part = s.substr(5, 6);
    cout << "[Q1] s + [ Lab] = [" << longer << "]   s.substr(5, 6) = ["
        << part << "]" << endl;
    bool e1 = equalStrings("Thing 1", "Thing 1");
    bool e2 = equalStrings("Thing 1", "Thing 2");
    bool e3 = equalStrings("Thing", "Thing 1");
    cout << "[Q1] equalStrings  (Thing 1, Thing 1): " << e1 << endl;
    cout << "[Q1] equalStrings  (Thing 1, Thing 2): " << e2
        << "   (Thing, Thing 1): " << e3 << endl;
    char a[] = "Thing 1";           // two different arrays ...
    char b[] = "Thing 1";           // ... that hold the same characters
    const char* pa = a;
    const char* pb = b;
    bool sameAddress = (pa == pb);  // this is what a == b would compare
    bool sameText = equalStrings(a, b);
    cout << "[Q1] char arrays: == says " << sameAddress
        << ", equalStrings says " << sameText << endl;

    // ---------- Q2: prefix and suffix ----------
    string w = "ababd";
    cout << "[Q2] prefixes of " << w << ":";
    for (int k = 0; k <= (int)w.length(); k++)
        cout << " [" << w.substr(0, k) << "]";
    cout << endl;
    cout << "[Q2] suffixes of " << w << ":";
    for (int k = 0; k <= (int)w.length(); k++)
        cout << " [" << w.substr(k) << "]";
    cout << endl;
    string pm = "Pattern matching";
    bool p1 = isPrefix("Patter", pm);
    bool p2 = isPrefix("matching", pm);
    bool p3 = isPrefix("Patrick", pm);
    bool p4 = isPrefix("", pm);
    cout << "[Q2] isPrefix  Patter: " << p1 << "  matching: " << p2
        << "  Patrick: " << p3 << "  empty: " << p4 << endl;
    bool s1 = isSuffix("ing", pm);
    bool s2 = isSuffix("tern", pm);
    bool s3 = isSuffix("ring", pm);
    bool s4 = isSuffix(pm, "ing");
    cout << "[Q2] isSuffix  ing: " << s1 << "  tern: " << s2
        << "  ring: " << s3 << "  too long: " << s4 << endl;

    // ---------- Q3: one alignment ----------
    string text = "ABABDABACDABABCABAB";
    string pattern = "ABABC";
    cout << "[Q3] text    " << text << "  (n = " << text.length() << ")"
        << endl;
    cout << "[Q3] pattern " << pattern << "  (m = " << pattern.length()
        << ")" << endl;
    const int tryAt[] = { 0, 1, 2, 5, 10, 15 };
    cout << "[Q3] matchLength at shift 0, 1, 2, 5, 10, 15:";
    for (int shift : tryAt) {
        int j = matchLength(text, pattern, shift);
        cout << " " << j;
    }
    cout << endl;

    // ---------- Q4: the naive search ----------
    string run(10, 'A');                        // AAAAAAAAAA
    string longRun(1000, 'A');
    string almost = string(9, 'A') + "B";       // AAAAAAAAAB
    MatchResult found = naiveSearch(text, pattern);
    w11Search("[Q4] ABABC in the text  :", found);
    found = naiveSearch("HELLO WORLD", "LO");
    w11Search("[Q4] LO in HELLO WORLD  :", found);
    found = naiveSearch("ABABABA", "ABA");
    w11Search("[Q4] ABA in ABABABA     :", found);
    found = naiveSearch(run, "AAAB");
    w11Search("[Q4] AAAB in 10 x A     :", found);
    found = naiveSearch(run, "XYZ");
    w11Search("[Q4] XYZ in 10 x A      :", found);
    found = naiveSearch(run, "AAA");
    w11Search("[Q4] AAA in 10 x A      :", found);
    found = naiveSearch("AB", pattern);
    w11Search("[Q4] ABABC in AB        :", found);
    found = naiveSearch(longRun, almost);
    w11Search("[Q4] 9 x A + B in 1000 x A:", found);

    // ---------- Q5: the LPS table by definition ----------
    const char* words[] = { "ABAB", "ABABC", "AAAA", "ABCAB", "A" };
    cout << "[Q5] longestPrefixSuffix:";
    for (const char* word : words) {
        int k = longestPrefixSuffix(word);
        cout << "  " << word << " " << k;
    }
    cout << endl;
    vector<int> slow = lpsByDefinition("ABABC");
    cout << "[Q5] by definition, ABABC    :";
    w11List(slow);
    cout << endl;
    slow = lpsByDefinition("ACABACACD");
    cout << "[Q5] by definition, ACABACACD:";
    w11List(slow);
    cout << endl;

    // ---------- Q6: the LPS table in one pass ----------
    const char* patterns[] = { "ABABC", "ACABACACD", "AAAAB", "ABABB" };
    for (const char* p : patterns) {
        vector<int> fast = computeLPS(p);
        bool same = (fast == lpsByDefinition(p));
        cout << "[Q6] computeLPS " << setw(9) << p << ":";
        w11List(fast);
        cout << "   as by definition: " << same << endl;
    }

    // ---------- Q7: KMP, and the comparison ----------
    found = kmpSearch(text, pattern);
    w11Search("[Q7] kmp: ABABC in the text:", found);
    found = kmpSearch("ABABABA", "ABA");
    w11Search("[Q7] kmp: ABA in ABABABA   :", found);
    cout << "[Q7] comparisons             naive    kmp" << endl;
    w11Compare("ABABC in the text     ", text, pattern);
    w11Compare("AAAB in 10 x A        ", run, "AAAB");
    w11Compare("AAA in 10 x A         ", run, "AAA");
    w11Compare("XYZ in 10 x A         ", run, "XYZ");
    w11Compare("AABAB in AABAABAB     ", "AABAABAB", "AABAB");
    w11Compare("9 x A + B in 1000 x A ", longRun, almost);
    w11Compare("SIMPLE in a sentence  ", "THIS IS A SIMPLE EXAMPLE",
        "SIMPLE");
}
