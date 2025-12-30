#ifndef SUDOKUGRIDWIDGET_H
#define SUDOKUGRIDWIDGET_H

#include <QWidget>
#include <QGridLayout>
#include <QLineEdit>
#include <QVector>
#include "SudokuModel.h"

class SudokuGridWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SudokuGridWidget(QWidget *parent = nullptr);
    void setModel(SudokuModel *model);
    void updateCell(int row, int col);
    void highlightCell(int row, int col);
    void clearHighlight();

signals:
    void cellSelected(int row, int col);

private slots:
    void onCellChanged(int row, int col, int value);
    void onCellTextChanged();
    void onCellClicked();

private:
    static const int GRID_SIZE = 9;
    static const int BOX_SIZE = 3;
    
    SudokuModel *m_model;
    QGridLayout *m_layout;
    QVector<QVector<QLineEdit*>> m_cells;
    int m_selectedRow;
    int m_selectedCol;
    
    void setupGrid();
    QLineEdit* createCell(int row, int col);
    void updateCellStyle(int row, int col);
    void highlightConflicts(int row, int col);
    void clearConflictHighlights();
    QString getCellStyle(int row, int col, bool isSelected, bool hasConflict) const;
    
protected:
    bool eventFilter(QObject *obj, QEvent *event) override;
};

#endif // SUDOKUGRIDWIDGET_H

