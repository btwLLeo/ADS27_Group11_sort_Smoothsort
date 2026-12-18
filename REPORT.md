# Smoothsort 
## History
Smoothsort is an algorithm devised by Edsger W. Dijkstra for sorting in the same memory position (situ). It is born as an optimized alternative to the famous J.W.J. Williams's algorithm "Heapsort".
### Official paper
Most of the informations used for this report come directly from the official paper published in _Science of Computer Programming 1 (1982)_, written by the computer scientist Edsger W. Dijkstra and named "Smoothsort, an alternative for sorting in SITU". 

The paper is structured in four sections, where the author covers the reasons of the ideation, introduces some technical concepts on which the algorithm stands on, provides a code in which he applies function,variable and relation discussed and motivates some technical choices needed in order to arrive at the aimed efficiency.

During the entire presentation of the algorithm Dijkstra uses an approach he calls "program-projections", which consists of introducing definitions or variables in a restricted way, slowly expanding the projection subset to avoid overwhelming the reader. Although this method facilitate comprehension by avoiding bulk introductions of new concepts and restricting the presentation to one complication at a time, as the author noted it has the drawback of hiding the heuristics of the algorithm and presenting notions that do not make sense in isolation, but indeed facilitate the comprehension of the final outcome.
### The problem with Heapsort
Dijkstra devised the Smoothsort algorithm taking inspiration from Williams's Heapsort model. He found Heapsort efficient, although unable to exploit sorting condition of the sequence given, leading to the same execution time both when the sequence is completely unsorted and when it is nearly done. The two algorithms share in fact the same _O(n*log(n))_ in the worst case scenario, however Smoothsort is capable of taking advantage of a nearly sorted sequence and the author claims that the best case scenario in just _O(n)_ (compared to Heapsort's _O(n*log(n))_).

The key difference between the two implementations is the modality of pruning a max heap tree (containing the sequence elements). While Heapsort trims the tree leaf by leaf, Smoothsort prunes the tree at the root, potentially causing more unbalanced subtrees (taken care by multiple functions) but overall transitioning smoothly between worst and best case scenario's orders. Hence the origin of its name. 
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
- **n, m(i)**\
	Length and array. The paper defines the algorithm only for n ≥ 1;
- **q**	\
    Length of the unsorted prefix;
- **r**\
	Index of the last element of the prefix, i.e. r = q−1. Starting from r := X instead sorts m(X..X+n−1);
- **LPₙ** \
    Leonardo numbers: LP₀ = LP₁ = 1, LPₙ₊₂ = LPₙ₊₁ + LPₙ + 1. \
    i.e. 1, 1, 3, 5, 9, 15, 25, 41, … (LP₋₁ = −1);
- **stretch**	\
    Block of LPₙ consecutive elements read as the postorder traversal of a binary tree: seqₙ = seqₙ₋₁ seqₙ₋₂ root. Its root is its last element;
- **standard concatenation**\
	Split of the prefix into the longest stretch that fits, then recursively the remainder. It uses the minimum number of stretches (Remark 1);
- **(p, b, c)**\
	Compact description of that split. b = LPₙ, c = LPₙ₋₁ (called "companion"), and p is a binary representation of the stretches present;
- **UP, DOWN**\
	UP increases (b,c) = (b+c+1, b), DOWN decreases (b,c) = (c, b−c−1). In the code they are paired with a shift in p (p = p/2; UP and DOWN; p = 2p);
- **trusty and dubious** \
    A stretch is trusty if it is max heap and it is dubious if its two sub-stretches are trusty (so only its root may violate heap order). A stretch of length 1 is both. 

#### Relations
- **P0**	\
    ∀ i < j, j ≥ q: m(i) ≤ m(j). The suffix is sorted and is greater or equal everything before it, q=1 means fully sorted;
- **P1**	\
    The prefix is the postorder traversal of a tree where no son exceeds its father, so that the rightmost element is the maximum one;
- **P2**	\
    (p,b,c) represents the standard concatenation of length q;
- **P3**	\
    (during phase 2) all stretches of the standard concatenation of the prefix are trusty;
- **P3′**	\
    (during phase 1) only the rightmost stretch of the prefix may be dubious, because of the just added element;
- **P4**	\
    (during phase 2) the roots of the stretches are ascending left to right. In the last sections Dijkstra argues on how it would be possible to omit it and just search for the maximum root among the stretches, however that would require a higher execution time (not _O(n)_ anymore);
- **P4′**	\
    (during phase 1) the roots of the trusty stretches that also appear in the standard concatenation of length n are ascending left to right.

#### Repair functions
- **SIFT**\
    Equivalent to heapsort's sift-down but simpler, because the Leonardo numbers give every inner node exactly two sons. Is applied to the root of a dubious stretch to make it trusty (checks for sons larger that roots and swaps);
- **TRINKLE**\
    Like sift, but it also compares with the root of the stretch to the left. It makes a dubious stretch trusty and puts its root into the ascending sequence of roots;
- **SEMITRINKLE**\
    Used when the stretch is already trusty (the sons just exposed in phase 2). It only compares with the root to its left and calls trinkle if a swap is needed.

### Pseudocode
The pseudocode follows the the paper's final code (last pages of seciton 3), although there have been made personal changes to it: 
- guarded commands (if … [] … fi, do … od) are written as if/else and while;
- the routines take explicit parameters instead of sharing variables such as r1, b1, c1; 
- where the paper's guards overlap on equal keys, a fixed rule is applied (see Ambiguities).

```
UP(b,c):   (b,c) := (b+c+1, b)
DOWN(b,c): (b,c) := (c, b−c−1)

procedure SMOOTHSORT(m[0..N−1]):                   // n ≥ 1
    q := 1; r := 0;  (p, b, c) := (1, 1, 1); 
    
    // phase 1: construction, P3′ ∧ P4′ (all stretches trusty, except the rightmost, which may be dubious)
    while q ≠ n:
        if p mod 8 = 3:                            // two adjacent stretches (last digits of p are 11)
            SIFT(r, b, c)                          
            p := (p+1)/4 ; UP(b,c) ; UP(b,c)       // merge the two trees (see note A)
        else if p mod 4 = 1:                       // no merge is possible
            if q + c < n:                          // (see note B)
                SIFT(r, b, c)                      
            else:         
                TRINKLE(r, p, b, c)
            DOWN(b,c) ; p := 2p
            while b ≠ 1: DOWN(b,c) ; p := 2p
            p:= p + 1                              // append a stretch of length 1
        q := q+1 ; r := r+1
    TRINKLE(r, p, b, c)                            // now P3 ∧ P4 hold
    
    // ---- phase 2: extraction
    while q ≠ 1:
        q := q − 1                                 // rightmost root (maximum one) is removed 
        if b = 1:                                  // rightmost stretch is singleton 
            r := r − 1 ; p := p − 1
            while even(p): p := p/2 ; UP(b,c)
        else if b ≥ 3:                             // (see note C)
            p := p − 1 ; r := (r − b + c)          // r becomes root of left son
            if p > 0: SEMITRINKLE(r, p, b, c)
            DOWN(b,c) ; p := 2p + 1
            r := r + c                             // r becomes root of right son
            SEMITRINKLE(r, p, b, c)
            DOWN(b,c) ; p := 2p + 1

procedure SIFT(r1, b1, c1):
    while b1 ≥ 3:
        r2 := (r1 − b1 + c1)                       // left son (right son is r1−1)
        if m[r2] < m[r1−1]:                        // left son smaller than right one
            r2 := r1 − 1; DOWN(b1,c1)
        if m[r1] ≥ m[r2]: b1 := 1                  // if heap order holds, force exit
        else: swap(m[r1], m[r2]) ; r1 := r2 ; DOWN(b1,c1)

procedure TRINKLE(r1, p1, b1, c1):
    while p1 > 0:
        while even(p1): p1 := p1/2 ; UP(b1,c1)
        r3 := r1 − b1                              // root of the stretch to the left
        if p1 = 1 cor m[r3] ≤ m[r1]:               // either no son or not larger than father
            p1 := 0
        else if p1 > 1 cand m[r3] > m[r1]:         // son larger than father
            p1 := p1 − 1
            if b1 = 1:                             // if no sons, swap r1, r3
                swap(m[r1], m[r3]) ; r1 := r3
            else if b1 ≥ 3:                        // otherwise take r2 as largest son
                r2 := r1 − b1 + c1
                if m[r2] < m[r1−1]:
                    r2 := r1 − 1 ; DOWN(b1,c1) ; p1 := 2·p1
                if m[r3] ≥ m[r2]:                  // if son is the largest of the three, swap r1,r3
                    swap(m[r1], m[r3]) ; r1 := r3
                else:                              // otherwise swap r1,r2
                    swap(m[r1], m[r2]) ; r1 := r2 ; DOWN(b1,c1) ; p1 := 0
    SIFT(r1, b1, c1)

procedure SEMITRINKLE(r, p, b, c):               
    r1 := r − c                                    // root of the preceding stretch
    if m[r1] > m[r]:                               // swaps just if the root is smaller than preceding stretch's root
        swap(m[r], m[r1]) ; TRINKLE(r1, p, b, c)
```

#### Notes on the code
- **A, merge.** \
p mod 8 = 3 means the two lowest stretches have consecutive Leonardo sizes. With the new element they form one stretch two levels up, so the bits 011 become 1, and the two UPs move (b, c) accordingly.
- **B, SIFT or TRINKLE.** \
If the stretch just completed will still be in the final standard concatenation (q + c ≥ n), its root must also fit into the ascending sequence of roots (P4′), so use TRINKLE. Otherwise it will be absorbed later, and SIFT is enough.
- **C, phase 2.** \
If b = 1, just drop the root and renormalise p. If b ≥ 3, the root's two sons become two stretches of their own, and each gets a SEMITRINKLE because it is already trusty.

### Ambiguities and choices

- **Parameter passing** \
  In the paper the calling conventions are given in prose only, because the author did not want to assume a parameter mechanism, the routines share the variables r1, b1, c1. On this report are used explicit by-value parameters, so TRINKLE and SEMITRINKLE work on copies of (p, b, c), as the paper describes.

- **Equal keys**\
  In SIFT and TRINKLE, the paper's guards m(r2) ≥ m(r1−1) / m(r2) ≤ m(r1−1) both hold when the two sons are equal. The same happens in TRINKLE with m(r3) ≥ m(r2) / m(r3) ≤ m(r2), so the guarded command may take either branch. In the above pseudocode has been used a fixed rule, between two sons the left son wins, and between the left root r3 and the son r2 , r3 wins.

- **cor / cand**\
  They are Dijkstra's conditional "or" and "and", here are implemented as short-circuit || and &&, so m[r3] is never read when r3 = −1.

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
