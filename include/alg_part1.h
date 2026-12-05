#ifndef alg_part1_h_INCLUDED
#define alg_part1_h_INCLUDED

#include <istream>
#include <map>
#include <set>
#include <string.h>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include "alg_graphs.h"

class DepsGraphComponents;

// a dependency graph, which is a digraph with...
// - strings attached to each vertex (the package names)
// - bools attached to each vertex (to mark it as explicit or dependency)
class DepGraph : public Digraph {
private:
    // map from vertex to package name
    std::vector<std::string> _package_names;
    // map from package name to vertex
    std::unordered_map<std::string, int> _package_vertices;
    // is the package explicit or implicit?
    std::vector<bool> _is_explicit;
public:
    // add a new package with the name and whether it's explicitly installed
    // return the vertex index
    int add_package(std::string, bool);

    // get the vertex corresponding to the package name, or a negative value if not found
    int get_package(const std::string &) const;

    const std::string &get_package_name(int) const;
    bool is_vertex_explicit(int) const;
    DepGraph reverse() const;

    // sort the vertices according to the package names (for tests)
    DepGraph sorted() const;

    DepsGraphComponents strongly_connected_components() const;

    bool operator==(const DepGraph &) const;
    friend std::ostream &operator<<(std::ostream &out, const DepGraph &g);
    friend std::istream &operator>>(std::istream &in, DepGraph &g);
};

// parse a file representing a dependency graph
//
// the code is not very efficient, but it's not the focus of the assignment so that's fine
//
// format:
// - each line is a package name follow by a colon followed by a space separated list of the package's dependencies
// - NOTE: there must be a space before the colon to parse correctly
std::istream &operator>>(std::istream &in, DepGraph &g);

// the strongly connected components of any digraph
class DepsGraphComponents : public Digraph {
private:
    // map from the vertex index to a list of original vertices in the component
    std::vector<std::vector<int>> components;
    // map from an original vertex to its component
    std::vector<int> component_of_vertex;
    std::vector<bool> _is_explicit;
public:
    void set_components(std::vector<std::vector<int>> &&components, std::vector<int> &&component_of_vertex, std::vector<bool> is_explicit) {
        this->components = std::move(components);
        this->component_of_vertex = std::move(component_of_vertex);
        this->_is_explicit = std::move(is_explicit);
        V(this->components.size());
    }

    const std::vector<int> &members(int component) const {
        return components[component];
    }

    int component(int v) const {
        return component_of_vertex[v];
    }

    bool is_explicit(int v) const {
        return _is_explicit[v];
    }

    bool operator==(const DepsGraphComponents &other) const {
        return _V == other._V &&
            _E == other._E &&
            *_adj == *other._adj &&
            components == other.components &&
            _is_explicit == other._is_explicit &&
            component_of_vertex == other.component_of_vertex;
    }

    friend std::ostream &operator<<(std::ostream &out, const DepsGraphComponents &g);
};

// given a dependency graph and a list of packages, find all of the "explicit reverse dependencies", i.e. "why are these packages installed?"
// returns a vector where each entry is the list of explicit packages for the corresponding package in the input package list
std::vector<std::unordered_set<std::string>> get_explicit_reverse_dependencies(const DepGraph &revdeps, const std::vector<std::string> &packages);

// given a dependency graph and a list of packages, find all of the "explicit reverse dependencies", i.e. "why are these packages installed?"
// returns a vector where each entry is the list of explicit packages for the corresponding package in the input package list
std::vector<std::unordered_set<std::string>> get_explicit_reverse_dependencies_naive(const DepGraph &revdeps, const std::vector<std::string> &packages);

#endif // alg_part1_h_INCLUDED
