#include <bits/stdc++.h>
using namespace std;

struct Student {
    string name;
    char gender; // 'M' or 'F'
    int klass;   // class number 1..20
    int score[9];
    int avg;     // floor average of 9 courses
};

static inline int calc_avg(const int s[9]) {
    long long sum = 0;
    for (int i = 0; i < 9; ++i) sum += s[i];
    return (int)(sum / 9);
}

// We keep students in a vector; map from name -> index.
// Ranking set stores indices with comparator referencing students vector.

vector<Student> students; // stable storage

struct RankComp {
    bool operator()(int a, int b) const {
        if (a == b) return false;
        const Student &sa = students[a];
        const Student &sb = students[b];
        if (sa.avg != sb.avg) return sa.avg > sb.avg; // higher first
        for (int i = 0; i < 9; ++i) {
            if (sa.score[i] != sb.score[i]) return sa.score[i] > sb.score[i];
        }
        return sa.name < sb.name; // lexicographically smaller first
    }
};

unordered_map<string, int> name2idx; // name -> index in students
set<int, RankComp> ranking;           // dynamic ranking order (updated on UPDATE)
vector<int> index2rank;               // cached rank per index after FLUSH/START
vector<int> last_order;               // cached leaderboard order (indices) after FLUSH/START

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string cmd;
    bool started = false;

    while (cin >> cmd) {
        if (cmd == "ADD") {
            string name; char gender_char; int klass; int sc[9];
            cin >> name >> gender_char >> klass;
            for (int i = 0; i < 9; ++i) cin >> sc[i];
            if (started) {
                cout << "[Error]Cannot add student now." << '\n';
                continue;
            }
            if (name2idx.count(name)) {
                cout << "[Error]Add failed." << '\n';
                continue;
            }
            Student st;
            st.name = name;
            st.gender = gender_char;
            st.klass = klass;
            for (int i = 0; i < 9; ++i) st.score[i] = sc[i];
            st.avg = calc_avg(st.score);
            int idx = (int)students.size();
            students.push_back(st);
            name2idx[name] = idx;
        } else if (cmd == "START") {
            if (!started) {
                ranking.clear();
                int n = (int)students.size();
                for (int i = 0; i < n; ++i) ranking.insert(i);
                // build cached ranks
                index2rank.assign(students.size(), 0);
                last_order.clear();
                last_order.reserve(ranking.size());
                int r = 1;
                for (int idx : ranking) {
                    index2rank[idx] = r++;
                    last_order.push_back(idx);
                }
                started = true;
            } else {
                // START appears only once per statement, per problem guarantee
            }
        } else if (cmd == "UPDATE") {
            string name; int code; int score;
            cin >> name >> code >> score;
            auto it = name2idx.find(name);
            if (it == name2idx.end()) {
                cout << "[Error]Update failed." << '\n';
                continue;
            }
            int idx = it->second;
            if (started) {
                // Need to update ranking: erase old, modify, reinsert
                ranking.erase(idx);
                students[idx].score[code] = score;
                students[idx].avg = calc_avg(students[idx].score);
                ranking.insert(idx);
                // cache remains stale until FLUSH requested
            } else {
                students[idx].score[code] = score;
                students[idx].avg = calc_avg(students[idx].score);
            }
        } else if (cmd == "FLUSH") {
            if (started) {
                // rebuild cached ranks from current ranking
                index2rank.assign(students.size(), 0);
                last_order.clear();
                last_order.reserve(ranking.size());
                int r = 1;
                for (int idx : ranking) {
                    index2rank[idx] = r++;
                    last_order.push_back(idx);
                }
            }
        } else if (cmd == "PRINTLIST") {
            if (!started) continue; // before start, likely no output required
            // Output N lines in last flushed order with cached ranks, but data can reflect updates
            for (int idx : last_order) {
                const Student &st = students[idx];
                int rank_val = 0;
                if (idx < (int)index2rank.size()) rank_val = index2rank[idx];
                cout << rank_val << ' ' << st.name << ' ';
                cout << (st.gender == 'M' ? "male" : "female") << ' ' << st.klass << ' ' << st.avg << '\n';
            }
        } else if (cmd == "QUERY") {
            string name; cin >> name;
            auto it = name2idx.find(name);
            if (it == name2idx.end()) {
                cout << "[Error]Query failed." << '\n';
                continue;
            }
            int idx = it->second;
            if (!started) {
                // not started, no rank yet, but per problem, QUERY may appear after START only
                cout << "[Error]Query failed." << '\n';
                continue;
            }
            int rank_val = 0;
            if (idx < (int)index2rank.size()) rank_val = index2rank[idx];
            cout << "STUDENT " << students[idx].name << " NOW AT RANKING " << rank_val << '\n';
        } else if (cmd == "END") {
            break;
        } else {
            // unknown command; inputs guaranteed valid per statement
        }
    }

    return 0;
}
