# Smoothsort 
## History
Smoothsort is an algorith ideated by Esdger W. Dijkstra for sorting in the same memory space (situ). It is born as an optimiszed alternative to the famous J.W.j. Williams algorithm Heapsort.
### Official paper
Most of the informations used for this report come directly from the official paper published in October 1981 by the computer scientist Esdger W. Dijkstra with the name "EWD796a", "Smooth sort, an alternative for sorting in SITU". 

The paper is structured in four chapters, where he covers the reasons of the ideation, introduces some technical concepts on which the algorithm stands on, gives a detailed pseudocode with an explanation of every function used and in the conclusions motivates technical choices he had to do in order to arrive at the aimed efficiency.

During the entire presentation of the algorithm Dijkstra uses an approach he calls "program-projections", which consists of introducing definitions or variables in a restricted way, slowly expanding the projection subset to avoid overwhelming the reader. Although this method facilitate comprehension by avoiding bulk introductions of new concepts and restricting the presentation of on only one at a time, as the author noted it has the drawback of hiding the heuristics of the algorithm and presenting notions that do not make sense in isolation, but indeed facilitate the comprehension of the final outcome.   
### The problem with Heapsort
Dijkstra proposed the Smoothsort algorithm because he fount the Heapsort efficient but unable to exploit sorting condition of the sequence given. The two algorithms share in fact the same order N * log(N) in the worst case scenario, however Smoothsort is capable take advantage of a nearly sorted sequence computing the best case scenario in order N (compared to Heapsort order N * log(N)).

The key difference between the two implementations is the modality of pruning a max heap tree (containing the sequence elements). While Heapsorts trims the tree leaf by leaf, Smoothsort prunes the tree at the root, potentially causing more unbalanced subrtees (taken care by multiple funcitons) but overall transitioning smoothly between worst and best case scenario's orders. Hence the origin of its name. 
## Reconstruction
### The idea
### Pseudocode
### Implementation
### Ambiguities

## Evaluation
### Theoretical analysis
### Practical analysis

## Legacy
### Real case use

## Conclusions

## Sources and references