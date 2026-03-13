# C Data Structure Visualizer

## Overview
An interactive, terminal-based visualizer for fundamental data structures, written entirely in C. This project demonstrates core computer science concepts, dynamic memory allocation, and pointer manipulation by allowing users to interactively build and visualize data structures in real-time.

## Features
- **Stack (LIFO):** Push and pop elements with a visual representation of the top pointer.
- **Queue (FIFO):** Enqueue and dequeue elements, visualizing the front and rear pointers in a linear array.
- **Circular Queue:** Demonstrates efficient array usage by wrapping the rear pointer using modulo arithmetic.
- **Singly Linked List:** Dynamic memory allocation allowing insertion and deletion of nodes with visual pointer tracking.
- **Doubly Linked List:** Advanced list traversal visualization showing both `next` and `prev` pointers.
- **Binary Search Tree (BST):** Real-time insertion and searching, featuring a 90-degree rotated 2D terminal rendering of the tree structure.

## How to Compile and Run

### Prerequisites
You will need a C compiler (like GCC) installed on your system.

### Compilation
Open your terminal and navigate to the directory containing the source code. Run the following command:

```bash
gcc Visual_Stack.c -o visualizer

After compiling, run the executable:

On Linux/macOS:

Bash
./visualizer
On Windows:

Bash
visualizer.exe