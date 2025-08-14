#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <map>
#include <set>
using namespace std;

class Grammar {
    vector<string> nts;
    map<string, vector<string>> prods;
    map<string, set<string>> firsts;
    map<string, set<string>> follows;
    ofstream fout;

public:
    Grammar(const string& inFile, const string& outFile) : fout(outFile) {
        ifstream fin(inFile);
        string line;
        while (getline(fin, line)) {
            stringstream ss(line);
            string nonterminal;
            getline(ss, nonterminal, '-');
            nts.push_back(nonterminal);

            string rhs;
            getline(ss, rhs);
            stringstream ss2(rhs);
            string p;
            while (getline(ss2, p, '|')) {
                prods[nonterminal].push_back(p);
            }
        }

        for (auto &nt : nts) 
        getFirst(nt);
        getFollow();

        for (auto &x : firsts) {
            fout << "first(" << x.first << ") = { ";
            cout << "first(" << x.first << ") = { ";
            for (auto &y : x.second) {
                fout << y << " ";
                cout << y << " ";
            }
            fout << "}\n";
            cout << "}\n";
        }

        for (auto &x : follows) {
            fout << "follow(" << x.first << ") = { ";
            cout << "follow(" << x.first << ") = { ";
            for (auto &y : x.second) {
                fout << y << " ";
                cout << y << " ";
            }
            fout << "}\n";
            cout << "}\n";
        }
    }

private:
    set<string> getFirst(const string& sym) {
        if (!isNT(sym)) return {sym};
        if (firsts.count(sym)) return firsts[sym];

        set<string> res;
        for (auto &p : prods[sym]) {
            vector<string> tokens = split(p, ',');
            bool allEps = true;
            for (auto &t : tokens) {
                set<string> f = getFirst(t);
                for (auto &s : f) if (s != "ε") res.insert(s);
                if (f.find("ε") == f.end()) {
                    allEps = false;
                    break;
                }
            }
            if (allEps) res.insert("ε");
        }
        firsts[sym] = res;
        return res;
    }

    void getFollow() {
        follows[nts[0]].insert("$");
        bool changed;
        do {
            changed = false;
            for (auto &nt : nts) {
                for (auto &p : prods[nt]) {
                    vector<string> rule = split(p, ',');
                    for (size_t i = 0; i < rule.size(); i++) {
                        string B = rule[i];
                        if (!isNT(B)) continue;

                        set<string> after;
                        bool addFollowNT = true;

                        for (size_t j = i + 1; j < rule.size(); j++) {
                            set<string> f = getFirst(rule[j]);
                            bool hasEps = false;
                            for (auto &s : f) {
                                if (s != "ε") after.insert(s);
                                else hasEps = true;
                            }
                            if (!hasEps) {
                                addFollowNT = false;
                                break;
                            }
                        }

                        size_t old = follows[B].size();
                        follows[B].insert(after.begin(), after.end());
                        if (follows[B].size() != old) changed = true;

                        if (addFollowNT) {
                            old = follows[B].size();
                            follows[B].insert(follows[nt].begin(), follows[nt].end());
                            if (follows[B].size() != old) changed = true;
                        }
                    }
                }
            }
        } while (changed);
    }

    vector<string> split(const string &str, char delim) {
        vector<string> result;
        stringstream ss(str);
        string item;
        while (getline(ss, item, delim)) result.push_back(item);
        return result;
    }

    bool isNT(const string& s) {
        for (auto &x : nts) if (x == s) return true;
        return false;
    }
};

int main() {
    Grammar g("input.txt", "output.txt");
    return 0;
}
