# Generalized Hyperplane Tree for Nearest Neighbor Search

A C++ implementation of the **Generalized Hyperplane (GH) Tree** for efficient nearest neighbor search in multidimensional datasets. The project constructs a hierarchical tree using hyperplane-based partitioning and performs optimized nearest neighbor search with recursive pruning.

---

## Features

- Recursive construction of a Generalized Hyperplane Tree
- Euclidean distance–based nearest neighbor search
- Hyperplane partitioning using two pivot points
- Efficient recursive pruning to reduce unnecessary traversal
- Interactive console-based interface
- Support for multiple nearest neighbor queries without rebuilding the tree
- Input validation for dataset size and dimensions
- Clean and modular C++ implementation using STL and smart pointers

---

## Algorithm Overview

### Tree Construction

1. Select the first point as **Pivot A**.
2. Select the first distinct point as **Pivot B**.
3. Compute the Euclidean distance of every point to both pivots.
4. Partition the dataset into:
   - Left subtree → Points closer to Pivot A
   - Right subtree → Points closer to Pivot B
5. Recursively repeat the process until the leaf size is reached.

### Nearest Neighbor Search

1. Compare the query point with both pivots.
2. Traverse the subtree that is more likely to contain the nearest neighbor.
3. Update the current best distance.
4. Apply the GH Tree pruning condition to determine whether the opposite subtree should also be explored.
5. Return the nearest point and its Euclidean distance.

---

## Technologies Used

- C++
- Standard Template Library (STL)
- Smart Pointers (`std::unique_ptr`)
- Recursive Tree Data Structure

---

## Project Structure

```
Nearest-Neighbour-Search-using-Generalized-Hyperplane-Tree
│── main.cpp
└── README.md
```

---

## Time Complexity

| Operation | Complexity |
|-----------|------------|
| Tree Construction | O(n log n) average |
| Nearest Neighbor Search | O(log n) average |
| Worst Case Search | O(n) |

---

## Applications

- Pattern Recognition
- Machine Learning
- Recommendation Systems
- Image Retrieval
- Geographic Information Systems (GIS)
- Similarity Search

---

## How to Compile

Using **g++**

```bash
g++ main.cpp -o main
```

Run the program

### Windows

```bash
main.exe
```

### Linux / macOS

```bash
./main
```

---

## Sample Input

```
Enter number of points:
5

Enter dimension:
2

Point 1:
1 2

Point 2:
2 3

Point 3:
5 6

Point 4:
8 8

Point 5:
10 10

Enter query point:
3 3
```

---

## Sample Output

```
Nearest Point : (2, 3)

Distance      : 1.0000
```

---

## Future Enhancements

- Dynamic pivot selection strategies
- File-based dataset loading
- Performance comparison with KD Trees
- Graphical visualization of tree partitions
- Support for approximate nearest neighbor search

---

## Author

**Sai Shanmukhi Angara**
