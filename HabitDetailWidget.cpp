#include "HabitDetailWidget.h"
#include <QSizePolicy>

// ---------- HabitCalendarWidget ----------

HabitCalendarWidget::HabitCalendarWidget(QWidget* parent)
    : QWidget(parent) {
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    setMinimumHeight(OFFSET_Y + 6 * (CELL + GAP) + 20);
}

void HabitCalendarWidget::setLogs(const std::vector<HabitLog>& logs) {
    m_completed.clear();
    for (const auto& log : logs)
        if (log.isCompleted())
            m_completed.insert(log.getDate());
    update();
}

void HabitCalendarWidget::setMonth(int year, int month) {
    m_year  = year;
    m_month = month;
    update();
}

QSize HabitCalendarWidget::sizeHint() const {
    return { 7 * (CELL + GAP) + OFFSET_X * 2,
             OFFSET_Y + 6 * (CELL + GAP) + 20 };
}

QColor HabitCalendarWidget::colorForDate(const QDate& date) const {
    if (date > QDate::currentDate())
        return QColor(220, 220, 220, 60);       // future
    if (m_completed.contains(date))
        return QColor(29, 158, 117);             // done
    return QColor(200, 200, 200, 120);           // missed
}

void HabitCalendarWidget::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    const QStringList days = {"Mo","Tu","We","Th","Fr","Sa","Su"};
    p.setFont(QFont("Arial", 9));
    p.setPen(QColor(120, 120, 120));

    for (int col = 0; col < 7; ++col) {
        int x = OFFSET_X + col * (CELL + GAP);
        p.drawText(QRect(x, 16, CELL, 20), Qt::AlignCenter, days[col]);
    }

    QDate first(m_year, m_month, 1);
    int startCol = first.dayOfWeek() - 1;  // Mon=0, Sun=6
    int daysInMonth = first.daysInMonth();
    QDate today = QDate::currentDate();

    for (int day = 1; day <= daysInMonth; ++day) {
        QDate date(m_year, m_month, day);
        int index = startCol + day - 1;
        int col   = index % 7;
        int row   = index / 7;
        int x = OFFSET_X + col * (CELL + GAP);
        int y = OFFSET_Y + row * (CELL + GAP);

        QRect cell(x, y, CELL, CELL);

        p.setPen(Qt::NoPen);
        p.setBrush(colorForDate(date));
        p.drawRoundedRect(cell, 6, 6);

        // highlight today
        if (date == today) {
            p.setPen(QPen(QColor(29, 158, 117), 2));
            p.setBrush(Qt::NoBrush);
            p.drawRoundedRect(cell.adjusted(1, 1, -1, -1), 5, 5);
        }

        p.setPen(m_completed.contains(date)
            ? Qt::white
            : QColor(80, 80, 80));
        p.setFont(QFont("Arial", 9));
        p.drawText(cell, Qt::AlignCenter, QString::number(day));
    }
}


// ---------- HabitDetailWidget ----------

HabitDetailWidget::HabitDetailWidget(QWidget* parent)
    : QWidget(parent) {
    setupUI();
}

void HabitDetailWidget::setupUI() {
    auto* root = new QVBoxLayout(this);
    root->setSpacing(10);
    root->setContentsMargins(16, 16, 16, 16);

    m_backBtn = new QPushButton("← Back");
    m_backBtn->setFixedWidth(80);
    connect(m_backBtn, &QPushButton::clicked, this, &HabitDetailWidget::backRequested);
    root->addWidget(m_backBtn, 0, Qt::AlignLeft);

    m_titleLabel = new QLabel;
    m_titleLabel->setStyleSheet("font-size: 20px; font-weight: bold;");
    root->addWidget(m_titleLabel);

    // stats cards
    auto* statsRow = new QHBoxLayout;
    m_streakLabel = new QLabel;
    m_bestLabel   = new QLabel;
    m_rateLabel   = new QLabel;
    for (auto* lbl : {m_streakLabel, m_bestLabel, m_rateLabel}) {
        lbl->setStyleSheet(
            "background: #f0faf6; border: 1px solid #1d9e75;"
            "border-radius: 6px; padding: 6px 12px;"
            "font-size: 13px; color: #0f6e56;");
        statsRow->addWidget(lbl);
    }
    statsRow->addStretch();
    root->addLayout(statsRow);

    // month navigation
    auto* navRow = new QHBoxLayout;
    m_prevBtn   = new QPushButton("‹");
    m_nextBtn   = new QPushButton("›");
    m_monthLabel = new QLabel;
    m_monthLabel->setAlignment(Qt::AlignCenter);
    m_monthLabel->setStyleSheet("font-size: 14px; font-weight: bold;");
    m_prevBtn->setFixedWidth(32);
    m_nextBtn->setFixedWidth(32);
    connect(m_prevBtn, &QPushButton::clicked, this, &HabitDetailWidget::onPrevMonth);
    connect(m_nextBtn, &QPushButton::clicked, this, &HabitDetailWidget::onNextMonth);
    navRow->addWidget(m_prevBtn);
    navRow->addWidget(m_monthLabel, 1);
    navRow->addWidget(m_nextBtn);
    root->addLayout(navRow);

    m_calendar = new HabitCalendarWidget;
    root->addWidget(m_calendar);
    root->addStretch();
}

void HabitDetailWidget::loadHabit(const Habit* habit) {
    m_habit = habit;
    m_year  = QDate::currentDate().year();
    m_month = QDate::currentDate().month();
    updateStats();
    refreshCalendar();
}
void HabitDetailWidget::updateStats() {
    if (!m_habit) return;
    m_titleLabel->setText(m_habit->getName());
    m_streakLabel->setText(QString("🔥 Streak: %1 days").arg(m_habit->getStreak()));
    m_bestLabel->setText(QString("🏆 Best: %1 days").arg(m_habit->getBestStreak()));
    m_rateLabel->setText(QString("📊 Rate: %1%")
        .arg(static_cast<int>(m_habit->getCompletionRate() * 100)));
}

void HabitDetailWidget::refreshCalendar() {
    m_monthLabel->setText(monthName());
    m_calendar->setMonth(m_year, m_month);
    if (m_habit)
        m_calendar->setLogs(m_habit->getLogs());
}

void HabitDetailWidget::onPrevMonth() {
    if (--m_month < 1) { m_month = 12; --m_year; }
    refreshCalendar();
}
void HabitDetailWidget::onNextMonth() {
    if (++m_month > 12) { m_month = 1; ++m_year; }
    refreshCalendar();
}

QString HabitDetailWidget::monthName() const {
    return QDate(m_year, m_month, 1).toString("MMMM yyyy");
}