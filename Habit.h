#pragma once
#include "Entity.h"
#include "HabitLog.h"
#include <vector>

enum class Frequency { Daily, Weekly };

class Habit : public Entity {
public:
    Habit(int id, const QString& name, Frequency freq = Frequency::Daily);

    Frequency getFrequency() const;
    int getStreak() const;
    int getBestStreak() const;
    const std::vector<HabitLog>& getLogs() const;

    void markComplete(const QDate& date);
    int calcStreak() const;
    float getCompletionRate() const;

    QString display() const override;
    bool isValid() const override;

private:
    Frequency m_freq;
    int m_streak;
    int m_bestStreak;
    std::vector<HabitLog> m_logs;

    friend class HabitStorage;
    void recalcStreak();
    bool isCompletedOn(const QDate& date) const;
};