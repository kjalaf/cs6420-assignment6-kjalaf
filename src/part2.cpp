#include <iostream>
#include <fstream>
#include <sstream>
#include <utility>
#include "alg_graphs.h"
#include "alg_part1.h"
#include "alg_stopwatch.h"

struct BenchmarkResults {
    std::string name;
    double parse_time;
    double optimized_time;
    double naive_time;
};

BenchmarkResults run_benchmark(std::string &name, std::string &filename, std::vector<std::string> &packages) {
    BenchmarkResults results;
    results.name = name;

    StopWatch stopwatch;

    // load and parse
    stopwatch.reset();
    std::ifstream file(filename);
    DepGraph deps;

    stopwatch.reset();
    file >> deps;
    DepGraph revdeps = deps.reverse();
    results.parse_time = stopwatch.elapsed_time();

    // get the explicitly installed reverse dependencies
    stopwatch.reset();
    auto explicit_revdeps_optimized = get_explicit_reverse_dependencies(revdeps, packages);
    results.optimized_time = stopwatch.elapsed_time();

    // get the explicitly installed reverse dependencies with naive algorithm
    stopwatch.reset();
    auto explicit_revdeps_naive = get_explicit_reverse_dependencies_naive(revdeps, packages);
    results.naive_time = stopwatch.elapsed_time();

    if (explicit_revdeps_optimized != explicit_revdeps_naive) {
        std::cerr << "IMPLEMENTATION ERROR: implementations do not have matching results" << std::endl;
        exit(2);
    }

    return results;
}

BenchmarkResults run_benchmark_all_packages(std::string &name, std::string &filename) {
    BenchmarkResults results;
    results.name = name;

    StopWatch stopwatch;

    // load and parse
    stopwatch.reset();
    std::ifstream file(filename);
    DepGraph deps;

    stopwatch.reset();
    file >> deps;
    DepGraph revdeps = deps.reverse();
    results.parse_time = stopwatch.elapsed_time();

    // get all packages
    std::vector<std::string> packages;
    for (int v = 0; v < revdeps.BaseGraph::V(); ++v) {
        packages.push_back(revdeps.get_package_name(v));
    }

    // get the explicitly installed reverse dependencies
    stopwatch.reset();
    auto explicit_revdeps_optimized = get_explicit_reverse_dependencies(revdeps, packages);
    results.optimized_time = stopwatch.elapsed_time();

    // get the explicitly installed reverse dependencies with naive algorithm
    stopwatch.reset();
    auto explicit_revdeps_naive = get_explicit_reverse_dependencies_naive(revdeps, packages);
    results.naive_time = stopwatch.elapsed_time();

    if (explicit_revdeps_optimized != explicit_revdeps_naive) {
        std::cerr << "IMPLEMENTATION ERROR: implementations do not have matching results" << std::endl;
        exit(2);
    }

    return results;
}

void print_result(const BenchmarkResults &result) {
    std::cout << result.name << "," << result.parse_time << "," << result.naive_time << "," << result.optimized_time << std::endl;
}

int main() {
    std::cout << "name,parse_time,naive_time,optimized_time" << std::endl;
    {
        std::string name = "codespace: small number of packages";
        std::string filename = "../resources/packages_example_codespace.txt";
        std::vector<std::string> packages = { "gcc", "gpg", "libssl3" };
        BenchmarkResults result = run_benchmark(name, filename, packages);
        print_result(result);
    }
    {
        std::string name = "codespace: all packages";
        std::string filename = "../resources/packages_example_codespace.txt";
        BenchmarkResults result = run_benchmark_all_packages(name, filename);
        print_result(result);
    }
    {
        std::string name = "pacman: small number of packages";
        std::string filename = "../resources/packages_example_pacman.txt";
        std::vector<std::string> packages = { "glibc", "libffi", "libx11" };
        BenchmarkResults result = run_benchmark(name, filename, packages);
        print_result(result);
    }
    {
        std::string name = "pacman: all packages";
        std::string filename = "../resources/packages_example_pacman.txt";
        BenchmarkResults result = run_benchmark_all_packages(name, filename);
        print_result(result);
    }
    {
        std::string name = "giant: small number of packages";
        std::string filename = "../resources/packages_example_giant.txt";
        std::vector<std::string> packages = { "package_99_50", "package_90_10", "package_10_15" };
        BenchmarkResults result = run_benchmark(name, filename, packages);
        print_result(result);
    }
    {
        std::string name = "giant: large number of packages";
        std::string filename = "../resources/packages_example_giant.txt";
        std::vector<std::string> packages;
        for (int v = 0; v < 99; ++v) {
            std::stringstream ss;
            ss << "package_99_" << v;
            packages.push_back(ss.str());
        }
        BenchmarkResults result = run_benchmark(name, filename, packages);
        print_result(result);
    }
    // {
    //     std::string name = "giant all packages";
    //     std::string filename = "../resources/packages_example_giant.txt";
    //     BenchmarkResults result = run_benchmark_all_packages(name, filename);
    //     print_result(result);
    // }

    // for (const auto &result : results) {
    // }
    return 0;
}
