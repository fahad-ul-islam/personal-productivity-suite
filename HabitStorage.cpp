#include "HabitStorage.h"
#include <QFile>
#include <QTextStream>
#include <QDir>

HabitStorage::HabitStorage(const QString& dirPath) : m_dirPath(dirPath) {
    QDir().mkpath(dirPath);
}

void HabitStorage::setHabits(std::vector<Habit>* habits) { m_habits = habits; }

bool HabitStorage::save() { return saveHabits() && saveLogs(); }
bool HabitStorage::load() { return loadHabits() && loadLogs(); }

bool HabitStorage::saveHabits() {
    QFile f(m_dirPath + "/habits.csv");
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) return false;
    QTextStream out(&f);
    out << "id,name,frequency,createdDate,bestStreak\n";
    for (const auto& h : *m_habits)
        out << h.getId() << "," << h.getName() << ","
            << frequencyToString(h.getFrequency()) << ","
            << h.getCreatedDate().toString("yyyy-MM-dd") << ","
            << h.getBestStreak() << "\n";
    return true;
}

bool HabitStorage::saveLogs() {
    QFile f(m_dirPath + "/habit_logs.csv");
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) return false;

    QTextStream out(&f);
    out << "id,habitId,date,completed\n";
    for (const auto& h : *m_habits)
        for (const auto& log : h.getLogs())
            out << log.getId() << "," << log.getHabitId() << ","
                << log.getDate().toString("yyyy-MM-dd") << ","
                << (log.isCompleted() ? 1 : 0) << "\n";
    return true;
}

bool HabitStorage::loadHabits() {
    QFile f(m_dirPath + "/habits.csv");
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) return false;

    QTextStream in(&f);
    in.readLine(); // header
    while (!in.atEnd()) {
        QStringList parts = in.readLine().split(",");
        if (parts.size() < 5) continue;
        Habit h(parts[0].toInt(), parts[1],
                stringToFrequency(parts[2]));
        h.m_createdDate = QDate::fromString(parts[3], "yyyy-MM-dd");
        h.m_bestStreak = parts[4].toInt();
        m_habits->push_back(h);
    }
    return true;
}

bool HabitStorage::loadLogs() {
    QFile f(m_dirPath + "/habit_logs.csv");
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) return true; // no logs file is fine

    QTextStream in(&f);
    in.readLine(); // header

    while (!in.atEnd()) {
        QStringList p = in.readLine().split(",");
        if (p.size() < 4) continue;

        int logId   = p[0].toInt();
        int habitId = p[1].toInt();
        QDate date  = QDate::fromString(p[2], "yyyy-MM-dd");
        bool done   = p[3].toInt() == 1;

        for (auto& h : *m_habits) {
            if (h.getId() == habitId) {
                h.m_logs.emplace_back(logId, habitId, date, done);
                break;
            }
        }
    }

    // recalc streaks after loading everything
    for (auto& h : *m_habits)
        h.recalcStreak();

    return true;
}

QString HabitStorage::frequencyToString(Frequency f) {
    return f == Frequency::Daily ? "daily" : "weekly";
}
Frequency HabitStorage::stringToFrequency(const QString& s) {
    return s == "daily" ? Frequency::Daily : Frequency::Weekly;
}