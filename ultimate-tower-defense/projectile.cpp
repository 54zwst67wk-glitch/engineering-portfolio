#include "projectile.h"
#include <QtMath>

Projectile::Projectile(QPointF startPos, Enemy* target, int damage, qreal speed, ProjectileType type)
    : m_position(startPos), m_target(target), m_damage(damage), m_speed(speed), m_type(type) {}

void Projectile::move() {
    if (!m_target) return;
    QPointF targetPos = m_target->getPosition();
    QLineF lineToTarget(m_position, targetPos);
    if (lineToTarget.length() < m_speed) {
        m_position = targetPos;
    } else {
        QLineF unitLine = lineToTarget.unitVector();
        QPointF direction(unitLine.dx(), unitLine.dy());
        m_position += direction * m_speed;
    }
}

void Projectile::render(QPainter& painter) const {
    painter.save();
    switch (m_type) {
        case Bullet: painter.setBrush(Qt::yellow); painter.drawEllipse(m_position, 4, 4); break;
        case Fireball: painter.setBrush(QColor("orange")); painter.drawEllipse(m_position, 6, 6); break;
        case Frostbolt: painter.setBrush(Qt::cyan); painter.drawEllipse(m_position, 5, 5); break;
        case Bomb: painter.setBrush(Qt::black); painter.drawEllipse(m_position, 8, 8); break;
    }
    painter.restore();
}

bool Projectile::hasHitTarget() const {
    if (!m_target || !m_target->isAlive()) return true;
    return QLineF(m_position, m_target->getPosition()).length() < 5.0;
}
