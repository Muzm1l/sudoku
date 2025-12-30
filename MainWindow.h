#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMenuBar>
#include <QStatusBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>
#include "SudokuModel.h"
#include "SudokuGridWidget.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void newGame();
    void newGameEasy();
    void newGameMedium();
    void newGameHard();
    void checkSolution();
    void solvePuzzle();
    void clearUserInputs();
    void onCellSelected(int row, int col);
    void onPuzzleGenerated();

private:
    void setupUI();
    void setupMenuBar();
    void setupStatusBar();
    void updateStatusBar();
    
    SudokuModel *m_model;
    SudokuGridWidget *m_gridWidget;
    QLabel *m_statusLabel;
    QLabel *m_difficultyLabel;
};

#endif // MAINWINDOW_H

