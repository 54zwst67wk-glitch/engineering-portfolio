#include "wave.h"
#include <QDebug>

WaveManager::WaveManager(QObject *parent)
    : QObject(parent), m_currentWave(0), m_isSpawning(false), m_enemiesToSpawn(0), m_spawnedCount(0), m_currentSpawnIndex(0) {
    loadWaves();
    m_spawnTimer = new QTimer(this);
    connect(m_spawnTimer, &QTimer::timeout, this, &WaveManager::spawnEnemy);
}

void WaveManager::loadWaves() {
    // Wave 1: Simple introduction
    m_waves.append(QList<WaveComposition>{ {Enemy::TinyImp, 10} });
    // Wave 2: Introduce a tougher enemy
    m_waves.append(QList<WaveComposition>{ {Enemy::TinyImp, 8}, {Enemy::GiantTroll, 4} });
    // Wave 3: Introduce speed
    m_waves.append(QList<WaveComposition>{ {Enemy::SwiftWraith, 12} });
    // Wave 4: A mix of slow but tough and fast but weak
    m_waves.append(QList<WaveComposition>{ {Enemy::SluggishOoze, 10}, {Enemy::SwiftWraith, 10} });
    // Wave 5: First armored challenge
    m_waves.append(QList<WaveComposition>{ {Enemy::ArmoredBehemoth, 5}, {Enemy::GiantTroll, 8} });
    // Wave 6: Fast and numerous
    m_waves.append(QList<WaveComposition>{ {Enemy::TinyImp, 30}, {Enemy::SwiftWraith, 5} });
    // Wave 7: Tanky wave
    m_waves.append(QList<WaveComposition>{ {Enemy::SluggishOoze, 15}, {Enemy::ArmoredBehemoth, 5} });
    // Wave 8: Mixed chaos
    m_waves.append(QList<WaveComposition>{ {Enemy::GiantTroll, 10}, {Enemy::SwiftWraith, 10}, {Enemy::TinyImp, 15} });
    // Wave 9: The armor wall
    m_waves.append(QList<WaveComposition>{ {Enemy::ArmoredBehemoth, 12}, {Enemy::GiantTroll, 10} });
    // Wave 10: Final Boss Wave
    m_waves.append(QList<WaveComposition>{ {Enemy::ArmoredBehemoth, 10}, {Enemy::SluggishOoze, 10}, {Enemy::SwiftWraith, 20} });
}

int WaveManager::getTotalWaves() const {
    return m_waves.size();
}

void WaveManager::prepareNextWave() {
    if (m_currentWave >= m_waves.size()) return;
    m_currentWave++;
    m_isSpawning = true;
    m_enemiesToSpawn = 0;
    for(const auto& comp : m_waves[m_currentWave - 1]) { m_enemiesToSpawn += comp.count; }
    m_spawnedCount = 0;
    m_currentSpawnIndex = 0;
}

void WaveManager::startSpawning() {
    if (!m_isSpawning) return;
    m_spawnTimer->start(800);
}

void WaveManager::spawnEnemy() {
    if (!m_paths || m_paths->isEmpty() || m_spawnedCount >= m_enemiesToSpawn) {
        m_spawnTimer->stop();
        m_isSpawning = false;
        return;
    }
    const auto& waveComp = m_waves[m_currentWave - 1];
    int totalSpawnedBeforeThisType = 0;
    for(int i = 0; i < m_currentSpawnIndex; ++i) { totalSpawnedBeforeThisType += waveComp[i].count; }
    if (m_spawnedCount - totalSpawnedBeforeThisType >= waveComp[m_currentSpawnIndex].count) { m_currentSpawnIndex++; }
    if (m_currentSpawnIndex >= waveComp.size()) return;

    int pathIndex = m_spawnedCount % m_paths->size();
    const QList<QPoint>& path = m_paths->at(pathIndex);
    if (path.isEmpty()) return;

    Enemy::EnemyType type = waveComp[m_currentSpawnIndex].type;
    Enemy* enemy = nullptr;
    qreal healthMultiplier = 1.0 + ((m_currentWave - 1) * 0.15);
    qreal speedMultiplier = 1.0 + ((m_currentWave - 1) * 0.05);

    switch(type) {
        case Enemy::GiantTroll: enemy = new class GiantTroll(path.first(), pathIndex, 100 * healthMultiplier, 1.0 * speedMultiplier); break;
        case Enemy::TinyImp: enemy = new class TinyImp(path.first(), pathIndex, 30 * healthMultiplier, 2.5 * speedMultiplier); break;
        case Enemy::SluggishOoze: enemy = new class SluggishOoze(path.first(), pathIndex, 180 * healthMultiplier, 0.7 * speedMultiplier); break;
        case Enemy::SwiftWraith: enemy = new class SwiftWraith(path.first(), pathIndex, 60 * healthMultiplier, 3.5 * speedMultiplier); break;
        case Enemy::ArmoredBehemoth: enemy = new class ArmoredBehemoth(path.first(), pathIndex, 300 * healthMultiplier, 1.2 * speedMultiplier); break;
    }

    if (enemy) {
        emit newEnemySpawned(enemy);
        m_spawnedCount++;
    }
}

void WaveManager::setPaths(const QList<QList<QPoint>>* paths) { m_paths = paths; }
