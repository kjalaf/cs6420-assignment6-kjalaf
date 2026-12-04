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
        std::string example = "package1 : dep1 dep2\npackage2 :\npackage3 : dep3 dep1\ndep3 : dep4\n";

        std::cerr << "  building `expected` graph" << std::endl;
        DepGraph expected;
        {
            DepGraph &g = expected;
            g.V(7);
            int dep1 = g.add_vertex("dep1");
            int dep2 = g.add_vertex("dep2");
            int dep3 = g.add_vertex("dep3");
            int dep4 = g.add_vertex("dep4");
            int package1 = g.add_vertex("package1");
            int package2 = g.add_vertex("package2");
            int package3 = g.add_vertex("package3");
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
}

TEST_CASE("Strongly connected components", "[scc]")
{
    SECTION("two-vertex loop")
    {
        std::string example = "a : b\nb : a\n";

        DepGraph g;
        {
            g.V(2);
            int a = g.add_vertex("a");
            int b = g.add_vertex("b");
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
        std::cerr << "starting test..." << std::endl;
        std::string example = "a : b\nb : c\nc : b\n";

        std::cerr << "  building `expected` graph" << std::endl;
        DepGraph g;
        {
            g.V(3);
            int a = g.add_vertex("a");
            int b = g.add_vertex("b");
            int c = g.add_vertex("c");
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
        std::string example = "a :\nb :\nc :\n";

        DepGraph g;
        {
            g.V(3);
            int a = g.add_vertex("a");
            int b = g.add_vertex("b");
            int c = g.add_vertex("c");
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
        std::cerr << "starting test..." << std::endl;
        std::string example = "a :\nb :\nc :\n";

        std::cerr << "  building `expected` graph" << std::endl;
        DepGraph g;
        {
            g.V(3);
            int a = g.add_vertex("a");
            int b = g.add_vertex("b");
            int c = g.add_vertex("c");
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