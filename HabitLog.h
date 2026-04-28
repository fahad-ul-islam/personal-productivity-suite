#pragma once
#include "Entity.h"

class HabitLog : public Entity {
public:
    HabitLog(int id, int habitId, const QDate& date, bool completed = false);

    int getHabitId() const;
    QDate getDate() const;
    bool isCompleted() const;
    void setCompleted(bool completed);

    QString display() const override;
    bool isValid() const override;

private:
    int m_habitId;
    QDate m_date;
    bool m_completed;
};