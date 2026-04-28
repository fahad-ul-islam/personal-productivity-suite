#pragma once
#include "IStorable.h"
#include "Habit.h"
#include <vector>
#include <QString>

class HabitStorage : public IStorable {
public:
    explicit HabitStorage(const QString& dirPath);

    void setHabits(std::vector<Habit>* habits);

    bool save() override;
    bool load() override;

private:
    QString m_dirPath;
    std::vector<Habit>* m_habits = nullptr;

    bool saveHabits();
    bool saveLogs();
    bool loadHabits();
    bool loadLogs();

    static QString frequencyToString(Frequency f);
    static Frequency stringToFrequency(const QString& s);
};