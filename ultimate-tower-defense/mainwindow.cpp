#include "mainwindow.h"
#include "serverbrowserdialog.h"
#include "networkmanager.h"
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QInputDialog>
#include <QMessageBox>
#include <QGroupBox>
#include <QApplication>
#include <QPainter>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("Ultimate Tower Defense");
    setMinimumSize(800, 600);
    resize(1200, 900);

    m_stackedWidget = new QStackedWidget(this);
    setCentralWidget(m_stackedWidget);

    QWidget* mainMenu = createMainMenu();
    QWidget* spMenu = createSinglePlayerMenu();
    m_gameView = new GameView(this);

    connect(m_gameView, &GameView::gameEnded, this, &MainWindow::showMainMenu);

    m_stackedWidget->addWidget(mainMenu);
    m_stackedWidget->addWidget(spMenu);
    m_stackedWidget->addWidget(m_gameView);

    showMainMenu();
}

QPixmap MainWindow::generateMapPreview(int mapId, const QSize& size) {
    QPixmap pixmap(size);
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    QPen pathPen;
    pathPen.setWidth(15);
    pathPen.setCapStyle(Qt::RoundCap);
    pathPen.setJoinStyle(Qt::RoundJoin);

    switch (mapId) {
        case 1: {
            painter.fillRect(pixmap.rect(), QColor("#D2B48C"));
            pathPen.setColor(QColor("#8B4513"));
            painter.setPen(pathPen);
            QPainterPath path;
            path.moveTo(0, size.height() * 0.15);
            path.lineTo(size.width() * 0.85, size.height() * 0.15);
            path.lineTo(size.width() * 0.85, size.height() * 0.85);
            path.lineTo(size.width() * 0.15, size.height() * 0.85);
            path.lineTo(size.width() * 0.15, size.height() * 0.4);
            path.lineTo(size.width() * 0.6, size.height() * 0.4);
            painter.drawPath(path);
            break;
        }
        case 2: {
            QLinearGradient gradient(0, 0, 0, size.height());
            gradient.setColorAt(0, QColor("#100505"));
            gradient.setColorAt(1, QColor("#D32F2F"));
            painter.fillRect(pixmap.rect(), gradient);
            pathPen.setColor(QColor("#4E342E"));
            painter.setPen(pathPen);
            QPainterPath path;
            path.moveTo(0, size.height() * 0.8);
            path.cubicTo(size.width() * 0.2, size.height() * 0.9,
                         size.width() * 0.3, size.height() * 0.1,
                         size.width() * 0.6, size.height() * 0.4);
            path.cubicTo(size.width() * 0.8, size.height() * 0.6,
                         size.width() * 0.9, size.height() * 0.9,
                         size.width(), size.height() * 0.2);
            painter.drawPath(path);
            break;
        }
        case 3: {
            painter.fillRect(pixmap.rect(), QColor("#187498"));
            painter.setPen(Qt::NoPen);
            painter.setBrush(QColor("#2E7D32"));
            painter.drawEllipse(QRectF(size.width()*0.05, size.height()*0.05, size.width()*0.4, size.height()*0.4));
            painter.drawEllipse(QRectF(size.width()*0.55, size.height()*0.05, size.width()*0.4, size.height()*0.4));
            painter.drawEllipse(QRectF(size.width()*0.05, size.height()*0.55, size.width()*0.4, size.height()*0.4));
            painter.drawEllipse(QRectF(size.width()*0.55, size.height()*0.55, size.width()*0.4, size.height()*0.4));
            pathPen.setColor(QColor("#8D6E63"));
            painter.setPen(pathPen);
            painter.drawLine(0, size.height() * 0.25, size.width(), size.height() * 0.25);
            painter.drawLine(0, size.height() * 0.75, size.width(), size.height() * 0.75);
            break;
        }
    }
    return pixmap;
}


QWidget* MainWindow::createMainMenu() {
    QWidget *menuWidget = new QWidget();
    menuWidget->setStyleSheet("background-color: #2F4F4F;");
    QVBoxLayout *layout = new QVBoxLayout(menuWidget);
    layout->setAlignment(Qt::AlignCenter);
    layout->setSpacing(20);

    QLabel *title = new QLabel("ULTIMATE TOWER DEFENSE");
    title->setStyleSheet("font-size: 48px; font-weight: bold; color: #FFD700;");
    layout->addWidget(title, 0, Qt::AlignCenter);

    QString buttonStyle = "QPushButton { font-size: 20px; background-color: #556B2F; color: white; border-radius: 10px; padding: 15px; min-width: 250px; }"
                          "QPushButton:hover { background-color: #6B8E23; }";

    QPushButton *hostButton = new QPushButton("Host Game (Multiplayer)");
    hostButton->setStyleSheet(buttonStyle);
    connect(hostButton, &QPushButton::clicked, this, &MainWindow::hostGame);
    layout->addWidget(hostButton, 0, Qt::AlignCenter);

    QPushButton *joinButton = new QPushButton("Join Game (Multiplayer)");
    joinButton->setStyleSheet(buttonStyle);
    connect(joinButton, &QPushButton::clicked, this, &MainWindow::joinGame);
    layout->addWidget(joinButton, 0, Qt::AlignCenter);

    QPushButton *spButton = new QPushButton("Single Player");
    spButton->setStyleSheet(buttonStyle);
    connect(spButton, &QPushButton::clicked, this, &MainWindow::showSinglePlayerMenu);
    layout->addWidget(spButton, 0, Qt::AlignCenter);

    QPushButton *quitButton = new QPushButton("Quit");
    quitButton->setStyleSheet(buttonStyle);
    connect(quitButton, &QPushButton::clicked, this, &QApplication::quit);
    layout->addWidget(quitButton, 0, Qt::AlignCenter);

    layout->addStretch();
    return menuWidget;
}

QWidget* MainWindow::createSinglePlayerMenu() {
    QWidget *menuWidget = new QWidget();
    menuWidget->setStyleSheet("background-color: #2F4F4F;");
    QVBoxLayout *mainLayout = new QVBoxLayout(menuWidget);
    mainLayout->setAlignment(Qt::AlignCenter);
    mainLayout->setSpacing(50);

    QLabel *title = new QLabel("SELECT A MAP");
    title->setStyleSheet("font-size: 48px; font-weight: bold; color: #FFD700;");
    mainLayout->addWidget(title, 0, Qt::AlignCenter);

    QHBoxLayout *mapsLayout = new QHBoxLayout();
    mapsLayout->setSpacing(20);

    QString mapContainerStyle = "QWidget { background-color: #3e6161; border-radius: 15px; }";
    QString mapTitleStyle = "font-size: 22px; font-weight: bold; color: white;";
    QString mapDescStyle = "font-size: 14px; color: #dddddd;";
    QString playButtonStyle = "QPushButton { font-size: 18px; background-color: #556B2F; color: white; border-radius: 8px; padding: 10px 30px; }"
                              "QPushButton:hover { background-color: #6B8E23; }";

    auto createMapWidget = [&](const QString& titleText, const QString& descText, int mapId) {
        QWidget* container = new QWidget();
        container->setStyleSheet(mapContainerStyle);
        container->setFixedSize(300, 450);
        QVBoxLayout* layout = new QVBoxLayout(container);
        QLabel* imageLabel = new QLabel();
        QPixmap pix = generateMapPreview(mapId, QSize(280, 210));
        imageLabel->setPixmap(pix);
        imageLabel->setAlignment(Qt::AlignCenter);
        QLabel* titleLabel = new QLabel(titleText);
        titleLabel->setStyleSheet(mapTitleStyle);
        titleLabel->setAlignment(Qt::AlignCenter);
        titleLabel->setWordWrap(true);
        QLabel* descLabel = new QLabel(descText);
        descLabel->setStyleSheet(mapDescStyle);
        descLabel->setAlignment(Qt::AlignCenter);
        descLabel->setWordWrap(true);
        QPushButton *playButton = new QPushButton("Play Map");
        playButton->setStyleSheet(playButtonStyle);
        connect(playButton, &QPushButton::clicked, [this, mapId](){ this->playMap(mapId); });
        layout->addWidget(imageLabel);
        layout->addWidget(titleLabel);
        layout->addWidget(descLabel);
        layout->addStretch();
        layout->addWidget(playButton, 0, Qt::AlignCenter);
        layout->addSpacing(10);
        return container;
    };

    mapsLayout->addWidget(createMapWidget("Canyon Enigma", "A long, winding path that doubles back on itself. A perfect central killzone for splash towers.", 1));
    mapsLayout->addWidget(createMapWidget("Volcanic Pass", "A single, treacherous path. Choke points are key for piercing and area damage.", 2));
    mapsLayout->addWidget(createMapWidget("Island Hopping", "Two separate lanes demand split defenses and careful resource management.", 3));

    mainLayout->addLayout(mapsLayout);

    QPushButton* backButton = new QPushButton("Back to Main Menu");
    backButton->setStyleSheet(playButtonStyle);
    connect(backButton, &QPushButton::clicked, this, &MainWindow::showMainMenu);
    mainLayout->addWidget(backButton, 0, Qt::AlignCenter);

    mainLayout->addStretch();
    return menuWidget;
}

void MainWindow::hostGame() {
    bool ok;
    QString hostName = QInputDialog::getText(this, "Host Game", "Enter your name:", QLineEdit::Normal, "Host", &ok);
    if (!ok || hostName.isEmpty()) return;

    // ADDED MAP SELECTION FOR MULTIPLAYER
    QStringList maps;
    maps << "Canyon Enigma" << "Volcanic Pass" << "Island Hopping";
    QString mapName = QInputDialog::getItem(this, "Select Map", "Choose a map for the game:", maps, 0, false, &ok);
    if (!ok) return;

    int mapId = 1;
    if (mapName == "Volcanic Pass") mapId = 2;
    if (mapName == "Island Hopping") mapId = 3;

    m_gameView->startGame(mapId, NetworkManager::Host, hostName);
    m_stackedWidget->setCurrentWidget(m_gameView);
    this->showFullScreen();
}

void MainWindow::joinGame() {
    ServerBrowserDialog browser(this);
    NetworkManager networkFinder;
    connect(&networkFinder, &NetworkManager::hostDiscovered, &browser, &ServerBrowserDialog::addHost);
    networkFinder.discoverGames();

    if (browser.exec() == QDialog::Accepted) {
        QHostAddress addr = browser.getSelectedAddress();
        if (!addr.isNull()) {
            // Note: The map is determined by the host. The mapId here is a placeholder.
            m_gameView->startGame(1, NetworkManager::Client, "", addr);
            m_stackedWidget->setCurrentWidget(m_gameView);
            this->showFullScreen();
        }
    }
}

void MainWindow::showSinglePlayerMenu() {
    m_stackedWidget->setCurrentIndex(1);
}

void MainWindow::playMap(int mapId) {
    m_gameView->startGame(mapId, NetworkManager::None);
    m_stackedWidget->setCurrentWidget(m_gameView);
    this->showFullScreen();
}

void MainWindow::showMainMenu() {
    m_gameView->cleanupGame();
    this->showNormal();
    setMinimumSize(800, 600);
    setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
    resize(1200, 900);
    m_stackedWidget->setCurrentIndex(0);
}
