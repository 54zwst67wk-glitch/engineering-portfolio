#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include "gameview.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow() = default;

private slots:
    void hostGame();
    void joinGame();
    void showSinglePlayerMenu();
    void playMap(int mapId);
    void showMainMenu();

private:
    QWidget* createMainMenu();
    QWidget* createSinglePlayerMenu();
    // New function to generate map previews
    QPixmap generateMapPreview(int mapId, const QSize& size);

    QStackedWidget *m_stackedWidget;
    GameView *m_gameView;
};

#endif // MAINWINDOW_H
