#ifndef GAMEMAP_H
#define GAMEMAP_H

#include <QList>
#include <QPoint>
#include <QPainter>
#include <QPixmap>
#include <QVector>

class GameMap {
public:
    enum TileType {
        Buildable,
        Path,
        Blocked
    };

    GameMap();
    void loadMap(int mapId);
    void render(QPainter &painter) const;
    const QList<QList<QPoint>>& getPaths() const { return m_paths; }
    TileType getTileType(const QPoint& point) const;
    QPoint getGridPosition(const QPoint& pixelPos) const;
    static int getGridSize() { return s_gridSize; }

private:
    // Correct declarations for all map loading functions
    void loadCanyonEnigmaMap();
    void loadVolcanicPassMap();
    void loadIslandHoppingMap();

    QPixmap m_background;
    QList<QList<QPoint>> m_paths;
    QVector<QVector<TileType>> m_tileGrid;
    static const int s_gridSize = 50;
};

#endif // GAMEMAP_H
