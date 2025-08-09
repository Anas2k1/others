/*******************************************************
 * Program 1: Remove Single-line and Multi-line Comments
 * -----------------------------------------------------
 * Takes user input (multiple lines) until "END" is entered
 * and removes both // single-line and /* multi-line * / comments.
 *******************************************************/

#include <iostream>
#include <string>
using namespace std;

int main() {
    string input, code = "";
    string line;

    cout << "Enter your code (type END to finish):\n";

    // Take multiline input from user until they type "END"
    while (getline(cin, line)) {
        if (line == "END") break;
        code += line + "\n";
    }

    string result = "";
    bool inSingleComment = false;
    bool inMultiComment = false;

    for (size_t i = 0; i < code.length(); i++) {
        if (inSingleComment) {
            if (code[i] == '\n') {
                inSingleComment = false;
                result += '\n';
            }
        }
        else if (inMultiComment) {
            if (code[i] == '*' && code[i + 1] == '/') {
                inMultiComment = false;
                i++;
            }
        }
        else {
            if (code[i] == '/' && code[i + 1] == '/') {
                inSingleComment = true;
                i++;
            }
            else if (code[i] == '/' && code[i + 1] == '*') {
                inMultiComment = true;
                i++;
            }
            else {
                result += code[i];
            }
        }
    }

    cout << "\nCode without comments:\n";
    cout << result;

    return 0;
}


/*******************************************************
 * PROGRAM 2: COMPUTE FIRST SET
 * -----------------------------------------------------
 * Computes FIRST sets for a given grammar.
 *******************************************************/

#include <bits/stdc++.h>
using namespace std;

map<char, set<char>> firstSet;
map<char, vector<string>> productions;
set<char> visited;

void findFirst(char nonTerminal) {
    if (visited.count(nonTerminal)) return;
    visited.insert(nonTerminal);

    for (string prod : productions[nonTerminal]) {
        if (!isupper(prod[0]) || prod[0] == '#') {
            firstSet[nonTerminal].insert(prod[0]);
        } else {
            for (int i = 0; i < prod.size(); i++) {
                char symbol = prod[i];

                if (isupper(symbol)) {
                    findFirst(symbol);
                    for (char f : firstSet[symbol]) {
                        if (f != '#')
                            firstSet[nonTerminal].insert(f);
                    }
                    if (firstSet[symbol].count('#'))
                        continue;
                    else
                        break;
                } else {
                    firstSet[nonTerminal].insert(symbol);
                    break;
                }
            }
        }
    }
}

int main() {
    productions['E'] = {"TX"};
    productions['X'] = {"+TX", "#"};
    productions['T'] = {"FY"};
    productions['Y'] = {"*FY", "#"};
    productions['F'] = {"(E)", "i"};

    cout << "\nFIRST sets are:\n";

    for (auto p : productions) {
        findFirst(p.first);
    }

    for (auto p : firstSet) {
        cout << "FIRST(" << p.first << ") = { ";
        for (char f : p.second) {
            cout << f << " ";
        }
        cout << "}\n";
    }

    return 0;
}


/*******************************************************
 * PROGRAM 3: COMPUTE FOLLOW SET
 * -----------------------------------------------------
 * Computes FOLLOW sets for a given grammar.
 *******************************************************/

#include <iostream>
#include <map>
#include <set>
#include <vector>
using namespace std;

map<char, vector<string>> productions;
map<char, set<char>> firstSet;
map<char, set<char>> followSet;
set<char> visitedFirst;
char startSymbol = 'E';

void findFirst(char nonTerminal);

void computeFirstSets() {
    for (auto p : productions) {
        findFirst(p.first);
    }
}

void findFirst(char nonTerminal) {
    if (visitedFirst.count(nonTerminal)) return;
    visitedFirst.insert(nonTerminal);

    for (string prod : productions[nonTerminal]) {
        if (!isupper(prod[0]) || prod[0] == '#') {
            firstSet[nonTerminal].insert(prod[0]);
        } else {
            for (int i = 0; i < prod.size(); i++) {
                char symbol = prod[i];

                if (isupper(symbol)) {
                    findFirst(symbol);
                    for (char f : firstSet[symbol]) {
                        if (f != '#')
                            firstSet[nonTerminal].insert(f);
                    }
                    if (firstSet[symbol].count('#'))
                        continue;
                    else
                        break;
                } else {
                    firstSet[nonTerminal].insert(symbol);
                    break;
                }
            }
        }
    }
}

void findFollow(char nonTerminal) {
    for (auto p : productions) {
        char lhs = p.first;
        for (string rhs : p.second) {
            for (size_t i = 0; i < rhs.length(); ++i) {
                if (rhs[i] == nonTerminal) {
                    if (i + 1 < rhs.length()) {
                        char next = rhs[i + 1];

                        if (isupper(next)) {
                            for (char f : firstSet[next]) {
                                if (f != '#')
                                    followSet[nonTerminal].insert(f);
                            }
                            if (firstSet[next].count('#')) {
                                if (nonTerminal != lhs)
                                    findFollow(lhs);
                                for (char f : followSet[lhs]) {
                                    followSet[nonTerminal].insert(f);
                                }
                            }
                        } else {
                            followSet[nonTerminal].insert(next);
                        }
                    } else {
                        if (nonTerminal != lhs) {
                            findFollow(lhs);
                            for (char f : followSet[lhs]) {
                                followSet[nonTerminal].insert(f);
                            }
                        }
                    }
                }
            }
        }
    }
}

int main() {
    productions['E'] = {"TX"};
    productions['X'] = {"+TX", "#"};
    productions['T'] = {"FY"};
    productions['Y'] = {"*FY", "#"};
    productions['F'] = {"(E)", "i"};

    computeFirstSets();
    followSet[startSymbol].insert('$');

    for (auto p : productions) {
        findFollow(p.first);
    }

    cout << "\nFOLLOW sets:\n";
    for (auto p : followSet) {
        cout << "FOLLOW(" << p.first << ") = { ";
        for (char f : p.second) {
            cout << f << " ";
        }
        cout << "}\n";
    }

    return 0;
}



/*******************************************************
 * PROGRAM 4: LEFT FACTORING
 * -----------------------------------------------------
 * Performs left factoring on a given grammar.
 *******************************************************/

#include <iostream>
#include <map>
#include <vector>
#include <set>
#include <algorithm>
using namespace std;

map<char, vector<string>> grammar;
map<char, vector<string>> factoredGrammar;
char nextNonTerminal = 'Z';

// Find common prefix among productions
string getCommonPrefix(vector<string>& v) {
    if (v.empty()) return "";
    string prefix = v[0];
    for (int i = 1; i < v.size(); i++) {
        int j = 0;
        while (j < prefix.size() && j < v[i].size() && prefix[j] == v[i][j])
            j++;
        prefix = prefix.substr(0, j);
        if (prefix == "") break;
    }
    return prefix;
}

// Perform left factoring for a non-terminal
void leftFactor(char nonTerminal) {
    vector<string> prods = grammar[nonTerminal];
    map<string, vector<string>> grouped;

    // Group productions by their first character
    for (string prod : prods) {
        grouped[prod.substr(0, 1)].push_back(prod);
    }

    bool changed = false;

    for (auto group : grouped) {
        vector<string> samePrefixProds = group.second;

        if (samePrefixProds.size() <= 1) {
            factoredGrammar[nonTerminal].push_back(samePrefixProds[0]);
        } else {
            string prefix = getCommonPrefix(samePrefixProds);
            changed = true;

            // Create new non-terminal
            char newNT = nextNonTerminal--;
            factoredGrammar[nonTerminal].push_back(prefix + newNT);

            vector<string> newProds;
            for (string prod : samePrefixProds) {
                string suffix = prod.substr(prefix.length());
                if (suffix == "") suffix = "#"; // Epsilon
                newProds.push_back(suffix);
            }

            grammar[newNT] = newProds;
            leftFactor(newNT); // Recursive factoring
        }
    }

    if (!changed) {
        factoredGrammar[nonTerminal] = grammar[nonTerminal];
    }
}

int main() {
    grammar['A'] = {"abcd", "abef", "ag"};

    cout << "Original Grammar:\n";
    for (auto p : grammar) {
        cout << p.first << " → ";
        for (int i = 0; i < p.second.size(); i++) {
            cout << p.second[i];
            if (i != p.second.size() - 1) cout << " | ";
        }
        cout << endl;
    }

    leftFactor('A');

    cout << "\nLeft Factored Grammar:\n";
    for (auto p : factoredGrammar) {
        cout << p.first << " → ";
        for (int i = 0; i < p.second.size(); i++) {
            cout << p.second[i];
            if (i != p.second.size() - 1) cout << " | ";
        }
        cout << endl;
    }

    return 0;
}



/*******************************************************
 * PROGRAM 5: REMOVE LEFT RECURSION
 * -----------------------------------------------------
 * Removes immediate left recursion from a given grammar.
 *******************************************************/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {
    char nonTerminal = 'A';
    vector<string> productions = {"Aa", "Ab", "c", "d"};

    vector<string> alpha; // Left-recursive parts
    vector<string> beta;  // Non-left-recursive parts

    // Separate alpha and beta
    for (string prod : productions) {
        if (prod[0] == nonTerminal) {
            alpha.push_back(prod.substr(1)); // Remove left recursion
        } else {
            beta.push_back(prod);
        }
    }

    if (alpha.empty()) {
        cout << "No left recursion found.\n";
        cout << nonTerminal << " → ";
        for (int i = 0; i < productions.size(); i++) {
            cout << productions[i];
            if (i != productions.size() - 1) cout << " | ";
        }
        cout << endl;
    } else {
        char newNT = nonTerminal + 1;

        cout << "Left recursion removed grammar:\n";
        cout << nonTerminal << " → ";
        for (int i = 0; i < beta.size(); i++) {
            cout << beta[i] << newNT;
            if (i != beta.size() - 1) cout << " | ";
        }
        cout << endl;

        cout << newNT << " → ";
        for (int i = 0; i < alpha.size(); i++) {
            cout << alpha[i] << newNT << " | ";
        }
        cout << "#\n"; // Epsilon
    }

    return 0;
}


/*******************************************************
 * PROGRAM 6: PREDICTIVE PARSING TABLE
 * -----------------------------------------------------
 * Builds and displays the predictive parsing table
 * for a given grammar.
 *******************************************************/

#include <iostream>
#include <map>
#include <set>
#include <vector>
#include <sstream>
#include <iomanip>
using namespace std;

map<char, vector<string>> productions;
map<char, set<char>> firstSet, followSet;
map<pair<char, char>, string> parsingTable;
set<char> visitedFirst;
char startSymbol = 'E';

// Compute FIRST set
void findFirst(char nonTerminal) {
    if (visitedFirst.count(nonTerminal)) return;
    visitedFirst.insert(nonTerminal);

    for (string prod : productions[nonTerminal]) {
        if (!isupper(prod[0]) || prod[0] == '#') {
            firstSet[nonTerminal].insert(prod[0]);
        } else {
            for (int i = 0; i < prod.size(); ++i) {
                char symbol = prod[i];
                if (isupper(symbol)) {
                    findFirst(symbol);
                    for (char f : firstSet[symbol]) {
                        if (f != '#') firstSet[nonTerminal].insert(f);
                    }
                    if (firstSet[symbol].count('#')) continue;
                    else break;
                } else {
                    firstSet[nonTerminal].insert(symbol);
                    break;
                }
            }
        }
    }
}

// Compute FOLLOW set
void findFollow(char nonTerminal) {
    for (auto p : productions) {
        char lhs = p.first;
        for (string rhs : p.second) {
            for (size_t i = 0; i < rhs.size(); ++i) {
                if (rhs[i] == nonTerminal) {
                    if (i + 1 < rhs.size()) {
                        char next = rhs[i + 1];
                        if (isupper(next)) {
                            for (char f : firstSet[next]) {
                                if (f != '#')
                                    followSet[nonTerminal].insert(f);
                            }
                            if (firstSet[next].count('#')) {
                                if (nonTerminal != lhs)
                                    findFollow(lhs);
                                for (char f : followSet[lhs]) {
                                    followSet[nonTerminal].insert(f);
                                }
                            }
                        } else {
                            followSet[nonTerminal].insert(next);
                        }
                    } else {
                        if (nonTerminal != lhs) {
                            findFollow(lhs);
                            for (char f : followSet[lhs]) {
                                followSet[nonTerminal].insert(f);
                            }
                        }
                    }
                }
            }
        }
    }
}

// Build predictive parsing table
void buildParsingTable() {
    for (auto p : productions) {
        char nt = p.first;
        for (string prod : p.second) {
            set<char> firsts;

            if (!isupper(prod[0]) || prod[0] == '#') {
                firsts.insert(prod[0]);
            } else {
                for (int i = 0; i < prod.size(); i++) {
                    char sym = prod[i];
                    if (isupper(sym)) {
                        for (char f : firstSet[sym]) {
                            if (f != '#') firsts.insert(f);
                        }
                        if (firstSet[sym].count('#')) continue;
                        else break;
                    } else {
                        firsts.insert(sym);
                        break;
                    }
                }
            }

            for (char t : firsts) {
                if (t != '#')
                    parsingTable[{nt, t}] = prod;
            }

            if (firsts.count('#')) {
                for (char f : followSet[nt]) {
                    parsingTable[{nt, f}] = prod;
                }
            }
        }
    }
}

// Display parsing table
void displayTable() {
    set<char> terminals = {'+', '*', '(', ')', 'i', '$'};

    cout << "\nPredictive Parsing Table:\n";
    cout << setw(6) << " ";
    for (char t : terminals) cout << setw(8) << t;
    cout << "\n";

    for (auto nt : productions) {
        cout << setw(6) << nt.first;
        for (char t : terminals) {
            auto key = make_pair(nt.first, t);
            if (parsingTable.count(key))
                cout << setw(8) << nt.first + string("→") + parsingTable[key];
            else
                cout << setw(8) << " ";
        }
        cout << "\n";
    }
}

int main() {
    productions['E'] = {"TX"};
    productions['X'] = {"+TX", "#"};
    productions['T'] = {"FY"};
    productions['Y'] = {"*FY", "#"};
    productions['F'] = {"(E)", "i"};

    for (auto p : productions) findFirst(p.first);

    followSet[startSymbol].insert('$');
    for (auto p : productions) findFollow(p.first);

    buildParsingTable();
    displayTable();

    return 0;
}
