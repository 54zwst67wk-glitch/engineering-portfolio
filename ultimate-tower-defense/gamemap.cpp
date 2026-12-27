#include "gamemap.h"
#include <QPainter>
#include <QtMath>

GameMap::GameMap() {
    loadMap(1);
}

void GameMap::loadMap(int mapId) {
    m_paths.clear();
    m_tileGrid.clear();

    switch(mapId) {
        case 2:
            loadVolcanicPassMap();
            break;
        case 3:
            loadIslandHoppingMap();
            break;
        case 1:
        default:
            // This call must match the declaration
            loadCanyonEnigmaMap();
            break;
    }
}

void setPathTiles(const QList<QList<QPoint>>& paths, QVector<QVector<GameMap::TileType>>& grid, int gridSize) {
    int rows = grid.size();
    if (rows == 0) return;
    int cols = grid[0].size();

    for (const auto& path : paths) {
        for (int i = 0; i < path.size() - 1; ++i) {
            QLineF segment(path[i], path[i+1]);
            for (int y = 0; y < rows; ++y) {
                for (int x = 0; x < cols; ++x) {
                    QPointF tileCenter(x * gridSize + gridSize / 2.0, y * gridSize + gridSize / 2.0);
                    QPointF p1 = segment.p1();
                    QPointF lineVec = segment.p2() - p1;
                    qreal lineLenSqr = QPointF::dotProduct(lineVec, lineVec);
                    qreal t = 0.0;
                    if (lineLenSqr != 0) {
                        t = QPointF::dotProduct(tileCenter - p1, lineVec) / lineLenSqr;
                        t = qMax(0.0, qMin(1.0, t));
                    }
                    QPointF projection = p1 + t * lineVec;
                    if (QLineF(tileCenter, projection).length() < gridSize * 0.7) {
                        grid[y][x] = GameMap::Path;
                    }
                }
            }
        }
    }
}

// This definition must match the declaration
void GameMap::loadCanyonEnigmaMap() {
    m_background = QPixmap(1200, 800);
    m_background.fill(QColor(210, 180, 140)); // Sandy color
    QPainter bgPainter(&m_background);
    bgPainter.setPen(QColor(220, 190, 150));
    for (int i = 0; i < 1200; i += s_gridSize) bgPainter.drawLine(i, 0, i, 800);
    for (int i = 0; i < 800; i += s_gridSize) bgPainter.drawLine(0, i, 1200, i);

    int cols = m_background.width() / s_gridSize;
    int rows = m_background.height() / s_gridSize;
    m_tileGrid.resize(rows);
    for(int i = 0; i < rows; ++i) {
        m_tileGrid[i].fill(Buildable, cols);
    }

    QList<QPoint> path;
    path << QPoint(-s_gridSize, 2 * s_gridSize);
    path << QPoint(20 * s_gridSize, 2 * s_gridSize);
    path << QPoint(20 * s_gridSize, 12 * s_gridSize);
    path << QPoint(4 * s_gridSize, 12 * s_gridSize);
    path << QPoint(4 * s_gridSize, 6 * s_gridSize);
    path << QPoint(16 * s_gridSize, 6 * s_gridSize);
    path << QPoint(16 * s_gridSize, 16 * s_gridSize);
    m_paths.append(path);

    bgPainter.setPen(QPen(QColor(139, 69, 19, 150), s_gridSize, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    for (int i = 0; i < path.size() - 1; ++i) { bgPainter.drawLine(path[i], path[i+1]); }

    setPathTiles(m_paths, m_tileGrid, s_gridSize);
}

void GameMap::loadVolcanicPassMap() {
    m_background = QPixmap(1200, 800);
    m_background.fill(QColor(20, 0, 0));
    QPainter bgPainter(&m_background);
    QLinearGradient grad(0,0,0,800);
    grad.setColorAt(0, QColor(255,100,0,50));
    grad.setColorAt(1, QColor(255,0,0,100));
    bgPainter.fillRect(m_background.rect(), grad);

    int cols = m_background.width() / s_gridSize;
    int rows = m_background.height() / s_gridSize;
    m_tileGrid.resize(rows);
    for(int i = 0; i < rows; ++i) {
        m_tileGrid[i].fill(Buildable, cols);
    }

    QList<QPoint> path1;
    path1 << QPoint(-s_gridSize, 8 * s_gridSize) << QPoint(3 * s_gridSize, 8 * s_gridSize) << QPoint(5 * s_gridSize, 2 * s_gridSize) << QPoint(12 * s_gridSize, 4 * s_gridSize) << QPoint(10 * s_gridSize, 13 * s_gridSize) << QPoint(19 * s_gridSize, 11 * s_gridSize) << QPoint(21 * s_gridSize, 3 * s_gridSize) << QPoint(1200 + s_gridSize, 1 * s_gridSize);
    m_paths.append(path1);

    bgPainter.setPen(QPen(QColor(255, 69, 0), s_gridSize, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    for (int i = 0; i < path1.size() - 1; ++i) { bgPainter.drawLine(path1[i], path1[i+1]); }
    setPathTiles(m_paths, m_tileGrid, s_gridSize);
}

void GameMap::loadIslandHoppingMap() {
    m_background = QPixmap(1200, 800);
    m_background.fill(QColor(24, 116, 152));

    int cols = m_background.width() / s_gridSize;
    int rows = m_background.height() / s_gridSize;
    m_tileGrid.resize(rows);
    for(int i = 0; i < rows; ++i) {
        m_tileGrid[i].fill(Blocked, cols);
    }

    QPainter bgPainter(&m_background);
    bgPainter.setRenderHint(QPainter::Antialiasing);

    bgPainter.setPen(Qt::NoPen);
    bgPainter.setBrush(QColor(34, 139, 34));
    auto drawIsland = [&](const QRect& rect) {
        bgPainter.drawEllipse(rect);
        for(int r = rect.top()/s_gridSize; r < rect.bottom()/s_gridSize; ++r) {
            for(int c = rect.left()/s_gridSize; c < rect.right()/s_gridSize; ++c) {
                 if (r >= 0 && r < rows && c >= 0 && c < cols) {
                    if(QLineF(QPoint(c*s_gridSize+s_gridSize/2, r*s_gridSize+s_gridSize/2), rect.center()).length() < rect.width()/2)
                        m_tileGrid[r][c] = Buildable;
                }
            }
        }
    };
    drawIsland(QRect(100, 50, 400, 300));
    drawIsland(QRect(700, 50, 400, 300));
    drawIsland(QRect(100, 450, 400, 300));
    drawIsland(QRect(700, 450, 400, 300));
    drawIsland(QRect(500, 200, 200, 400));

    QList<QPoint> path1, path2;
    path1 << QPoint(-s_gridSize, 4 * s_gridSize) << QPoint(1200+s_gridSize, 4 * s_gridSize);
    path2 << QPoint(-s_gridSize, 12 * s_gridSize) << QPoint(1200+s_gridSize, 12 * s_gridSize);
    m_paths.append(path1);
    m_paths.append(path2);

    bgPainter.setPen(QPen(QColor(139, 69, 19), s_gridSize, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    for (const auto& path : m_paths) {
        for (int i = 0; i < path.size() - 1; ++i) { bgPainter.drawLine(path[i], path[i+1]); }
    }
    setPathTiles(m_paths, m_tileGrid, s_gridSize);
}

void GameMap::render(QPainter &painter) const {
    painter.drawPixmap(0, 0, m_background);
}

GameMap::TileType GameMap::getTileType(const QPoint &point) const {
    if (point.x() < 0 || point.y() < 0 || point.x() >= 1200 || point.y() >= 800) return Blocked;
    int col = point.x() / s_gridSize;
    int row = point.y() / s_gridSize;
    if (row >= 0 && row < m_tileGrid.size() && col >= 0 && col < m_tileGrid[row].size()) {
        return m_tileGrid[row][col];
    }
    return Blocked;
}

QPoint GameMap::getGridPosition(const QPoint &pixelPos) const {
    int col = pixelPos.x() / s_gridSize;
    int row = pixelPos.y() / s_gridSize;
    return QPoint(col * s_gridSize, row * s_gridSize);
}
