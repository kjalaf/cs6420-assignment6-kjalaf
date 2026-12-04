#ifndef alg_part1_h_INCLUDED
#define alg_part1_h_INCLUDED

#include <istream>
#include <string.h>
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
    std::vector<bool> _is_explicit;
public:
    // add a new package with the name and whether it's explicitly installed
    // return the vertex index
    int add_package(std::string, bool);

    DepsGraphComponents strongly_connected_components();

    bool operator==(DepGraph &);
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
public:
    void set_components(std::vector<std::vector<int>> components, std::vector<int> component_of_vertex) {
        this->components = components;
        this->component_of_vertex = component_of_vertex;
        V(this->components.size());
    }

    const std::vector<int> &members(int component) {
        return components[component];
    }

    int component(int v) {
        return component_of_vertex[v];
    }

    bool operator==(DepsGraphComponents &other) {
        return _V == other._V &&
            _E == other._E &&
            *_adj == *other._adj &&
            components == other.components &&
            component_of_vertex == other.component_of_vertex;
    }

    friend std::ostream &operator<<(std::ostream &out, const DepsGraphComponents &g);
};

// topological sort based on breadth-first search
// this is based on the same principle as [Kahn's algorithm](https://en.wikipedia.org/wiki/Topological_sorting#Kahn's_algorithm)
// but doesn't mutate the graph
//
// assumes the graph is a DAG with no self-loops
//
// (copied from assignment 2)
std::vector<int> toposort_bfs(Digraph &graph);

#endif // alg_part1_h_INCLUDED
