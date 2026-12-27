#ifndef DEFENSE_H
#define DEFENSE_H

#include <QPainter>
#include <QPoint>
#include <QElapsedTimer>
#include "enemy.h"
#include "projectile.h"

class Defense {
public:
    Defense(QPoint pos, int range, int damage, int fireRate, int cost);
    virtual ~Defense() = default;

    virtual void render(QPainter &painter, bool showRange) const = 0;
    virtual void attack(QList<Enemy*> &enemies, QList<Projectile*>& projectiles) = 0;

    void upgrade();
    bool isFullyUpgraded() const { return m_level >= m_maxLevel; }

    QPoint getPosition() const { return m_position; }
    int getRange() const { return m_range; }
    int getCost() const { return m_cost; }
    int getUpgradeCost() const;
    int getDamage() const { return m_damage; }
    int getLevel() const { return m_level; }
    QString getName() const { return m_name; }

protected:
    void attackFirstEnemyInRange(QList<Enemy*> &enemies, QList<Projectile*>& projectiles, Projectile::ProjectileType projType, qreal projSpeed);

    QString m_name;
    QPoint m_position;
    int m_range;
    int m_damage;
    int m_fireRate;
    int m_cost;
    int m_level;
    int m_maxLevel;

    QElapsedTimer m_fireRateTimer;
};

class BasicTower : public Defense {
public:
    BasicTower(QPoint pos);
    void render(QPainter &painter, bool showRange) const override;
    void attack(QList<Enemy*> &enemies, QList<Projectile*>& projectiles) override;
};

class FireTower : public Defense {
public:
    FireTower(QPoint pos);
    void render(QPainter &painter, bool showRange) const override;
    void attack(QList<Enemy*> &enemies, QList<Projectile*>& projectiles) override;
};

class FrostTower : public Defense {
public:
    FrostTower(QPoint pos);
    void render(QPainter &painter, bool showRange) const override;
    void attack(QList<Enemy*> &enemies, QList<Projectile*>& projectiles) override;
};

class SplashTower : public Defense {
public:
    SplashTower(QPoint pos);
    void render(QPainter &painter, bool showRange) const override;
    void attack(QList<Enemy*> &enemies, QList<Projectile*>& projectiles) override;
    static int getSplashRange() { return 60; }
};

// NEW BOMB TOWER
class BombTower : public Defense {
public:
    BombTower(QPoint pos);
    void render(QPainter &painter, bool showRange) const override;
    void attack(QList<Enemy*> &enemies, QList<Projectile*>& projectiles) override;
    static int getBombSplashRange() { return 80; }
};

#endif // DEFENSE_H
