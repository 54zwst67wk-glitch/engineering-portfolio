#include "gamestate.h"
#include <QDataStream>

GameState::GameState(QObject *parent) : QObject(parent) {
    reset();
}

GameState::~GameState() {
    clearAll();
}

void GameState::reset() {
    clearAll();
    m_playerHealth = 20;
    m_gold = 1000; // Updated starting gold
}

void GameState::clearAll() {
    qDeleteAll(m_defenses);
    m_defenses.clear();
    qDeleteAll(m_enemies);
    m_enemies.clear();
    qDeleteAll(m_projectiles);
    m_projectiles.clear();
    qDeleteAll(m_explosions);
    m_explosions.clear();
}

void GameState::update(const GameMap& map) {
    if (m_playerHealth <= 0) {
        emit gameOver();
        return;
    }

    // Update game objects
    for (Enemy *enemy : m_enemies) {
        enemy->move(map.getPaths());
        enemy->updateEffects();
    }
    for (Defense *defense : m_defenses) {
        defense->attack(m_enemies, m_projectiles);
    }
    for (Projectile *p : m_projectiles) {
        p->move();
    }
    handleCollisions();

    // Update and remove finished explosion effects
    QMutableListIterator<ExplosionEffect*> explosionIter(m_explosions);
    while (explosionIter.hasNext()) {
        if (explosionIter.next()->timer.hasExpired(explosionIter.value()->duration)) {
            delete explosionIter.value();
            explosionIter.remove();
        }
    }

    // Check for enemies reaching the end
    QMutableListIterator<Enemy*> enemyIter(m_enemies);
    while (enemyIter.hasNext()) {
        Enemy* enemy = enemyIter.next();
        for (const auto& path : map.getPaths()) {
            if (!path.isEmpty() && QLineF(enemy->getPosition(), path.last()).length() < 10.0) {
                m_playerHealth--;
                emit enemyReachedEnd();
                delete enemy;
                enemyIter.remove();
                break;
            }
        }
    }
    emit stateChanged();
}

void GameState::handleCollisions() {
    QMutableListIterator<Projectile*> projIter(m_projectiles);
    while (projIter.hasNext()) {
        Projectile* p = projIter.next();
        if (p->hasHitTarget()) {
            Enemy* target = p->getTarget();
            if (target && target->isAlive()) {
                if (p->getType() == Projectile::Bomb) {
                    // Create visual explosion effect
                    ExplosionEffect* explosion = new ExplosionEffect{p->getPosition(), (qreal)BombTower::getBombSplashRange(), QElapsedTimer(), 400};
                    explosion->timer.start();
                    m_explosions.append(explosion);

                    // Deal splash damage
                    for (Enemy* enemy : m_enemies) {
                        if (QLineF(p->getPosition(), enemy->getPosition()).length() < BombTower::getBombSplashRange()) {
                            enemy->takeDamage(p->getDamage());
                        }
                    }
                } else if (p->getType() == Projectile::Frostbolt) {
                    target->applySlow(2000, 0.4);
                    target->takeDamage(p->getDamage());
                } else {
                    target->takeDamage(p->getDamage());
                }
            }
            delete p;
            projIter.remove();
        }
    }

    QMutableListIterator<Enemy*> enemyIter(m_enemies);
    while (enemyIter.hasNext()) {
        Enemy* enemy = enemyIter.next();
        if (!enemy->isAlive()) {
            m_gold += enemy->getGoldValue();
            emit enemyKilled();
            delete enemy;
            enemyIter.remove();
        }
    }
}

void GameState::addDefense(int towerType, const QPoint& pos) {
    for (Defense* d : m_defenses) {
        if (d->getPosition() == pos) return;
    }

    Defense* newTower = nullptr;
    switch(towerType) {
        case 1: newTower = new BasicTower(pos); break;
        case 2: newTower = new FireTower(pos); break;
        case 3: newTower = new FrostTower(pos); break;
        case 4: newTower = new SplashTower(pos); break;
        case 5: newTower = new BombTower(pos); break; // Add Bomb Tower
        default: return;
    }

    if (m_gold >= newTower->getCost()) {
        m_gold -= newTower->getCost();
        m_defenses.append(newTower);
        emit stateChanged();
    } else {
        delete newTower;
    }
}

void GameState::upgradeDefense(const QPoint& pos) {
    for (Defense* d : m_defenses) {
        if (d->getPosition() == pos && !d->isFullyUpgraded()) {
            int cost = d->getUpgradeCost();
            if (m_gold >= cost) {
                m_gold -= cost;
                d->upgrade();
                emit stateChanged();
            }
            break;
        }
    }
}

void GameState::addEnemy(Enemy* enemy) {
    if (enemy) m_enemies.append(enemy);
}

void GameState::addGold(int amount) {
    m_gold += amount;
    emit stateChanged();
}


void GameState::setInitialState(int health, int gold) {
    m_playerHealth = health;
    m_gold = gold;
    emit stateChanged();
}

void GameState::createTower(int type, int level, const QPoint& pos) {
    Defense* newTower = nullptr;
    switch(type) {
        case 1: newTower = new BasicTower(pos); break;
        case 2: newTower = new FireTower(pos); break;
        case 3: newTower = new FrostTower(pos); break;
        case 4: newTower = new SplashTower(pos); break;
        case 5: newTower = new BombTower(pos); break;
    }
    if(newTower) {
        while(newTower->getLevel() < level && !newTower->isFullyUpgraded()) {
            newTower->upgrade();
        }
        m_defenses.append(newTower);
    }
}

void GameState::setStateFromPacket(const QByteArray& data) {
    clearAll();
    QDataStream stream(data);
    stream.setVersion(QDataStream::Qt_5_12);
    stream >> m_playerHealth >> m_gold;

    int towerCount;
    stream >> towerCount;
    for (int i=0; i < towerCount; ++i) {
        int type, level;
        QPoint pos;
        stream >> type >> pos >> level;
        createTower(type, level, pos);
    }

    int enemyCount;
    stream >> enemyCount;
    for (int i = 0; i < enemyCount; ++i) {
        quint8 type_u8;
        QPointF pos;
        int health, maxHealth;
        bool isSlowed;
        stream >> type_u8 >> pos >> health >> maxHealth >> isSlowed;
        Enemy* enemy = nullptr;
        switch(static_cast<Enemy::EnemyType>(type_u8)) {
            case Enemy::GiantTroll:      enemy = new GiantTroll(pos); break;
            case Enemy::TinyImp:         enemy = new TinyImp(pos); break;
            case Enemy::SluggishOoze:    enemy = new SluggishOoze(pos); break;
            case Enemy::SwiftWraith:     enemy = new SwiftWraith(pos); break;
            case Enemy::ArmoredBehemoth: enemy = new ArmoredBehemoth(pos); break;
        }
        if (enemy) {
            enemy->setHealth(health);
            enemy->setMaxHealth(maxHealth);
            enemy->setSlowed(isSlowed);
            m_enemies.append(enemy);
        }
    }
}

QByteArray GameState::createFullStatePacket() const {
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_5_12);
    stream << m_playerHealth << m_gold;

    stream << m_defenses.size();
    for (const Defense* d : m_defenses) {
        int type = 0;
        if(dynamic_cast<const BasicTower*>(d)) type = 1;
        else if(dynamic_cast<const FireTower*>(d)) type = 2;
        else if(dynamic_cast<const FrostTower*>(d)) type = 3;
        else if(dynamic_cast<const SplashTower*>(d)) type = 4;
        else if(dynamic_cast<const BombTower*>(d)) type = 5;
        stream << type << d->getPosition() << d->getLevel();
    }

    stream << m_enemies.size();
    for (const Enemy* e : m_enemies) {
        quint8 type_u8 = 0;
        if (dynamic_cast<const GiantTroll*>(e))         type_u8 = 0;
        else if (dynamic_cast<const TinyImp*>(e))        type_u8 = 1;
        else if (dynamic_cast<const SluggishOoze*>(e))   type_u8 = 2;
        else if (dynamic_cast<const SwiftWraith*>(e))    type_u8 = 3;
        else if (dynamic_cast<const ArmoredBehemoth*>(e))type_u8 = 4;
        stream << type_u8 << e->getPosition() << e->getHealth() << e->getMaxHealth() << e->isSlowed();
    }
    return data;
}

void GameState::buyHealth() {
    int cost = 150 + (m_playerHealth * 10);
    if (m_gold >= cost) {
        m_gold -= cost;
        m_playerHealth++;
        emit stateChanged();
    }
}
