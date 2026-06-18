#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

const int M_Users = 20, M_door = 50, M_Rule = 50, M_RTypes = 10, M_Edges = 200;
const int Inf = 1000000000;

struct User
{
    string id, name, role;
};

struct Door
{
    string id, type;
};

struct Rule
{
    string role;
    string types[M_RTypes];
    int tCount;
};

struct Edge
{
    string a, b;
    int w;
};

int userCount = 0, d_c = 0, r_c = 0, e_c = 0;
User users[M_Users];
Door doors[M_door];
Rule rules[M_Rule];
Edge edges[M_Edges];

int adj[M_door][M_door];
int degreeArr[M_door];

long long logicalTime = 1;

int lastvisit[M_Users];
long long lastVTime[M_Users];

string trim(const string& s)
{
    int i = 0;
    int j = (int)s.size() - 1;
    while (i <= j && (s[i] == ' ' || s[i] == '\t' || s[i] == '\r' || s[i] == '\n'))
    {
        i++;
    }
    while (j >= i && (s[j] == ' ' || s[j] == '\t' || s[j] == '\r' || s[j] == '\n'))
    {
        j--;
    }

    if (i > j)
    {
        return "";
    }

    return s.substr(i, j - i + 1);
}

void loadUsers(const string& path)
{
    userCount = 0;
    ifstream in(path.c_str());

    if (!in.is_open())
    {
        return;
    }
    string line;

    while (getline(in, line) && userCount < M_Users)
    {
        if (line.empty())
        {
            continue;
        }
        stringstream ss(line);
        string id, name, role;

        getline(ss, id, '|');
        getline(ss, name, '|');
        getline(ss, role, '|');

        users[userCount].id = trim(id);
        users[userCount].name = trim(name);
        users[userCount].role = trim(role);

        userCount++;
    }
    in.close();
    for (int i = 0; i < M_Users; ++i)
    {
        lastvisit[i] = -1;
        lastVTime[i] = 0;
    }
}

void loadDoors(const string& path)
{
    d_c = 0;
    ifstream in(path.c_str());

    if (!in.is_open())
    {
        return;
    }

    string line;
    while (getline(in, line) && d_c < M_door)
    {
        if (line.empty())
        {
            continue;
        }
        stringstream ss(line);
        string id, type;
        getline(ss, id, '|');
        getline(ss, type, '|');
        doors[d_c].id = trim(id);
        doors[d_c].type = trim(type);
        d_c++;
    }
    in.close();

    for (int i = 0; i < M_door; ++i)
    {
        for (int j = 0; j < M_door; ++j)
        {
            adj[i][j] = -1;
        }
        degreeArr[i] = 0;
    }
}

void loadRules(const string& path)
{
    r_c = 0;
    ifstream in(path.c_str());
    if (!in.is_open()) return;
    string line;
    while (getline(in, line) && r_c < M_Rule)
    {
        if (line.empty())
        {
            continue;
        }

        stringstream ss(line);
        string role;
        ss >> role;
        rules[r_c].role = trim(role);
        rules[r_c].tCount = 0;
        string typ;

        while (ss >> typ && rules[r_c].tCount < M_RTypes)
        {
            rules[r_c].types[rules[r_c].tCount++] = trim(typ);
        }
        r_c++;
    }
    in.close();
}

void loadMap(const string& path)
{
    e_c = 0;
    ifstream in(path.c_str());

    if (!in.is_open())
    {
        return;
    }

    string line;
    while (getline(in, line) && e_c < M_Edges)
    {
        if (line.empty()) continue;
        stringstream ss(line);
        string a, b;
        int w = 1;
        getline(ss, a, '|');
        getline(ss, b, '|');
        ss >> w;
        edges[e_c].a = trim(a);
        edges[e_c].b = trim(b);
        edges[e_c].w = w;
        e_c++;
    }
    in.close();

    for (int i = 0; i < e_c; ++i)
    {
        int ai = -1, bi = -1;
        for (int j = 0; j < d_c; ++j)
        {
            if (doors[j].id == edges[i].a)
            {
                ai = j;
            }

            if (doors[j].id == edges[i].b)
            {
                bi = j;
            }
        }

        if (ai >= 0 && bi >= 0)
        {
            adj[ai][bi] = edges[i].w;
            adj[bi][ai] = edges[i].w;
        }
    }

    for (int i = 0; i < d_c; ++i)
    {
        int cnt = 0;
        for (int j = 0; j < d_c; ++j)
        {
            if (adj[i][j] != -1)
            {
                cnt++;
            }
        }
        degreeArr[i] = cnt;
    }
}

int findUserIdx(const string& id)
{
    for (int i = 0; i < userCount; ++i)
    {
        if (users[i].id == id)
        {
            return i;
        }
    }
    return -1;
}

int findDoorIdx(const string& id)
{
    for (int i = 0; i < d_c; ++i)
    {
        if (doors[i].id == id)
        {
            return i;
        }
    }
    return -1;
}

bool isAlld(const string& role, const string& dtype)
{
    for (int i = 0; i < r_c; ++i)
    {
        if (rules[i].role == role)
        {
            for (int j = 0; j < rules[i].tCount; ++j)
            {
                if (rules[i].types[j] == "all" || rules[i].types[j] == dtype)
                {
                    return true;
                }
            }
        }
    }
    return false;
}

void appendLog(const string& userId, const string& doorId, const string& status, const string& reason)
{
    ofstream out("log.txt", ios::app);
    if (!out.is_open())
    {
        return;
    }
    out << logicalTime << "|" << userId << "|" << doorId << "|" << status << "|" << reason << "\n";
    out.close();
    logicalTime++;
}

int short_dist(int srcIdx, int dstIdx)
{
    if (srcIdx < 0 || dstIdx < 0)
    {
        return -1;
    }
    int n = d_c;
    int dist[M_door];
    int vis[M_door];

    for (int i = 0; i < n; ++i)
    {
        dist[i] = Inf; vis[i] = 0;
    }

    dist[srcIdx] = 0;
    for (int it = 0; it < n; ++it)
    {
        int u = -1;
        int best = Inf;
        for (int i = 0; i < n; ++i)
        {
            if (!vis[i] && dist[i] < best)
            {
                best = dist[i]; u = i;
            }
        }

        if (u == -1) break;
        vis[u] = 1;
        for (int v = 0; v < n; ++v)
        {
            if (adj[u][v] != -1)
            {
                int w = adj[u][v];
                if (dist[v] > dist[u] + w)
                {
                    dist[v] = dist[u] + w;
                }
            }
        }
    }

    if (dist[dstIdx] >= Inf)
    {
        return -1;
    }
    return dist[dstIdx];
}

int shortestDistByIds(const string& a, const string& b)
{
    int ai = findDoorIdx(a);
    int bi = findDoorIdx(b);

    if (ai == -1 || bi == -1)
    {
        return -1;
    }
    return short_dist(ai, bi);
}

void printMSTSimple()
{
    int n = d_c;
    if (n == 0)
    {
        cout << "MST: no doors\n";
        return;
    }

    int key[M_door], parent[M_door], inMST[M_door];

    for (int i = 0; i < n; ++i)
    {
        key[i] = Inf; parent[i] = -1; inMST[i] = 0;
    }
    key[0] = 0;

    for (int c = 0; c < n; ++c)
    {
        int u = -1; int best = Inf;
        for (int i = 0; i < n; ++i)
        {
            if (!inMST[i] && key[i] < best)
            {
                best = key[i]; u = i;
            }
        }

        if (u == -1)
        {
            break;
        }

        inMST[u] = 1;
        for (int v = 0; v < n; ++v)
        {
            if (adj[u][v] != -1 && !inMST[v] && adj[u][v] < key[v])
            {
                key[v] = adj[u][v];
                parent[v] = u;
            }
        }
    }
    cout << "MST edges:\n";
    for (int i = 1; i < n; ++i)
    {
        if (parent[i] != -1)
        {
            cout << doors[parent[i]].id << " - " << doors[i].id << "\n";
        }
    }
}

bool dfsHamIdx(int u, int n, int vis[], int path[], int pathLen)
{
    if (pathLen == n)
    {
        return true;
    }

    for (int v = 0; v < n; ++v)
    {
        if (adj[u][v] != -1 && !vis[v])
        {
            vis[v] = 1;
            path[pathLen] = v;
            if (dfsHamIdx(v, n, vis, path, pathLen + 1))
            {
                return true;
            }
            vis[v] = 0;
        }
    }
    return false;
}

bool findHam()
{
    int n = d_c;
    if (n == 0) return false;
    int vis[M_door];
    int path[M_door];

    for (int s = 0; s < n; ++s)
    {
        for (int i = 0; i < n; ++i)
        {
            vis[i] = 0;
        }
        vis[s] = 1;
        path[0] = s;
        if (dfsHamIdx(s, n, vis, path, 1))
        {
            cout << "Hamiltonian path:\n";
            for (int i = 0; i < n; ++i)
            {
                cout << doors[path[i]].id << " ";
            }
            cout << "\n";
            return true;
        }
    }
    return false;
}

bool hasEulerian()
{
    int odd = 0;
    for (int i = 0; i < d_c; ++i)
    {
        if (degreeArr[i] % 2 != 0)
        {
            odd++;
        }
    }
    return (odd == 0 || odd == 2);
}

void chkPolicyC()
{
    bool any = false;
    for (int i = 0; i < r_c; ++i)
    {
        for (int a = 0; a < rules[i].tCount; ++a)
        {
            for (int b = a + 1; b < rules[i].tCount; ++b)
            {
                if (rules[i].types[a] == rules[i].types[b])
                {
                    cout << "Policy conflict: role " << rules[i].role << " has duplicate type " << rules[i].types[a] << "\n";
                    any = true;
                }
            }
        }
    }

    if (!any)
    {
        cout << "No Duplicates!!!\n";
    }
}

const int TIME_PER_WEIGHT = 5;
bool detAnmSimp(int userIdx, int n_door, long long now, string& reason)
{
    if (userIdx < 0)
    {
        return false;
    }

    if (lastvisit[userIdx] == -1)
    {
        return false;
    }

    int p_door = lastvisit[userIdx];
    int dist = short_dist(p_door, n_door);

    if (dist == -1)
    {
        reason = "No Path!!!";
        return true;
    }
    long long obs = now - lastVTime[userIdx];
    long long needed = (long long)dist * TIME_PER_WEIGHT;
    if (obs < needed)
    {
        stringstream ss;
        ss << "Too fast: need " << needed << " units, obs " << obs;
        reason = ss.str();
        return true;
    }
    return false;
}

int main()
{
    loadUsers("users.txt");
    loadDoors("doors.txt");
    loadRules("rules.txt");
    loadMap("map.txt");
    chkPolicyC();

    while (true)
    {
        cout << "\nOptions:\n1 Access Door\n2 Shortest Path\n3 MST\n4 Hamiltonian\n5 Euler\n6 Show Rules\n7 Exit\n> ";
        int opt;
        if (!(cin >> opt))
        {
            break;
        }

        if (opt == 1)
        {
            string uid, did;
            cout << "User ID: "; cin >> uid;
            cout << "Door ID: "; cin >> did;
            int uidx = findUserIdx(uid);
            int didx = findDoorIdx(did);

            if (uidx == -1)
            {
                cout << "Unknown user\n";
                appendLog(uid, did, "DENIED", "user-not-found");
                continue;
            }
            if (didx == -1)
            {
                cout << "Unknown door\n";
                appendLog(uid, did, "DENIED", "door-not-found");
                continue;
            }
            string reason;
            if (detAnmSimp(uidx, didx, logicalTime, reason))
            {
                cout << "Anomaly: " << reason << "\n";
                appendLog(uid, did, "ANOMALY", reason);
            }
            if (isAlld(users[uidx].role, doors[didx].type))
            {
                cout << "Access GRANTED\n";
                appendLog(uid, did, "GRANTED", "rule-match");
            }
            else
            {
                cout << "Access DENIED\n";
                appendLog(uid, did, "DENIED", "rule-failed");
            }

            lastvisit[uidx] = didx;
            lastVTime[uidx] = logicalTime;
            logicalTime++;
        }
        else if (opt == 2)
        {
            string a, b;
            cout << "From door: "; cin >> a;
            cout << "To door: "; cin >> b;
            int d = shortestDistByIds(a, b);
            if (d == -1) cout << "No path\n";
            else cout << "Shortest weight: " << d << "\n";
        }
        else if (opt == 3)
        {
            printMSTSimple();
        }
        else if (opt == 4)
        {
            if (!findHam()) cout << "No Hamiltonian path found\n";
        }
        else if (opt == 5)
        {
            if (hasEulerian())
            {
                cout << "Graph has Eulerian path/circuit\n";
            }
            else
            {
                cout << "Graph has NO Eulerian path/circuit\n";
            }
        }
        else if (opt == 6)
        {
            cout << "Rules:\n";
            for (int i = 0; i < r_c; ++i)
            {
                cout << rules[i].role << " -> ";
                for (int j = 0; j < rules[i].tCount; ++j)
                {
                    cout << rules[i].types[j];
                    if (j + 1 < rules[i].tCount)
                    {
                        cout << ", ";
                    }
                }
                cout << "\n";
            }
        }
        else if (opt == 7)
        {
            break;
        }
        else
        {
            cout << "Invalid!!!\n";
        }
    }

    cout << "Exits\n";
    return 0;
}
