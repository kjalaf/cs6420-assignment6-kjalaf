#include "alg_part1.h"
#include <iostream>
#include <sstream>
#define CATCH_CONFIG_MAIN // Tells Catch2 to provide a main() function
#include <catch2/catch_all.hpp>
#include <fstream>
#include <string>

TEST_CASE("Test parsing", "[parser]")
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