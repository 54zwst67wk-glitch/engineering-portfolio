#include "gameview.h"
#include "Defense.h"
#include <QPainter>
#include <QMouseEvent>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QDataStream>
#include <QHostAddress>
#include <QGraphicsBlurEffect>

GameView::GameView(QWidget *parent)
    : QWidget(parent), m_isPaused(false), m_gamePhase(MainMenu), m_towerTypeToPlace(0), m_selectedTower(nullptr)
{
    setMouseTracking(true);

    m_gameState = new GameState(this);
    m_networkManager = new NetworkManager(this);
    m_waveManager = nullptr;
    m_gameTimer = new QTimer(this);
    m_countdownTimer = new QTimer(this);
    m_passiveIncome = 50;

    setupUI();
    setupSounds();

    connect(m_gameTimer, &QTimer::timeout, this, &GameView::updateGame);
    connect(m_countdownTimer, &QTimer::timeout, this, &GameView::updateCountdown);
    connect(m_networkManager, &NetworkManager::dataReceived, this, &GameView::processNetworkData);
    connect(m_networkManager, &NetworkManager::newClientConnected, this, &GameView::handleNewClientConnection);
    connect(m_networkManager, &NetworkManager::gameDisconnected, this, &GameView::onGameDisconnected);
    connect(m_gameState, &GameState::gameOver, this, &GameView::onGameOver);
    connect(m_gameState, &GameState::enemyKilled, m_hitSound, static_cast<void (QSoundEffect::*)()>(&QSoundEffect::play));
    connect(m_gameState, &GameState::enemyReachedEnd, m_lifeLostSound, static_cast<void (QSoundEffect::*)()>(&QSoundEffect::play));
    connect(m_gameState, &GameState::waveCompleted, m_gameState, &GameState::addGold);
}

GameView::~GameView() {
    cleanupGame();
}

void GameView::startGame(int mapId, NetworkManager::Role role, const QString& hostName, const QHostAddress& addr) {
    cleanupGame();
    m_map.loadMap(mapId);
    m_gameState->reset();
    m_isPaused = false;
    m_pauseButton->setText("Pause");

    if (role == NetworkManager::Host) {
        m_networkManager->startHosting(hostName);
    } else if (role == NetworkManager::Client) {
        m_networkManager->joinGame(addr);
    }

    if (role != NetworkManager::Client) {
        m_waveManager = new WaveManager(this);
        m_waveManager->setPaths(&m_map.getPaths());
        connect(m_waveManager, &WaveManager::newEnemySpawned, m_gameState, &GameState::addEnemy);
        m_startWaveButton->show();
    } else {
        m_startWaveButton->hide();
    }

    m_gamePhase = BETWEEN_WAVES;
    m_towerBuildPanel->show();
    m_pauseButton->show();
    m_exitToMenuButton->hide();
    m_gameTimer->start(16);
    if (m_backgroundMusic->state() != QMediaPlayer::PlayingState) {
        m_backgroundMusic->play();
    }
}

void GameView::cleanupGame() {
    m_gameTimer->stop();
    m_countdownTimer->stop();
    if (m_backgroundMusic && m_backgroundMusic->state() == QMediaPlayer::PlayingState) {
        m_backgroundMusic->stop();
    }
    if (m_waveManager) {
        m_waveManager->deleteLater();
        m_waveManager = nullptr;
    }
    m_networkManager->disconnect();
    m_gameState->reset();
    m_selectedTower = nullptr;
    m_towerTypeToPlace = 0;
    m_pauseButton->hide();
    m_exitToMenuButton->hide();
}

void GameView::updateGame() {
    if (m_isPaused) return;

    if (m_networkManager->getRole() != NetworkManager::Client && m_gamePhase == WAVE_ACTIVE) {
        m_gameState->update(m_map);
    }
    if (m_networkManager->getRole() != NetworkManager::Client && m_gamePhase == WAVE_ACTIVE) {
        if (m_waveManager && !m_waveManager->isSpawning() && m_gameState->getEnemies().isEmpty()) {
            handleWaveFinished();
        }
    }
    updateUI();
    update();
}

void GameView::processNetworkData(const QByteArray& data) {
    QDataStream stream(data);
    stream.setVersion(QDataStream::Qt_5_12);
    quint8 eventType;
    stream >> eventType;

    if (m_networkManager->getRole() != NetworkManager::Client) {
        switch (static_cast<GameEventType>(eventType)) {
            case PlaceTower: { int towerType; QPoint pos; stream >> towerType >> pos; m_gameState->addDefense(towerType, pos); break; }
            case UpgradeTower: { QPoint pos; stream >> pos; m_gameState->upgradeDefense(pos); break; }
            case BuyHealth: { m_gameState->buyHealth(); break; }
            case StartWave: {
                if (m_networkManager->getRole() == NetworkManager::Host) {
                    QByteArray waveData;
                    QDataStream waveStream(&waveData, QIODevice::WriteOnly);
                    waveStream.setVersion(QDataStream::Qt_5_12);
                    waveStream << static_cast<quint8>(StartWave);
                    sendData(waveData);
                }
                startLocalWaveCountdown();
                break;
            }
            default: break;
        }
        if (m_networkManager->getRole() == NetworkManager::Host) { sendFullStateToClients(); }
    }
    else if (m_networkManager->getRole() == NetworkManager::Client) {
        switch (static_cast<GameEventType>(eventType)) {
            case FullState: { QByteArray stateData; stream >> stateData; m_gameState->setStateFromPacket(stateData); break; }
            case StartWave: { startLocalWaveCountdown(); break; }
            default: break;
        }
    }
}

void GameView::startLocalWaveCountdown() {
    if (m_gamePhase != BETWEEN_WAVES) return;
    m_gamePhase = WAVE_COUNTDOWN;
    m_countdownValue = 5;
    if(m_waveManager) m_waveManager->prepareNextWave();
    m_waveNotificationLabel->show();
    m_countdownTimer->start(1000);
    m_waveStartSound->play();
    m_startWaveButton->hide();
}

void GameView::handleNewClientConnection() { if (m_networkManager->getRole() == NetworkManager::Host) sendFullStateToClients(); }
void GameView::sendData(const QByteArray& data) { if (m_networkManager->getRole() == NetworkManager::Host) m_networkManager->sendData(data); }

void GameView::sendFullStateToClients() {
    if (m_networkManager->getRole() != NetworkManager::Host) return;
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_5_12);
    stream << static_cast<quint8>(FullState);
    stream << m_gameState->createFullStatePacket();
    sendData(data);
}

void GameView::paintEvent(QPaintEvent *) {
    QPainter painter(this);
    painter.fillRect(rect(), Qt::black);
    painter.translate(m_offsetX, m_offsetY);
    painter.setRenderHint(QPainter::Antialiasing);

    m_map.render(painter);
    for (Defense *d : m_gameState->getDefenses()) d->render(painter, d == m_selectedTower);
    for (Enemy *e : m_gameState->getEnemies()) e->render(painter);
    for (Projectile *p : m_gameState->getProjectiles()) p->render(painter);
    if (m_towerTypeToPlace != 0) drawTowerPlacementPreview(painter);
    drawExplosions(painter);

    if (m_isPaused && m_gamePhase != GameOver && m_gamePhase != Victory) {
        painter.fillRect(0, 0, GAME_WIDTH, GAME_HEIGHT, QColor(0, 0, 0, 100));
        painter.setPen(Qt::white);
        painter.setFont(QFont("Arial", 48, QFont::Bold));
        painter.drawText(0, 0, GAME_WIDTH, GAME_HEIGHT, Qt::AlignCenter, "PAUSED");
    }

    if (m_gamePhase == GameOver || m_gamePhase == Victory) {
        painter.fillRect(0, 0, GAME_WIDTH, GAME_HEIGHT, QColor(0, 0, 0, 180));
        painter.setPen(Qt::white);
        painter.setFont(QFont("Arial", 48, QFont::Bold));
        QString message = (m_gamePhase == GameOver) ? "GAME OVER" : "VICTORY!";
        painter.drawText(0, 0, GAME_WIDTH, GAME_HEIGHT, Qt::AlignCenter, message);
    }
}

void GameView::resizeEvent(QResizeEvent *event) {
    m_offsetX = (width() - GAME_WIDTH) / 2;
    m_offsetY = (height() - GAME_HEIGHT) / 2;
    m_hudLabel->setGeometry(10 + m_offsetX, 10 + m_offsetY, 400, 40);
    m_startWaveButton->setGeometry(GAME_WIDTH - 160 + m_offsetX, 10 + m_offsetY, 150, 40);
    m_pauseButton->setGeometry(GAME_WIDTH - 160 + m_offsetX, 60 + m_offsetY, 150, 40);
    m_waveNotificationLabel->setGeometry(0, height()/2 - 100, width(), 200);
    m_towerBuildPanel->setGeometry(10 + m_offsetX, GAME_HEIGHT - 80 + m_offsetY, 600, 70);
    m_towerInfoPanel->setGeometry(GAME_WIDTH - 210 + m_offsetX, GAME_HEIGHT - 120 + m_offsetY, 200, 110);
    // Position the new exit button in the center of the screen
    m_exitToMenuButton->setGeometry(width()/2 - 100, height()/2 + 50, 200, 50);
    QWidget::resizeEvent(event);
}

void GameView::mousePressEvent(QMouseEvent *event) {
    if(m_isPaused) return;
    QPoint gamePos = event->pos() - QPoint(m_offsetX, m_offsetY);
    if (gamePos.x() < 0 || gamePos.x() >= GAME_WIDTH || gamePos.y() < 0 || gamePos.y() >= GAME_HEIGHT) return;
    if (m_gamePhase == GameOver || m_gamePhase == Victory || m_gamePhase == WAVE_COUNTDOWN) return;

    if (event->button() == Qt::LeftButton) {
        if (m_towerTypeToPlace != 0) {
            QPoint gridPos = m_map.getGridPosition(gamePos) + QPoint(GameMap::getGridSize()/2, GameMap::getGridSize()/2);
            bool isOccupied = false;
            for (const auto& defense : m_gameState->getDefenses()) if (defense->getPosition() == gridPos) isOccupied = true;
            if (m_map.getTileType(gamePos) == GameMap::Buildable && !isOccupied) {
                QByteArray data; QDataStream stream(&data, QIODevice::WriteOnly);
                stream.setVersion(QDataStream::Qt_5_12);
                stream << static_cast<quint8>(PlaceTower) << m_towerTypeToPlace << gridPos;
                sendRequest(data);
            }
            m_towerTypeToPlace = 0;
        } else {
            selectTower(gamePos);
        }
    } else if (event->button() == Qt::RightButton) {
        m_towerTypeToPlace = 0;
        m_selectedTower = nullptr;
    }
}

void GameView::mouseMoveEvent(QMouseEvent *event) {
    m_mousePos = event->pos() - QPoint(m_offsetX, m_offsetY);
    if(m_towerTypeToPlace != 0) update();
}

void GameView::setupUI() {
    m_hudLabel = new QLabel(this);
    m_hudLabel->setStyleSheet("font-size: 18px; color: yellow; font-weight: bold; background: transparent;");
    QString mainButtonStyle = "QPushButton { background-color: #3a86ff; color: white; border: none; border-radius: 8px; font-size: 16px; font-weight: bold; padding: 10px; } QPushButton:hover { background-color: #0055d4; }";
    m_startWaveButton = new QPushButton("Start Wave", this);
    m_startWaveButton->setStyleSheet(mainButtonStyle);
    connect(m_startWaveButton, &QPushButton::clicked, this, &GameView::startNextWave);
    m_pauseButton = new QPushButton("Pause", this);
    m_pauseButton->setStyleSheet(mainButtonStyle);
    connect(m_pauseButton, &QPushButton::clicked, this, &GameView::togglePause);
    m_pauseButton->hide();

    // SETUP FOR THE NEW EXIT BUTTON
    m_exitToMenuButton = new QPushButton("Exit to Main Menu", this);
    m_exitToMenuButton->setStyleSheet("QPushButton { background-color: #d00000; color: white; border: none; border-radius: 8px; font-size: 16px; font-weight: bold; padding: 10px; } QPushButton:hover { background-color: #9d0208; }");
    connect(m_exitToMenuButton, &QPushButton::clicked, this, &GameView::gameEnded);
    m_exitToMenuButton->hide();


    m_waveNotificationLabel = new QLabel(this);
    m_waveNotificationLabel->setAlignment(Qt::AlignCenter);
    m_waveNotificationLabel->setStyleSheet("background-color: rgba(0, 0, 0, 150); color: #FFD700; font-size: 48px; font-weight: bold; border-radius: 15px;");
    m_waveNotificationLabel->hide();
    m_towerBuildPanel = new QWidget(this);
    m_towerBuildPanel->setStyleSheet("QWidget { background-color: rgba(0,0,0,120); border-radius: 10px; }");
    QHBoxLayout* buildLayout = new QHBoxLayout(m_towerBuildPanel);
    QString buttonStyle = "QPushButton { font-size: 10px; padding: 5px; background-color: #495057; color: white; border: 1px solid #6c757d; border-radius: 5px; } QPushButton:hover { background-color: #6c757d; border: 1px solid #adb5bd; }";
    auto addBuildButton = [&](const QString& text, int type) {
        QPushButton* btn = new QPushButton(text, this); btn->setStyleSheet(buttonStyle);
        connect(btn, &QPushButton::clicked, [this, type](){ m_towerTypeToPlace = type; m_selectedTower = nullptr; });
        buildLayout->addWidget(btn);
    };
    addBuildButton("Basic\n100G", 1); addBuildButton("Fire\n150G", 2); addBuildButton("Frost\n120G", 3); addBuildButton("Bomb\n300G", 5);
    buildLayout->addStretch();
    m_buyHealthButton = new QPushButton(this); m_buyHealthButton->setStyleSheet(buttonStyle);
    connect(m_buyHealthButton, &QPushButton::clicked, this, &GameView::buyHealth);
    buildLayout->addWidget(m_buyHealthButton);
    m_towerBuildPanel->hide();
    m_towerInfoPanel = new QWidget(this);
    m_towerInfoPanel->setStyleSheet("background-color: rgba(0,0,0,150); border: 1px solid white; border-radius: 5px;");
    QVBoxLayout* infoLayout = new QVBoxLayout(m_towerInfoPanel);
    m_infoPanelLabel = new QLabel("Tower Info", this);
    m_infoPanelLabel->setStyleSheet("color: white; border: none; background: transparent;");
    m_upgradeButton = new QPushButton("Upgrade", this);
    m_upgradeButton->setStyleSheet(mainButtonStyle);
    connect(m_upgradeButton, &QPushButton::clicked, this, &GameView::upgradeSelectedTower);
    infoLayout->addWidget(m_infoPanelLabel); infoLayout->addWidget(m_upgradeButton);
    m_towerInfoPanel->hide();
}

void GameView::setupSounds() {
    m_backgroundMusic = new QMediaPlayer(this); m_placeTowerSound = new QSoundEffect(this);
    m_upgradeTowerSound = new QSoundEffect(this); m_hitSound = new QSoundEffect(this);
    m_deathSound = new QSoundEffect(this); m_waveStartSound = new QSoundEffect(this);
    m_gameOverSound = new QSoundEffect(this); m_victorySound = new QSoundEffect(this);
    m_lifeLostSound = new QSoundEffect(this);
    m_backgroundMusic->setMedia(QUrl("qrc:/sounds/background_music.wav")); m_backgroundMusic->setVolume(25);
    connect(m_backgroundMusic, &QMediaPlayer::stateChanged, [this](QMediaPlayer::State state){ if (state == QMediaPlayer::StoppedState) m_backgroundMusic->play(); });
    m_placeTowerSound->setSource(QUrl("qrc:/sounds/towerplace.wav")); m_upgradeTowerSound->setSource(QUrl("qrc:/sounds/tower_upgrade.flac"));
    m_hitSound->setSource(QUrl("qrc:/sounds/projectilehit.wav")); m_deathSound->setSource(QUrl("qrc:/sounds/enemy_death.wav"));
    m_waveStartSound->setSource(QUrl("qrc:/sounds/wave_start.wav")); m_gameOverSound->setSource(QUrl("qrc:/sounds/game_over.wav"));
    m_victorySound->setSource(QUrl("qrc:/sounds/victory.wav")); m_lifeLostSound->setSource(QUrl("qrc:/sounds/lifelost.wav"));
}

void GameView::updateUI() {
    int nextWaveNum = (m_waveManager) ? m_waveManager->getCurrentWaveNumber() + 1 : 1;
    int totalWaves = (m_waveManager) ? m_waveManager->getTotalWaves() : 10;

    // UPDATE START WAVE BUTTON TEXT
    m_startWaveButton->setText(QString("Start Wave %1").arg(nextWaveNum));

    m_hudLabel->setText(QString("Health: %1 | Gold: %2G | Wave: %3 / %4").arg(m_gameState->getPlayerHealth()).arg(m_gameState->getGold()).arg(nextWaveNum - 1).arg(totalWaves));
    int healthCost = 150 + (m_gameState->getPlayerHealth() * 10);
    m_buyHealthButton->setText(QString("Buy Health\n%1G").arg(healthCost));
    m_buyHealthButton->setEnabled(m_gameState->getGold() >= healthCost && m_gamePhase == BETWEEN_WAVES);
    if (m_selectedTower) {
        m_towerInfoPanel->show();
        QString infoText = QString("<b>%1</b> (Lvl %2)<br>Dmg: %3<br>Range: %4").arg(m_selectedTower->getName()).arg(m_selectedTower->getLevel()).arg(m_selectedTower->getDamage()).arg(m_selectedTower->getRange());
        m_infoPanelLabel->setText(infoText);
        if (m_selectedTower->isFullyUpgraded()) { m_upgradeButton->setText("Max Level"); m_upgradeButton->setEnabled(false);
        } else { m_upgradeButton->setText(QString("Upgrade (%1G)").arg(m_selectedTower->getUpgradeCost())); m_upgradeButton->setEnabled(m_gameState->getGold() >= m_selectedTower->getUpgradeCost()); }
    } else { m_towerInfoPanel->hide(); }
}

void GameView::sendRequest(const QByteArray& data) {
    if (m_networkManager->getRole() == NetworkManager::Client) m_networkManager->sendData(data);
    else processNetworkData(data);
}

void GameView::startNextWave() {
    QByteArray data; QDataStream stream(&data, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_5_12); stream << static_cast<quint8>(StartWave); sendRequest(data);
}

void GameView::updateCountdown() {
    m_countdownValue--;
    int waveNum = m_waveManager ? (m_waveManager->getCurrentWaveNumber() == 0 ? 1 : m_waveManager->getCurrentWaveNumber() + 1) : 1;
    m_waveNotificationLabel->setText(QString("WAVE %1\nStarting in %2...").arg(waveNum).arg(m_countdownValue));
    if (m_countdownValue <= 0) {
        m_countdownTimer->stop(); m_waveNotificationLabel->hide();
        m_gamePhase = WAVE_ACTIVE; if (m_waveManager) m_waveManager->startSpawning();
    }
}

void GameView::handleWaveFinished() {
    m_gamePhase = BETWEEN_WAVES;
    int bonus = m_passiveIncome + (m_waveManager->getCurrentWaveNumber() * 10);
    emit m_gameState->waveCompleted(bonus);
    if (m_networkManager->getRole() != NetworkManager::Client) m_startWaveButton->show();
    if(m_networkManager->getRole() != NetworkManager::Client && m_waveManager){
        if (m_waveManager->getCurrentWaveNumber() >= m_waveManager->getTotalWaves()) handleAllWavesFinished();
    }
}

void GameView::handleAllWavesFinished() {
    m_gamePhase = Victory; m_backgroundMusic->stop(); m_victorySound->play();
    QTimer::singleShot(4000, this, &GameView::gameEnded);
}

void GameView::buyHealth() {
    QByteArray data; QDataStream stream(&data, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_5_12); stream << static_cast<quint8>(BuyHealth); sendRequest(data);
}

void GameView::upgradeSelectedTower() {
    if (!m_selectedTower) return;
    QByteArray data; QDataStream stream(&data, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_5_12); stream << static_cast<quint8>(UpgradeTower) << m_selectedTower->getPosition(); sendRequest(data);
}

void GameView::onGameOver() {
    m_gamePhase = GameOver; m_backgroundMusic->stop(); m_gameOverSound->play();
    m_gameTimer->stop(); QTimer::singleShot(4000, this, &GameView::gameEnded);
}

void GameView::onGameDisconnected() {
    if (m_networkManager->getRole() == NetworkManager::Client) {
        QMessageBox::information(this, "Disconnected", "Lost connection to the host.");
        emit gameEnded();
    }
}

void GameView::selectTower(const QPoint& pos) {
    m_selectedTower = nullptr; m_towerTypeToPlace = 0;
    for (Defense* d : m_gameState->getDefenses()) {
        if (QLineF(pos, d->getPosition()).length() < GameMap::getGridSize() / 2) {
            m_selectedTower = d; break;
        }
    }
}

void GameView::togglePause() {
    m_isPaused = !m_isPaused;
    if (m_isPaused) {
        m_pauseButton->setText("Resume");
        m_exitToMenuButton->show(); // Show exit button when paused
        if(m_backgroundMusic) m_backgroundMusic->pause();
    } else {
        m_pauseButton->setText("Pause");
        m_exitToMenuButton->hide(); // Hide exit button when resumed
        if(m_backgroundMusic) m_backgroundMusic->play();
    }
    update();
}

void GameView::drawExplosions(QPainter& painter) {
    for (const auto& explosion : m_gameState->getExplosions()) {
        float progress = (float)explosion->timer.elapsed() / explosion->duration;
        if (progress > 1.0f) progress = 1.0f;
        float currentRadius = explosion->maxRadius * progress;
        int alpha = 200 * (1.0f - progress);

        QRadialGradient gradient(explosion->position, currentRadius);
        gradient.setColorAt(0, QColor(255, 255, 150, alpha));
        gradient.setColorAt(0.5, QColor(255, 165, 0, alpha/2));
        gradient.setColorAt(1, QColor(255, 69, 0, 0));
        painter.setBrush(gradient);
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(explosion->position, currentRadius, currentRadius);
    }
}

void GameView::drawTowerPlacementPreview(QPainter& painter) {
    QPoint gridPos = m_map.getGridPosition(m_mousePos) + QPoint(GameMap::getGridSize()/2, GameMap::getGridSize()/2);
    int range = 0, cost = 0;
    switch(m_towerTypeToPlace) {
        case 1: { BasicTower t({}); range=t.getRange(); cost=t.getCost(); break; }
        case 2: { FireTower t({}); range=t.getRange(); cost=t.getCost(); break; }
        case 3: { FrostTower t({}); range=t.getRange(); cost=t.getCost(); break; }
        case 5: { BombTower t({}); range=t.getRange(); cost=t.getCost(); break; }
    }
    bool isOccupied = false;
    for (const auto& defense : m_gameState->getDefenses()) {
        if (defense->getPosition() == gridPos) { isOccupied = true; break; }
    }
    bool canPlace = m_map.getTileType(m_mousePos) == GameMap::Buildable && m_gameState->getGold() >= cost && !isOccupied;
    painter.setPen(QPen(canPlace ? Qt::white : Qt::red, 1, Qt::DashLine));
    painter.setBrush(QColor(canPlace ? 255 : 0, canPlace ? 255 : 0, 255, 50));
    painter.drawEllipse(gridPos, range, range);
    painter.setBrush(QColor(100, 100, 100, 150));
    painter.drawRect(gridPos.x() - 15, gridPos.y() - 15, 30, 30);
}
