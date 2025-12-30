#include "SudokuGridWidget.h"
#include <QKeyEvent>
#include <QFocusEvent>
#include <QEvent>
#include <QApplication>
#include <QPalette>

SudokuGridWidget::SudokuGridWidget(QWidget *parent)
    : QWidget(parent)
    , m_model(nullptr)
    , m_selectedRow(-1)
    , m_selectedCol(-1)
{
    m_layout = new QGridLayout(this);
    m_layout->setSpacing(2);
    m_layout->setContentsMargins(5, 5, 5, 5);
    
    setupGrid();
}

void SudokuGridWidget::setupGrid()
{
    m_cells.resize(GRID_SIZE);
    for (int r = 0; r < GRID_SIZE; ++r) {
        m_cells[r].resize(GRID_SIZE);
        for (int c = 0; c < GRID_SIZE; ++c) {
            QLineEdit *cell = createCell(r, c);
            m_cells[r][c] = cell;
            m_layout->addWidget(cell, r, c);
        }
    }
}

QLineEdit* SudokuGridWidget::createCell(int row, int col)
{
    QLineEdit *cell = new QLineEdit(this);
    cell->setAlignment(Qt::AlignCenter);
    cell->setMaxLength(1);
    cell->setReadOnly(false);
    
    // Set size
    cell->setFixedSize(50, 50);
    cell->setFont(QFont("Arial", 18, QFont::Bold));
    
    // Add borders for 3x3 boxes
    QString style = getCellStyle(row, col, false, false);
    cell->setStyleSheet(style);
    
    // Connect signals
    connect(cell, &QLineEdit::textChanged, this, &SudokuGridWidget::onCellTextChanged);
    connect(cell, &QLineEdit::selectionChanged, this, &SudokuGridWidget::onCellClicked);
    
    // Install event filter for keyboard navigation
    cell->installEventFilter(this);
    
    return cell;
}

void SudokuGridWidget::setModel(SudokuModel *model)
{
    if (m_model) {
        disconnect(m_model, nullptr, this, nullptr);
    }
    
    m_model = model;
    
    if (m_model) {
        connect(m_model, &SudokuModel::cellChanged, this, &SudokuGridWidget::onCellChanged);
        connect(m_model, &SudokuModel::puzzleGenerated, this, [this]() {
            for (int r = 0; r < GRID_SIZE; ++r) {
                for (int c = 0; c < GRID_SIZE; ++c) {
                    updateCell(r, c);
                }
            }
        });
        
        // Initialize display
        for (int r = 0; r < GRID_SIZE; ++r) {
            for (int c = 0; c < GRID_SIZE; ++c) {
                updateCell(r, c);
            }
        }
    }
}

void SudokuGridWidget::updateCell(int row, int col)
{
    if (row < 0 || row >= GRID_SIZE || col < 0 || col >= GRID_SIZE)
        return;
    
    QLineEdit *cell = m_cells[row][col];
    if (!cell || !m_model) return;
    
    int value = m_model->getValue(row, col);
    bool isGiven = m_model->isGiven(row, col);
    
    // Update text
    if (value == 0) {
        cell->setText("");
    } else {
        cell->setText(QString::number(value));
    }
    
    // Update style
    updateCellStyle(row, col);
    
    // Set read-only for given cells
    cell->setReadOnly(isGiven);
}

void SudokuGridWidget::updateCellStyle(int row, int col)
{
    if (row < 0 || row >= GRID_SIZE || col < 0 || col >= GRID_SIZE)
        return;
    
    QLineEdit *cell = m_cells[row][col];
    if (!cell || !m_model) return;
    
    bool isSelected = (row == m_selectedRow && col == m_selectedCol);
    bool isGiven = m_model->isGiven(row, col);
    
    // Check for conflicts
    bool hasConflict = false;
    if (m_model->getValue(row, col) != 0) {
        QSet<QPair<int, int>> conflicts = m_model->getConflicts(row, col);
        hasConflict = !conflicts.isEmpty();
    }
    
    QString style = getCellStyle(row, col, isSelected, hasConflict);
    cell->setStyleSheet(style);
}

QString SudokuGridWidget::getCellStyle(int row, int col, bool isSelected, bool hasConflict) const
{
    QString style;
    
    // Base border
    int borderWidth = 1;
    if (row % BOX_SIZE == 0) borderWidth = 3;
    if (col % BOX_SIZE == 0) borderWidth = 3;
    if (row % BOX_SIZE == 0 && col % BOX_SIZE == 0) borderWidth = 3;
    
    style += QString("border: %1px solid #333;").arg(borderWidth);
    
    // Background color
    if (hasConflict) {
        style += "background-color: #ffcccc;";
    } else if (isSelected) {
        style += "background-color: #e6f3ff;";
    } else {
        style += "background-color: white;";
    }
    
    // Text color for given cells
    if (m_model && m_model->isGiven(row, col)) {
        style += "color: #000080; font-weight: bold;";
    } else {
        style += "color: #000000;";
    }
    
    return style;
}

void SudokuGridWidget::highlightCell(int row, int col)
{
    int oldRow = m_selectedRow;
    int oldCol = m_selectedCol;
    
    m_selectedRow = row;
    m_selectedCol = col;
    
    if (oldRow >= 0 && oldRow < GRID_SIZE && oldCol >= 0 && oldCol < GRID_SIZE) {
        updateCellStyle(oldRow, oldCol);
    }
    
    if (row >= 0 && row < GRID_SIZE && col >= 0 && col < GRID_SIZE) {
        updateCellStyle(row, col);
        highlightConflicts(row, col);
        emit cellSelected(row, col);
    }
}

void SudokuGridWidget::clearHighlight()
{
    int oldRow = m_selectedRow;
    int oldCol = m_selectedCol;
    
    m_selectedRow = -1;
    m_selectedCol = -1;
    
    if (oldRow >= 0 && oldRow < GRID_SIZE && oldCol >= 0 && oldCol < GRID_SIZE) {
        updateCellStyle(oldRow, oldCol);
    }
    
    clearConflictHighlights();
}

void SudokuGridWidget::highlightConflicts(int row, int col)
{
    if (!m_model) return;
    
    QSet<QPair<int, int>> conflicts = m_model->getConflicts(row, col);
    for (const auto &pos : conflicts) {
        updateCellStyle(pos.first, pos.second);
    }
}

void SudokuGridWidget::clearConflictHighlights()
{
    for (int r = 0; r < GRID_SIZE; ++r) {
        for (int c = 0; c < GRID_SIZE; ++c) {
            updateCellStyle(r, c);
        }
    }
}

void SudokuGridWidget::onCellChanged(int row, int col, int value)
{
    updateCell(row, col);
    if (row == m_selectedRow && col == m_selectedCol) {
        highlightConflicts(row, col);
    }
}

void SudokuGridWidget::onCellTextChanged()
{
    QLineEdit *sender = qobject_cast<QLineEdit*>(QObject::sender());
    if (!sender || !m_model) return;
    
    // Find which cell this is
    for (int r = 0; r < GRID_SIZE; ++r) {
        for (int c = 0; c < GRID_SIZE; ++c) {
            if (m_cells[r][c] == sender) {
                QString text = sender->text();
                if (text.isEmpty()) {
                    m_model->clearValue(r, c);
                } else {
                    bool ok;
                    int value = text.toInt(&ok);
                    if (ok && value >= 1 && value <= 9) {
                        m_model->setValue(r, c, value);
                    } else {
                        sender->setText("");
                        m_model->clearValue(r, c);
                    }
                }
                return;
            }
        }
    }
}

void SudokuGridWidget::onCellClicked()
{
    QLineEdit *sender = qobject_cast<QLineEdit*>(QObject::sender());
    if (!sender) return;
    
    // Find which cell this is
    for (int r = 0; r < GRID_SIZE; ++r) {
        for (int c = 0; c < GRID_SIZE; ++c) {
            if (m_cells[r][c] == sender) {
                highlightCell(r, c);
                return;
            }
        }
    }
}

bool SudokuGridWidget::eventFilter(QObject *obj, QEvent *event)
{
    QLineEdit *cell = qobject_cast<QLineEdit*>(obj);
    if (!cell) return QWidget::eventFilter(obj, event);
    
    // Find cell position
    int row = -1, col = -1;
    for (int r = 0; r < GRID_SIZE && row == -1; ++r) {
        for (int c = 0; c < GRID_SIZE && col == -1; ++c) {
            if (m_cells[r][c] == cell) {
                row = r;
                col = c;
            }
        }
    }
    
    if (row == -1 || col == -1) return QWidget::eventFilter(obj, event);
    
    if (event->type() == QEvent::KeyPress) {
        QKeyEvent *keyEvent = static_cast<QKeyEvent*>(event);
        
        // Handle arrow keys for navigation
        switch (keyEvent->key()) {
            case Qt::Key_Up:
                if (row > 0) {
                    m_cells[row - 1][col]->setFocus();
                    highlightCell(row - 1, col);
                }
                return true;
            case Qt::Key_Down:
                if (row < GRID_SIZE - 1) {
                    m_cells[row + 1][col]->setFocus();
                    highlightCell(row + 1, col);
                }
                return true;
            case Qt::Key_Left:
                if (col > 0) {
                    m_cells[row][col - 1]->setFocus();
                    highlightCell(row, col - 1);
                }
                return true;
            case Qt::Key_Right:
                if (col < GRID_SIZE - 1) {
                    m_cells[row][col + 1]->setFocus();
                    highlightCell(row, col + 1);
                }
                return true;
            case Qt::Key_Delete:
            case Qt::Key_Backspace:
                m_model->clearValue(row, col);
                return true;
            default:
                // Let number keys through
                if (keyEvent->text().length() == 1 && keyEvent->text()[0].isDigit()) {
                    int num = keyEvent->text().toInt();
                    if (num >= 1 && num <= 9) {
                        m_model->setValue(row, col, num);
                        // Move to next cell
                        if (col < GRID_SIZE - 1) {
                            m_cells[row][col + 1]->setFocus();
                            highlightCell(row, col + 1);
                        } else if (row < GRID_SIZE - 1) {
                            m_cells[row + 1][0]->setFocus();
                            highlightCell(row + 1, 0);
                        }
                        return true;
                    }
                }
                break;
        }
    } else if (event->type() == QEvent::FocusIn) {
        highlightCell(row, col);
    }
    
    return QWidget::eventFilter(obj, event);
}

