# CSC 8530 Programming Assignment
---

(For the assignment, I used the Windows Command Prompt.)

## Files Included
* `dijkstra_openmp.c` — Sequential and OpenMP parallel implementations of Dijkstra's algorithm.
* `graph_generator.c` — Random weighted, undirected graph generator.
* `weighted_graph.txt`, `medium_graph.txt`, `large_graph.txt`, `xlarge_graph.txt` — Pre-generated test graphs.
* `README.md` — Error-free setup, compilation, and execution guide.

---

## Prerequisites
* **Compiler:** GCC with OpenMP support (`-fopenmp`)
  * **Linux / WSL:** `sudo apt update && sudo apt install -y build-essential`
  * **Windows (MinGW-w64):** Install WinLibs GCC (`winget install -e --id BrechtSanders.WinLibs.POSIX.UCRT`) and ensure its `bin` folder (e.g., `C:\mingw64\bin`) is added to your system `PATH`. (Note: On Windows, keep project and compiler paths free of spaces, such as `C:\CSC8530`.)
  * **macOS:** `brew install gcc libomp`

---

## Error-Prevention Checklist (Read Before Running)
To guarantee compilation and execution with **zero errors**, ensure the following:
1. **GCC with OpenMP Support:** Verify `gcc --version` works in your terminal. 
2. **No Spaces in Windows Paths:** If compiling on Windows with MinGW-w64, both the compiler directory (e.g., `C:\mingw64\bin`) and the project folder (e.g., `C:\CSC8530`) must not contain spaces (such as `C:\Users\First Last\...`), otherwise `ld.exe` will fail with a `file not recognized` linker error.
3. **Graph Generator Node Limit:** Keep `num_nodes <= 46340` when calling `graph_generator` to prevent a 32-bit signed integer overflow (`num_nodes * (num_nodes - 1) / 2`) in the provided generator code.
4. **Edge Count Limit:** Keep `num_edges <= num_nodes * (num_nodes - 1) / 2` and `num_nodes`, `num_edges`, `max_weight` all strictly positive (`> 0`).

---

## Step 1: Environment Setup & Compilation

### Option A: Windows Command Prompt (MinGW-w64)
1. Place all project files in a space-free folder such as `C:\CSC8530` and navigate there:
   ```cmd
   mkdir C:\CSC8530
   cd /d C:\CSC8530
   ```
2. Ensure GCC is in your `PATH` (adjust path if installed elsewhere) and create a space-free temp folder:
   ```cmd
   mkdir C:\Temp 2>nul
   set TMP=C:\Temp
   set TEMP=C:\Temp
   set PATH=C:\mingw64\bin;%PATH%
   ```
3. Compile both programs:
   ```cmd
   gcc -O3 graph_generator.c -o graph_generator.exe
   gcc -O3 -fopenmp dijkstra_openmp.c -o dijkstra_openmp.exe
   ```

### Option B: Linux / WSL / macOS
1. Open a terminal in the project directory:
   ```bash
   cd /path/to/project
   ```
2. Compile both programs (on macOS, replace `gcc` with Homebrew's `gcc-14` if Apple Clang lacks `-fopenmp`):
   ```bash
   gcc -O3 graph_generator.c -o graph_generator
   gcc -O3 -fopenmp dijkstra_openmp.c -o dijkstra_openmp
   ```

---

## Step 2: Generate Test Graphs
Run the generator using:
```text
graph_generator <num_nodes> <num_edges> <max_weight> <output_file>
```

**Windows Command Prompt:**
```cmd
graph_generator.exe 1000 5000 10 weighted_graph.txt
graph_generator.exe 20000 100000 100 medium_graph.txt
graph_generator.exe 40000 250000 100 large_graph.txt
graph_generator.exe 45000 400000 100 xlarge_graph.txt
```

**Linux / WSL / macOS:**
```bash
./graph_generator 1000 5000 10 weighted_graph.txt
./graph_generator 20000 100000 100 medium_graph.txt
./graph_generator 40000 250000 100 large_graph.txt
./graph_generator 45000 400000 100 xlarge_graph.txt
```

---

## Step 3: Execute Parallel Dijkstra's Algorithm
Run the solver using:
```text
dijkstra_openmp <graph_file> [source_node] [num_threads]
```
* `<graph_file>`: Existing input file in edge-list format (required).
* `[source_node]`: Integer between `0` and `num_nodes - 1` (optional; defaults to `0`).
* `[num_threads]`: Positive integer specifying OpenMP thread count (optional; defaults to max available CPU threads).

**Windows Command Prompt:**
```cmd
dijkstra_openmp.exe weighted_graph.txt 0 4
dijkstra_openmp.exe medium_graph.txt 0 4
dijkstra_openmp.exe large_graph.txt 0 2
dijkstra_openmp.exe large_graph.txt 0 4
dijkstra_openmp.exe large_graph.txt 0 8
dijkstra_openmp.exe xlarge_graph.txt 0 8
```

**Linux / WSL / macOS:**
```bash
./dijkstra_openmp weighted_graph.txt 0 4
./dijkstra_openmp medium_graph.txt 0 4
./dijkstra_openmp large_graph.txt 0 2
./dijkstra_openmp large_graph.txt 0 4
./dijkstra_openmp large_graph.txt 0 8
./dijkstra_openmp xlarge_graph.txt 0 8
```

---

## Expected Output Format
* For graphs with **\(\le 50\) nodes**, all shortest distances from the source node are printed (`INF` if unreachable).
* For graphs with **\(> 50\) nodes**, the first 10 distances are displayed followed by the execution timing and speedup summary:

```text
Shortest distances from node 0 (first 10 nodes shown):
Node 0: 0
Node 1: 86
Node 2: 63
Node 3: 84
Node 4: 69
Node 5: 58
Node 6: 86
Node 7: 69
Node 8: 81
Node 9: 69
...

--- Performance Summary (40000 nodes, 250000 edges, 4 threads) ---
Sequential Time : 5.958000 seconds
Parallel Time   : 13.133000 seconds
Speedup         : 0.45x
```
