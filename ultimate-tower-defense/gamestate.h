#ifndef GAMESTATE_H
#define GAMESTATE_H

#include <QObject>
#include <QList>
#include <QPoint>
#include <QElapsedTimer>
#include "Defense.h"
#include "enemy.h"
#include "projectile.h"
#include "gamemap.h"

// Struct for visual explosion effects
struct ExplosionEffect {
    QPointF position;
    qreal maxRadius;
    QElapsedTimer timer;
    int duration;
};

class GameState : public QObject {
    Q_OBJECT

public:
    explicit GameState(QObject *parent = nullptr);
    ~GameState();

    void update(const GameMap& map);
    void reset();

    // Getters
    const QList<Defense*>& getDefenses() const { return m_defenses; }
    const QList<Enemy*>& getEnemies() const { return m_enemies; }
    const QList<Projectile*>& getProjectiles() const { return m_projectiles; }
    const QList<ExplosionEffect*>& getExplosions() const { return m_explosions; }
    int getPlayerHealth() const { return m_playerHealth; }
    int getGold() const { return m_gold; }

signals:
    void stateChanged();
    void enemyKilled();
    void enemyReachedEnd();
    void gameOver();
    void waveCompleted(int goldBonus);

public slots:
    void addDefense(int towerType, const QPoint& pos);
    void upgradeDefense(const QPoint& pos);
    void addEnemy(Enemy* enemy);
    void setInitialState(int health, int gold);
    void setStateFromPacket(const QByteArray& data);
    QByteArray createFullStatePacket() const;
    void buyHealth();
    void addGold(int amount);

private:
    void handleCollisions();
    void clearAll();
    void createTower(int type, int level, const QPoint& pos);

    QList<Defense*> m_defenses;
    QList<Enemy*> m_enemies;
    QList<Projectile*> m_projectiles;
    QList<ExplosionEffect*> m_explosions;

    int m_playerHealth;
    int m_gold;
};

#endif // GAMESTATE_H
