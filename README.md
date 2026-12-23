# DSA_FINAL_PROJECT_250901054_AI-02
Title: WattWise: Large-Scale Electricity Consumption Analytics, Bill Estimation, and Energy Reduction System.

## Benchmarking

Run the program from the project folder, then select **3. Run Benchmark Comparison**. The benchmark runs 10,000 operations against the doubly linked list, AVL tree, and hash table at dataset sizes of 10,000, 25,000, 50,000, and 100,000 records. It runs only sizes that are available in `Data/dataset_100k.csv`; at least 10,000 records are needed to produce result rows.

Results are written to `Benchmarks/benchmark_results.csv`. Each row reports the dataset size, data structure, workload time, estimated memory use, comparisons, AVL rotations, and hash collisions. The CSV is replaced each time the benchmark is run.
