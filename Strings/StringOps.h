#pragma once
#include <string>
#include <vector>

// Week 11: string operations and pattern matching.
// The text T has n characters, the pattern P has m characters. P occurs
// in T with SHIFT s if T[s], T[s+1], ..., T[s+m-1] are exactly the
// characters of P - the pattern starts at index s of the text.

// What a search reports
struct MatchResult
{
    std::vector<int> shifts;        // every shift at which P occurs
    int comparisons;                // character comparisons made
};

bool equalStrings(const std::string& s, const std::string& t);      // Q1

bool isPrefix(const std::string& s, const std::string& t);          // Q2
bool isSuffix(const std::string& s, const std::string& t);          // Q2

int  matchLength(const std::string& text, const std::string& pattern,
    int shift);                                        // Q3
MatchResult naiveSearch(const std::string& text,
    const std::string& pattern);                // Q4

int  longestPrefixSuffix(const std::string& s);                     // Q5
std::vector<int> lpsByDefinition(const std::string& pattern);   // given
std::vector<int> computeLPS(const std::string& pattern);            // Q6
MatchResult kmpSearch(const std::string& text,
    const std::string& pattern);                  // Q7
