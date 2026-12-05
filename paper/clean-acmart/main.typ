#import "@preview/clean-acmart:0.0.1": acmart, acmart-keywords, acmart-ref, to-string
#import "@preview/diagraph:0.3.8": render

#let weber = super(sym.suit.heart)

#let title = [
  Explicit Reverse Dependencies in Package Managers
]
#let authors = (
  // You can use grouped affiliations with mark
  (
    name: [Alex Parker],
    email: [alexparker1@mail.weber.edu],
    // mark: weber,
  ),
  // Or you can put affiliations directly in the author list
  // (
  //   name: [FirstName Surname],
  //   email: [email\@email.com],
  //   // You can put any thing here, and they will automatically be appended below the author name
  //   department: [Department of Computer Science and Engineering],
  //   institute: [The Chinese University of Hong Kong],
  //   city: [Hong Kong],
  // ),
)
#let affiliations = (
  (
    name: [Weber State University],
    // mark: weber,
    department: [Department of Computer Science],
    // You can put any thing here, and they will automatically be appended below
    // city: [Hong Kong],
  ),
  // More affiliations
)
#let conference = (
  name:  [ACM SIGOPS 31th Symposium on Operating Systems Principles],
  short: [SOSP ’25],
  year:  [2025],
  date:  [October 13–16],
  venue: [Seoul, Republic of Korea],
)
#let doi = "https://doi.org/10.1145/0000000000"
// #let ccs = (
//   (
//     generic: [Software and its engineering],
//     specific: ([Virtual machines], [Virtual memory], ),
//   ),
//   (
//     generic: [Computer systems organization],
//     specific: ([Heterogeneous (hybrid) systems], ),
//   ),
// )
#let keywords = ("Virtual machine", "Virtual memory", "Operating system", )

#show: acmart.with(
  title: title,
  authors: authors,
  affiliations: affiliations,
  conference: conference,
  doi: doi,
  copyright: "cc",
  // Set review to submission ID for the review process or to "none" for the final version.
  // review: [\#001],
)


= Abstract
Two algorithms are explored for the problem of finding a list of all explicitly installed reverse dependencies for a list of packages. The first is a naive algorithm based on repeated depth-first search, and the second is a variation of Purdom's algorithm. Where $V$ is the number packages in the total dependency graph, $E$ the number of edges, and $N$ the number of input packages, the naive algorithm runs in $O(N (V + E))$ time, whereas the second algorithm runs in $O(V + E)$. Despite this asymptotic advantage, rudimentary benchmarks show that the naive algorithm tends to perform better with real-world data.

// #acmart-ccs(ccs)
// #acmart-keywords(keywords)
// #acmart-ref(to-string(title), authors, conference, doi)

= Motivation and Background
In an operating system's package manager (for example, `apt` for Debian or `pacman` for Arch Linux), packages are generally marked as "explicit" or "manual"---meaning the user at some point explicitly requested that package be installed on the machine---or as a "dependendency", meaning package was installed to ensure the correct operation of some other package. Often, these dependencies can create long chains until it becomes unclear why a package was installed. To determine why a package `A` was installed, it is necessary to traverse the reverse dependendency graph to identify which explicitly installed packages have the package `A` as a transitive dependency.

This problem can be useful for auditing a system, for example to remove unwanted packages or minimize security risks. 

= Implementation
In order to test this problem, two algorithms are explored and analyzed based on input variables $V$ (the number of vertices in the dependency graph), $E$ (the number of edges), and $N$ (the number of packages we wish to explore). The first algorithm is a naive algorithm based on repeated depth first searches, and the second is based on Purdom's algorithm. To compare the efficiency of these algorithms, I generated files representing three dependency graphs: the `apt` dependencies of a relatively fresh GitHub CodeSpaces instance (henceforth referred to as the "codespaces graph"), the `pacman` dependencies of my development machine (the "pacman graph"), and very large graph with very dense dependencies (the "giant graph").

Benchmarks were performed on a Framework 13 laptop with a 13th Gen Intel(R) Core(TM) i7-1360P CPU. The benchmarks were run several times to verify the results were reasonably consistent. Each algorithm was evaluated on 6 benchmarks; one for each of three graphs with a small number of queried packages, and another with a large number of queried packages. See @figure1 for more details.

#figure(table(
  columns: 3,
  [Benchmark], [Total Packages], [Queried Package],
  [codespaces: small], $344$, $3$,
  [codespaces: all], $344$, $344$,
  [pacman: small], $1355$, $3$,
  [pacman: all], $1355$, $1355$,
  [giant: small], $10000$, $3$,
  [giant: all], $10000$, $100000$,
), caption: [Benchmark details]) <figure1>

The intent of the benchmarks is to compare each algorithm on real-world data, different query sizes, and different levels of overlapping reverse dependencies. The times obtained are intended to evaluate under what circumstances each algorithm should be used.

= Algorithm Analysis

The naive algorithm is based on repeated depth first searches (DFS). Say you want to determine the explicit reverse dependencies of a package `A`. Then you can simply perform a DFS on the reverse dependency graph starting from `A`, stopping the recursion any time you reach an explicitly installed package. The time complexity of a single DFS is $O(V + E)$ @Cormen_Leiserson_Rivest_Stein_2022. In order to solve for a list of packages $A_1,dots,A_n$, you can simply run the search once for each input $A_i$. Thus the final complexity is $O(N (V + E))$.

There's a certain amount of redundancy in the preceding algorithm which is somewhat dissatisfying. For example, if two input packages have a shared dependency, you end up traversing from that dependency twice. This sort of overlapping sub-problem suggests using dynamic programming by memoizing the explicit reverse dependencies of each package, this runs into an issue when cycles are present. (Cycles are allowed in both `apt` and `pacman`.) As an exercise, consider what might happen with a naive memoization algorithm applied to @exampleDependencyGraph with inputs `dep3` and `dep4`.

#figure(render(
  "digraph { pkg1 -> dep1 -> dep2 -> dep1 -> dep3; pkg2 -> dep2 -> dep4 }"
), caption: [A dependency graph with cycles.]) <exampleDependencyGraph>

Therefore, a more asymptotically optimal solution requires first identifying the strongly connected components of the dependency graph and computing the "condensation" graph. A strongly connected component (SCC) is a subset of vertices of a directed graph that are mutually reachable @Cormen_Leiserson_Rivest_Stein_2022, i.e. if `A` and `B` are in the same SCC, then there exists a path from `A` to `B` and vice versa. The condensation graph is the set set of all SCCs with edges wherever constituent edges connect the SCCs. Crucially, this condensation graph is acyclic. One algorithm which accomplishes this in linear time ($O(V + E)$) is Tarjan's algorithm @Tarjan1972. After obtaining the condensation graph, you can compute the transitive closure in $O(V + E)$ using a simple memoization algorithm based on depth first search. The cache from this algorithm can be reused for each input package $A_i$ to speed up the computation. Finally, the transitive closure of the original graph can be obtained in linear time from the condensation closure @Tarjan1972 @Purdom1970-xo

The above is referred to as Purdom's algorithm @Purdom1970-xo. Because it consists of a sequence of sub-algorithms, it can be described as an "algorithm schema", where each sub-algorithm can be replaced by another. With the sub-algorithms described above, each step is linear and thus the entire algorithm is linear. However, Purdom's algorithm does require the up-front step of computing the condensation graph. As we shall see, this up-front step proves to costly for this particular problem.

= Results

#figure(image("Figure_1.png"), caption: [Benchmark results]) <benchmarkResults>

From @benchmarkResults, you can see the naive algorithm generally outperforms Purdom's algorithm. The sole exception was in running the algorithm on the "pacman all" benchmark, presumably because it was better able to re-use results. Surprisingly, the naive algorithm even out-performed Purdom's algorithm on the "giant all" benchmark, despite the extreme overlap of dependencies involved.

= Conclusion

Despite Purdom's algorithm having improved asymptotic runtime complexity, the naive algorithm still outperformed for realistic inputs. There is certainly some optimization to be done, as well as more involved benchmarks, but it seems that in case, at least, simpler really is better.

#bibliography("refs.bib", title: "References", style: "association-for-computing-machinery")

#colbreak(weak: true)
#set heading(numbering: "A.a.a")
