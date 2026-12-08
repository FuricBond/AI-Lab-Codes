# AI Lab Exam: Codes and Quick Notes

All 63 programs are in this folder (Q1–Q62, plus `Q06b`, the unnumbered A* warehouse grid problem
that appears between Q6 and Q7 in the PDF). Every file has been compiled with g++ and run.

## How to compile and run

```
g++ Q01_astar_ambulance.cpp -o q1
q1
```

Code::Blocks, Dev-C++ or VS Code with MinGW also work: open the file and press Build & Run.
All files use `#include<bits/stdc++.h>`, which needs g++ (MinGW). It will not work with Turbo C++ or MSVC.

**Watch out:** on Windows, don't give an exe a name containing `patch`, `setup`, `install` or `update`
(for example `load_dispatch.exe`). Windows treats those as installers and refuses to run them without admin.
That's why Q30 and Q39 are named `economic_load`.

Interactive programs: **Q2** (Connect-3), **Q13** (Tic-Tac-Toe) and **Q22** (N-Queens asks for N).
All others run without input.

The GA, PSO and ACO programs use `srand(time(0))`, so every run is a bit different. They all reach the same
or a very similar best answer.

---

## Index

| Q | File | Algorithm |
|---|------|-----------|
| 1 | Q01_astar_ambulance | A* (Euclidean heuristic from GPS coords), open/closed lists |
| 2 | Q02_connect3_minimax | Minimax, 4x4 Connect-3, human vs AI |
| 3 | Q03_bfs_dfs_campus_evacuation | BFS + DFS, compare paths |
| 4 | Q04_bfs_dfs_hospital_robot | BFS + DFS (stack), compare nodes explored |
| 5 | Q05_bfs_dfs_water_network | BFS + DFS on directed graph, unreachable junctions |
| 6 | Q06_astar_smart_city | A* with given straight-line distances, open/closed lists |
| 6b | Q06b_astar_warehouse_grid | A* on grid with obstacles, open/closed lists, grid output |
| 7 | Q07_astar_tourist | A*, open/closed lists |
| 8 | Q08_greedy_bfs_tourist | Greedy Best First Search (same map as Q7) |
| 9 | Q09_goal_stack_warehouse_robot | Goal Stack Planning |
| 10 | Q10_goal_stack_smart_home | Goal Stack Planning |
| 11 | Q11_goal_stack_hospital | Goal Stack Planning |
| 12 | Q12_partial_order_planning | POP: causal links, threats, ordering |
| 13 | Q13_tictactoe_minimax | Minimax, human vs AI |
| 14–21 | Q14…Q21_csp_* | CSP backtracking |
| 22 | Q22_csp_nqueens | N-Queens CSP |
| 23–34 | Q23…Q34_ga_* | Genetic Algorithm |
| 35–46 | Q35…Q46_pso_* | Particle Swarm Optimization (Q44 = Binary PSO) |
| 47–58 | Q47…Q58_aco_* | Ant Colony Optimization |
| 59 | Q59_astar_grid | A* on 6x6 grid |
| 60 | Q60_best_first_grid | Greedy Best First on 6x6 grid |
| 61 | Q61_search_timetable | DFS state-space search |
| 62 | Q62_csp_timetable | CSP with MRV + forward checking |

---

## Viva notes (the main points of each algorithm)

### BFS / DFS
- BFS uses a **queue** and visits level by level. It always finds the path with the **fewest edges**.
- DFS uses a **stack** (or recursion) and goes deep first. It can find a longer path, but uses less memory.
- `vis[]` stops revisiting, and `par[]` stores the parent so the path can be rebuilt backwards.

### A* search
- `f(n) = g(n) + h(n)`. g is the cost so far, h is the estimated cost to the goal.
- Always expand the OPEN node with the **smallest f**, then move it to CLOSED.
- If h never overestimates (it is **admissible**), A* gives the optimal path.
- Grid problems use **Manhattan distance** `|r1-r2| + |c1-c2|`. Map problems use straight-line distance.

### Greedy Best First Search
- Uses only `h(n)`, so it's fast but **not optimal**. Q8 shows this: greedy finds 17 km while A* (Q7) finds 14 km.

### Minimax (Q2, Q13)
- MAX picks the highest score and MIN picks the lowest, recursively until a win, loss or draw.
- Score `10 - depth` (or `100 - depth`) makes the AI prefer **faster wins**.
- Q2 limits the depth (MAXD = 8) because the full game tree is too big.
- Alpha-beta pruning gives the same answer while skipping branches (a good viva question).

### Goal Stack Planning (Q9–Q11)
- Actions are STRIPS style: **preconditions, add list, delete list**.
- Push the goals onto the stack, then loop:
  - goal already true → pop it
  - goal not true → push an action that achieves it, plus that action's preconditions
  - AND-goal → check that all parts are still true (an action may have undone one); if not, push them again
  - action → apply it to the state and add it to the plan

### Partial Order Planning (Q12)
- Start with the Start and Finish steps and an agenda of open preconditions.
- For each open precondition, reuse an existing step or add a new one, then add a **causal link** and an **ordering**.
- **Threat**: a step deletes a condition that a causal link protects. Fix it by:
  - **promotion**: put the threat after the consumer
  - **demotion**: put the threat before the producer
- The output is a partial order. Steps in the same "stage" can run in parallel.

### CSP (Q14–Q22, Q62)
- A CSP has **variables, domains and constraints**.
- **Backtracking**: assign one variable, check the constraints, recurse, and undo if it fails.
- **MRV** (Q62): pick the variable with the fewest values left.
- **Forward checking** (Q62): after each assignment, remove the values that are no longer allowed from other domains. If a domain becomes empty, backtrack straight away.

### Genetic Algorithm (Q23–Q34)
1. Random population → 2. fitness → 3. **selection** (tournament) → 4. **crossover** → 5. **mutation** → repeat.
- **Elitism**: the best individual is copied unchanged into the next generation.
- Permutation problems (TSP, task assignment) need **Order Crossover (OX)** so that no city or task repeats.
  Normal one-point crossover would create duplicates (Q24 fixes those with a repair step).
- Constraints are handled with a **penalty** added to the fitness, or with a **repair** function (Q30 load dispatch).

### PSO (Q35–Q46)
```
v = w*v + c1*r1*(pBest - x) + c2*r2*(gBest - x)
x = x + v
```
- w = inertia (0.7), c1 = cognitive (own best), c2 = social (swarm best). r1 and r2 are random numbers in [0,1].
- After moving, clamp x to its limits (boundary constraints).
- Discrete problems: **random keys** (Q36: sort the positions to get an order), take the integer part (Q37),
  or **priority decoding** (Q45).
- Binary PSO (Q44): `x = 1 if rand() < sigmoid(v), else 0`.

### ACO (Q47–Q58)
- Probability of moving to j: `p = tau^alpha * eta^beta / sum`, where eta = heuristic (usually 1/distance).
- **Evaporation**: `tau = (1 - rho) * tau`.
- **Deposit**: `tau += Q / L` on the edges each ant used, so shorter tours get more pheromone.
- **Elitist ant** (Q53): the best route so far gets extra pheromone.
- Roulette wheel picks the next node in proportion to p.

---

## Assumptions I made (say these if the examiner asks)
- **Q15**: six courses with five rooms at exactly the same time is impossible (pigeonhole), so each course
  has its own lecture timing inside the 9–12 session. A room can't hold two courses whose timings overlap.
- **Q29/Q35 traffic**: the four signals share one cycle at a junction. Waiting time uses Webster's delay formula.
- **Q32/Q44/Q55 feature selection**: synthetic dataset (features 1–5 useful, 6–7 copies of them, 8–20 noise)
  with a nearest-centroid classifier. Accuracy with all features is about 87%; with the selected ones it's about 100%.
- **Q33/Q43 hyperparameters**: training a real neural network for every chromosome or particle is too slow in
  plain C++, so validation accuracy comes from a formula that behaves like a real network.
  You can replace `validationAcc()` with real training if asked.
- **Q46/Q56 images**: a 20x40 synthetic "scan" (background, organ, bright spot) shown as ASCII characters.
- Data (graphs, coordinates, costs) is made up but realistic. If the examiner gives you data, change the arrays at the top of the file.






Give me the Code for this Problem Statement in C++ and make sure it does not look like AI generated make it humanize and i don't want any commands in that just pure code 