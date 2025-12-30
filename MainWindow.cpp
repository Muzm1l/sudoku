#include "MainWindow.h"
#include <QApplication>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_model(new SudokuModel(this))
    , m_gridWidget(new SudokuGridWidget(this))
    , m_statusLabel(new QLabel(this))
    , m_difficultyLabel(new QLabel(this))
{
    setWindowTitle("Sudoku Game");
    setMinimumSize(600, 700);
    resize(600, 700);
    
    setupUI();
    setupMenuBar();
    setupStatusBar();
    
    m_gridWidget->setModel(m_model);
    
    connect(m_gridWidget, &SudokuGridWidget::cellSelected, this, &MainWindow::onCellSelected);
    connect(m_model, &SudokuModel::puzzleGenerated, this, &MainWindow::onPuzzleGenerated);
    
    // Generate initial puzzle
    newGameMedium();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(10, 10, 10, 10);
    
    // Title
    QLabel *titleLabel = new QLabel("Sudoku", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setFont(QFont("Arial", 24, QFont::Bold));
    mainLayout->addWidget(titleLabel);
    
    // Grid widget
    mainLayout->addWidget(m_gridWidget, 0, Qt::AlignCenter);
    
    // Control buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(10);
    
    QPushButton *checkButton = new QPushButton("Check Solution", this);
    QPushButton *solveButton = new QPushButton("Solve", this);
    QPushButton *clearButton = new QPushButton("Clear Inputs", this);
    
    connect(checkButton, &QPushButton::clicked, this, &MainWindow::checkSolution);
    connect(solveButton, &QPushButton::clicked, this, &MainWindow::solvePuzzle);
    connect(clearButton, &QPushButton::clicked, this, &MainWindow::clearUserInputs);
    
    buttonLayout->addWidget(checkButton);
    buttonLayout->addWidget(solveButton);
    buttonLayout->addWidget(clearButton);
    buttonLayout->addStretch();
    
    mainLayout->addLayout(buttonLayout);
    mainLayout->addStretch();
}

void MainWindow::setupMenuBar()
{
    QMenuBar *menuBar = this->menuBar();
    
    // Game menu
    QMenu *gameMenu = menuBar->addMenu("&Game");
    
    QAction *newEasyAction = gameMenu->addAction("New Game (&Easy)");
    QAction *newMediumAction = gameMenu->addAction("New Game (&Medium)");
    QAction *newHardAction = gameMenu->addAction("New Game (&Hard)");
    gameMenu->addSeparator();
    QAction *checkAction = gameMenu->addAction("&Check Solution");
    QAction *solveAction = gameMenu->addAction("&Solve Puzzle");
    QAction *clearAction = gameMenu->addAction("Clear &User Inputs");
    gameMenu->addSeparator();
    QAction *exitAction = gameMenu->addAction("E&xit");
    
    connect(newEasyAction, &QAction::triggered, this, &MainWindow::newGameEasy);
    connect(newMediumAction, &QAction::triggered, this, &MainWindow::newGameMedium);
    connect(newHardAction, &QAction::triggered, this, &MainWindow::newGameHard);
    connect(checkAction, &QAction::triggered, this, &MainWindow::checkSolution);
    connect(solveAction, &QAction::triggered, this, &MainWindow::solvePuzzle);
    connect(clearAction, &QAction::triggered, this, &MainWindow::clearUserInputs);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);
    
    // Help menu
    QMenu *helpMenu = menuBar->addMenu("&Help");
    QAction *aboutAction = helpMenu->addAction("&About");
    connect(aboutAction, &QAction::triggered, []() {
        QMessageBox::about(nullptr, "About Sudoku",
            "Sudoku Game\n\n"
            "A classic Sudoku puzzle game built with Qt 5.\n\n"
            "Instructions:\n"
            "- Click on a cell to select it\n"
            "- Enter numbers 1-9 using keyboard\n"
            "- Use arrow keys to navigate\n"
            "- Red cells indicate conflicts\n"
            "- Blue cells indicate selection");
    });
}

void MainWindow::setupStatusBar()
{
    statusBar()->addWidget(m_statusLabel);
    statusBar()->addPermanentWidget(m_difficultyLabel);
    updateStatusBar();
}

void MainWindow::updateStatusBar()
{
    m_statusLabel->setText("Ready");
    
    // Count filled cells
    int filled = 0;
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            if (m_model->getValue(r, c) != 0) {
                filled++;
            }
        }
    }
    
    m_statusLabel->setText(QString("Cells filled: %1/81").arg(filled));
}

void MainWindow::newGame()
{
    newGameMedium();
}

void MainWindow::newGameEasy()
{
    m_model->generatePuzzle(SudokuModel::Easy);
    m_difficultyLabel->setText("Difficulty: Easy");
    updateStatusBar();
}

void MainWindow::newGameMedium()
{
    m_model->generatePuzzle(SudokuModel::Medium);
    m_difficultyLabel->setText("Difficulty: Medium");
    updateStatusBar();
}

void MainWindow::newGameHard()
{
    m_model->generatePuzzle(SudokuModel::Hard);
    m_difficultyLabel->setText("Difficulty: Hard");
    updateStatusBar();
}

void MainWindow::checkSolution()
{
    if (m_model->isComplete()) {
        if (m_model->checkSolution()) {
            QMessageBox::information(this, "Congratulations!", 
                "Congratulations! You solved the puzzle correctly!");
        } else {
            QMessageBox::warning(this, "Incorrect Solution", 
                "The puzzle is complete but contains errors. "
                "Please check for conflicts (highlighted in red).");
        }
    } else {
        QMessageBox::information(this, "Incomplete", 
            "The puzzle is not yet complete. Keep solving!");
    }
    updateStatusBar();
}

void MainWindow::solvePuzzle()
{
    int ret = QMessageBox::question(this, "Solve Puzzle", 
        "Are you sure you want to solve the puzzle? This will fill in all cells.",
        QMessageBox::Yes | QMessageBox::No);
    
    if (ret == QMessageBox::Yes) {
        m_model->solve();
        QMessageBox::information(this, "Solved", "The puzzle has been solved!");
        updateStatusBar();
    }
}

void MainWindow::clearUserInputs()
{
    int ret = QMessageBox::question(this, "Clear Inputs", 
        "Are you sure you want to clear all user inputs? Given cells will remain.",
        QMessageBox::Yes | QMessageBox::No);
    
    if (ret == QMessageBox::Yes) {
        for (int r = 0; r < 9; ++r) {
            for (int c = 0; c < 9; ++c) {
                if (!m_model->isGiven(r, c)) {
                    m_model->clearValue(r, c);
                }
            }
        }
        updateStatusBar();
    }
}

void MainWindow::onCellSelected(int row, int col)
{
    updateStatusBar();
}

void MainWindow::onPuzzleGenerated()
{
    updateStatusBar();
}

