#ifndef SUDOKUMODEL_H
#define SUDOKUMODEL_H

#include <QObject>
#include <QVector>
#include <QSet>

class SudokuModel : public QObject
{
    Q_OBJECT

public:
    enum Difficulty {
        Easy = 35,      // ~35 given cells
        Medium = 28,    // ~28 given cells
        Hard = 22       // ~22 given cells
    };

    explicit SudokuModel(QObject *parent = nullptr);
    
    // Grid access
    int getValue(int row, int col) const;
    bool isGiven(int row, int col) const;
    bool setValue(int row, int col, int value);
    void clearValue(int row, int col);
    
    // Game state
    bool isValid(int row, int col, int value) const;
    bool isComplete() const;
    bool checkSolution() const;
    QSet<QPair<int, int>> getConflicts(int row, int col) const;
    
    // Puzzle generation
    void generatePuzzle(Difficulty difficulty = Medium);
    void clear();
    
    // Utility
    bool solve(); // Solve the current puzzle (for generation)

signals:
    void cellChanged(int row, int col, int value);
    void puzzleGenerated();

private:
    static const int GRID_SIZE = 9;
    static const int BOX_SIZE = 3;
    
    QVector<QVector<int>> m_grid;
    QVector<QVector<bool>> m_givens; // Which cells are given (not editable)
    
    bool isValidPlacement(int row, int col, int value) const;
    bool findEmptyCell(int &row, int &col) const;
    bool solveRecursive();
    bool solveWithBacktracking();
    bool solveWithOkiidoku(); // Uses okiidoku library if available
    void shuffleGrid();
    void removeCells(Difficulty difficulty);
    bool hasUniqueSolution();
};

#endif // SUDOKUMODEL_H

