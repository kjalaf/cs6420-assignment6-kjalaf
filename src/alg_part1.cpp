#include "alg_part1.h"
#include "alg_graphs.h"
#include <algorithm>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

int DepGraph::add_package(std::string package_name, bool is_explicit) {
    int v = _package_names.size();
    _package_names.push_back(package_name);
    _is_explicit.push_back(is_explicit);
    return v;
}

bool DepGraph::operator==(DepGraph &other) {
    return _V == other._V &&
        _E == other._E &&
        *_adj == *other._adj &&
        _package_names == other._package_names &&
        _is_explicit == other._is_explicit;
}

// parse a file into a `map` representing a dependency graph
// adapted from alg_graphs.h to handle string vertex names
std::map<std::string, std::pair<std::set<std::string>, bool>> read_graph_raw(std::istream &in) {
    std::map<std::string, std::pair<std::set<std::string>, bool>> adj;

    std::string line;
    while (std::getline(in, line)) {
        std::istringstream ss(line);

        // read the package name
        std::string package_name;
        ss >> package_name;

        // read whether it's explicit or dependency
        std::string package_type;
        ss >> package_type;
        bool is_explicit = false;
        if (package_type == "explicit") {
            is_explicit = true;
        }

        // get the dependency list
        if (!adj.contains(package_name)) {
            std::set<std::string> deps;
            adj[package_name] = std::make_pair(deps, is_explicit);
        }
        auto &deps = adj[package_name];

        // read the colon
        char colon;
        ss >> colon;

        // read the dependency list
        std::string dep;
        while (ss >> dep) {
            deps.first.insert(dep);
            if (!adj.contains(dep)) {
                std::set<std::string> xs;
                adj[dep].first = xs;
            }
        }
    }

    return adj;
}

// adapted from alg_graphs.h to handle string vertex names
std::ostream &operator<<(std::ostream &out, const DepGraph &g) {
    out << g._V << std::endl
        << g._E << std::endl;
    std::string name;
    for (int v = 0; v < g._V; v++) {
        if (v < g._package_names.size()) {
            name = g._package_names[v];
        } else {
            name = "unknown2";
        }
        out << name << ' ';
        if (g._is_explicit[v]) {
            out << "explicit";
        } else {
            out << "dep";
        }
        out << " : ";
        for (int w : g._adj[v]) {
            if (w < g._package_names.size()) {
                name = g._package_names[w];
            } else {
                name = "unknown2";
            }
            out << name << " ";
        }
        out << std::endl;
    }

    return out;
}

std::istream &operator>>(std::istream &in, DepGraph &g) {
    std::map<std::string, std::pair<std::set<std::string>, bool>> adj = read_graph_raw(in);
    g.V(adj.size());
    g._package_names.resize(adj.size(), "unknown");
    g._is_explicit.resize(adj.size(), false);

    std::map<std::string, int> indices;
    for (auto kv : adj) {
        std::string package_name = kv.first;
        std::set<std::string> &deps = kv.second.first;
        bool is_explicit = kv.second.second;

        int v;
        if (indices.contains(package_name)) {
            v = indices[package_name];
        } else {
            v = indices.size();
            indices[package_name] = v;
            g._package_names[v] = package_name;
            g._is_explicit[v] = is_explicit;
        }

        for (const std::string &dep : deps) {
            int w;
            if (indices.contains(dep)) {
                w = indices[dep];
            } else {
                w = indices.size();
                indices[dep] = w;
                g._package_names[w] = dep;
            }

            g.add_edge(v, w);
        }
    }

    return in;
}

struct TarjanVertexData {
    int lowlink;
    int number;
    bool in_stack;

    TarjanVertexData() {
        lowlink = -1;
        number = -1;
        in_stack = false;
    }
};

struct TarjanAlgorithmState {
    DepGraph &g;
    std::vector<int> stack;
    std::vector<TarjanVertexData> data;
    std::vector<std::vector<int>> components;
    std::vector<int> component_of_vertex;
    int i;

    TarjanAlgorithmState(DepGraph &g) : g(g) {
        stack = std::vector<int>();
        data = std::vector<TarjanVertexData>(g.BaseGraph::V());
        components = std::vector<std::vector<int>>();
        component_of_vertex = std::vector<int>(g.BaseGraph::V(), -1);
        i = 0;
    }

    void strong_connect(int v);
};

void TarjanAlgorithmState::strong_connect(int v) {
    i += 1;
    data[v].lowlink = i;
    data[v].number = i;

    stack.push_back(v);
    data[v].in_stack = true;

    for (int w : g.adj(v)) {
        if (data[w].number < 0) {
            // w has not been assigned to a component yet

            strong_connect(w);
            data[v].lowlink = std::min(data[v].lowlink, data[w].number);
        } else if (data[w].number < data[v].number) {
            // w was assigned to a previously constructed component

            if (data[v].in_stack) {
                // w is in the stack, i.e. still being processed
                data[v].lowlink = std::min(data[v].lowlink, data[w].number);
            }
        }
    }

    if (data[v].lowlink == data[v].number) {
        // v is the root of a component, i.e. the lowest-index vertex in the component

        // start a new component
        int current_component = components.size();
        components.push_back(std::vector<int>());
        while (!stack.empty() && data[stack.back()].number >= data[v].number) {
            // pop w
            int w = stack.back();
            stack.pop_back();
            data[w].in_stack = false;

            // put it in the current component
            components.back().push_back(w);
            component_of_vertex[w] = current_component;
        }
    }
}

DepsGraphComponents DepGraph::strongly_connected_components() {
    DepsGraphComponents result;

    {
        TarjanAlgorithmState state(*this);
        for (int v = 0; v < _V; ++v) {
            if (state.data[v].number < 0) {
                state.strong_connect(v);
            }
        }

        result.set_components(state.components, state.component_of_vertex);
    }

    // track which edges have been added to reduce redundancy
    std::vector<std::set<int>> edges(result.BaseGraph::V());

    for (int component = 0; component < result.BaseGraph::V(); ++component) {
        for (int v : result.members(component)) {
            for (int w : adj(v)) {
                int component2 = result.component(w);
                if (component != component2 && !edges[component].contains(component2)) {
                    result.add_edge(component, component2);
                    edges[component].insert(component2);
                }
            }
        }
    }

    return result;
}

// adapted from alg_graphs.h to handle component data
std::ostream &operator<<(std::ostream &out, const DepsGraphComponents &g) {
    {
        const Digraph &digraph = g;
        out << digraph;
    }

    out << "components: [";
    for (auto members : g.components) {
        out << "[";
        for (auto v : members) {
            out << v << ",";
        }
        out << "]";
    }
    out << "]" << std::endl;

    out << "component_of_vertex: [";
    for (auto component : g.component_of_vertex) {
        out << component << ",";
    }
    out << "]" << std::endl;

    return out;
}

std::vector<int> toposort_bfs(Digraph &graph) {
    // precondition: graph is acyclic and has no self loops

    int vertex_count = graph.BaseGraph::V();

    // find how many incoming edges for each vertex
    std::vector<int> incoming_edge_count(vertex_count, 0);
    for (int v = 0; v < vertex_count; v++) {
        incoming_edge_count[v] = graph.in_degree(v);
    }

    // initialize the queue with nodes with no incoming edges
    std::deque<int> q;
    for (int v = 0; v < vertex_count; v++) {
        if (incoming_edge_count[v] == 0) {
            q.push_back(v);
        }
    }

    // modified breadth-first search
    std::vector<int> result;
    while (!q.empty()) {
        // pop the next vertex and add to the output
        int u = q.front();
        q.pop_front();
        result.push_back(u);

        // add next vertices to queue
        for (int v : graph.adj(u)) {
            incoming_edge_count[v]--;
            if (incoming_edge_count[v] == 0) {
                q.push_back(v);
            }
        }
    }

    return result;
}
