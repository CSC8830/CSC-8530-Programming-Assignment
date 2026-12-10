# CSC 8530 Programming Assignment

---

## Project Files
* `dijkstra_openmp.c` — Sequential and OpenMP parallel implementations of Dijkstra's algorithm.
* `graph_generator.c` — Utility to generate random weighted, undirected graphs in edge-list format.
* `weighted_graph.txt` / `medium_graph.txt` / `large_graph.txt` / `xlarge_graph.txt` — Sample test input graphs.
* `README.md` — Compilation and execution instructions.

---

## Prerequisites
* **Compiler:** GCC with OpenMP support (`-fopenmp`)
  * **Linux / WSL:** `sudo apt update && sudo apt install -y build-essential`
  * **Windows (MinGW-w64):** Install WinLibs GCC (`winget install -e --id BrechtSanders.WinLibs.POSIX.UCRT`) and ensure its `bin` folder (e.g., `C:\mingw64\bin`) is added to your system `PATH`. *(Note: On Windows, keep project and compiler paths free of spaces, such as `C:\CSC8530`.)*
  * **macOS:** `brew install gcc libomp`

---

## Compilation Instructions

Open a terminal (or Windows Command Prompt) in the project directory and compile both programs:

### Linux / macOS / WSL
```bash
gcc -O3 graph_generator.c -o graph_generator
gcc -O3 -fopenmp dijkstra_openmp.c -o dijkstra_openmp
```

### Windows Command Prompt
```cmd
gcc -O3 graph_generator.c -o graph_generator.exe
gcc -O3 -fopenmp dijkstra_openmp.c -o dijkstra_openmp.exe
```

---

## Execution Instructions

### Step 1: Generate Test Graphs
Run the graph generator with the following syntax:
```text
./graph_generator <num_nodes> <num_edges> <max_weight> <output_file>
```
*(Note: Due to a 32-bit `int` calculation in `graph_generator.c`, keep `num_nodes <= 46340`.)*

**Linux / macOS / WSL:**
```bash
./graph_generator 1000 5000 10 weighted_graph.txt
./graph_generator 20000 100000 100 medium_graph.txt
./graph_generator 40000 250000 100 large_graph.txt
```

**Windows Command Prompt:**
```cmd
graph_generator.exe 1000 5000 10 weighted_graph.txt
graph_generator.exe 20000 100000 100 medium_graph.txt
graph_generator.exe 40000 250000 100 large_graph.txt
```

---

### Step 2: Run Parallel Dijkstra's Algorithm
Run the solver with the following syntax:
```text
./dijkstra_openmp <graph_file> [source_node] [num_threads]
```
* `<graph_file>`: Path to the input edge-list file (required).
* `[source_node]`: Starting vertex index `0` to `num_nodes - 1` (optional, defaults to `0`).
* `[num_threads]`: Number of OpenMP threads to spawn (optional, defaults to max available hardware threads).

**Linux / macOS / WSL:**
```bash
./dijkstra_openmp weighted_graph.txt 0 4
./dijkstra_openmp large_graph.txt 0 8
```

**Windows Command Prompt:**
```cmd
dijkstra_openmp.exe weighted_graph.txt 0 4
dijkstra_openmp.exe large_graph.txt 0 8
```

---

## Input & Output Format

### Input Format (`<graph_file>`)
```text
<num_nodes> <num_edges>
<u1> <v1> <weight1>
<u2> <v2> <weight2>
...
```

### Sample Output
For graphs with 50 or fewer nodes, all shortest distances are displayed (`INF` indicates an unreachable node). For larger graphs, the first 10 node distances are previewed alongside the performance summary:

```text
Shortest distances from node 0:
Node 0: 0
Node 1: 7
Node 2: 3
Node 3: 10
Node 4: 7

--- Performance Summary (5 nodes, 6 edges, 4 threads) ---
Sequential Time : 0.000004 seconds
Parallel Time   : 0.000210 seconds
Speedup         : 0.02x
```
