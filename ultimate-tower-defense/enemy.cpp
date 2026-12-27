#include "enemy.h"

Enemy::Enemy(QPointF startPos, int health, qreal speed, int size, int goldValue, const QString &name, int pathIndex)
    : m_position(startPos), m_maxHealth(health), m_health(health), m_baseSpeed(speed), m_currentSpeed(speed),
      m_size(size), m_goldValue(goldValue), m_name(name), m_pathIndex(pathIndex), m_currentWaypoint(1),
      m_slowDuration(0), m_isSlowed(false) {}

void Enemy::move(const QList<QList<QPoint>> &paths) {
    if (m_pathIndex < 0 || m_pathIndex >= paths.size()) return;
    const QList<QPoint>& path = paths[m_pathIndex];
    if (path.isEmpty() || m_currentWaypoint >= path.size()) return;
    QPointF target = path[m_currentWaypoint];
    QLineF lineToTarget(m_position, target);
    if (lineToTarget.length() < m_currentSpeed) {
        m_position = target;
        m_currentWaypoint++;
    } else {
        QLineF unit = lineToTarget.unitVector();
        QPointF direction(unit.dx(), unit.dy());
        m_position += direction * m_currentSpeed;
    }
}

void Enemy::takeDamage(int damage) {
    m_health -= damage;
    if (m_health < 0) m_health = 0;
}

void Enemy::applySlow(int duration, qreal factor) {
    if (!m_isSlowed) {
        m_isSlowed = true;
        m_currentSpeed = m_baseSpeed * (1.0 - factor);
    }
    m_slowDuration = duration;
    m_slowTimer.start();
}

void Enemy::updateEffects() {
    if (m_isSlowed && m_slowTimer.elapsed() > m_slowDuration) {
        m_isSlowed = false;
        m_currentSpeed = m_baseSpeed;
    }
}

void Enemy::render(QPainter &painter) const {
    painter.save();
    QColor bodyColor = getBodyColor();
    if (m_isSlowed) {
        painter.setBrush(QColor(173, 216, 230));
    } else {
        painter.setBrush(bodyColor);
    }
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(m_position, m_size, m_size);
    painter.restore();
    renderHealthBar(painter);
}

void Enemy::renderHealthBar(QPainter &painter) const {
    painter.save();
    QPointF barPos = m_position + QPointF(-m_size, -m_size - 10);
    qreal healthPercent = (qreal)m_health / m_maxHealth;
    painter.setBrush(Qt::red);
    painter.drawRect(QRectF(barPos, QSizeF(m_size * 2, 5)));
    painter.setBrush(Qt::green);
    painter.drawRect(QRectF(barPos, QSizeF(m_size * 2 * healthPercent, 5)));
    painter.setPen(Qt::black);
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(QRectF(barPos, QSizeF(m_size * 2, 5)));
    painter.restore();
}

GiantTroll::GiantTroll(QPointF startPos, int pathIndex, int health, qreal speed) : Enemy(startPos, health, speed, 18, 25, "Giant Troll", pathIndex) {}
QColor GiantTroll::getBodyColor() const { return Qt::darkGreen; }
TinyImp::TinyImp(QPointF startPos, int pathIndex, int health, qreal speed) : Enemy(startPos, health, speed, 8, 5, "Tiny Imp", pathIndex) {}
QColor TinyImp::getBodyColor() const { return Qt::red; }
SluggishOoze::SluggishOoze(QPointF startPos, int pathIndex, int health, qreal speed) : Enemy(startPos, health, speed, 20, 10, "Sluggish Ooze", pathIndex) {}
QColor SluggishOoze::getBodyColor() const { return Qt::blue; }
SwiftWraith::SwiftWraith(QPointF startPos, int pathIndex, int health, qreal speed) : Enemy(startPos, health, speed, 10, 20, "Swift Wraith", pathIndex) {}
QColor SwiftWraith::getBodyColor() const { return Qt::gray; }
ArmoredBehemoth::ArmoredBehemoth(QPointF startPos, int pathIndex, int health, qreal speed) : Enemy(startPos, health, speed, 22, 75, "Armored Behemoth", pathIndex) {}
QColor ArmoredBehemoth::getBodyColor() const { return Qt::darkYellow; }
void ArmoredBehemoth::takeDamage(int damage) { Enemy::takeDamage(damage * 0.6); }
