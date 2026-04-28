#pragma once
#include <QString>
#include <QDate>

class Entity {
public:
    Entity(int id, const QString& name, const QDate& createdDate = QDate::currentDate());
    virtual ~Entity() = default;

    int getId() const;
    QString getName() const;
    QDate getCreatedDate() const;
    void setName(const QString& name);

    virtual QString display() const = 0;
    virtual bool isValid() const = 0;

protected:
    int m_id;
    QString m_name;
    QDate m_createdDate;
};