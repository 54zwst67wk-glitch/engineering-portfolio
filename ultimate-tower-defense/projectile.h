#ifndef PROJECTILE_H
#define PROJECTILE_H

#include <QPointF>
#include <QPainter>
#include "enemy.h"

class Projectile {
public:
    enum ProjectileType {
        Bullet,
        Fireball,
        Frostbolt,
        Bomb
    };

    Projectile(QPointF startPos, Enemy* target, int damage, qreal speed, ProjectileType type);

    void move();
    void render(QPainter& painter) const;
    bool hasHitTarget() const;

    QPointF getPosition() const { return m_position; }
    int getDamage() const { return m_damage; }
    Enemy* getTarget() const { return m_target; }
    ProjectileType getType() const { return m_type; }

private:
    QPointF m_position;
    Enemy* m_target;
    int m_damage;
    qreal m_speed;
    ProjectileType m_type;
};

#endif // PROJECTILE_H
