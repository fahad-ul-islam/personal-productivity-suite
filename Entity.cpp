#include "Entity.h"

Entity::Entity(int id, const QString& name, const QDate& createdDate)
    : m_id(id), m_name(name), m_createdDate(createdDate) {}

int Entity::getId() const { return m_id; }
QString Entity::getName() const { return m_name; }
QDate Entity::getCreatedDate() const { return m_createdDate; }

void Entity::setName(const QString& name) { m_name = name; }