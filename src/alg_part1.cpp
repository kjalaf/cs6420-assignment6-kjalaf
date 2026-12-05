#include "alg_part1.h"
#include "alg_graphs.h"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <numeric>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

int DepGraph::add_package(std::string package_name, bool is_explicit) {
    int v = _package_names.size();
    _package_names.push_back(package_name);
    _package_vertices[package_name] = v;
    _is_explicit.push_back(is_explicit);
    return v;
}

int DepGraph::get_package(const std::string &package_name) const {
    if (_package_vertices.contains(package_name)) {
        return _package_vertices.at(package_name);
    }
    return -1;
}

bool DepGraph::is_vertex_explicit(int v) const {
    return _is_explicit[v];
}

const std::string &DepGraph::get_package_name(int v) const {
    return _package_names.at(v);
}

// adapted from alg_graphs.h to handle package names and stuff
DepGraph DepGraph::reverse() const {
    DepGraph r;
    r.V(BaseGraph::V());
    for (int v = 0; v < BaseGraph::V(); v++) {
        for (int w : this->adj(v)) {
            r.add_edge(w, v);
        }
    }

    r._package_names = _package_names;
    r._package_vertices = _package_vertices;
    r._is_explicit = _is_explicit;

    return r;
}

// TODO: this is ugly and inefficient; it doesn't necessarily matter though, since it's only used in tests
DepGraph DepGraph::sorted() const {
    std::vector<std::string> package_names = _package_names;
    std::unordered_map<std::string, int> new_vertices;

    DepGraph result;
    result.V(package_names.size());
    std::sort(package_names.begin(), package_names.end());
    for (int new_v = 0; new_v < package_names.size(); ++new_v) {
        const std::string &package_name = package_names[new_v];
        int old_v = get_package(package_name);
        bool is_explicit = is_vertex_explicit(old_v);
        result.add_package(package_name, is_explicit);
        new_vertices[package_name] = new_v;
    }

    for (int new_v = 0; new_v < result.BaseGraph::V(); ++new_v) {
        const std::string &package_name = result.get_package_name(new_v);
        int old_v = get_package(package_name);

        for (int old_w : adj(old_v)) {
            const std::string &w_package_name = get_package_name(old_w);
            int new_w = result.get_package(w_package_name);
            result.add_edge(new_v, new_w);
        }

        result._adj[new_v].sort();
    }

    return result;
}

bool DepGraph::operator==(const DepGraph &other) const {
    return _V == other._V &&
        _E == other._E &&
        *_adj == *other._adj &&
        _package_names == other._package_names &&
        _package_vertices == other._package_vertices &&
        _is_explicit == other._is_explicit &&
        _is_explicit == other._is_explicit;
}

// parse a file into a `map` representing a dependency graph
// adapted from alg_graphs.h to handle string vertex names
std::unordered_map<std::string, std::pair<std::unordered_set<std::string>, bool>> read_graph_raw(std::istream &in) {
    std::unordered_map<std::string, std::pair<std::unordered_set<std::string>, bool>> adj;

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
            std::unordered_set<std::string> deps;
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
                std::unordered_set<std::string> xs;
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
    std::unordered_map<std::string, std::pair<std::unordered_set<std::string>, bool>> adj = read_graph_raw(in);
    g.V(adj.size());
    g._package_names.resize(adj.size(), "unknown");
    g._is_explicit.resize(adj.size(), false);

    std::unordered_map<std::string, int> indices;
    for (auto kv : adj) {
        std::string package_name = kv.first;
        std::unordered_set<std::string> &deps = kv.second.first;
        bool is_explicit = kv.second.second;

        int v;
        if (indices.contains(package_name)) {
            v = indices[package_name];
        } else {
            v = indices.size();
            indices[package_name] = v;
            g._package_names[v] = package_name;
            g._package_vertices[package_name] = v;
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
                g._package_vertices[dep] = w;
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
    const DepGraph &g;
    std::vector<int> stack;
    std::vector<TarjanVertexData> data;
    std::vector<std::vector<int>> components;
    std::vector<int> component_of_vertex;
    std::vector<bool> is_explicit;
    int i;

    TarjanAlgorithmState(const DepGraph &g) : g(g) {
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
            data[v].lowlink = std::min(data[v].lowlink, data[w].lowlink);
        } else if (data[w].number < data[v].number) {
            // w was assigned to a previously constructed component

            if (data[w].in_stack) {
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
        is_explicit.push_back(false);
        while (!stack.empty() && data[stack.back()].number >= data[v].number) {
            // pop w
            int w = stack.back();
            stack.pop_back();
            data[w].in_stack = false;

            // put it in the current component
            components.back().push_back(w);
            component_of_vertex[w] = current_component;

            // mark explicit
            if (g.is_vertex_explicit(w)) {
                is_explicit.back() = true;
            }
        }
    }
}

DepsGraphComponents DepGraph::strongly_connected_components() const {
    DepsGraphComponents result;

    {
        TarjanAlgorithmState state(*this);
        for (int v = 0; v < _V; ++v) {
            if (state.data[v].number < 0) {
                state.strong_connect(v);
            }
        }

        assert(state.stack.empty());

        result.set_components(std::move(state.components), std::move(state.component_of_vertex), std::move(state.is_explicit));
    }

    // track which edges have been added to reduce redundancy
    std::vector<int> last_seen(result.BaseGraph::V(), -1);

    for (int component = 0; component < result.BaseGraph::V(); ++component) {
        for (int v : result.members(component)) {
            for (int w : adj(v)) {
                int component2 = result.component(w);
                if (component != component2 && last_seen[component2] != component) {
                    result.add_edge(component, component2);
                    last_seen[component2] = component;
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
    for (const auto &members : g.components) {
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

    out << "is_explicit: [";
    for (auto p : g._is_explicit) {
        out << p << ",";
    }
    out << "]" << std::endl;

    return out;
}

void get_explicit_reverse_dependencies_inner(const DepsGraphComponents &components, const DepGraph &revdeps, std::vector<std::unordered_set<int>> &cache, std::vector<bool> &is_cached, int component) {
    if (is_cached[component]) return;

    bool is_explicit = components.is_explicit(component);
    if (is_explicit) {
        cache[component] = { component };
        is_cached[component] = true;
        return;
    }

    std::unordered_set<int> result;
    for (int next_component : components.adj(component)) {
        if (!is_cached[next_component]) get_explicit_reverse_dependencies_inner(components, revdeps, cache, is_cached, next_component);
        // TODO: optimize merging
        // result.merge(cache[next_component]);
        for (auto x : cache[next_component]) {
            result.insert(x);
        }
    }

    cache[component] = std::move(result);
    is_cached[component] = true;
}

std::vector<std::unordered_set<std::string>> get_explicit_reverse_dependencies(const DepGraph &revdeps, const std::vector<std::string> &packages) {
    DepsGraphComponents components = revdeps.strongly_connected_components();

    std::vector<std::unordered_set<int>> cache(components.BaseGraph::V());
    std::vector<bool> is_cached(revdeps.BaseGraph::V(), false); 
    std::vector<std::unordered_set<std::string>> result;
    result.reserve(packages.size());
    for (auto package = packages.begin(); package != packages.end(); package++) {
        int package_vertex = revdeps.get_package(*package);
        if (package_vertex < 0) {
            // if the package name is not in the dependency graph, just return "no dependencies"
            result.push_back(std::unordered_set<std::string>());
            continue;
        }

        int package_component = components.component(package_vertex);
        get_explicit_reverse_dependencies_inner(components, revdeps, cache, is_cached, package_component);

        std::unordered_set<std::string> explicit_revdeps;
        for (auto revdep_component : cache[package_component]) {
            for (auto revdep_vertex : components.members(revdep_component)) {
                if (revdeps.is_vertex_explicit(revdep_vertex)) {
                    const std::string &revdep_name = revdeps.get_package_name(revdep_vertex);
                    explicit_revdeps.insert(revdep_name);
                }
            }
        }
        result.push_back(explicit_revdeps);
    }

    return result;
}

// TODO: handle packages that aren't in the graph
void get_explicit_reverse_dependencies_naive_one_package_inner(const DepGraph &revdeps, std::vector<std::unordered_set<int>> &cache, std::vector<bool> &is_cached, int v) {
    if (is_cached[v]) return;

    // here, is_cached doubles as a loop-prevent a la standard DFS
    is_cached[v] = true;

    if (revdeps.is_vertex_explicit(v)) {
        cache[v] = { v };
        is_cached[v] = true;
        return;
    }

    std::unordered_set<int> result;
    for (int w : revdeps.adj(v)) {
        if (!is_cached[w]) get_explicit_reverse_dependencies_naive_one_package_inner(revdeps, cache, is_cached, w);

        // TODO: optimize merging
        // result.merge(cache[next_component]);
        for (auto x : cache[w]) {
            result.insert(x);
        }
    }

    cache[v] = result;
}

std::unordered_set<std::string> get_explicit_reverse_dependencies_naive_one_package(const DepGraph &revdeps, int v) {
    std::vector<std::unordered_set<int>> cache(revdeps.BaseGraph::V());
    std::vector<bool> is_cached(revdeps.BaseGraph::V(), false);

    get_explicit_reverse_dependencies_naive_one_package_inner(revdeps, cache, is_cached, v);

    std::unordered_set<std::string> result;
    for (auto w : cache[v]) {
        const auto& package_name = revdeps.get_package_name(w);
        result.insert(package_name);
    }
    return result;
}

std::vector<std::unordered_set<std::string>> get_explicit_reverse_dependencies_naive(const DepGraph &revdeps, const std::vector<std::string> &packages) {
    std::vector<std::unordered_set<std::string>> result;
    for (const auto &package_name : packages) {
        int v = revdeps.get_package(package_name);
        result.push_back(get_explicit_reverse_dependencies_naive_one_package(revdeps, v));
    }
    return result;
}
