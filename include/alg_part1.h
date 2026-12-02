#ifndef alg_part1_h_INCLUDED
#define alg_part1_h_INCLUDED

#include <istream>
#include <string.h>
#include <vector>
#include "alg_graphs.h"

class Revdeps : public Digraph {
private:
    // map from vertex to package name
    std::vector<std::string> _package_names;
public:
    // add a new package with the name
    // return the vertex index
    int add_vertex(std::string);

    bool operator==(Revdeps &);
    friend std::ostream &operator<<(std::ostream &out, const Revdeps &g);
    friend std::istream &operator>>(std::istream &in, Revdeps &g);
};

// parse a file representing a dependency graph and return the corresponding reverse dependency graph
//
// the code is not very efficient, but it's not the focus of the assignment so that's fine
//
// format:
// - each line is a package name follow by a colon followed by a space separated list of the package's dependencies
// - NOTE: there must be a space before the colon to parse correctly
std::istream &operator>>(std::istream &in, BaseGraph &g);

#endif // alg_part1_h_INCLUDED
