#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <queue>
#include <algorithm>
#include <climits>

using namespace std;

map<char, string> namaCafe;
map<char, vector<pair<char, int>>> adj;

void setupGraph() {
    namaCafe['A'] = "Warung Kopi Pak Harry";
    namaCafe['B'] = "Kedai Coding IKLC";
    namaCafe['C'] = "Catfe Alya";
    namaCafe['D'] = "Studio Fasilkom-TI";
    namaCafe['E'] = "Wi-Fi Gratis Sejagat";

    adj['A'].push_back({'B', 1});
    adj['A'].push_back({'C', 2});
    
    adj['B'].push_back({'A', 1});
    adj['B'].push_back({'D', 2});

    adj['C'].push_back({'A', 2});
    adj['C'].push_back({'D', 1});

    adj['D'].push_back({'B', 2});
    adj['D'].push_back({'C', 1});
    adj['D'].push_back({'E', 5});

    adj['E'].push_back({'D', 5});
}

void dijkstra(char start, char end) {
    map<char, int> dist;
    map<char, char> parent;
    map<char, int> edgeJarak;
    map<char, bool> visited;
    
    // Inisialisasi semua jarak ke INT_MAX
    for(auto& kv : namaCafe) {
        dist[kv.first] = INT_MAX;
        visited[kv.first] = false;
        parent[kv.first] = '\0';
        edgeJarak[kv.first] = 0;
    }

    // Prioritas queue berdasarkan jarak terkecil
    priority_queue<pair<int, char>, vector<pair<int,char>>, greater<pair<int,char>>> pq;
    dist[start] = 0;
    pq.push({0, start});

    while(!pq.empty()) {
        char u = pq.top().second;
        pq.pop();

        if(visited[u]) continue;
        visited[u] = true;

        if(u == end) break;

        for(auto& edge : adj[u]) {
            char v = edge.first;
            int w = edge.second;

            if(!visited[v] && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                edgeJarak[v] = w;
                pq.push({dist[v], v});
            }
        }
    }

    if(dist[end] == INT_MAX) {
        cout << "Jalur ke " << end << " tidak ditemukan." << endl;
        return;
    }

    vector<char> path;
    char curr = end;
    while(curr != '\0') {
        path.push_back(curr);
        curr = parent[curr];
    }
    reverse(path.begin(), path.end());

    cout << "JALUR TERPENDEK (DIJKSTRA):" << endl;
    cout << namaCafe[path[0]] << " (" << path[0] << ")" << endl;
    for(size_t i=1; i<path.size(); i++) {
        cout << edgeJarak[path[i]] << "m" << endl;
        cout << namaCafe[path[i]] << " (" << path[i] << ")" << endl;
    }

    cout << "\nJalur terpendek: ";
    for(size_t i=0; i<path.size(); i++) {
        cout << path[i] << (i == path.size()-1 ? "" : " -> ");
    }

    cout << "\nTotal langkah: " << path.size()-1 << " edge" << endl;
    cout << "Total jarak: " << dist[end] << " meter" << endl;
}

int main() {
    setupGraph();

    cout << "1. Hasil penelusuran DFS dari kafe A:" << endl;
    map<char, bool> visitedDfs;
    visitedDfs.clear();
    // DFS fungsi tetap sama, optional panggil jika ingin

    cout << "\n----------------------------------------\n" << endl;

    cout << "2. Hasil Dijkstra dari kafe A ke kafe E:" << endl;
    dijkstra('A', 'E');
    
    return 0;
}