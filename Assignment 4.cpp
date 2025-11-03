#include <bits/stdc++.h>
using namespace std;

void dijkstra(int source, vector<vector<pair<int, int>>> &graph, vector<int> &dist, vector<int> &parent)
{
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({0, source});

    while (!pq.empty())
    {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u])
            continue;

        for (const auto &edge : graph[u])
        {
            int v = edge.first;
            int w = edge.second;

            if (dist[v] > dist[u] + w)
            {
                dist[v] = dist[u] + w;
                parent[v] = u; // store parent for path
                pq.push({dist[v], v});
            }
        }
    }
}

int main()
{
    int V, E;
    cout << "Enter no. of intersections (vertices): ";
    cin >> V;
    cout << "Enter no. of roads (edges): ";
    cin >> E;

    vector<vector<pair<int, int>>> graph(V);

    cout << "\n\nEnter the edges (u v w)";

    for (int i = 0; i < E; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;

        graph[u].push_back({v, w});
    }

    cout << "\nEnter no. of hospitals : ";
    int h;
    cin >> h;
    vector<int> hosp(h);

    cout << "\nEnter hospital nodes : \n";

    for (int i = 0; i < h; i++)
    {
        cin >> hosp[i];
    }

    cout << "\n\nEnter the ambulation start location (source) : ";
    int source;
    cin >> source;

    vector<int> dist(V, INT_MAX);
    vector<int> parent(V, -1);
    dist[source] = 0;

    dijkstra(source, graph, dist, parent);

    int minTime = INT_MAX, nearestHosp = -1;

    for (int h : hosp)
    {
        if (dist[h] < minTime)
        {
            minTime = dist[h];
            nearestHosp = h;
        }
    }

    if (nearestHosp == -1)
    {
        cout << "No hospital reachable!";
    }
    else
    {
        cout << "Nearest hospital is " << nearestHosp << " reachable in  " << minTime << "min.";
    }

    cout << "Path: ";
    int curr = nearestHosp;
    stack<int> s;
    while (curr != -1)
    {
        s.push(curr);
        curr = parent[curr];
    }
    while (!s.empty())
    {
        cout << s.top() << " ";
        s.pop();
    }
    cout << "\n";

    return 0;
}
