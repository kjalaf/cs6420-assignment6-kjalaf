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
    double elapsed_revdeps = stopwatch.elapsed_time();
    std::cout << "time to parse input file and reverse the graph: " << elapsed_revdeps << std::endl;

    // get the packages
    std::vector<std::string> packages;
    for (int i = 2; i < argc; ++i) {
        packages.push_back(argv[i]);
    }

    // get the explicitly installed reverse dependencies
    stopwatch.reset();
    auto explicit_revdeps = get_explicit_reverse_dependencies(revdeps, packages);
    double elapsed_explicit_revdeps = stopwatch.elapsed_time();
    std::cout << "time to compute explicit reverse dependencies: " << elapsed_explicit_revdeps << std::endl;

    // get the explicitly installed reverse dependencies with naive algorithm
    stopwatch.reset();
    auto explicit_revdeps_naive = get_explicit_reverse_dependencies_naive(revdeps, packages);
    double elapsed_explicit_revdeps_naive = stopwatch.elapsed_time();
    std::cout << "time to compute explicit reverse dependencies (naive): " << elapsed_explicit_revdeps_naive << std::endl;

    if (explicit_revdeps != explicit_revdeps_naive) {
        std::cerr << "IMPLEMENTATION ERROR: implementations do not have matching results" << std::endl;
        exit(2);
    }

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
