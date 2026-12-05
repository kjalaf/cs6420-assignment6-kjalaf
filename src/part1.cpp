#include <iostream>
#include <fstream>
#include "alg_graphs.h"
#include "alg_part1.h"
#include "alg_stopwatch.h"

void print_usage_and_exit(char *progname) {
    std::cout << "Usage: " << progname << " [input file] [package names...]" << std::endl;
    std::cout << "  input file        text file representing a dependency graph" << std::endl;
    std::cout << "  package names     list of package names for which to find explicitly installed reverse dependencies" << std::endl;
    exit(1);
}

int main(int argc, char *argv[]) {
    if (argc < 2) print_usage_and_exit(argv[0]);
    StopWatch stopwatch;

    // parse the input file and reverse the graph
    stopwatch.reset();
    DepGraph deps;
    {
        char *filename = argv[1];

        std::ifstream input_file(filename);
        input_file >> deps;
    }
    DepGraph revdeps = deps.reverse();
    std::cout << "time to parse input file and reverse the graph: " << stopwatch.elapsed_time() << std::endl;

    // get the packages
    std::vector<std::string> packages;
    for (int i = 2; i < argc; ++i) {
        packages.push_back(argv[i]);
    }

    // get the explicitly installed reverse dependencies
    stopwatch.reset();
    auto explicit_revdeps = get_explicit_reverse_dependencies(revdeps, packages);
    std::cout << "time to compute explicit reverse dependencies: " << stopwatch.elapsed_time() << std::endl;

    // print output
    for (int i = 0; i < packages.size(); ++i) {
        std::cout << packages[i] << " :";
        for (auto revdep : explicit_revdeps[i]) {
            std::cout << " " << revdep;
        }
        std::cout << std::endl;
    }

    return 0;
}
