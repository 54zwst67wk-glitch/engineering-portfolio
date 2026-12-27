#include "Defense.h"
#include <QtMath>
#include <QRadialGradient>

Defense::Defense(QPoint pos, int range, int damage, int fireRate, int cost)
    : m_position(pos), m_range(range), m_damage(damage), m_fireRate(fireRate),
      m_cost(cost), m_level(1), m_maxLevel(3)
{
    m_fireRateTimer.start();
}

int Defense::getUpgradeCost() const {
    if (isFullyUpgraded()) return -1;
    return m_cost * (m_level + 1) * 0.75;
}

void Defense::upgrade() {
    if (isFullyUpgraded()) return;
    m_level++;
    m_range *= 1.1;
    m_damage *= 1.5;
    m_fireRate *= 0.9;
}

void Defense::attackFirstEnemyInRange(QList<Enemy*> &enemies, QList<Projectile*>& projectiles, Projectile::ProjectileType projType, qreal projSpeed) {
    if (m_fireRateTimer.elapsed() < m_fireRate) return;
    Enemy* target = nullptr;
    for (Enemy *enemy : enemies) {
        if (QLineF(m_position, enemy->getPosition()).length() <= m_range) {
            target = enemy;
            break;
        }
    }
    if (target) {
        projectiles.append(new Projectile(m_position, target, m_damage, projSpeed, projType));
        m_fireRateTimer.restart();
    }
}

BasicTower::BasicTower(QPoint pos) : Defense(pos, 150, 10, 1000, 100) { m_name = "Basic Tower"; }
void BasicTower::attack(QList<Enemy*> &enemies, QList<Projectile*>& projectiles) { attackFirstEnemyInRange(enemies, projectiles, Projectile::Bullet, 10); }
void BasicTower::render(QPainter &painter, bool showRange) const {
    if (showRange) {
        painter.setPen(QColor(255, 255, 255, 100));
        painter.setBrush(QColor(255, 255, 255, 50));
        painter.drawEllipse(m_position, m_range, m_range);
    }
    painter.setPen(Qt::black);
    painter.setBrush(Qt::gray);
    painter.drawRect(m_position.x() - 15, m_position.y() - 15, 30, 30);
    painter.setBrush(Qt::cyan);
    painter.drawRect(m_position.x() - 5, m_position.y() - 25, 10, 25);
    painter.setBrush(Qt::yellow);
    for (int i = 0; i < m_level; ++i) { painter.drawEllipse(m_position.x() - 15 + i*10, m_position.y() + 10, 5, 5); }
}

FireTower::FireTower(QPoint pos) : Defense(pos, 120, 15, 1200, 150) { m_name = "Fire Tower"; }
void FireTower::attack(QList<Enemy*>& enemies, QList<Projectile*>& projectiles) { attackFirstEnemyInRange(enemies, projectiles, Projectile::Fireball, 8); }
void FireTower::render(QPainter &painter, bool showRange) const {
    if (showRange) {
        painter.setPen(QColor(255, 255, 255, 100));
        painter.setBrush(QColor(255, 255, 255, 50));
        painter.drawEllipse(m_position, m_range, m_range);
    }
    painter.setPen(Qt::black);
    painter.setBrush(Qt::darkRed);
    painter.drawRect(m_position.x() - 15, m_position.y() - 15, 30, 30);
    painter.setBrush(QColor("orange"));
    painter.drawEllipse(m_position, 10, 10);
    painter.setBrush(Qt::yellow);
    for (int i = 0; i < m_level; ++i) { painter.drawEllipse(m_position.x() - 15 + i*10, m_position.y() + 10, 5, 5); }
}

FrostTower::FrostTower(QPoint pos) : Defense(pos, 180, 5, 1500, 120) { m_name = "Frost Tower"; }
void FrostTower::attack(QList<Enemy*>& enemies, QList<Projectile*>& projectiles) { attackFirstEnemyInRange(enemies, projectiles, Projectile::Frostbolt, 9); }
void FrostTower::render(QPainter &painter, bool showRange) const {
    if (showRange) {
        painter.setPen(QColor(255, 255, 255, 100));
        painter.setBrush(QColor(255, 255, 255, 50));
        painter.drawEllipse(m_position, m_range, m_range);
    }
    painter.setPen(Qt::black);
    painter.setBrush(QColor(70, 130, 180));
    painter.drawRect(m_position.x() - 15, m_position.y() - 15, 30, 30);
    painter.setBrush(Qt::white);
    QPolygonF star;
    for (int i = 0; i < 5; ++i) { star << m_position + QPointF(12 * cos(0.8 * i * M_PI), 12 * sin(0.8 * i * M_PI)); }
    painter.drawPolygon(star);
    painter.setBrush(Qt::yellow);
    for (int i = 0; i < m_level; ++i) { painter.drawEllipse(m_position.x() - 15 + i*10, m_position.y() + 10, 5, 5); }
}

SplashTower::SplashTower(QPoint pos) : Defense(pos, 130, 20, 2500, 250) { m_name = "Splash Tower"; }
void SplashTower::attack(QList<Enemy*>& enemies, QList<Projectile*>& projectiles) { attackFirstEnemyInRange(enemies, projectiles, Projectile::Bomb, 5); }
void SplashTower::render(QPainter &painter, bool showRange) const {
    if (showRange) {
        painter.setPen(QColor(255, 255, 255, 100));
        painter.setBrush(QColor(255, 255, 255, 50));
        painter.drawEllipse(m_position, m_range, m_range);
    }
    painter.setPen(Qt::black);
    painter.setBrush(Qt::darkGreen);
    painter.drawRect(m_position.x() - 15, m_position.y() - 15, 30, 30);
    painter.setBrush(Qt::black);
    painter.drawEllipse(m_position, 12, 12);
    painter.setBrush(Qt::yellow);
    for (int i = 0; i < m_level; ++i) { painter.drawEllipse(m_position.x() - 15 + i*10, m_position.y() + 10, 5, 5); }
}

// NEW BOMB TOWER IMPLEMENTATION
BombTower::BombTower(QPoint pos) : Defense(pos, 200, 40, 3000, 300) { m_name = "Bomb Tower"; }
void BombTower::attack(QList<Enemy*>& enemies, QList<Projectile*>& projectiles) { attackFirstEnemyInRange(enemies, projectiles, Projectile::Bomb, 4); }
void BombTower::render(QPainter &painter, bool showRange) const {
    if (showRange) {
        painter.setPen(QColor(255, 255, 255, 100));
        painter.setBrush(QColor(255, 165, 0, 40));
        painter.drawEllipse(m_position, m_range, m_range);
    }
    painter.setPen(Qt::black);
    painter.setBrush(QColor(70, 70, 70)); // Dark grey base
    painter.drawRect(m_position.x() - 20, m_position.y() - 10, 40, 20);
    painter.setBrush(QColor(139, 69, 19)); // Brown
    painter.drawRect(m_position.x() - 5, m_position.y() - 30, 10, 20); // catapult arm
    painter.setBrush(Qt::black);
    painter.drawEllipse(m_position + QPoint(0, -30), 8, 8); // Bomb in catapult
    painter.setBrush(Qt::yellow);
    for (int i = 0; i < m_level; ++i) { painter.drawEllipse(m_position.x() - 18 + i*18, m_position.y() + 5, 8, 8); }
}
