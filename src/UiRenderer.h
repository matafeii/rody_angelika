#ifndef UIRENDERER_H
#define UIRENDERER_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include "AngModel.h"

class UiRenderer : public QObject
{
    Q_OBJECT

public:
    explicit UiRenderer(QGraphicsView *view);
    void render(AngModel *model);

private:
    QGraphicsView *view;
    QGraphicsScene *scene;
    void clearScene();
    QGraphicsRectItem* renderNode(AngNode *node, qreal x = 0, qreal y = 0);
};

#endif // UIRENDERER_H

