#pragma once
#include "Habit.h"
#include "HabitStorage.h"
#include <vector>
#include <optional>

class HabitController {
public:
    explicit HabitController(const QString& storagePath);

    bool loadFromDisk();
    bool saveToDisk();

    void addHabit(const QString& name, Frequency freq = Frequency::Daily);
    bool removeHabit(int id);
    bool markDone(int id, const QDate& date = QDate::currentDate());

    const std::vector<Habit>& getAll() const;
    Habit* findById(int id);

private:
    std::vector<Habit> m_habits;
    HabitStorage m_storage;
    int m_nextId = 1;
};