# Discrete Structures Semester Project (Fall 2026)

Group members: Ghulam Shabir (Roll No: 25F-0785), Ahmad Mujtaba (Roll No: 25F-0803)

Language: C++ only. The code uses just `<iostream>` and `<string>`, so it compiles with a plain `g++` and needs no extra flags.

## Files

| File                                      | Contents                                                                               |
| ----------------------------------------- | -------------------------------------------------------------------------------------- |
| `q1.cpp`                                  | Question 1: Propositional Logic (Part a: simplification, Part b: rules of inference)   |
| `q2.cpp`                                  | Question 2: Graph Theory (Part a: bipartite, Part b: Hamiltonian, Part c: Kruskal MST) |
| `Discrete_Structures_Project_Report.docx` | Source code and test cases with outputs                                                |

## How to compile and run

```
g++ q1.cpp -o q1
g++ q2.cpp -o q2
```

Windows: run `q1.exe` and `q2.exe`. Linux/Mac: run `./q1` and `./q2`.

---

## Question 1: Propositional Logic

### Input symbols

| Meaning   | Type this   |
| --------- | ----------- |
| NOT       | `~`         |
| AND       | `&`         |
| OR        | `\|`        |
| IMPLIES   | `->`        |
| IFF       | `<->`       |
| Constants | `T` and `F` |

Variables are single letters, e.g. `p q r s`.

### Menu

1. Simplify an equation (Part a)
2. Test rules of inference (Part b)
3. Exit

### Part (a): simplification

The equation is read at runtime and checked first. It is rejected, with the reason, if it has:

- more than 4 distinct variables
- a variable longer than 1 character
- fewer than 10 or more than 20 tokens (variables and operators, brackets not counted)
- unbalanced brackets, two operators in a row, a missing operand, or an unknown symbol

Then the program:

1. Removes `<->` and `->` first (Biconditional and Conditional laws).
2. Applies the other laws from the top of the equation in a fixed order and prints each numbered step with the law name.
3. Stops when no law applies (at most 100 steps, so it always terminates).
4. Prints the final equation and a truth table of the original and final equation, then `EQUIVALENT` or `NOT EQUIVALENT`.

The 13 laws: Biconditional, Contrapositive, Conditional, Double Negation, De Morgan's, Identity, Domination, Negation, Idempotent, Absorption, Distributive, Commutative, Associative.

Example: `~(~p) & T | (q & F | (r & ~r))` gives `p`.

### Part (b): rules of inference

Choose 1 to 9 to test a built-in rule, or 0 to type your own argument in this form:

```
p -> q, q / p
```

Premises are separated by commas, then `/`, then the conclusion (up to 10 premises, up to 6 variables).

- If the argument is valid, it prints `Valid` and the full truth table with critical rows (all premises true) marked.
- If it is not valid, it prints `False` and one counterexample row.

Built-in rules: 1 Modus Ponens, 2 Modus Tollens, 3 Hypothetical Syllogism, 4 Disjunctive Syllogism, 5 Addition, 6 Simplification, 7 Conjunction, 8 Resolution, 9 Constructive Dilemma.

| Test | How to run                    | Result |
| ---- | ----------------------------- | ------ |
| 1    | choice `1`                    | Valid  |
| 2    | choice `3`                    | Valid  |
| 3    | choice `4`                    | Valid  |
| 4    | choice `0`, `p -> q, q / p`   | False  |
| 5    | choice `0`, `p -> q, ~p / ~q` | False  |
| 6    | choice `9`                    | Valid  |

---

## Question 2: Graph Theory

The graph is stored as an adjacency matrix (1 = edge, 0 = no edge). Run the parts in order on the same graph.

### Input

1. Number of vertices (1 to 20).
2. One name per vertex.
3. Number of edges.
4. Each edge as two vertex names, e.g. `A B`.

### Menu

1. Check if the graph is bipartite and, if not, make it bipartite (Part a)
2. Make the bipartite graph Hamiltonian (Part b)
3. Make the graph Kruskal-ready and find its MST (Part c)
4. Exit

### Part (a): bipartite check

- BFS 2-colouring of every component.
- If bipartite, it prints the two sets.
- If not, it prints the odd cycle, subdivides an edge of the cycle with a new vertex, prints the new matrix, and checks again.

### Part (b): Hamiltonian

- Backtracking search (with a `visited` array) for a Hamiltonian circuit and a Hamiltonian path, reported separately in `{v1, v2, ...}` form.
- If there is no circuit, it explains why (bridges and degree-2 vertices), lists the edges that would create a circuit and keep the graph bipartite, and asks you to choose one.
- It then re-checks and confirms the graph is still bipartite.

### Part (c): Kruskal's algorithm

1. Asks for a positive weight for every edge.
2. Checks connectivity with Union-Find. If the graph is disconnected, it shows the components and asks for an edge between two of them (with its weight).
3. Sorts the edges by weight.
4. Prints every edge considered as accepted or rejected, then the MST edges and the total weight.

### Test graphs

**Test Graph 1** (7 vertices `A B C D E F G`, 8 edges `A B, A C, B D, C D, D E, E F, E G, F G`)

| Step   | What happens                                                                                                                                                      |
| ------ | ----------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Menu 1 | Not bipartite, odd cycle E-F-G. Edge E-G is subdivided with new vertex H. Sets `{A, D, F, H}` and `{B, C, E, G}`                                                  |
| Menu 2 | No circuit (D-E is a bridge). Path `{B, A, C, D, E, F, G, H}`. Choose edge **C-F** (option 3 in the list). Circuit `{A, B, D, E, H, G, F, C, A}`, still bipartite |
| Menu 3 | Weights in the order asked: A-B 4, A-C 6, B-D 5, C-D 3, C-F 9, D-E 8, E-F 2, E-H 3, F-G 7, G-H 4. MST has 7 edges, **total weight 29**                            |

**Test Graph 2** (7 vertices `S1 S2 S3 C1 C2 C3 C4`, 5 edges `S1 C1, S1 C2, S2 C2, S3 C3, S3 C4`)

| Step   | What happens                                                                                                                                          |
| ------ | ----------------------------------------------------------------------------------------------------------------------------------------------------- |
| Menu 1 | Bipartite: `{S1, S2, S3}` and `{C1, C2, C3, C4}`                                                                                                      |
| Menu 3 | Weights: S1-C1 2, S1-C2 4, S2-C2 1, S3-C3 3, S3-C4 5. Two components, so enter the edge `S2 C3` with weight `6`. MST has 6 edges, **total weight 21** |

Tip: weights are asked in vertex order, so read each prompt (e.g. `Weight of C-F:`) before typing.

---

## Notes

- Equal-weight edges are taken in the order they appear, so the accepted edges for ties can differ from another valid MST. The total weight is the same.
- The Hamiltonian path printed may differ from another valid one (several exist).
- Maximum graph size is 30 vertices (20 on input, the rest for added vertices).
- Not every law is applied to every shape of input. The Distributive and Commutative laws are used only when they help another law apply (for example `p & (~p | q)`). The task does not require a minimal form.
