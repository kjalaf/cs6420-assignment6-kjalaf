#include "alg_part1.h"
#include <iostream>
#include <sstream>
#define CATCH_CONFIG_MAIN // Tells Catch2 to provide a main() function
#include <catch2/catch_all.hpp>
#include <fstream>
#include <string>

TEST_CASE("Parsing", "[parsing]")
{
    SECTION("example1")
    {
        std::cerr << "starting test..." << std::endl;
        std::string example = "package1 explicit : dep1 dep2\npackage2 explicit :\npackage3 explicit : dep3 dep1\ndep3 dep : dep4\n";

        std::cerr << "  building `expected` graph" << std::endl;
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

        std::cerr << "  parsing `actual` graph" << std::endl;
        std::istringstream ss(example);
        DepGraph actual;
        ss >> actual;

        std::cerr << "  checking equality" << std::endl;
        CHECK(expected == actual);
    }

    SECTION("two-vertex loop")
    {
        std::string example = "a explicit : b\nb dep : a\n";

        DepGraph expected;
        {
            expected.V(2);
            int a = expected.add_package("a", true);
            int b = expected.add_package("b", false);
            expected.add_edge(a, b);
            expected.add_edge(b, a);
        }

        std::istringstream ss(example);
        DepGraph actual;
        ss >> actual;

        CHECK(expected == actual);
    }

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

        CHECK(expected == actual);
    }
}

TEST_CASE("Strongly connected components", "[scc]")
{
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
            expected.set_components(expected_components, expected_component_of_vertex);
        }

        CHECK(expected == actual);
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
            expected.set_components(expected_components, expected_component_of_vertex);
            expected.add_edge(1, 0);
        }

        CHECK(expected == actual);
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
            expected.set_components(expected_components, expected_component_of_vertex);
        }

        CHECK(expected == actual);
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
            expected.set_components(expected_components, expected_component_of_vertex);
            expected.add_edge(2, 1);
            expected.add_edge(1, 0);
        }

        CHECK(expected == actual);
    }
}