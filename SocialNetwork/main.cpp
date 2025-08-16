#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <fstream>
#include <unordered_map>
#include <set>
#include <algorithm>
#include <limits>
#include <sstream>

using namespace std;

struct User {
    int id;
    string name;
};

class SocialNetwork {
private:
    vector<User> users;
    vector<vector<pair<int, int>>> adj; // pair<neighborID, weight>
    unordered_map<int, string> idToName;

public:
    SocialNetwork(int n) {
        adj.resize(n);
    }

    void addUser(int id, string name) {
        if (idToName.find(id) == idToName.end()) {
            users.push_back({id, name});
            idToName[id] = name;
        }
    }

    void addFriendship(int u, int v, int weight) {
        adj[u].push_back({v, weight});
        adj[v].push_back({u, weight});
    }

    vector<int> topFriendsBFS(int start) {
        vector<bool> visited(adj.size(), false);
        queue<int> q;
        unordered_map<int, int> distance;

        visited[start] = true;
        distance[start] = 0;
        q.push(start);

        while (!q.empty()) {
            int curr = q.front(); q.pop();
            for (auto &neighbor : adj[curr]) {
                int next = neighbor.first;
                if (!visited[next]) {
                    visited[next] = true;
                    distance[next] = distance[curr] + 1;
                    q.push(next);
                }
            }
        }

        vector<pair<int,int>> sorted;
        for (auto &p : distance) {
            if (p.first != start) sorted.push_back({p.second, p.first});
        }
        sort(sorted.begin(), sorted.end());
        vector<int> top3;
        for (int i = 0; i < min(3, (int)sorted.size()); i++)
            top3.push_back(sorted[i].second);
        return top3;
    }

    void dfs(int u, vector<bool> &visited, vector<int> &component) {
        visited[u] = true;
        component.push_back(u);
        for (auto &neighbor : adj[u]) {
            int v = neighbor.first;
            if (!visited[v]) dfs(v, visited, component);
        }
    }

    vector<vector<int>> detectCommunities() {
        vector<bool> visited(adj.size(), false);
        vector<vector<int>> communities;
        for (int i = 0; i < adj.size(); i++) {
            if (!visited[i]) {
                vector<int> component;
                dfs(i, visited, component);
                communities.push_back(component);
            }
        }
        return communities;
    }

    void printTopFriends() {
        cout << "\nTop-3 Friend Suggestions:\n";
        for (auto &user : users) {
            vector<int> top = topFriendsBFS(user.id);
            cout << user.name << ": ";
            for (int id : top) cout << idToName[id] << " ";
            cout << endl;
        }
    }

    void printCommunities() {
        vector<vector<int>> communities = detectCommunities();
        cout << "\nCommunities Detected: " << communities.size() << endl;
        int count = 1;
        for (auto &comp : communities) {
            cout << "Community " << count++ << ": ";
            for (int id : comp) cout << idToName[id] << " ";
            cout << endl;
        }
    }

    void loadFromFile(string filename) {
        ifstream fin(filename);
        if (!fin) {
            cerr << "File not found!" << endl;
            return;
        }

        string line;
        bool readingUsers = true;

        while (getline(fin, line)) {
            if (line.empty() || line[0] == '#') continue;

            stringstream ss(line);
            if (readingUsers) {
                int id;
                string name;
                if (ss >> id >> name) {
                    addUser(id, name);
                }
                // Check next line, if numbers count = 3, switch to friendships
                streampos pos = ss.tellg();
                string temp;
                if (ss >> temp) readingUsers = false;
                ss.clear(); ss.seekg(pos);
            }

            if (!readingUsers) {
                int u, v, w;
                if (ss >> u >> v >> w) addFriendship(u, v, w);
            }
        }
        fin.close();
    }
};

int main() {
    SocialNetwork sn(10); // max users
    sn.loadFromFile("network.txt");

    sn.printTopFriends();
    sn.printCommunities();

    return 0;
}
