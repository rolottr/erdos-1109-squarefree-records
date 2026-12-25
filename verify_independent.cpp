// Independent C++17 verifier for Erdős Problem #1109 squarefree-sumset witnesses.
// Zero third-party dependencies. Checks EVERY pairwise sum a + b (including 2a)
// directly by exact integer trial division (no sieve shared with Python).

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

static bool is_squarefree_trial(long long n) {
    if (n <= 0) return false;
    if (n % 4 == 0) return false;
    for (long long d = 3; d * d <= n; d += 2) {
        if (n % (d * d) == 0) return false;
    }
    return true;
}

struct JsonVal {
    enum Type { J_NULL, J_INT, J_STR, J_ARR, J_OBJ } type = J_NULL;
    long long iv = 0;
    std::string sv;
    std::vector<JsonVal> av;
    std::map<std::string, JsonVal> ov;
};

struct JsonParser {
    const std::string &s;
    size_t pos = 0;
    void skip_ws() {
        while (pos < s.size() && (s[pos] == ' ' || s[pos] == '\n' || s[pos] == '\r' || s[pos] == '\t')) ++pos;
    }
    std::string parse_str() {
        skip_ws();
        if (pos >= s.size() || s[pos] != '"') { std::cerr << "JSON error\n"; std::exit(2); }
        ++pos;
        std::string out;
        while (pos < s.size() && s[pos] != '"') {
            if (s[pos] == '\\') { ++pos; if (pos < s.size()) out.push_back(s[pos++]); }
            else out.push_back(s[pos++]);
        }
        ++pos;
        return out;
    }
    JsonVal parse() {
        skip_ws();
        char c = s[pos];
        if (c == '"') { JsonVal v; v.type = JsonVal::J_STR; v.sv = parse_str(); return v; }
        if (c == '[') {
            ++pos; JsonVal v; v.type = JsonVal::J_ARR; skip_ws();
            if (s[pos] == ']') { ++pos; return v; }
            while (true) {
                v.av.push_back(parse()); skip_ws();
                if (s[pos] == ',') { ++pos; continue; }
                if (s[pos] == ']') { ++pos; break; }
                std::cerr << "JSON arr error\n"; std::exit(2);
            }
            return v;
        }
        if (c == '{') {
            ++pos; JsonVal v; v.type = JsonVal::J_OBJ; skip_ws();
            if (s[pos] == '}') { ++pos; return v; }
            while (true) {
                std::string k = parse_str(); skip_ws();
                if (s[pos] != ':') { std::cerr << "JSON obj error\n"; std::exit(2); }
                ++pos; v.ov[k] = parse(); skip_ws();
                if (s[pos] == ',') { ++pos; continue; }
                if (s[pos] == '}') { ++pos; break; }
                std::cerr << "JSON obj end error\n"; std::exit(2);
            }
            return v;
        }
        size_t start = pos;
        if (s[pos] == '-') ++pos;
        while (pos < s.size() && s[pos] >= '0' && s[pos] <= '9') ++pos;
        JsonVal v; v.type = JsonVal::J_INT; v.iv = std::stoll(s.substr(start, pos - start));
        return v;
    }
};

int main(int argc, char **argv) {
    std::string data_dir = (argc > 1) ? argv[1] : "data";
    std::ifstream in(data_dir + "/witnesses.json");
    if (!in) { std::cerr << "Cannot open witnesses.json\n"; return 2; }
    std::ostringstream ss; ss << in.rdbuf();
    std::string text = ss.str();
    JsonVal root = JsonParser{text, 0}.parse();

    std::map<std::string, std::vector<long long>> wmap;
    long long total_sums = 0;
    int best10 = 0, best30 = 0, best100 = 0;

    for (const auto &w : root.ov.at("witnesses").av) {
        std::string wid = w.ov.at("id").sv;
        long long sz = w.ov.at("size").iv;
        long long mx = w.ov.at("max_element").iv;
        std::vector<long long> A;
        for (const auto &e : w.ov.at("elements").av) A.push_back(e.iv);
        if ((long long)A.size() != sz || A.empty() || A.back() != mx) {
            std::cerr << "VIOLATION: metadata mismatch in " << wid << "\n"; return 10;
        }
        for (size_t i = 0; i < A.size(); ++i) {
            if (A[i] <= 0 || (i > 0 && A[i] <= A[i - 1])) {
                std::cerr << "VIOLATION: non-increasing elements in " << wid << "\n"; return 10;
            }
            for (size_t j = i; j < A.size(); ++j) {
                if (!is_squarefree_trial(A[i] + A[j])) {
                    std::cerr << "VIOLATION: non-squarefree sum " << A[i] << "+" << A[j] << " in " << wid << "\n";
                    return 10;
                }
                ++total_sums;
            }
        }
        int c10 = 0, c30 = 0, c100 = 0;
        for (long long x : A) {
            if (x <= 10000) ++c10;
            if (x <= 30000) ++c30;
            if (x <= 100000) ++c100;
        }
        best10 = std::max(best10, c10);
        best30 = std::max(best30, c30);
        best100 = std::max(best100, c100);
        wmap[wid] = A;
        std::cout << "[C++ OK] " << wid << " |A|=" << A.size() << " max=" << A.back() << "\n";
    }

    const auto &table = root.ov.at("table").av;
    if (table.size() != 155) { std::cerr << "VIOLATION: table size != 155\n"; return 10; }
    for (size_t idx = 0; idx < table.size(); ++idx) {
        long long k = table[idx].ov.at("k").iv;
        long long ub = table[idx].ov.at("upper_bound").iv;
        std::string wid = table[idx].ov.at("witness_id").sv;
        if (k != (long long)(101 + idx) || !wmap.count(wid) || (long long)wmap[wid].size() < k || wmap[wid][k - 1] != ub) {
            std::cerr << "VIOLATION: table entry mismatch at k=" << k << "\n"; return 10;
        }
    }

    std::cout << "CPP_VERDICT: ALL_CHECKS_PASSED"
              << " total_sums_trial_checked=" << total_sums
              << " f10k=" << best10
              << " f30k=" << best30
              << " f100k=" << best100 << "\n";
    return 0;
}
