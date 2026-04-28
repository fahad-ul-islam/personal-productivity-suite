#pragma once
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QListWidget>
#include <QPushButton>
#include <QLabel>
#include <QInputDialog>
#include <QMessageBox>
#include <QComboBox>
#include "HabitController.h"

class HabitListWidget : public QWidget {
    Q_OBJECT

signals:
    void habitDetailRequested(int habitId);

public:
    explicit HabitListWidget(HabitController* controller, QWidget* parent = nullptr);

public slots:
    void refresh();

private slots:
    void onAddClicked();
    void onRemoveClicked();
    void onMarkDoneClicked();
    void onItemSelectionChanged();

private:
    HabitController* m_controller;

    QListWidget*  m_listWidget;
    QLabel*       m_streakLabel;
    QLabel*       m_rateLabel;
    QPushButton*  m_addBtn;
    QPushButton*  m_removeBtn;
    QPushButton*  m_markDoneBtn;

    void setupUI();
    void populateList();
    int  selectedHabitId() const;
    void updateStatsPanel(const Habit* habit);
};