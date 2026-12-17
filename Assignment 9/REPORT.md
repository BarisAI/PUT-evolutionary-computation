# Hybrid evolutionary algorithm

Baris Surmelioglu (152048) and Ozan Polat (150918)

Poznan University of Technology / Evolutionary Computation / Assignment 9

## 1. Research question and problem

Can combining two locally optimized tours outperform repeated starts (MSLS), perturbation (ILS) or removal and repair (LNS) under the same nominal time limit? We compare random assembly of inherited paths with heuristic repair and isolate the effect of local search after repair.

Each instance contains 200 nodes. Select exactly 100 distinct nodes and order them in a cycle. Minimize the sum of selected node costs and all 100 edge lengths, including the return to the first node. Round each Euclidean distance to the nearest integer before summing, with halves rounded up.

## 2. Steady-state evolution

The population holds 20 tours keyed by objective. Equal scores are rejected even when the tours differ. This is stricter than checking identical tours. Each iteration generates one child. A successful child immediately replaces the worst member and can become a parent in the next iteration.

### 2.1 Population and replacement pseudocode

```
HEA(instance, method, seed, budget)
    seed the random generator
    start timer and create empty ordered map P
    while size(P) < 20
        t = STEEPEST(first 100 nodes of a random permutation)
        if cost(t) absent from P then insert t keyed by cost(t)
        abort if initialization would exceed 10,000 attempts
    while elapsed time < budget
        i = uniform integer in [0,19]
        j = uniform integer in [0,18]
        if j >= i then j = j + 1
        A, B = tours at ranks i, j in P
        if method = 1 then t = BLOCKS(A,B)
        else t = REPAIR_CROSS(A,B,instance)
        if method != 3 then t = STEEPEST(t)
        if cost(t) in P then reject and count duplicate
        else if cost(t) < largest key in P
            replace the worst tour with t
    return tour at smallest key in P
```

Each ordered pair has probability 1/380. Selecting the first parent uniformly also randomizes the base tour for repair. The best population score can only stay constant or decrease.

## 3. Recombination operators

### 3.1 Operator 1 / Random assembly of common paths

Edges are undirected. A path traversed backwards in the second parent therefore remains a shared path. Cutting at a missing edge prevents an inherited path from being split at the array boundary.

```
BLOCKS(A,B)
    index each node by its position in B
    mark edge (u,v) of A shared if both endpoints occur in B
        and their positions differ by 1 or 99
    if all edges shared then return A
    traverse A once starting after the first nonshared edge
        skip nodes absent from B
        if the incoming edge is nonshared then start a new block
        append the node to the current block
    shuffle all nodes outside the intersection
    add singleton blocks from this list until 100 nodes are present
    shuffle the blocks uniformly
    independently reverse each block with probability 1/2
    concatenate and close the cycle
```

The child inherits every shared edge before local search. Isolated common nodes are singleton blocks. New connections may be long, giving steepest search more work to do.

### 3.2 Operator 2 / Ordered intersection and weighted repair

```
REPAIR_CROSS(A,B,instance)
    T = nodes of A also present in B, in their original order
    if T is empty then seed it with one uniformly random node of A
    if instance = TSPB then rotate T at a random cut
    while size(T) < 100
        for each node u outside T
            evaluate every legal insertion position of u
            b, s = smallest and second smallest insertion costs
            if only one position exists then s = b
            priority(u) = (s - b) - b
        choose maximum priority, then lower b, then smaller node ID
        insert at the first minimum-cost position
    return T as a cycle
```

Assignment 7 uses a closed cycle on TSPA and an open path with both end positions on TSPB. Between v and w the cost is c(u) + d(v,u) + d(u,w) - d(v,w). At an open end only c(u) and the new edge are added. Rotation preserves cyclic order. Insertions may separate consecutive survivors. Method 3 stops here, while method 2 applies steepest search.

## 4. Local search and experimental design

### 4.1 Joint steepest descent pseudocode

```
STEEPEST(T)
    repeat
        best change = 0
        for each pair of nonadjacent cycle edges (a,b), (c,d)
            change = d(a,c) + d(b,d) - d(a,b) - d(c,d)
            retain move if change is strictly below best change
        for each selected v with neighbors a,b and each unused u
            change = c(u) - c(v) + d(a,u) + d(u,b) - d(a,v) - d(v,b)
            retain move if change is strictly below best change
        if best change = 0 then return T
        reverse the chosen segment or replace v by u
        update membership and objective
```

The implementation reuses Assignment 3. Each pass considers 4,850 legal 2-opt moves and 10,000 replacements. All three methods optimize every initial tour, including retries after duplicate scores.

### 4.2 Protocol and validation

The experiment uses 20 runs per method and instance, for 120 runs in total. The limits come from Assignment 6, where each MSLS run used 400 starts. TSPA gets 3,715.396616 ms and TSPB gets 3,858.478861 ms. Initialization counts against the limit. The current child finishes even if the deadline passes.

Trial IDs run from 0 to 19. Seeds start at 902000 for TSPA and 902100 for TSPB and increase by trial ID. Methods share the same starting population within a trial. The job order uses shuffle seed 9. We used GCC 14.2, C++17, level O3 and six concurrent workers.

Tests cover reversed and wraparound paths, identical and disjoint parents, cyclic order, cardinality and replacement. A separate Python checker verified all 120 costs directly from the coordinates and node costs. It also checked distinct nodes, matching initial scores, trial coverage and time limits.

### 4.3 Interpretation limits

Assignments 6 and 7 supply historical results. Their hardware and process loads may differ. The comparison fixes nominal wall time, while the amount of work can vary. Within HEA, pairing controls initialization. No extra mutation, restart or custom crossover was used.

## 5. Solution quality

Each row aggregates 20 best-of-run objectives. Lower is better. Trial identifies the best saved tour for that row.

| Instance | Method | Mean | Median | Min | Max | Trial |
|---|---|---:|---:|---:|---:|---:|
| TSPA | Op1 + LS | 71,857.40 | 71,729.5 | 71,484 | 73,907 | 0 |
| TSPA | Op2 + LS | 72,638.15 | 72,656.0 | 72,298 | 73,190 | 10 |
| TSPA | Op2 only | 72,807.95 | 72,802.5 | 72,438 | 73,207 | 1 |
| TSPB | Op1 + LS | 48,681.15 | 48,638.5 | 48,263 | 49,163 | 14 |
| TSPB | Op2 + LS | 48,840.30 | 48,792.0 | 48,529 | 49,451 | 15 |
| TSPB | Op2 only | 49,189.15 | 49,227.0 | 48,775 | 49,560 | 2 |

![Objective distributions](results/scores.png)

Boxes show the middle 50% of runs. The line marks the median and the triangle marks the mean. Whiskers extend to observations within 1.5 interquartile ranges. Circles mark observations beyond the whiskers.

### 5.1 Comparison with previous assignments

Mean objective values from Assignment 6, section on MSLS and ILS results, and Assignment 7, section 5. The final row gives the strongest HEA variant by mean.

| Method | Offspring or repair LS | TSPA | TSPB |
|---|---|---:|---:|
| MSLS | n/a | 73,563.20 | 50,182.80 |
| ILS | n/a | 71,650.55 | 48,265.45 |
| LNS random nodes | No | 72,203.40 | 48,969.65 |
| LNS random nodes | Yes | 72,141.45 | 48,582.35 |
| LNS single subpath | No | 72,243.25 | 49,312.30 |
| LNS single subpath | Yes | 72,103.40 | 48,366.05 |
| LNS multiple subpaths | No | 71,776.10 | 48,685.20 |
| LNS multiple subpaths | Yes | 71,714.50 | 48,446.05 |
| HEA Op1 | Yes | 71,857.40 | 48,681.15 |

## 6. Computational effort and conclusions

Iterations count completed offspring. Accepted counts replacements per run. Duplicates are pooled equal-score rejections divided by all offspring in the group. Other rejections failed the worst-score threshold.

| Data | Method | Mean ms | Mean iterations (min-max) | Accepted | Duplicates |
|---|---|---:|---:|---:|---:|
| TSPA | Op1 + LS | 3721.53 | 932.45 (33-3040) | 180.80 | 26.9% |
| TSPA | Op2 + LS | 3716.56 | 5,736.60 (2888-12358) | 45.00 | 90.0% |
| TSPA | Op2 only | 3716.52 | 7,941.75 (2891-13853) | 46.70 | 94.3% |
| TSPB | Op1 + LS | 3861.62 | 883.25 (162-3047) | 174.45 | 24.4% |
| TSPB | Op2 + LS | 3859.84 | 7,358.75 (1372-13541) | 106.85 | 53.1% |
| TSPB | Op2 only | 3861.90 | 28,314.60 (5241-60864) | 109.60 | 56.3% |

### 6.1 Does faster repair help?

On TSPB, removing offspring local search raised the mean number of repair iterations from 7,359 to 28,315. Yet the mean objective worsened by 348.85. Adding local search to Op2 improved 19 of 20 paired TSPB trials and 16 of 20 TSPA trials. The TSPA mean improvement was 169.80.

On TSPA, Op2 without offspring search produced an equal score in 94.3% of attempts. Op1 had just 26.9% such rejections and accepted nearly four times as many replacements per run. This suggests loss of diversity under repeated repair. A matching objective alone cannot establish that two tours have identical edges.

### 6.2 Best run versus typical performance

Op1 reached 71,484 on TSPA, 19 points below the historical ILS minimum of 71,503. Its mean was 206.85 points higher than ILS. Trial 16 produced the outlier of 73,907 after only 33 offspring. Keeping this run in the table shows the variability of the time-limited experiment. Even the Op1 median exceeded the ILS mean.

On TSPB, Op1 trailed ILS by 415.70 points on average. Its best tour scored 48,263, compared with 48,149 for ILS. The strongest LNS means also beat Op1 by 142.90 on TSPA and 315.10 on TSPB.

### 6.3 Recommendation

Use Op1 with local search among these HEA variants. It improved on MSLS by 1,705.80 points on TSPA and 1,501.65 on TSPB. ILS remains the strongest reference by mean on both instances. A follow-up experiment could track common-edge fractions over time and introduce a random immigrant after prolonged stagnation to test the diversity hypothesis.

## 7. Best tours

Each panel shows the lowest-cost run for one method and instance. Gray dots represent unselected nodes. Teal points and lines show the 100 selected nodes and their closed cycle in the original coordinates.

![Six best tours](results/tours.png)

The complete zero-based node sequences are in results/runs.csv. Select the instance, method number and trial from section 5. Methods 1, 2 and 3 correspond to Op1 + LS, Op2 + LS and Op2 only.
