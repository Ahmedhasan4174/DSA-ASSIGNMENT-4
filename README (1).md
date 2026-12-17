# DSA Assignment 4: City Information and Navigation System

- **Name:** AHMED HASSAN
- **Roll Number:** F24-0670
- **Assignment:** 4

## Description
A menu-driven C++ program for places and routes in Haripur, using data structures written from scratch (no STL containers).

## Personalized Parameters
| Parameter | Calculation | Value |
|---|---|---|
| RR, T, U | last two digits of roll number | 70, 7, 0 |
| Hash table size | 11 + (70 mod 5) | 11 |
| Hash function | (ASCII sum + 70) mod 11 | |
| BST keys | (70 + 13i) mod 100 | 70, 83, 96, 9, 22, 35, 48, 61, 74, 87 |
| Start vertex | 70 mod 7 | 0 |
| Destination vertex | (70 + 3) mod 7 | 3 |

## Compile and Run
    g++ -std=c++11 Source_Code/Assignment4.cpp -o Assignment4
    ./Assignment4          (Windows: .\Assignment4.exe)

## Data Structures and Operations
- **Hash table (chaining):** insert, search, delete, display, load factor
- **Hash table (linear probing):** insert, display, collision count
- **BST:** insert, search, delete, traversals, smallest, largest, height
- **Weighted graph (adjacency list):** BFS, DFS
- **Binary min-heap:** insert, extractMin, display; used by Dijkstra
- **Topological sort (Kahn):** array queue, cycle detection
