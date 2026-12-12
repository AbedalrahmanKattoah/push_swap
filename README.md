*This project has been created as part of the 42 curriculum by akattoua, oabu-jal.*

# push_swap

## Description

**push_swap** is a sorting project written in C. Given a list of unique integers placed in a stack `a`, and an empty stack `b`, the program must print the shortest possible sequence of operations that sorts `a` in ascending order (smallest number on top).

Only the following operations are allowed:

| Operation | Effect |
|---|---|
| `sa` / `sb` / `ss` | swap the first two elements of a / b / both |
| `pa` / `pb` | push the top of b onto a / the top of a onto b |
| `ra` / `rb` / `rr` | rotate a / b / both (top goes to the bottom) |
| `rra` / `rrb` / `rrr` | reverse rotate a / b / both (bottom goes to the top) |

The goal is to understand algorithmic complexity in practice: several strategies are implemented, and the program can report how many operations each one used.

### Features

- Strict input validation: non-numeric values, duplicates and values outside the `int` range print `Error` on `stderr`. No arguments prints nothing.
- Four sorting strategies selectable by flag, plus a hardcoded sorter for tiny inputs.
- An `--adaptive` mode that picks a strategy according to how disordered the input is.
- A `--bench` mode that prints statistics on `stderr`, so `stdout` stays clean for the checker.

## Contributions

| Part | Author |
|---|---|
| Circular doubly linked list and the stack operations (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`) | akattoua |
| Simple strategy (selection sort) | akattoua |
| Input parsing and validation (from `main`) | oabu-jal |
| Medium strategy (chunk sort) | oabu-jal |
| Complex strategy (LIS-based insertion) | akattoua and oabu-jal, together |

## Instructions

### Compilation

```bash
make        # builds ./push_swap
make clean  # removes object files
make fclean # removes objects and the binary
make re     # fclean + all
```

The project links against our own `libft`.

### Usage

```bash
./push_swap [--bench] [--simple | --medium | --complex | --adaptive] <numbers...>
```

Flags must come **before** the numbers. At most one strategy flag and at most one `--bench` are accepted; anything else is an error.

```bash
./push_swap 3 2 5 1 4
./push_swap --simple 3 2 5 1 4
./push_swap --bench --complex "3 2 5 1 4"
```

The numbers can be given as separate arguments or as one quoted string.

### Testing

```bash
ARG=($(shuf -i 0-10000 -n 100)); ./push_swap "${ARG[@]}" | ./checker_linux "${ARG[@]}"
ARG=($(shuf -i 0-10000 -n 500)); ./push_swap "${ARG[@]}" | wc -l
```

The first command should print `OK`; the second counts the operations.

### Error handling

| Input | Result |
|---|---|
| non-numeric argument | `Error` on stderr |
| duplicate number | `Error` on stderr |
| number above `INT_MAX` or below `INT_MIN` | `Error` on stderr |
| no arguments | nothing printed, prompt returned |

## Algorithms

Before any strategy runs, the values are ranked (`set_index`) so each element has an index from `0` to `n - 1`. This lets the algorithms compare small consecutive integers instead of arbitrary values.

### Hardcoded sort (n ≤ 5)

For 2 to 5 elements the number of possible permutations is tiny, so a general algorithm would waste operations on overhead.

- **2 elements**: `sa` if they are inverted.
- **3 elements**: the 5 possible unsorted cases are matched explicitly and solved in at most 2 operations.
- **4 and 5 elements**: the smallest element is repeatedly rotated to the top (using `ra` or `rra`, whichever is shorter) and pushed to `b`, until 3 remain. Those are sorted with the 3-element case, then everything is pushed back with `pa`.

Worst case stays well below the 12-operation limit for 5 elements, and the cost is bounded by a constant, so we consider it O(1).

### Simple strategy: selection sort, O(n²)

Repeatedly find the minimum in `a`, bring it to the top with the shortest rotation direction, and push it to `b`. When `a` is empty, push everything back. It is easy to reason about and correct, but the operation count grows quadratically, which is why it is only competitive on small or nearly sorted inputs.

### Medium strategy: chunk sort, O(n√n)

The sorted range of indexes is divided into about √n chunks.

1. **Phase one**: walk through `a` and push elements to `b` chunk by chunk, smallest chunk first. Elements of the current chunk are pushed; the rest are rotated past. Inside `b`, the smaller elements of a chunk are rotated to the bottom so `b` is roughly ordered.
2. **Phase two**: repeatedly bring the largest remaining element of `b` to the top (shortest direction) and push it to `a`.

Using about √n chunks keeps each rotation short, which gives the O(n√n) behaviour. Stacks are circular doubly linked lists, so rotations and pushes are O(1).

### Complex strategy: LIS-based insertion, O(n log n)

The idea is to avoid moving elements that are already in a good relative order.

1. Compute the **Longest Increasing Subsequence** (LIS) of the values in `a`. These elements stay in `a`; everything else is pushed to `b`.
2. For every element of `b`, compute the cost of inserting it at its correct position in `a`: the number of `ra`/`rra` needed in `a` plus `rb`/`rrb` needed to bring it to the top of `b`. Moves in the same direction are merged into `rr` or `rrr`.
3. Push the **cheapest** element each time and recompute, until `b` is empty.
4. Finally rotate `a` so the smallest element is on top.

Keeping the LIS in place minimizes the number of pushes, and always choosing the cheapest insertion gives a low total operation count in practice.

### Adaptive strategy

The program computes a **disorder** value between 0 and 1 (the ratio of inversions to the maximum possible). It then selects a strategy:

- low disorder: the simple strategy, which is very cheap on nearly sorted data;
- medium disorder: the chunk strategy;
- high disorder: the LIS-based strategy.

Inputs of 5 elements or fewer always use the hardcoded sorter.

### Why these choices

- **Selection sort** is the baseline required by the project and shows the O(n²) cost clearly.
- **Chunk sort** is simple to implement and reaches O(n√n) without heavy bookkeeping.
- **LIS + cheapest insertion** gives the best operation counts for 100 and 500 numbers.
- **Adaptive** combines them, because no single strategy is best for every kind of input.
- **Circular doubly linked lists** make every stack operation O(1).

### Bench output

With `--bench`, the following goes to `stderr`: the disorder percentage, the strategy used and its complexity class, the total number of operations, and a per-operation breakdown (`sa sb ss pa pb`, then `ra rb rr rra rrb rrr`).

## Resources

### References

- [Push_swap subject (42)](https://projects.intra.42.fr/) (project subject)
- [Longest increasing subsequence (Wikipedia)](https://en.wikipedia.org/wiki/Longest_increasing_subsequence)
- [Selection sort (Wikipedia)](https://en.wikipedia.org/wiki/Selection_sort)
- [Big-O notation (Wikipedia)](https://en.wikipedia.org/wiki/Big_O_notation)
- [Sorting algorithm overview (Wikipedia)](https://en.wikipedia.org/wiki/Sorting_algorithm)
- [Inversion count (Wikipedia)](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics))
- [Doubly linked list (Wikipedia)](https://en.wikipedia.org/wiki/Doubly_linked_list)

### Use of AI

AI (Claude) was used as a helper, not as a replacement for understanding the project. It was used for:

- discussing the logic of the algorithms (chunk sort and the LIS-based approach) before we wrote them;
- reviewing code and fixing norm and compile errors (function length, number of variables per function, file splitting);
- writing and debugging the hardcoded sort for 2 to 5 elements and its operation helpers;
- suggesting shell commands to generate random test inputs and check results;
- drafting this README.

All code was read, tested and understood by us before being kept.
