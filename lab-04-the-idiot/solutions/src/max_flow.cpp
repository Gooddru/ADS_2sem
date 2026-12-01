#include <iostream>
#include <vector>
#include <queue>
#include <fstream>
#include <sstream>
#include <map>
#include <cmath>
#include <limits>
#include <stdexcept>

constexpr double EPSILON = 1e-9;

struct Edge
{
    std::string from, to;
    double capacity;
    double flow = 0;
};

std::vector<Edge> edges;
std::map<std::string, std::vector<std::size_t>> adj;
std::map<std::string, int> level;
std::map<std::string, std::size_t> ptr;

void reset_graph()
{
    edges.clear();
    adj.clear();
    level.clear();
    ptr.clear();
}

void add_edge(const std::string& u, const std::string& v, double cap)
{
    if (!std::isfinite(cap) || cap <= 0)
    {
        throw std::invalid_argument("Пропускная способность ребра должна быть положительной и конечной.");
    }

    const std::size_t id = edges.size();
    edges.push_back({u, v, cap});
    edges.push_back({v, u, 0});
    adj[u].push_back(id);
    adj[v].push_back(id + 1);
}

bool bfs(const std::string& s, const std::string& t)
{
    level.clear();
    std::queue<std::string> q;
    q.push(s);
    level[s] = 0;

    while (!q.empty())
    {
        std::string v = q.front();
        q.pop();
        for (std::size_t id : adj[v])
        {
            const Edge& e = edges[id];
            if (e.capacity - e.flow > EPSILON && !level.count(e.to))
            {
                level[e.to] = level[v] + 1;
                q.push(e.to);
            }
        }
    }
    return level.count(t) != 0;
}

double dfs(const std::string& v, const std::string& t, double pushed)
{
    if (pushed <= EPSILON) return 0;
    if (v == t) return pushed;

    for (std::size_t& cid = ptr[v]; cid < adj[v].size(); ++cid)
    {
        const std::size_t id = adj[v][cid];
        Edge& e = edges[id];
        if (level[v] + 1 != level[e.to] || e.capacity - e.flow <= EPSILON) continue;
        double tr = dfs(e.to, t, std::min(pushed, e.capacity - e.flow));
        if (tr > EPSILON)
        {
            edges[id].flow += tr;
            edges[id ^ 1].flow -= tr;
            return tr;
        }
    }
    return 0;
}

double dinic(const std::string& s, const std::string& t)
{
    if (s == t)
    {
        return 0;
    }

    double flow = 0;
    while (bfs(s, t))
    {
        ptr.clear();
        for (const auto& [v, _] : adj) ptr[v] = 0;
        while (double pushed = dfs(s, t, std::numeric_limits<double>::max()))
        {
            flow += pushed;
        }
    }
    return flow;
}

void load_graph(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file)
    {
        throw std::runtime_error("Не удалось открыть файл графа: " + filename);
    }

    std::string line;

    while (getline(file, line))
    {
        std::stringstream ss(line);
        std::string vertex;
        ss >> vertex;

        std::string neighbor_weight;
        while (ss >> neighbor_weight)
        {
            size_t pos = neighbor_weight.find('?');
            if (pos == std::string::npos)
            {
                throw std::runtime_error("Некорректное ребро в файле графа: " + neighbor_weight);
            }

            std::string neighbor = neighbor_weight.substr(0, pos);
            const std::string distance_text = neighbor_weight.substr(pos + 1);
            std::size_t parsed_length = 0;
            double distance = std::stod(distance_text, &parsed_length);
            if (parsed_length != distance_text.size() || !std::isfinite(distance) || distance <= 0)
            {
                throw std::runtime_error("Вес ребра должен быть положительным и конечным.");
            }
            add_edge(vertex, neighbor, 1.0 / distance);
        }
    }
}

void calculate_flow(const std::string& graph_path,
                    const std::string& source,
                    const std::string& sink,
                    const std::string& label)
{
    reset_graph();
    load_graph(graph_path);

    double flow = dinic(source, sink);

    std::cout << "[" << label << "]" << std::endl;
    std::cout << "Максимальный поток: " << flow << "\n\n";
}
