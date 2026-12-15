# Smoothsort 
## History
Smoothsort is an algorithm ideated by Edsger W. Dijkstra for sorting in the same memory position (situ). It is born as an optimized alternative to the famous J.W.J. Williams's algorithm "Heapsort".
### Official paper
Most of the informations used for this report come directly from the official paper published in _Science of Computer Programming 1 (1982)_, written by the computer scientist Edsger W. Dijkstra and named "EWD796a, Smoothsort, an alternative for sorting in SITU". 

The paper is structured in four sections, where the author covers the reasons of the ideation, introduces some technical concepts on which the algorithm stands on, gives a detailed pseudocode with an explanation of every function,variable and relation and motivates some technical choices needed in order to arrive at the aimed efficiency.

During the entire presentation of the algorithm Dijkstra uses an approach he calls "program-projections", which consists of introducing definitions or variables in a restricted way, slowly expanding the projection subset to avoid overwhelming the reader. Although this method facilitate comprehension by avoiding bulk introductions of new concepts and restricting the presentation to one complication at a time, as the author noted it has the drawback of hiding the heuristics of the algorithm and presenting notions that do not make sense in isolation, but indeed facilitate the comprehension of the final outcome.
### The problem with Heapsort
Dijkstra ideated the Smoothsort algorithm taking inspiration from William's Heapsort model. He found his algorithm efficient, although unable to exploit sorting condition of the sequence given, leading to the same execution time both when the sequence is completely unsorted and when it is nearly done. The two algorithms share in fact the same _O(n*log(n))_ in the worst case scenario, however Smoothsort is capable of taking advantage of a nearly sorted sequence, computing the best case scenario in just _O(n)_ (compared to Heapsort _O(n*log(n))_).

The key difference between the two implementations is the modality of pruning a max heap tree (containing the sequence elements). While Heapsorts trims the tree leaf by leaf, Smoothsort prunes the tree at the root, potentially causing more unbalanced subtrees (taken care by multiple functions) but overall transitioning smoothly between worst and best case scenario's orders. Hence the origin of its name. 
## Reconstruction
The general idea of Smoothsort is to sort in place by managing a forest of ordered binary trees inside the starting array, without the need of pointers or extra memory.\
The array m[0...n-1] is split by the variable q into prefix (m[0...q-1]) and suffix (m[q...n-1]). The prefix is the unsorted part of the sequence, although it is organized in a postorder traversal tree in wich no son exceeds the value of the father (and so where the route is the maximum value), while the suffix is the already ordered part in its final position.

The algorithm can be divided in two main phases:
- a construction phase, where q grows from 1 to n and one element at a time is added to the right of the prefix's forest;
- an extraction phase, where at every step q is reduced by 1 and the rightmost element of the tree is removed and placed in its final place in the suffix. Removing the root makes the tree split into two subtrees, which are taken care of by ad hoc functions.

What makes the algorithm apparently complex is the recurrent computation to derive the shape of the next three from that of the preceding one, essential to ensure the maximum efficiency in the case of a nearly sorted sequence.
### The concepts
During the presentation of the algorithm, Dijkstra introduced one at a time relations (identified by the letter P), variables and functions. 

#### Variables and definitions
- n, m(i)\
	Length and array. The paper defines the algorithm only for n ≥ 1;
- q	\
    Length of the unsorted prefix;
- r\
	Index of the last element of the prefix, i.e. r = q−1. Starting from r := X instead sorts m(X..X+n−1);
- LPₙ \
    Leonardo numbers: LP₀ = LP₁ = 1, LPₙ₊₂ = LPₙ₊₁ + LPₙ + 1, \
    i.e. 1, 1, 3, 5, 9, 15, 25, 41, … (LP₋₁ = −1);
- stretch	\
    Block of LPₙ consecutive elements read as the postorder traversal of a binary tree: seqₙ = seqₙ₋₁ seqₙ₋₂ root. Its root is its last element;
- standard concatenation\
	Split of the prefix into the longest stretch that fits, then recursively the remainder. It uses the minimum number of stretches (Remark 1);
- (p, b, c)\
	Compact description of that split. b = LPₙ, c = LPₙ₋₁ (called "companion"), and p is a binary representation of the stretches present;
- up, down\
	Up increases (b,c) = (b+c+1, b), down decreases (b,c) = (c, b−c−1). In the code they are paired with a shift in p (p := p/2; up and down; p := 2p);
- trusty and dubious \
    A stretch is trusty if it is max heap and it is dubious if its two sub-stretches are trusty (so only its root may violate heap order). A stretch of length 1 is both. 

#### Relations
- P0	\
    ∀ i < j, j ≥ q: m(i) ≤ m(j). The suffix is sorted and is greater or equal everything before it, q=1 means fully sorted;
- P1	\
    The prefix is the postorder traversal of a tree where no son exceeds its father, so that the rightmost element is the maximum one;
- P2	\
    (p,b,c) represents the standard concatenation of length q;
- P3	\
    (during phase 2) all stretches of the standard concatenation are trusty;
- P3′	\
    (during phase 1) only the rightmost stretch may be dubious;
- P4	\
    (during phase 2) the roots of the stretches are ascending left to right;
- P4′	\
    (during phase 1) the same, only for trusty stretches that also appear in the standard concatenation of length N.

#### Repair functions
- sift\
    Equivalent to heapsort's sift-down but simpler, because the Leonardo numbers give every inner node exactly two sons. Applied to the root of a dubious stretch to make it trusty (checks for sons larger that roots and swaps);
- trinkle\
    Like sift, but it also compares with the root of the stretch to the left. It makes a dubious stretch trusty and puts its root into the ascending sequence of roots;
- semitrinkle\
    Used when the stretch is already trusty (the sons just exposed in phase 2). It only compares with the root to its left and calls trinkle if a swap is needed.

### Pseudocode

### Implementation
??
### Ambiguities and choices
??

## Evaluation
### Theoretical analysis
### Practical analysis

## Legacy
### Real case use
## Conclusions

## Sources and references
- Official paper EWD796a, "Smoothsort, an alternative for sorting in SITU" - Edsger W. Dijkstra
- Treesort 3, Communications of the ACM - Robert W. Floyd
- Heapsort, Communications of the ACM - J.W.J. Williams
