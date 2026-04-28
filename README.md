# Personal Productivity Suite

Desktop productivity app built with C++17 and Qt 6.

## Modules
- [x] Habit Tracker
- [ ] Task Manager
- [ ] Financial Tracker (optional)

## Tech Stack
- C++17 · Qt 6 · CSV file I/O

## Build
```bash
mkdir build && cd build
cmake .. && cmake --build .
```

## OOP Highlights
- Abstract base: `Entity`
- Interface: `IStorable`
- Composition: `Habit` ◆ `HabitLog`
- MVC-inspired: models / controllers / views
