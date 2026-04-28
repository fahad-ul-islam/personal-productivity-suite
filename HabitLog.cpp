#include "HabitLog.h"

HabitLog::HabitLog(int id, int habitId, const QDate& date, bool completed)
    : Entity(id, "log_" + QString::number(id)), m_habitId(habitId),
      m_date(date), m_completed(completed) {}

int HabitLog::getHabitId() const { return m_habitId; }
QDate HabitLog::getDate() const { return m_date; }
bool HabitLog::isCompleted() const { return m_completed; }
void HabitLog::setCompleted(bool completed) { m_completed = completed; }

QString HabitLog::display() const {
    return QString("Log[%1] habit=%2 date=%3 done=%4")
        .arg(m_id).arg(m_habitId)
        .arg(m_date.toString("yyyy-MM-dd"))
        .arg(m_completed ? "yes" : "no");
}

bool HabitLog::isValid() const {
    return m_habitId > 0 && m_date.isValid();
}