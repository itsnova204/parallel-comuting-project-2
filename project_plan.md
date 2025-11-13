## Project Assignment II: Ecosystem Simulation

### Goal
Allow students to acquire sensibility and practical experience with parallel programming for shared memory environments.

---

### Description

The problem involves simulating a simple ecosystem with foxes and rabbits whose existence is mutually dependent. The simulation uses a matrix of $R$ rows and $C$ columns (the ecosystem world), where each cell represents the ecosystem space. Each cell may be free or occupied. A cell can be occupied by a fox, a rabbit, or a rock. The world is initialized with a given population of foxes, rabbits, and rocks which, over the generations, evolves accordingly to a fixed set of rules. The simulation builds the successive generations until a given number of generations ($N\_GEN$) is reached.

#### Rules for Rabbits
* Rabbits can move horizontally or vertically (north, east, south, and west directions), but not diagonally.
* In each generation, rabbits attempt to move themselves to an empty adjacent cell.
* If there are many empty adjacent cells, they choose one accordingly to a common criteria for selecting adjacent cells (see below).
* If there is no empty adjacent cell, they stay in the same place.
* Rabbits can procreate whenever $GEN\_PROC\_RABBITS$ generations have passed since they were born or since they last procreated.
* Whenever a rabbit reaches such age (to procreate) and makes a move, it leaves in its last position a new rabbit and both rabbits' procreation age is set to zero.

#### Rules for Foxes
* Foxes can move horizontally or vertically, but not diagonally.
* In each generation, foxes try to eat a rabbit by moving to an adjacent cell that is occupied by a rabbit.
* If there are many adjacent cells occupied with rabbits, they choose one accordingly to the common criteria for selecting adjacent cells.
* If there is no adjacent cell occupied by a rabbit, foxes attempt to move themselves to an empty adjacent cell by following the same criteria.
* If there is no adjacent cell occupied with a rabbit or empty, they stay in the same place.
* Foxes starve and die whenever $GEN\_FOOD\_FOXES$ generations have passed since they were born or since they last ate a rabbit.
* Foxes die after not finding a rabbit to eat and before attempting to move themselves to an empty adjacent cell.
* Foxes can procreate whenever $GEN\_PROC\_FOXES$ generations have passed since they were born or since they last procreated.
* Whenever a fox reaches such age (to procreate) and makes a move, it leaves in its last position a new fox and both foxes' procreation age is set to zero.

#### Rules for Rocks
* Rocks do not move and no animal can occupy its space.

---

### Criteria for Selecting Adjacent Cells
1.  By following the clockwise order, start numbering from 0 the possible $P$ cells to where a fox/rabbit can move (adjacent north, east, south and west cells).
2.  Let $G$ represent the current generation and $(X,Y)$ represent the cell coordinates where a fox/rabbit is positioned in the ecosystem space.
3.  The adjacent cell to be chosen is determined by $(G+X+Y) \pmod P$.
    * Assume that the initial generation is number 0 and that the world origin is $(0,0)$.

---

### Conflict Resolution

1.  In each generation, start by moving the set of **rabbits** and only after the set of **foxes**.
2.  When moving the set of rabbits/foxes, you should assume as if all the rabbits/foxes move at same time, i.e., the particular order by which the rabbits/foxes are moved should not affect the final result.
3.  When multiple animals try to move to the same cell:
    * **Rabbits:** When two or more rabbits move to the same cell, only the one with the **older procreation age** ($GEN\_PROC\_RABBITS$) is kept and all the other rabbits die.
    * **Foxes:** When two or more foxes move to the same cell, only the one with the **older procreation age** ($GEN\_PROC\_FOXES$) is kept and all the other foxes die. If there are two or more foxes with the same procreation age, we keep the **least hungry fox** ($GEN\_FOOD\_FOXES$).

---

### Implementation

* Start by implementing a **sequential version** of the application and only then develop a **parallel implementation** for shared memory environments.
* For the parallel implementation, you can use processes combined with shared memory segments or threads by using the Pthreads or OpenMP programming models.
* For the parallel implementation, start with simple strategies, e.g., having each worker responsible for the moves of a fixed portion of the world.
* Note that at the end of each generation, it may be required to synchronize data with adjacent workers about foxes and rabbits that moved from the space of one worker to the space of another.
* You can also split the matrix horizontally, vertically or in both dimensions in a static way, although more efficient solutions should be adaptive to dynamically balance the workload among the executing workers.

---

### Input and Output

The application must accept as input a file with the configuration parameters and the description of the initial state of the ecosystem. The input file must be read from the standard input and the results are to be printed to the standard output.

#### Input Format
The first input line has all the configuration parameters (including an integer $N$ representing the number of objects in the initial ecosystem), followed by $N$ lines each representing one object of the initial ecosystem.

**Configuration Parameters (in order):**
1.  $GEN\_PROC\_RABBITS$ - number of generations until a rabbit can procreate
2.  $GEN\_PROC\_FOXES$ - number of generations until a fox can procreate
3.  $GEN\_FOOD\_FOXES$ - number of generations for a fox to die of starvation
4.  $N\_GEN$ - number of generations for the simulation
5.  $R$ - number of rows of the matrix representing the ecosystem
6.  $C$ - number of columns of the matrix representing the ecosystem
7.  $N$ - number of objects in the initial ecosystem

**Initial Objects Format:**
* `OBJECT X Y` where OBJECT can be `ROCK`, `FOX` or `RABBIT`, and $X$ and $Y$ are the coordinates where the OBJECT is positioned in the matrix.

#### Output Format
The application should write to the standard output the description of the final state of the ecosystem, following the same format as the one used for the input.

---

### What to Deliver?

A **ZIP file** including:
* All **source code files** (can be just one) implementing your solution.
* A **makefile** that generates the executable program (assign name `ecosystem`).
* A **Short technical report** (no more than 5 pages) in PDF format describing the work done and including:
    * The names and student numbers of all students in the group.
    * A summary on the algorithm implementation (include details about the base idea of the algorithm, division of work, synchronization points, load balancing, main data structures, relevant auxiliary functions, ...).
    * **Performance evaluation** including execution times (in milliseconds and excluding I/O) and speedups (comparing with sequential execution and with execution with 1 worker) for, at least, **1, 2, 4, 8 and 16 workers**.
    * Main difficulties encountered in the development of the work (if any) and comments/suggestions about the work (optional).

The code must compile and execute in the machine made available. Legibility and code structure will be valued for the final mark.

---

### Deadline and Submission

* **Deadline for project submission:** December 10, 2025 23:59hrs (WEST).
* **The oral presentation** will be done on December 15-16, 2025.
* **Submission details:**
    * **What to submit:** A ZIP file (containing all the items described above).
    * **Where to submit and schedule the oral presentation:** Moodle (via the Parallel Computing course section Project Assignment II).
    * **Important notes:**
        * Each group must consist of exactly two students.
        * Only one of the group students follows the submission details. The chosen student must submit the ZIP file and schedule the slot for the oral presentation.
        * If more than one group student submits a ZIP file and/or schedules a slot, the group will incur in 50% penalty over the final grade.

--- 