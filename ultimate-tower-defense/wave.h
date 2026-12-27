#ifndef WAVE_H
#define WAVE_H

#include "enemy.h"
#include <QObject>
#include <QList>
#include <QTimer>

struct WaveComposition {
    Enemy::EnemyType type;
    int count;
};

class WaveManager : public QObject {
    Q_OBJECT

public:
    explicit WaveManager(QObject *parent = nullptr);

    void prepareNextWave();
    void startSpawning();

    void setPaths(const QList<QList<QPoint>>* paths);
    bool isSpawning() const { return m_isSpawning; }
    int getCurrentWaveNumber() const { return m_currentWave; }
    int getTotalWaves() const;
    void stopSpawning() { m_spawnTimer->stop(); }

signals:
    void newEnemySpawned(Enemy* enemy);

private:
    void loadWaves();
    void spawnEnemy();

    QList<QList<WaveComposition>> m_waves;
    int m_currentWave;
    bool m_isSpawning;
    int m_enemiesToSpawn;
    int m_spawnedCount;
    int m_currentSpawnIndex;

    const QList<QList<QPoint>>* m_paths = nullptr;
    QTimer *m_spawnTimer;
};

#endif // WAVE_H
