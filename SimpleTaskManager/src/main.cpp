#include <bits/stdc++.h>
using namespace std;

struct Task {
    int id;
    string title;
    string due;      // YYYY-MM-DD
    string priority; // low, medium, high
    string status;   // open, done
    vector<string> tags;
};

static string csv_path = "tasks.csv";

vector<string> split(const string &s, char delim) {
    vector<string> out; string cur; stringstream ss(s);
    while (getline(ss, cur, delim)) out.push_back(cur);
    return out;
}
string join(const vector<string>& v, char delim) {
    string out; for (size_t i=0;i<v.size();++i){ if(i) out+=delim; out+=v[i];}
    return out;
}

vector<Task> load() {
    vector<Task> a;
    ifstream f(csv_path);
    if (!f) return a;
    string line; // header skip
    getline(f,line);
    while (getline(f,line)) {
        if(line.empty()) continue;
        auto cols = split(line, ',');
        if (cols.size() < 6) continue;
        Task t;
        t.id = stoi(cols[0]);
        t.title = cols[1];
        t.due = cols[2];
        t.priority = cols[3];
        t.status = cols[4];
        t.tags = split(cols[5], ';');
        a.push_back(t);
    }
    return a;
}

void save(const vector<Task>& a) {
    ofstream f(csv_path);
    f << "id,title,due,priority,status,tags\n";
    for (auto &t : a) {
        // escape commas in title by replacing with spaces for simplicity
        string title = t.title; replace(title.begin(), title.end(), ',', ' ');
        f << t.id << "," << title << "," << t.due << "," << t.priority << "," << t.status << "," << join(t.tags,';') << "\n";
    }
}

int next_id(const vector<Task>& a) {
    int mx = 0; for (auto &t : a) mx = max(mx, t.id);
    return mx + 1;
}

void list_tasks(vector<Task> a, string sort_key, string status) {
    if (!status.empty()) {
        vector<Task> f; copy_if(a.begin(), a.end(), back_inserter(f), [&](auto &t){ return t.status==status;}); a.swap(f);
    }
    if (sort_key=="due") sort(a.begin(), a.end(), [](auto &x, auto &y){ return x.due < y.due; });
    else if (sort_key=="priority") {
        auto rank = [&](string p){ if(p=="high") return 0; if(p=="medium") return 1; return 2; };
        sort(a.begin(), a.end(), [&](auto &x, auto &y){ return rank(x.priority) < rank(y.priority); });
    } else if (sort_key=="title") sort(a.begin(), a.end(), [](auto &x, auto &y){ return x.title < y.title; });

    cout << left << setw(5) << "ID" << setw(24) << "Title" << setw(12) << "Due" << setw(9) << "Priority" << setw(7) << "Status" << "Tags\n";
    for (auto &t : a) {
        cout << left << setw(5) << t.id << setw(24) << t.title.substr(0,23) << setw(12) << t.due << setw(9) << t.priority << setw(7) << t.status << join(t.tags,';') << "\n";
    }
}

int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<string> args(argv+1, argv+argc);
    if (args.empty()) {
        cout << "Usage:\n"
             << "  taskmgr add \"Title\" --due YYYY-MM-DD --priority low|medium|high --tags a,b\n"
             << "  taskmgr list [--sort due|priority|title] [--status open|done]\n"
             << "  taskmgr done <id>\n"
             << "  taskmgr rm <id>\n";
        return 0;
    }

    auto tasks = load();

    if (args[0]=="add") {
        if (args.size()<2) { cerr<<"missing title\n"; return 1; }
        Task t{}; t.id = next_id(tasks); t.title = args[1]; t.status="open"; t.priority="medium";
        for (size_t i=2;i<args.size();++i) {
            if (args[i]=="--due" && i+1<args.size()) t.due = args[++i];
            else if (args[i]=="--priority" && i+1<args.size()) t.priority = args[++i];
            else if (args[i]=="--tags" && i+1<args.size()) { auto v = split(args[++i], ','); t.tags = v; }
        }
        tasks.push_back(t); save(tasks);
        cout << "Added #" << t.id << "\n";
    }
    else if (args[0]=="list") {
        string sort_key=""; string status="";
        for (size_t i=1;i<args.size();++i) {
            if (args[i]=="--sort" && i+1<args.size()) sort_key = args[++i];
            else if (args[i]=="--status" && i+1<args.size()) status = args[++i];
        }
        list_tasks(tasks, sort_key, status);
    }
    else if (args[0]=="done" && args.size()>=2) {
        int id = stoi(args[1]); bool ok=false;
        for (auto &t : tasks) if (t.id==id){ t.status="done"; ok=true; }
        if (!ok) { cerr<<"id not found\n"; return 1; }
        save(tasks); cout<<"Marked done\n";
    }
    else if (args[0]=="rm" && args.size()>=2) {
        int id = stoi(args[1]);
        auto n = remove_if(tasks.begin(), tasks.end(), [&](auto &t){ return t.id==id; });
        if (n==tasks.end()) { cerr<<"id not found\n"; return 1; }
        tasks.erase(n, tasks.end());
        save(tasks); cout<<"Removed\n";
    }
    else {
        cerr<<"unknown command\n";
        return 1;
    }
    return 0;
}