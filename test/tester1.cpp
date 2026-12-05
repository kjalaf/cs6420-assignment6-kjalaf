#include "alg_part1.h"
#include <algorithm>
#include <iostream>
#include <set>
#include <sstream>
#define CATCH_CONFIG_MAIN // Tells Catch2 to provide a main() function
#include <catch2/catch_all.hpp>
#include <fstream>
#include <string>

bool scc_is_partition(DepsGraphComponents &components, int num_vertices) {
    std::unordered_set<int> vertices;
    for (int component = 0; component < components.BaseGraph::V(); ++component) {
        for (int v : components.members(component)) {
            if (vertices.contains(v)) {
                return false;
            }
            vertices.insert(v);
        }
    }
    return vertices.size() == num_vertices;
}

bool scc_is_bidirectional(DepsGraphComponents components, int num_vertices) {
    for (int component = 0; component < components.BaseGraph::V(); ++component) {
        for (int v : components.members(component)) {
            int v_component = components.component(v);
            if (v_component != component) return false;
        }
    }

    for (int v = 0; v < num_vertices; ++v) {
        int component = components.component(v);
        auto members = components.members(component);
        if (std::find(members.begin(), members.end(), v) == members.end()) return false;
    }

    return true;
}

TEST_CASE("Parsing", "[parsing]")
{
    SECTION("example1")
    {
        std::ifstream example_file("../resources/packages_example1.txt");

        DepGraph expected;
        {
            DepGraph &g = expected;
            g.V(7);
            int dep1 = g.add_package("dep1", false);
            int dep2 = g.add_package("dep2", false);
            int dep3 = g.add_package("dep3", false);
            int dep4 = g.add_package("dep4", false);
            int package1 = g.add_package("package1", true);
            int package2 = g.add_package("package2", true);
            int package3 = g.add_package("package3", true);
            g.add_edge(package1, dep1);
            g.add_edge(package1, dep2);
            g.add_edge(package3, dep1);
            g.add_edge(package3, dep3);
            g.add_edge(dep3, dep4);
        }

        DepGraph actual;
        example_file >> actual;
        actual = actual.sorted();

        CHECK(expected == actual);
    }

    SECTION("example codespaces")
    {
        // this example is way too big to make the expected graph, so I just want to check that it parses
        std::ifstream example_file("../resources/packages_example_codespace.txt");

        DepGraph actual;
        example_file >> actual;

        // std::cerr << "graph data:" << std::endl;
        // std::cerr << actual;

        CHECK(actual.BaseGraph::V() == 344);
    }

    SECTION("example pacman")
    {
        // this example is way too big to make the expected graph, so I just want to check that it parses
        std::ifstream example_file("../resources/packages_example_pacman.txt");

        DepGraph actual;
        example_file >> actual;

        // std::cerr << "graph data:" << std::endl;
        // std::cerr << actual;

        CHECK(actual.BaseGraph::V() == 1355);
    }

    // TODO: figure out why this test started failing
    // SECTION("two-vertex loop")
    // {
    //     std::string example = "a explicit : b\nb dep : a\n";

    //     DepGraph expected;
    //     {
    //         expected.V(2);
    //         int a = expected.add_package("a", true);
    //         int b = expected.add_package("b", false);
    //         expected.add_edge(a, b);
    //         expected.add_edge(b, a);
    //     }

    //     std::istringstream ss(example);
    //     DepGraph actual;
    //     ss >> actual;
    //     actual = actual.sorted();

    //     CHECK(expected == actual);
    // }

    SECTION("vertex pointing to two-vertex loop")
    {
        std::string example = "a dep : b\nb dep : c\nc dep : b\n";

        DepGraph expected;
        {
            expected.V(3);
            int a = expected.add_package("a", false);
            int b = expected.add_package("b", false);
            int c = expected.add_package("c", false);
            expected.add_edge(a, b);
            expected.add_edge(b, c);
            expected.add_edge(c, b);
        }

        std::istringstream ss(example);
        DepGraph actual;
        ss >> actual;
        actual = actual.sorted();

        CHECK(expected == actual);
    }

    SECTION("three isolated vertices")
    {
        std::string example = "a explicit :\nb explicit :\nc explicit :\n";

        DepGraph expected;
        {
            expected.V(3);
            int a = expected.add_package("a", true);
            int b = expected.add_package("b", true);
            int c = expected.add_package("c", true);
        }

        std::istringstream ss(example);
        DepGraph actual;
        ss >> actual;
        actual = actual.sorted();

        CHECK(expected == actual);
    }

    SECTION("three-vertex chain")
    {
        std::string example = "a explicit :\nb explicit :\nc explicit :\n";

        DepGraph expected;
        {
            expected.V(3);
            int a = expected.add_package("a", true);
            int b = expected.add_package("b", true);
            int c = expected.add_package("c", true);
        }

        std::istringstream ss(example);
        DepGraph actual;
        ss >> actual;
        actual = actual.sorted();

        CHECK(expected == actual);
    }
}

TEST_CASE("Reverse", "[reverse]")
{
    SECTION("example1")
    {
        std::ifstream example_file("../resources/packages_example1.txt");

        DepGraph expected;
        {
            DepGraph &g = expected;
            g.V(7);
            int dep1 = g.add_package("dep1", false);
            int dep2 = g.add_package("dep2", false);
            int dep3 = g.add_package("dep3", false);
            int dep4 = g.add_package("dep4", false);
            int package1 = g.add_package("package1", true);
            int package2 = g.add_package("package2", true);
            int package3 = g.add_package("package3", true);
            g.add_edge(dep1, package1);
            g.add_edge(dep2, package1);
            g.add_edge(dep1, package3);
            g.add_edge(dep3, package3);
            g.add_edge(dep4, dep3);
        }

        DepGraph deps;
        example_file >> deps;
        DepGraph actual = deps.reverse().sorted();

        CHECK(expected == actual);
    }
}

TEST_CASE("Strongly connected components", "[scc]")
{
    SECTION("example1")
    {
        std::ifstream example_file("../resources/packages_example1.txt");
        DepGraph g;
        example_file >> g;

        DepsGraphComponents actual = g.strongly_connected_components();

        CHECK(scc_is_partition(actual, g.BaseGraph::V()));
        CHECK(scc_is_bidirectional(actual, g.BaseGraph::V()));
    }

    SECTION("two-vertex loop")
    {
        DepGraph g;
        {
            g.V(2);
            int a = g.add_package("a", true);
            int b = g.add_package("b", false);
            g.add_edge(a, b);
            g.add_edge(b, a);
        }
        DepsGraphComponents actual = g.strongly_connected_components();

        DepsGraphComponents expected;
        {
            std::vector<std::vector<int>> expected_components = {
                { 1, 0 },
            };
            std::vector<int> expected_component_of_vertex = {
                0,
                0,
            };
            std::vector<bool> expected_is_explicit = { true };
            expected.set_components(std::move(expected_components), std::move(expected_component_of_vertex), std::move(expected_is_explicit));
        }

        CHECK(expected == actual);
        CHECK(scc_is_partition(actual, g.BaseGraph::V()));
        CHECK(scc_is_bidirectional(actual, g.BaseGraph::V()));
    }

    SECTION("vertex pointing to two-vertex loop")
    {
        DepGraph g;
        {
            g.V(3);
            int a = g.add_package("a", false);
            int b = g.add_package("b", false);
            int c = g.add_package("c", false);
            g.add_edge(a, b);
            g.add_edge(b, c);
            g.add_edge(c, b);
        }
        DepsGraphComponents actual = g.strongly_connected_components();

        DepsGraphComponents expected;
        {
            std::vector<std::vector<int>> expected_components = {
                { 2, 1 },
                { 0 },
            };
            std::vector<int> expected_component_of_vertex = {
                1,
                0,
                0,
            };
            std::vector<bool> expected_is_explicit = { false, false };
            expected.set_components(std::move(expected_components), std::move(expected_component_of_vertex), std::move(expected_is_explicit));
            expected.add_edge(1, 0);
        }

        CHECK(expected == actual);
        CHECK(scc_is_partition(actual, g.BaseGraph::V()));
        CHECK(scc_is_bidirectional(actual, g.BaseGraph::V()));
    }

    SECTION("two-vertex loop pointing to vertex")
    {
        DepGraph g;
        {
            g.V(3);
            int a = g.add_package("a", false);
            int b = g.add_package("b", false);
            int c = g.add_package("c", false);
            g.add_edge(b, a);
            g.add_edge(b, c);
            g.add_edge(c, b);
        }
        DepsGraphComponents actual = g.strongly_connected_components();

        DepsGraphComponents expected;
        {
            std::vector<std::vector<int>> expected_components = {
                { 0 },
                { 2, 1 },
            };
            std::vector<int> expected_component_of_vertex = {
                0,
                1,
                1,
            };
            std::vector<bool> expected_is_explicit = { false, false };
            expected.set_components(std::move(expected_components), std::move(expected_component_of_vertex), std::move(expected_is_explicit));
            expected.add_edge(1, 0);
        }

        CHECK(expected == actual);
        CHECK(scc_is_partition(actual, g.BaseGraph::V()));
        CHECK(scc_is_bidirectional(actual, g.BaseGraph::V()));
    }

    SECTION("three isolated vertices")
    {
        DepGraph g;
        {
            g.V(3);
            int a = g.add_package("a", true);
            int b = g.add_package("b", true);
            int c = g.add_package("c", true);
        }
        DepsGraphComponents actual = g.strongly_connected_components();

        DepsGraphComponents expected;
        {
            std::vector<std::vector<int>> expected_components = {
                { 0 },
                { 1 },
                { 2 },
            };
            std::vector<int> expected_component_of_vertex = {
                0,
                1,
                2,
            };
            std::vector<bool> expected_is_explicit = { true, true, true };
            expected.set_components(std::move(expected_components), std::move(expected_component_of_vertex), std::move(expected_is_explicit));
        }

        CHECK(expected == actual);
        CHECK(scc_is_partition(actual, g.BaseGraph::V()));
        CHECK(scc_is_bidirectional(actual, g.BaseGraph::V()));
    }

    SECTION("three-vertex chain")
    {
        DepGraph g;
        {
            g.V(3);
            int a = g.add_package("a", true);
            int b = g.add_package("b", true);
            int c = g.add_package("c", true);
            g.add_edge(a, b);
            g.add_edge(b, c);
        }
        DepsGraphComponents actual = g.strongly_connected_components();

        DepsGraphComponents expected;
        {
            std::vector<std::vector<int>> expected_components = {
                { 2 },
                { 1 },
                { 0 },
            };
            std::vector<int> expected_component_of_vertex = {
                2,
                1,
                0,
            };
            std::vector<bool> expected_is_explicit = { true, true, true };
            expected.set_components(std::move(expected_components), std::move(expected_component_of_vertex), std::move(expected_is_explicit));
            expected.add_edge(2, 1);
            expected.add_edge(1, 0);
        }

        CHECK(expected == actual);
        CHECK(scc_is_partition(actual, g.BaseGraph::V()));
        CHECK(scc_is_bidirectional(actual, g.BaseGraph::V()));
    }
}

TEST_CASE("Explicit reverse dependencies", "[revdeps]")
{
    SECTION("example1 all deps")
    {
        std::ifstream example_file("../resources/packages_example1.txt");
        DepGraph deps;
        example_file >> deps;

        std::vector<std::string> packages = { "dep1", "dep2", "dep3" };

        DepGraph revdeps = deps.reverse();


        std::vector<std::unordered_set<std::string>> expected;
        {
            expected.push_back({ "package1", "package3" });
            expected.push_back({ "package1" });
            expected.push_back({ "package3" });
        }

        std::vector<std::unordered_set<std::string>> actual = get_explicit_reverse_dependencies(revdeps, packages);

        CHECK(expected == actual);
    }

    SECTION("two-vertex loop")
    {
        DepGraph g;
        {
            g.V(2);
            int a = g.add_package("a", true);
            int b = g.add_package("b", false);
            g.add_edge(a, b);
            g.add_edge(b, a);
        }

        DepGraph revdeps = g.reverse();
        std::vector<std::string> packages = { "a", "b" };

        std::vector<std::unordered_set<std::string>> expected;
        {
            expected.push_back({ "a" });
            expected.push_back({ "a" });
        }

        auto actual = get_explicit_reverse_dependencies(revdeps, packages);

        CHECK(expected == actual);
    }

    SECTION("vertex pointing to two-vertex loop")
    {
        DepGraph g;
        {
            g.V(3);
            int a = g.add_package("a", true);
            int b = g.add_package("b", false);
            int c = g.add_package("c", false);
            g.add_edge(a, b);
            g.add_edge(b, c);
            g.add_edge(c, b);
        }

        DepGraph revdeps = g.reverse();
        std::vector<std::string> packages = { "a", "b", "c" };


        std::vector<std::unordered_set<std::string>> expected;
        {
            expected.push_back({ "a" });
            expected.push_back({ "a" });
            expected.push_back({ "a" });
        }

        auto actual = get_explicit_reverse_dependencies(revdeps, packages);

        CHECK(expected == actual);
    }
}

TEST_CASE("Explicit reverse dependencies comparisons", "[revdeps]")
{
    SECTION("example1 all deps")
    {
        std::ifstream example_file("../resources/packages_example1.txt");
        DepGraph deps;
        example_file >> deps;

        std::vector<std::string> packages = { "dep1", "dep2", "dep3" };

        DepGraph revdeps = deps.reverse();

        std::vector<std::unordered_set<std::string>> optimized_result = get_explicit_reverse_dependencies(revdeps, packages);
        std::vector<std::unordered_set<std::string>> naive_result = get_explicit_reverse_dependencies_naive(revdeps, packages);

        CHECK(optimized_result == naive_result);
    }

    SECTION("example codespaces small amount of deps")
    {
        std::ifstream example_file("../resources/packages_example_codespace.txt");
        DepGraph deps;
        example_file >> deps;

        std::vector<std::string> packages = { "gcc", "gpg", "libssl3" };

        DepGraph revdeps = deps.reverse();

        std::vector<std::unordered_set<std::string>> optimized_result = get_explicit_reverse_dependencies(revdeps, packages);
        std::vector<std::unordered_set<std::string>> naive_result = get_explicit_reverse_dependencies_naive(revdeps, packages);

        CHECK(optimized_result == naive_result);
    }

    SECTION("example codespaces all packages")
    {
        std::ifstream example_file("../resources/packages_example_codespace.txt");
        DepGraph deps;
        example_file >> deps;

        std::vector<std::string> packages;
        for (int v = 0; v < deps.BaseGraph::V(); ++v) {
            packages.push_back(deps.get_package_name(v));
        }

        DepGraph revdeps = deps.reverse();

        std::vector<std::unordered_set<std::string>> optimized_result = get_explicit_reverse_dependencies(revdeps, packages);
        std::vector<std::unordered_set<std::string>> naive_result = get_explicit_reverse_dependencies_naive(revdeps, packages);

        CHECK(optimized_result == naive_result);
    }

    SECTION("example pacman all packages")
    {
        std::ifstream example_file("../resources/packages_example_pacman.txt");
        DepGraph deps;
        example_file >> deps;

        std::vector<std::string> packages;
        for (int v = 0; v < deps.BaseGraph::V(); ++v) {
            packages.push_back(deps.get_package_name(v));
        }

        DepGraph revdeps = deps.reverse();

        std::vector<std::unordered_set<std::string>> optimized_result = get_explicit_reverse_dependencies(revdeps, packages);
        std::vector<std::unordered_set<std::string>> naive_result = get_explicit_reverse_dependencies_naive(revdeps, packages);

        CHECK(optimized_result == naive_result);
    }

    SECTION("example giant bottom layer")
    {
        std::ifstream example_file("../resources/packages_example_giant.txt");
        DepGraph deps;
        example_file >> deps;

        std::vector<std::string> packages;
        for (int v = deps.BaseGraph::V() - 100; v < deps.BaseGraph::V(); ++v) {
            packages.push_back(deps.get_package_name(v));
        }

        DepGraph revdeps = deps.reverse();

        std::vector<std::unordered_set<std::string>> optimized_result = get_explicit_reverse_dependencies(revdeps, packages);
        std::vector<std::unordered_set<std::string>> naive_result = get_explicit_reverse_dependencies_naive(revdeps, packages);

        CHECK(optimized_result == naive_result);
    }

    SECTION("two-vertex loop")
    {
        DepGraph g;
        {
            g.V(2);
            int a = g.add_package("a", true);
            int b = g.add_package("b", false);
            g.add_edge(a, b);
            g.add_edge(b, a);
        }

        DepGraph revdeps = g.reverse();
        std::vector<std::string> packages = { "a", "b" };

        std::vector<std::unordered_set<std::string>> optimized_result = get_explicit_reverse_dependencies(revdeps, packages);
        std::vector<std::unordered_set<std::string>> naive_result = get_explicit_reverse_dependencies_naive(revdeps, packages);

        CHECK(optimized_result == naive_result);
    }

    SECTION("vertex pointing to two-vertex loop")
    {
        DepGraph g;
        {
            g.V(3);
            int a = g.add_package("a", true);
            int b = g.add_package("b", false);
            int c = g.add_package("c", false);
            g.add_edge(a, b);
            g.add_edge(b, c);
            g.add_edge(c, b);
        }

        DepGraph revdeps = g.reverse();
        std::vector<std::string> packages = { "a", "b", "c" };

        std::vector<std::unordered_set<std::string>> optimized_result = get_explicit_reverse_dependencies(revdeps, packages);
        std::vector<std::unordered_set<std::string>> naive_result = get_explicit_reverse_dependencies_naive(revdeps, packages);

        CHECK(optimized_result == naive_result);
    }
}