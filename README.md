# Assignment 6

Alex Parker \
W01584016

## Description

Some test files are in `resources`. Specifically...

- [resources](./resources/packages_example1.txt)
- [resources](./resources/packages_example_codespace.txt)
- [resources](./resources/packages_example_pacman.txt)

```
Usage: ./prog1 [input file] [package names...]
  input file        text file representing a dependency graph
  package names     list of package names for which to find explicitly installed reverse dependencies
```

For example:

```
$ ./prog1 ../resources/packages_example_codespace.txt gcc gpg libssl3
```

Or you can run `./prog2` to get a CSV table with several benchmarks all at once.

## Deliverables

- [main function](./src/part1.cpp)
  - [algorithms](./src/alg_part1.cpp) (in a separate file so I can test them)
- [tests](./test/tester1.cpp)
