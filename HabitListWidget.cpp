#include "HabitListWidget.h"

HabitListWidget::HabitListWidget(HabitController* controller, QWidget* parent)
    : QWidget(parent), m_controller(controller) {
    setupUI();
    refresh();
}

void HabitListWidget::setupUI() {
    auto* root = new QVBoxLayout(this);
    root->setSpacing(8);
    root->setContentsMargins(12, 12, 12, 12);

    auto* title = new QLabel("Habit Tracker");
    title->setStyleSheet("font-size: 18px; font-weight: bold;");
    root->addWidget(title);

    m_listWidget = new QListWidget;
    m_listWidget->setAlternatingRowColors(true);
    root->addWidget(m_listWidget, 1);

    // stats
    auto* statsBox = new QHBoxLayout;
    m_streakLabel = new QLabel("Streak: —");
    m_rateLabel   = new QLabel("Completion: —");
    statsBox->addWidget(m_streakLabel);
    statsBox->addStretch();
    statsBox->addWidget(m_rateLabel);
    root->addLayout(statsBox);

    // buttons
    auto* btnRow = new QHBoxLayout;
    m_addBtn      = new QPushButton("+ Add");
    m_removeBtn   = new QPushButton("Remove");
    m_markDoneBtn = new QPushButton("✓ Mark Done");
    m_removeBtn->setEnabled(false);
    m_markDoneBtn->setEnabled(false);
    btnRow->addWidget(m_addBtn);
    btnRow->addWidget(m_removeBtn);
    btnRow->addStretch();
    btnRow->addWidget(m_markDoneBtn);
    root->addLayout(btnRow);

    connect(m_addBtn,      &QPushButton::clicked, this, &HabitListWidget::onAddClicked);
    connect(m_removeBtn,   &QPushButton::clicked, this, &HabitListWidget::onRemoveClicked);
    connect(m_markDoneBtn, &QPushButton::clicked, this, &HabitListWidget::onMarkDoneClicked);
    connect(m_listWidget,  &QListWidget::itemSelectionChanged,
            this, &HabitListWidget::onItemSelectionChanged);
    connect(m_listWidget, &QListWidget::itemDoubleClicked, this, [this](QListWidgetItem* item) {
        emit habitDetailRequested(item->data(Qt::UserRole).toInt());
    });
}

void HabitListWidget::refresh() {
    populateList();
    m_streakLabel->setText("Streak: —");
    m_rateLabel->setText("Completion: —");
    m_removeBtn->setEnabled(false);
    m_markDoneBtn->setEnabled(false);
}

void HabitListWidget::populateList() {
    m_listWidget->clear();
    for (const auto& h : m_controller->getAll()) {
        QString label = QString("[%1] %2  |  🔥 %3 day streak")
            .arg(h.getId())
            .arg(h.getName())
            .arg(h.getStreak());
        auto* item = new QListWidgetItem(label);
        item->setData(Qt::UserRole, h.getId());
        m_listWidget->addItem(item);
    }
}

int HabitListWidget::selectedHabitId() const {
    auto* item = m_listWidget->currentItem();
    return item ? item->data(Qt::UserRole).toInt() : -1;
}

void HabitListWidget::updateStatsPanel(const Habit* habit) {
    if (!habit) return;
    m_streakLabel->setText(
        QString("🔥 Streak: %1  (best: %2)")
            .arg(habit->getStreak())
            .arg(habit->getBestStreak()));
    m_rateLabel->setText(
        QString("Completion: %1%")
            .arg(static_cast<int>(habit->getCompletionRate() * 100)));
}

void HabitListWidget::onItemSelectionChanged() {
    int id = selectedHabitId();
    bool valid = id != -1;
    m_removeBtn->setEnabled(valid);
    m_markDoneBtn->setEnabled(valid);
    if (valid) updateStatsPanel(m_controller->findById(id));
}

void HabitListWidget::onAddClicked() {
    bool ok;
    QString name = QInputDialog::getText(this, "New Habit", "Habit name:", QLineEdit::Normal, "", &ok);
    if (!ok || name.trimmed().isEmpty()) return;

    QStringList freqOpts = {"Daily", "Weekly"};
    QString freqStr = QInputDialog::getItem(this, "Frequency", "How often?", freqOpts, 0, false, &ok);
    if (!ok) return;

    Frequency freq = (freqStr == "Weekly") ? Frequency::Weekly : Frequency::Daily;
    m_controller->addHabit(name.trimmed(), freq);
    refresh();
}

void HabitListWidget::onRemoveClicked() {
    int id = selectedHabitId();
    if (id == -1) return;
    auto* habit = m_controller->findById(id);
    if (!habit) return;

    auto reply = QMessageBox::question(this, "Remove Habit",
        QString("Remove \"%1\"?").arg(habit->getName()),
        QMessageBox::Yes | QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        m_controller->removeHabit(id);
        refresh();
    }
}

void HabitListWidget::onMarkDoneClicked() {
    int id = selectedHabitId();
    if (id == -1) return;
    m_controller->markDone(id, QDate::currentDate());
    refresh();

    // re-select so stats update
    for (int i = 0; i < m_listWidget->count(); ++i) {
        if (m_listWidget->item(i)->data(Qt::UserRole).toInt() == id) {
            m_listWidget->setCurrentRow(i);
            break;
        }
    }
}