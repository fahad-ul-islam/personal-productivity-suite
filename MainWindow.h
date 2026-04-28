#pragma once
#include <QMainWindow>
#include <QStackedWidget>
#include "HabitController.h"
#include "HabitListWidget.h"
#include "HabitDetailWidget.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void showDetail(int habitId);
    void showList();

private:
    HabitController*   m_controller;
    QStackedWidget*    m_stack;
    HabitListWidget*   m_habitList;
    HabitDetailWidget* m_habitDetail;
};