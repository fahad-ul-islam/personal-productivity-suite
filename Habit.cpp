#include "Habit.h"
#include <algorithm>

Habit::Habit(int id, const QString& name, Frequency freq)
    : Entity(id, name), m_freq(freq), m_streak(0), m_bestStreak(0) {}

Frequency Habit::getFrequency() const { return m_freq; }
int Habit::getStreak() const { return m_streak; }
int Habit::getBestStreak() const { return m_bestStreak; }
const std::vector<HabitLog>& Habit::getLogs() const { return m_logs; }


void Habit::markComplete(const QDate& date) {
    if (!isCompletedOn(date)) {
        int newId = static_cast<int>(m_logs.size()) + 1;
        m_logs.emplace_back(newId, m_id, date, true);
        recalcStreak();
    }
}

bool Habit::isCompletedOn(const QDate& date) const {
    return std::any_of(m_logs.begin(), m_logs.end(),
        [&](const HabitLog& log) {
            return log.getDate() == date && log.isCompleted();
        });
}

int Habit::calcStreak() const {
    int streak = 0;
    QDate cursor = QDate::currentDate();

    // if not done today start checking from yesterday
    if (!isCompletedOn(cursor)) {
        cursor = cursor.addDays(m_freq == Frequency::Daily ? -1 : -7);
    }

    while (isCompletedOn(cursor)) {
        ++streak;
        cursor = cursor.addDays(m_freq == Frequency::Daily ? -1 : -7);
    }
    return streak;
}

void Habit::recalcStreak() {
    m_streak = calcStreak();
    if (m_streak > m_bestStreak)
        m_bestStreak = m_streak;
}
float Habit::getCompletionRate() const {
    if (m_logs.empty()) return 0.0f;
    int done = std::count_if(m_logs.begin(), m_logs.end(),
        [](const HabitLog& l) { return l.isCompleted(); });
    return static_cast<float>(done) / m_logs.size();
}

QString Habit::display() const {
    return QString("Habit[%1] %2 | streak=%3 | best=%4")
        .arg(m_id).arg(m_name).arg(m_streak).arg(m_bestStreak);
}

bool Habit::isValid() const {
    return m_id > 0 && !m_name.isEmpty();
}