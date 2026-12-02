#include "alg_part1.h"
#include "alg_graphs.h"
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

int Revdeps::add_vertex(std::string package_name) {
    int v = _package_names.size();
    _package_names.push_back(package_name);
    return v;
}

bool Revdeps::operator==(Revdeps &other) {
    return _V == other._V && _E == other._E && *_adj == *other._adj && _package_names == other._package_names;
}

// parse a file into a `map` representing a dependency graph
// adapted from alg_graphs.h to handle string vertex names
std::map<std::string, std::set<std::string>> read_graph_raw(std::istream &in) {
    std::map<std::string, std::set<std::string>> adj;

    std::string line;
    while (std::getline(in, line)) {
        std::istringstream ss(line);

        // read the package name
        std::string package_name;
        ss >> package_name;

        // get the dependency list
        if (!adj.contains(package_name)) {
            std::set<std::string> deps;
            adj[package_name] = deps;
        }
        std::set<std::string> &deps = adj[package_name];

        // read the colon
        char colon;
        ss >> colon;

        // read the dependency list
        std::string dep;
        while (ss >> dep) {
            deps.insert(dep);
            if (!adj.contains(dep)) {
                std::set<std::string> xs;
                adj[dep] = xs;
            }
        }
    }

    return adj;
}

// adapted from alg_graphs.h to handle string vertex names
std::ostream &operator<<(std::ostream &out, const Revdeps &g) {
    out << g._V << std::endl
        << g._E << std::endl;
    std::string name;
    for (int v = 0; v < g._V; v++) {
        if (v < g._package_names.size()) {
            name = g._package_names[v];
        } else {
            name = "unknown2";
        }
        out << name << " : ";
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

// parse a file representing a dependency graph and return the corresponding reverse dependency graph
//
// the code is not very efficient, but it's not the focus of the assignment so that's fine
//
// format:
// - each line is a package name follow by a colon followed by a space separated list of the package's dependencies
// - NOTE: there must be a space before the colon to parse correctly
std::istream &operator>>(std::istream &in, Revdeps &g) {
    std::map<std::string, std::set<std::string>> adj = read_graph_raw(in);
    g.V(adj.size());
    g._package_names.resize(adj.size(), "unknown");

    std::map<std::string, int> indices;
    for (auto kv : adj) {
        std::string package_name = kv.first;
        std::set<std::string> &deps = kv.second;

        int v;
        if (indices.contains(package_name)) {
            v = indices[package_name];
        } else {
            v = indices.size();
            indices[package_name] = v;
            g._package_names[v] = package_name;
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
