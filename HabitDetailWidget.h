#pragma once
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QPainter>
#include <QPaintEvent>
#include <QDate>
#include <QSet>
#include "Habit.h"

// calendar heatmap widget
class HabitCalendarWidget : public QWidget {
    Q_OBJECT
public:
    explicit HabitCalendarWidget(QWidget* parent = nullptr);

    void setLogs(const std::vector<HabitLog>& logs);
    void setMonth(int year, int month);

protected:
    void paintEvent(QPaintEvent* event) override;
    QSize sizeHint() const override;

private:
    QSet<QDate> m_completed;
    int m_year  = QDate::currentDate().year();
    int m_month = QDate::currentDate().month();

    static constexpr int CELL = 36;
    static constexpr int GAP  = 4;
    static constexpr int OFFSET_X = 12;
    static constexpr int OFFSET_Y = 48;

    QColor colorForDate(const QDate& date) const;
};


// detail panel for a single habit
class HabitDetailWidget : public QWidget {
    Q_OBJECT
public:
    explicit HabitDetailWidget(QWidget* parent = nullptr);
    void loadHabit(const Habit* habit);

signals:
    void backRequested();

private slots:
    void onPrevMonth();
    void onNextMonth();

private:
    const Habit* m_habit = nullptr;
    int m_year  = QDate::currentDate().year();
    int m_month = QDate::currentDate().month();

    QLabel*              m_titleLabel;
    QLabel*              m_streakLabel;
    QLabel*              m_bestLabel;
    QLabel*              m_rateLabel;
    QLabel*              m_monthLabel;
    QPushButton*         m_prevBtn;
    QPushButton*         m_nextBtn;
    QPushButton*         m_backBtn;
    HabitCalendarWidget* m_calendar;

    void setupUI();
    void refreshCalendar();
    void updateStats();
    QString monthName() const;
};