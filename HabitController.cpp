#include "HabitController.h"
#include <algorithm>

HabitController::HabitController(const QString& storagePath)
    : m_storage(storagePath) {
    m_storage.setHabits(&m_habits);
}

bool HabitController::loadFromDisk() {
    bool ok = m_storage.load();
    // figure out next available id
    for (const auto& h : m_habits)
        if (h.getId() >= m_nextId) m_nextId = h.getId() + 1;
    return ok;
}

bool HabitController::saveToDisk() { return m_storage.save(); }

void HabitController::addHabit(const QString& name, Frequency freq) {
    m_habits.emplace_back(m_nextId++, name, freq);
    saveToDisk();
}
bool HabitController::removeHabit(int id) {
    auto it = std::remove_if(m_habits.begin(), m_habits.end(),
        [id](const Habit& h) { return h.getId() == id; });
    if (it == m_habits.end()) return false;
    m_habits.erase(it, m_habits.end());
    saveToDisk();
    return true;
}

bool HabitController::markDone(int id, const QDate& date) {
    if (auto* h = findById(id)) {
        h->markComplete(date);
        saveToDisk();
        return true;
    }
    return false;
}

const std::vector<Habit>& HabitController::getAll() const { return m_habits; }

Habit* HabitController::findById(int id) {
    auto it = std::find_if(m_habits.begin(), m_habits.end(),
        [id](const Habit& h) { return h.getId() == id; });
    return it != m_habits.end() ? &(*it) : nullptr;
}