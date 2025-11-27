### Minesweeper

#### Overview

A simple console-based Minesweeper game written in C++.
The project includes board generation, mine placement, reveal/mark mechanics, and optional save/load functionality.

---

#### How to build?

`mkdir build && cmake -S . -B build && cmake --build build`

---


#### Example


```
Enter coordinates (x y) or 's' to save and quit: 3 e
    1   2   3   4   5   6   
  +-----------------------+
a | 0 | 1 |   | * |   | * |
  |---|---|---|---|---|---|
b | 1 | 2 | * | * | * | * |
  |---|---|---|---|---|---|
c | * |   |   |   | * |   |
  |---|---|---|---|---|---|
d |   |   |   |   |   |   |
  |---|---|---|---|---|---|
e |   |   | * |   |   |   |
  |---|---|---|---|---|---|
f |   |   | * |   | * | * |
  |---|---|---|---|---|---|
g | * | * |   |   |   |   |
  |---|---|---|---|---|---|
h |   | * |   |   | * |   |
  +-----------------------+
Game over!
```
---
#### Author

Ivana Lovric
