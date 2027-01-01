# SudokuSolver2027
New and faster version of Sudoku Solver.

Wanted to implement some strategies to the solver... Added hidden singles strategy.
But was able to get big performance gains from removing a lot of unnecessary calculations. And storing candidates in bitmask instead of set.

~3500 puzzles/s on forum_hardest_1905_11+
