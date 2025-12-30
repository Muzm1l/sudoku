#include "SudokuModel.h"
#include <QRandomGenerator>
#include <QDebug>

#ifdef USE_OKIIDOKU
// Uncomment and adjust based on actual okiidoku library:
// #include <okiidoku/solver.h>
// or
// #include <okiidoku.h>
#endif

SudokuModel::SudokuModel(QObject *parent)
    : QObject(parent)
{
    m_grid.resize(GRID_SIZE);
    m_givens.resize(GRID_SIZE);
    for (int i = 0; i < GRID_SIZE; ++i) {
        m_grid[i].resize(GRID_SIZE);
        m_grid[i].fill(0);
        m_givens[i].resize(GRID_SIZE);
        m_givens[i].fill(false);
    }
}

int SudokuModel::getValue(int row, int col) const
{
    if (row < 0 || row >= GRID_SIZE || col < 0 || col >= GRID_SIZE)
        return 0;
    return m_grid[row][col];
}

bool SudokuModel::isGiven(int row, int col) const
{
    if (row < 0 || row >= GRID_SIZE || col < 0 || col >= GRID_SIZE)
        return false;
    return m_givens[row][col];
}

bool SudokuModel::setValue(int row, int col, int value)
{
    if (row < 0 || row >= GRID_SIZE || col < 0 || col >= GRID_SIZE)
        return false;
    
    if (m_givens[row][col])
        return false; // Cannot modify given cells
    
    if (value < 0 || value > 9)
        return false;
    
    m_grid[row][col] = value;
    emit cellChanged(row, col, value);
    return true;
}

void SudokuModel::clearValue(int row, int col)
{
    if (!m_givens[row][col]) {
        m_grid[row][col] = 0;
        emit cellChanged(row, col, 0);
    }
}

bool SudokuModel::isValid(int row, int col, int value) const
{
    if (value == 0) return true; // Empty is always valid
    return isValidPlacement(row, col, value);
}

bool SudokuModel::isValidPlacement(int row, int col, int value) const
{
    // Check row
    for (int c = 0; c < GRID_SIZE; ++c) {
        if (c != col && m_grid[row][c] == value)
            return false;
    }
    
    // Check column
    for (int r = 0; r < GRID_SIZE; ++r) {
        if (r != row && m_grid[r][col] == value)
            return false;
    }
    
    // Check 3x3 box
    int boxRow = (row / BOX_SIZE) * BOX_SIZE;
    int boxCol = (col / BOX_SIZE) * BOX_SIZE;
    for (int r = boxRow; r < boxRow + BOX_SIZE; ++r) {
        for (int c = boxCol; c < boxCol + BOX_SIZE; ++c) {
            if (r != row && c != col && m_grid[r][c] == value)
                return false;
        }
    }
    
    return true;
}

bool SudokuModel::isComplete() const
{
    for (int r = 0; r < GRID_SIZE; ++r) {
        for (int c = 0; c < GRID_SIZE; ++c) {
            if (m_grid[r][c] == 0)
                return false;
        }
    }
    return true;
}

bool SudokuModel::checkSolution() const
{
    if (!isComplete())
        return false;
    
    for (int r = 0; r < GRID_SIZE; ++r) {
        for (int c = 0; c < GRID_SIZE; ++c) {
            if (!isValidPlacement(r, c, m_grid[r][c]))
                return false;
        }
    }
    return true;
}

QSet<QPair<int, int>> SudokuModel::getConflicts(int row, int col) const
{
    QSet<QPair<int, int>> conflicts;
    int value = m_grid[row][col];
    if (value == 0) return conflicts;
    
    // Check row
    for (int c = 0; c < GRID_SIZE; ++c) {
        if (c != col && m_grid[row][c] == value)
            conflicts.insert({row, c});
    }
    
    // Check column
    for (int r = 0; r < GRID_SIZE; ++r) {
        if (r != row && m_grid[r][col] == value)
            conflicts.insert({r, col});
    }
    
    // Check 3x3 box
    int boxRow = (row / BOX_SIZE) * BOX_SIZE;
    int boxCol = (col / BOX_SIZE) * BOX_SIZE;
    for (int r = boxRow; r < boxRow + BOX_SIZE; ++r) {
        for (int c = boxCol; c < boxCol + BOX_SIZE; ++c) {
            if (r != row && c != col && m_grid[r][c] == value)
                conflicts.insert({r, c});
        }
    }
    
    return conflicts;
}

void SudokuModel::generatePuzzle(Difficulty difficulty)
{
    clear();
    
    // Generate a complete valid solution
    solve();
    
    // Mark all as givens temporarily
    for (int r = 0; r < GRID_SIZE; ++r) {
        for (int c = 0; c < GRID_SIZE; ++c) {
            m_givens[r][c] = true;
        }
    }
    
    // Remove cells to create puzzle
    removeCells(difficulty);
    
    emit puzzleGenerated();
}

void SudokuModel::clear()
{
    for (int r = 0; r < GRID_SIZE; ++r) {
        for (int c = 0; c < GRID_SIZE; ++c) {
            m_grid[r][c] = 0;
            m_givens[r][c] = false;
        }
    }
}

bool SudokuModel::solve()
{
    // Try to use okiidoku library if available
    #ifdef USE_OKIIDOKU
    return solveWithOkiidoku();
    #else
    // Use improved backtracking solver
    return solveWithBacktracking();
    #endif
}

bool SudokuModel::solveWithBacktracking()
{
    // Clear non-given cells first
    for (int r = 0; r < GRID_SIZE; ++r) {
        for (int c = 0; c < GRID_SIZE; ++c) {
            if (!m_givens[r][c]) {
                if (m_grid[r][c] != 0) {
                    m_grid[r][c] = 0;
                    emit cellChanged(r, c, 0);
                }
            }
        }
    }
    
    // Solve using improved backtracking
    bool result = solveRecursive();
    
    // Emit all changes after solving
    if (result) {
        for (int r = 0; r < GRID_SIZE; ++r) {
            for (int c = 0; c < GRID_SIZE; ++c) {
                if (!m_givens[r][c] && m_grid[r][c] != 0) {
                    emit cellChanged(r, c, m_grid[r][c]);
                }
            }
        }
    }
    
    return result;
}

bool SudokuModel::solveWithOkiidoku()
{
#ifdef USE_OKIIDOKU
    // Include okiidoku header if available
    // #include <okiidoku/solver.h> or similar
    
    // Convert QVector grid to format expected by okiidoku
    // This is a placeholder - adjust based on actual okiidoku API
    /*
    std::vector<std::vector<int>> grid(9, std::vector<int>(9));
    for (int r = 0; r < GRID_SIZE; ++r) {
        for (int c = 0; c < GRID_SIZE; ++c) {
            grid[r][c] = m_grid[r][c];
        }
    }
    
    // Use okiidoku solver
    okiidoku::Solver solver;
    if (solver.solve(grid)) {
        // Copy solution back to m_grid
        for (int r = 0; r < GRID_SIZE; ++r) {
            for (int c = 0; c < GRID_SIZE; ++c) {
                if (!m_givens[r][c]) {
                    m_grid[r][c] = grid[r][c];
                    emit cellChanged(r, c, grid[r][c]);
                }
            }
        }
        return true;
    }
    return false;
    */
    
    // Fallback to backtracking if okiidoku not properly configured
    return solveWithBacktracking();
#else
    // Okiidoku not available, use backtracking
    return solveWithBacktracking();
#endif
}

bool SudokuModel::findEmptyCell(int &row, int &col) const
{
    for (row = 0; row < GRID_SIZE; ++row) {
        for (col = 0; col < GRID_SIZE; ++col) {
            if (m_grid[row][col] == 0)
                return true;
        }
    }
    return false;
}

bool SudokuModel::solveRecursive()
{
    int row, col;
    if (!findEmptyCell(row, col))
        return true; // Puzzle solved
    
    // Try numbers 1-9 in random order for variety
    QVector<int> numbers = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    for (int i = numbers.size() - 1; i > 0; --i) {
        int j = QRandomGenerator::global()->bounded(i + 1);
        qSwap(numbers[i], numbers[j]);
    }
    
    for (int num : numbers) {
        if (isValidPlacement(row, col, num)) {
            m_grid[row][col] = num;
            
            if (solveRecursive())
                return true;
            
            m_grid[row][col] = 0; // Backtrack
        }
    }
    
    return false;
}

void SudokuModel::removeCells(Difficulty difficulty)
{
    int cellsToRemove = 81 - static_cast<int>(difficulty);
    QVector<QPair<int, int>> positions;
    
    for (int r = 0; r < GRID_SIZE; ++r) {
        for (int c = 0; c < GRID_SIZE; ++c) {
            positions.append({r, c});
        }
    }
    
    // Shuffle positions
    for (int i = positions.size() - 1; i > 0; --i) {
        int j = QRandomGenerator::global()->bounded(i + 1);
        qSwap(positions[i], positions[j]);
    }
    
    int removed = 0;
    for (const auto &pos : positions) {
        if (removed >= cellsToRemove) break;
        
        int oldValue = m_grid[pos.first][pos.second];
        m_grid[pos.first][pos.second] = 0;
        m_givens[pos.first][pos.second] = false;
        
        // Check if solution is still unique (simplified check)
        // For a proper implementation, we'd need to count all solutions
        // For now, we'll just remove cells randomly
        removed++;
    }
}

bool SudokuModel::hasUniqueSolution()
{
    // Simplified: for a full implementation, we'd count all solutions
    // This is a placeholder - a proper implementation would use backtracking
    // to count solutions and ensure exactly one exists
    return true;
}

