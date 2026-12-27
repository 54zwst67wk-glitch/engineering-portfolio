#ifndef GAMEVIEW_H
#define GAMEVIEW_H

#include <QWidget>
#include "networkmanager.h"
#include <QTimer>
#include <QList>
#include <QPushButton>
#include <QLabel>
#include <QMediaPlayer>
#include <QSoundEffect>
#include "gamemap.h"
#include "wave.h"
#include "gamestate.h"

class GameView : public QWidget {
    Q_OBJECT

public:
    explicit GameView(QWidget *parent = nullptr);
    ~GameView();

    void startGame(int mapId, NetworkManager::Role role, const QString& hostName = "", const QHostAddress& addr = QHostAddress());
    void cleanupGame();

signals:
    void gameEnded();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void updateGame();
    void startNextWave();
    void updateCountdown();
    void handleWaveFinished();
    void handleAllWavesFinished();
    void handleNewClientConnection();
    void processNetworkData(const QByteArray& data);
    void onGameOver();
    void onGameDisconnected();
    void buyHealth();
    void upgradeSelectedTower();
    void togglePause();
    // No new slot needed for exit, we can connect it directly to gameEnded signal

private:
    void setupUI();
    void setupSounds();
    void updateUI();
    void selectTower(const QPoint& pos);
    void drawTowerPlacementPreview(QPainter& painter);
    void drawExplosions(QPainter& painter);
    void sendRequest(const QByteArray& data);
    void sendData(const QByteArray& data);
    void sendFullStateToClients();
    void startLocalWaveCountdown();

    enum GameEventType : quint8 {
        PlaceTower, UpgradeTower, StartWave, FullState, BuyHealth
    };

    static const int GAME_WIDTH = 1200;
    static const int GAME_HEIGHT = 800;
    int m_offsetX, m_offsetY;
    bool m_isPaused;

    enum GamePhase { MainMenu, BETWEEN_WAVES, WAVE_COUNTDOWN, WAVE_ACTIVE, GameOver, Victory };
    GamePhase m_gamePhase;

    GameMap m_map;
    WaveManager* m_waveManager;
    GameState* m_gameState;
    NetworkManager* m_networkManager;

    QTimer *m_gameTimer;
    QTimer* m_countdownTimer;

    QPushButton* m_startWaveButton;
    QPushButton* m_pauseButton;
    QPushButton* m_exitToMenuButton; // ADD THIS
    QLabel* m_hudLabel;
    QLabel* m_waveNotificationLabel;
    QWidget* m_towerBuildPanel;
    QWidget* m_towerInfoPanel;
    QLabel* m_infoPanelLabel;
    QPushButton* m_upgradeButton;
    QPushButton* m_buyHealthButton;

    int m_countdownValue;
    int m_passiveIncome;
    int m_towerTypeToPlace;
    QPoint m_mousePos;
    Defense* m_selectedTower;

    QMediaPlayer* m_backgroundMusic;
    QSoundEffect* m_placeTowerSound;
    QSoundEffect* m_upgradeTowerSound;
    QSoundEffect* m_hitSound;
    QSoundEffect* m_deathSound;
    QSoundEffect* m_waveStartSound;
    QSoundEffect* m_gameOverSound;
    QSoundEffect* m_victorySound;
    QSoundEffect* m_lifeLostSound;
};

#endif // GAMEVIEW_H
