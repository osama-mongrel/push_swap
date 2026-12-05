*This project has been created as part of the 42 curriculum by <login1>, <login2>.*

# push_swap

## Description

`push_swap` sorts a list of integers using two stacks, `a` and `b`, and a fixed set of
11 operations (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`).
The program receives the numbers as arguments, with the first argument on top of stack `a`,
and prints the shortest sequence of operations it can find that leaves `a` sorted in
ascending order and `b` empty.

This version implements **four strategies**:

| Flag | Strategy | Complexity class |
|---|---|---|
| `--simple` | Minimum extraction | O(n²) |
| `--medium` | Chunk sort | O(n√n) |
| `--complex` | LSD radix sort (binary) | O(n log n) |
| `--adaptive` (default) | Chooses one of the above from the input's disorder | depends on the regime |

It also measures the input's **disorder** before sorting and offers a `--bench` mode
that reports statistics on stderr.

## Instructions

### Compilation

```sh
make        # builds libft, then push_swap
make clean  # removes object files
make fclean # removes object files and the binaries
make re     # fclean + all
```

The project compiles with `cc -Wall -Wextra -Werror` and never relinks when nothing changed.

### Usage

```sh
./push_swap [flags] numbers...
```

```sh
./push_swap 2 1 3 6 5 8                 # adaptive strategy (default)
./push_swap --simple 5 4 3 2 1
./push_swap --medium "42 -7 100 3"      # numbers may be given in one string
./push_swap --complex "3 2" 1 0         # or mixed
./push_swap --bench --medium 4 67 3 87 23 > /dev/null
```

Check the result with the provided checker:

```sh
ARG=$(shuf -i 0-9999 -n 500 | tr '\n' ' ')
./push_swap $ARG | ./checker_linux $ARG   # OK
./push_swap $ARG | wc -l                  # number of operations
```

### Argument rules (our choices)

- Flags must come **before** the numbers. Any argument starting with `--` is treated as a flag.
  A single `-` followed by digits is a negative number.
- If several strategy flags are given, **the last one wins**.
- Unknown flag (`--foo`) → `Error`.
- Each argument may contain several numbers separated by spaces (`"3 2 1"`).
- `Error\n` is printed on stderr for: non-numeric input, a lone sign (`+`, `-`), an empty
  argument or one containing only spaces, a value outside the `int` range, or duplicates
  (`0` and `-0` count as duplicates).
- No numbers (no arguments, or flags only) → the program prints nothing.
- Input that is already sorted → the program prints nothing.

### Bench mode

With `--bench`, after sorting, the program prints to **stderr**:

```
[bench] disorder: 49.93%
[bench] strategy: Medium / O(n√n)
[bench] total_ops: 739
[bench] sa: 0 sb: 0 ss: 0 pa: 100 pb: 100
[bench] ra: 270 rb: 152 rr: 0 rra: 0 rrb: 117 rrr: 0
```

stdout still contains only the operations, so the output can still be piped into the checker.

## Algorithms

All strategies work on **ranks** rather than raw values. Right after parsing, each number is
replaced by the number of elements smaller than it (`42 -7 100 3` → `2 0 3 1`). The ranks are
exactly `0 … n-1`, so a rank is also the element's final position, groups of values are simple
ranges, and every rank is a small non-negative integer, which radix sort needs.

Two helpers are shared by several strategies:

- **Cheapest rotation.** To bring the element at position `p` (0 = top) of a stack of size `s`
  to the top, `ra` costs `p` moves and `rra` costs `s - p`. We use whichever is smaller.
- **Sorting 2 or 3 numbers.** All 6 orders of 3 numbers were solved by hand. The rule is: bring
  the maximum to the bottom (`ra` if it is on top, `rra` if it is in the middle), then `sa` if
  the top two are reversed. That takes at most 2 operations. Inputs of size 2 or 3 always use
  this rule, whatever the flag.

### Disorder metric

Before any operation, we count the pairs `(i, j)` with `i` above `j` and `a[i] > a[j]`
(the inversions), and divide by the total number of pairs `n(n-1)/2`.
0 means sorted, 1 means sorted in reverse, and a random list gives about 0.5.

### Simple: minimum extraction, O(n²)

While more than 3 elements remain in `a`: bring the minimum to the top using the cheapest
rotation, then `pb`. Sort the last 3 with the rule above, then `pa` everything back. The
elements come back in increasing order, because the smallest were pushed first.

**Complexity:** `n` pushes, each preceded by up to `n/2` rotations, gives O(n²) operations.
It is very good for small inputs (6 to 9 operations for 5 numbers), which is why the adaptive
strategy also uses it for 5 elements or fewer.

### Medium: chunk sort, O(n√n)

**Phase 1.** Split the ranks into chunks of size `k`. Push every element of chunk `[0, k)` to `b`
in whatever order they appear: if the top of `a` belongs to the current chunk, `pb`, otherwise
`ra`. When `b` holds `k` elements, move on to `[k, 2k)`, and so on until `a` is empty.

**Phase 2.** `b` is now sorted chunk by chunk (but not inside each chunk). Repeatedly bring the
maximum of `b` to the top (cheapest of `rb`/`rrb`) and `pa`. `a` builds up sorted from the bottom.

**Choosing `k`.** If chunks are too small, phase 1 makes too many passes over `a`. If they are
too large, `b` is messy and phase 2 rotates a lot. We measured random inputs (averages of 5 runs):

| Chunk size | 100 numbers | 500 numbers |
|---|---|---|
| 4 | ~1,270 | ~26,300 |
| 10 | ~820 | ~13,300 |
| 15 | ~740 | ~10,000 |
| 20 | ~755 | ~8,600 |
| 30 | ~770 | ~7,400 |
| 40 | ~870 | ~7,270 |

The best size grows like √n, so we use `k = 3·⌈√n⌉ / 2` (16 for 100, 34 for 500). `math.h` is
not allowed, so the square root is computed with an integer loop.

**Complexity:** with `k ≈ √n` there are √n chunks, and each one costs at most one pass over `a`
(n rotations), so phase 1 is O(n√n). In phase 2 the maximum of `b` is always in the top chunk,
so it is at most about `k` positions from the top or bottom, which is O(√n) per element and
O(n√n) in total.

### Complex: LSD radix sort, O(n log n)

We sort the ranks bit by bit, starting from the least significant bit. For each bit, we look at
the `n` elements of `a` exactly once: `pb` if the bit is 0, `ra` if it is 1. Then we `pa` everything
back. Each pass keeps the relative order inside the 0-group and the 1-group (it is stable), so
after the pass on the most significant bit the stack is sorted. The number of passes is the
number of bits of `n - 1`: 7 for 100 numbers, 9 for 500.

**Complexity:** ⌈log₂ n⌉ passes of at most 2n operations each gives O(n log n).
It uses exactly 1,084 operations for 100 numbers and 6,784 for 500.

### Adaptive

| Condition | Method | Class |
|---|---|---|
| size ≤ 3 | 3-element rule | O(1) |
| size ≤ 5 | Simple | O(n²), but n is tiny |
| disorder < 0.2 | Simple | O(n²) |
| 0.2 ≤ disorder < 0.5 | Medium | O(n√n) |
| disorder ≥ 0.5 | Complex | O(n log n) |

**Why these thresholds.** For low disorder, most elements are already in place relative to each
other, and minimum extraction stays cheap. For example, swapping two distant numbers in
`0 … 99` costs 251 operations. For medium disorder, chunks give the best counts at both sizes we
measured. For high disorder, radix has a fixed cost that does not depend on the order of the input.

**A method we tried and rejected: bubble sort.** One pass walks around stack `a`
(`sa` when the top two are reversed, then `ra`). It is excellent when the misplaced elements are
neighbours (`2 1 3 5 4 6` sorts in 8 operations), but an element far from its place moves only one
position per pass. With one swap of two distant numbers among 100, it needed 5,609 operations,
against 251 for minimum extraction, so we did not use it.

### Measured results (random inputs)

| Strategy | 100 numbers | 500 numbers |
|---|---|---|
| Simple | ~1,450 | ~32,000 |
| Medium | ~730 | ~7,250 |
| Complex | 1,084 | 6,784 |

Complexity classes describe how a strategy **grows**, not which one is fastest at a given size:
radix has the best class, but at 100 numbers the chunk sort uses fewer operations.

## Technical choices

- **Stack:** a singly linked list (`value`, `index` = rank, `next`). `ra` needs the last node and
  `rra` the second-to-last, which are found by walking the list. That costs time, not printed
  operations, and stays instant for 500 elements.
- **Operations layer:** four "silent" movements (`swap`, `push`, `rotate`, `rev_rotate`) only
  rearrange nodes. The 11 public operations call them, increase their own counter, and print their
  name exactly once. This is why `ss` prints `ss` and not `sa` + `sb`.
- **No global variables:** the operation counters live in a `t_count` struct created in `main`
  and passed down to every operation.
- **Memory:** every error path frees the stack and, during parsing, the array returned by
  `ft_split`. Checked with `valgrind --leak-check=full` and `-fsanitize=address`.

## Resources

- [Radix sort](https://en.wikipedia.org/wiki/Radix_sort)
- [Selection sort](https://en.wikipedia.org/wiki/Selection_sort): minimum extraction is its stack version
- [Bubble sort](https://en.wikipedia.org/wiki/Bubble_sort)
- [Inversions](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)): the basis of the disorder metric
- [Big O notation](https://en.wikipedia.org/wiki/Big_O_notation)

### Use of AI

We used Claude (Anthropic) as a **tutor**, on the condition that it would not hand us the
algorithms. Concretely:

- **Guidance, not solutions:** it proposed the overall architecture and broke the work into small
  steps. It asked questions and gave paper exercises (the 6 orders of 3 numbers, chunk and radix
  traces by hand). We wrote the parsing, the operations, the three sorting strategies, the ranks,
  the disorder metric, the flags and the bench counters ourselves.
- **Review and testing:** it compiled and tested our successive versions, with a memory checker and
  a script that replays the printed operations. It pointed out bugs (use-after-free, an index
  incremented twice, an off-by-one in `count_bits`, operator precedence with `t_list **`), and we
  fixed them ourselves.
- **Measurements:** it ran the chunk-size and bubble-sort experiments reported above.
- **Mechanical cleanup:** it wrote the header and Makefile, split the code into files for the Norm,
  replaced forbidden libc functions (`ft_atol`, digit-by-digit printing of the disorder percentage),
  and split `main` into `main` / `run` / `select_sort`. We reviewed every change.

## Contributions

| Member | Main work |
|---|---|
| <login1> | … |
| <login2> | … |
