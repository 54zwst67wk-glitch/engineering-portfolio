#ifndef ENEMY_H
#define ENEMY_H

#include <QPointF>
#include <QPainter>
#include <QElapsedTimer>
#include <QtMath>
#include <QColor>

class Enemy {
public:
    enum EnemyType {
        GiantTroll, TinyImp, SluggishOoze, SwiftWraith, ArmoredBehemoth
    };

    Enemy(QPointF startPos, int health, qreal speed, int size, int goldValue, const QString &name, int pathIndex);
    virtual ~Enemy() = default;

    virtual void move(const QList<QList<QPoint>> &paths);
    virtual void takeDamage(int damage);
    void applySlow(int duration, qreal factor);
    void updateEffects();
    void render(QPainter &painter) const;

    // --- GETTERS ---
    bool isAlive() const { return m_health > 0; }
    QPointF getPosition() const { return m_position; }
    int getGoldValue() const { return m_goldValue; }
    int getHealth() const { return m_health; }
    int getMaxHealth() const { return m_maxHealth; }
    bool isSlowed() const { return m_isSlowed; }

    // --- SETTERS for network replication ---
    void setPosition(const QPointF& pos) { m_position = pos; }
    void setHealth(int health) { m_health = health; }
    void setMaxHealth(int maxHealth) { m_maxHealth = maxHealth; }
    void setSlowed(bool slowed) { m_isSlowed = slowed; }

    virtual QColor getBodyColor() const = 0;

protected:
    void renderHealthBar(QPainter &painter) const;

    QPointF m_position;
    int m_maxHealth;
    int m_health;
    qreal m_baseSpeed;
    qreal m_currentSpeed;
    int m_size;
    int m_goldValue;
    QString m_name;
    int m_pathIndex;
    int m_currentWaypoint;

    QElapsedTimer m_slowTimer;
    int m_slowDuration;
    bool m_isSlowed;
};

class GiantTroll : public Enemy {
public:
    GiantTroll(QPointF startPos, int pathIndex, int health, qreal speed);
    GiantTroll(QPointF pos) : Enemy(pos, 100, 1.0, 18, 25, "Giant Troll", -1) {} // For client replication
    QColor getBodyColor() const override;
};

class TinyImp : public Enemy {
public:
    TinyImp(QPointF startPos, int pathIndex, int health, qreal speed);
    TinyImp(QPointF pos) : Enemy(pos, 30, 2.5, 8, 5, "Tiny Imp", -1) {} // For client replication
    QColor getBodyColor() const override;
};

class SluggishOoze : public Enemy {
public:
    SluggishOoze(QPointF startPos, int pathIndex, int health, qreal speed);
    SluggishOoze(QPointF pos) : Enemy(pos, 180, 0.7, 20, 10, "Sluggish Ooze", -1) {} // For client replication
    QColor getBodyColor() const override;
};

class SwiftWraith : public Enemy {
public:
    SwiftWraith(QPointF startPos, int pathIndex, int health, qreal speed);
    SwiftWraith(QPointF pos) : Enemy(pos, 60, 3.5, 10, 20, "Swift Wraith", -1) {} // For client replication
    QColor getBodyColor() const override;
};

class ArmoredBehemoth : public Enemy {
public:
    ArmoredBehemoth(QPointF startPos, int pathIndex, int health, qreal speed);
    ArmoredBehemoth(QPointF pos) : Enemy(pos, 300, 1.2, 22, 75, "Armored Behemoth", -1) {} // For client replication
    void takeDamage(int damage) override;
    QColor getBodyColor() const override;
};

#endif // ENEMY_H
