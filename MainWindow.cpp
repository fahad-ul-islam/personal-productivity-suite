#include "MainWindow.h"
#include <QStandardPaths>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent) {
    setWindowTitle("Personal Productivity Suite");
    setMinimumSize(640, 520);

    QString dataPath = QStandardPaths::writableLocation(
        QStandardPaths::AppDataLocation) + "/data";

    m_controller  = new HabitController(dataPath);
    m_controller->loadFromDisk();

    m_stack       = new QStackedWidget;
    m_habitList   = new HabitListWidget(m_controller);
    m_habitDetail = new HabitDetailWidget;

    m_stack->addWidget(m_habitList);     // 0
    m_stack->addWidget(m_habitDetail);   // 1
    setCentralWidget(m_stack);

    connect(m_habitList,   &HabitListWidget::habitDetailRequested,
            this, &MainWindow::showDetail);
    connect(m_habitDetail, &HabitDetailWidget::backRequested,
            this, &MainWindow::showList);
}

MainWindow::~MainWindow() {
    delete m_controller;
}

void MainWindow::showDetail(int habitId) {
    if (auto* h = m_controller->findById(habitId)) {
        m_habitDetail->loadHabit(h);
        m_stack->setCurrentIndex(1);
    }
}
void MainWindow::showList() {
    m_habitList->refresh();
    m_stack->setCurrentIndex(0);
}