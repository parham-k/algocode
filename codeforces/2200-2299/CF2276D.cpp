#include <deque>
#include <iostream>
#include <unordered_set>
#include <vector>

using Graph = std::vector<std::vector<unsigned>>;

unsigned solve(const Graph& graph)
{
    unsigned num_single = 0;
    std::unordered_set<unsigned> remaining;
    for (unsigned n = 0; n < graph.size(); n++) {
        if (graph[n].empty()) {
            return 0;
        }
        remaining.insert(n);
    }
    std::deque<unsigned> q;
    q.push_back(0);
    while (!q.empty()) {
        const auto n = q.front();
        q.pop_front();
        auto it = remaining.find(n);
        if (it == remaining.end()) {
            continue;
        } else {
            remaining.erase(n);
        }
        if (graph[n].size() == 1) {
            ++num_single;
        }
        for (auto ch : graph[n]) {
            q.push_back(ch);
        }
    }
    if (remaining.empty() && num_single == graph.size() - 1) {
        return 2;
    }
    return 67;
}

bool has_isolated(const Graph& graph)
{
    for (const auto ch : graph) {
        if (ch.empty()) {
            return true;
        }
    }
    return false;
}

int main(int, char**)
{
    unsigned T, n, m, u, v;
    std::cin >> T;
    while (T--) {
        std::cin >> n >> m;
        Graph graph(n, std::vector<unsigned>());
        while (m--) {
            std::cin >> u >> v;
            graph[u - 1].push_back(v - 1);
            graph[v - 1].push_back(u - 1);
        }
        const auto ans = solve(graph);
        if (ans == 0) {
            std::cout << "Brain Melt" << std::endl;
        } else if (ans == 2) {
            std::cout << 2 << std::endl;
        } else {
            std::cout << "Many" << std::endl;
        }
    }
}