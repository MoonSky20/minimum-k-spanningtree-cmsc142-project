# Minimum-k Spanning Tree (k-MST) Solver

## 📌 Project Overview
This project explores the **Minimum-k Spanning Tree (k-MST)** problem, an NP-hard combinatorial optimization problem. The primary objective is to implement two different algorithmic approaches in C—an exhaustive brute-force method and a more efficient non-brute-force method—and compare their performance, accuracy, and practical utility.

## 🧠 The Problem: Minimum-k Spanning Tree
Given an edge-weighted graph, the k-MST problem asks us to find a connected subgraph (a tree) that spans exactly (or at least) `k` vertices such that the total sum of the edge weights in the tree is minimized. Because this problem is NP-hard, its complexity scales rapidly as the size of the graph and the value of `k` increase, making it comparable in difficulty to the Subset Sum or Travelling Salesman problems.

---

## 🛠️ Project Specifications & Implementations

### 1. Brute-Force / Exhaustive Solution
* **File:** `kmst_bruteforce.c`
* **Description:** This solution generates all possible subgraphs/trees containing `k` vertices and calculates their total weights. It guarantees the absolute minimum weight but is highly inefficient for large graphs.
* *Note: Any external code used as a reference for this implementation is cited in the source comments.*

### 2. Optimized / Non-Brute-Force Solution
* **File:** `kmst_optimized.c`
* **Approach Used:** [Insert your approach here: e.g., Greedy Algorithm / Heuristic / Dynamic Programming]
* **Description:** [Briefly describe how your non-brute-force algorithm works. For example, if greedy, explain how it iteratively selects the cheapest edges while avoiding cycles and ensuring connectivity up to k vertices.]

---

## 📊 Analysis & Results
*(Compare your solutions here based on your testing)*

| Metric | Brute-Force Solution | Optimized Solution |
| :--- | :--- | :--- |
| **Time Complexity** | O(...) | O(...) |
| **Running Time (Small Graph)** | [e.g., 0.05s] | [e.g., 0.001s] |
| **Running Time (Large Graph)** | [e.g., DNF / >10 mins] | [e.g., 0.4s] |
| **Accuracy / Optimality** | 100% (Guaranteed optimal) | [e.g., Near-optimal, occasionally deviates by X%] |

**Performance Summary:**
* [Write a brief paragraph discussing the trade-offs between the two algorithms. Which one is better for small datasets? Which one is required for practical, large-scale problems?]

---

## 🌍 Real-World Applications
The k-MST problem is not just theoretical; it has several practical applications in the real world:
* **Telecommunications & Network Design:** Connecting a specific number of crucial nodes (e.g., cities, servers, or cell towers) with the minimum amount of fiber-optic cable or wiring.
* **Facility Location & Routing:** Designing a delivery route or utility network (like water or gas pipelines) that must service at least `k` high-priority neighborhoods while minimizing construction or travel costs.
* **Data Clustering & Image Processing:** Grouping together a specific number of strongly related data points or pixels while ignoring outliers.

---

## 🚀 How to Run the Code

**Prerequisites:** * GCC Compiler

**Compilation:**
```bash
# Compile the brute-force solution
gcc kmst_bruteforce.c -o bruteforce

# Compile the optimized solution
gcc kmst_optimized.c -o optimized