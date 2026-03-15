#include "UiRenderer.h"
#include <QGraphicsRectItem>
#include <QGraphicsTextItem>
#include <QPen>
#include <QBrush>

UiRenderer::UiRenderer(QGraphicsView *v)
    : QObject(v), view(v), scene(nullptr)
{
    scene = new QGraphicsScene(this);
    view->setScene(scene);
}

void UiRenderer::render(AngModel *model)
{
    clearScene();
    if (!model->rowCount())
        return;

    QModelIndex rootIndex = model->index(0, 0);
    AngNode *root = model->getNode(rootIndex);
    if (root)
        renderNode(root);
    view->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
}

void UiRenderer::clearScene()
{
    scene->clear();
}

QGraphicsRectItem* UiRenderer::renderNode(AngNode *node, qreal x, qreal y)
{
    qreal w = node->properties.value("width", 100).toReal();
    qreal h = node->properties.value("height", 50).toReal();
    x += node->properties.value("x", 0).toReal();
    y += node->properties.value("y", 0).toReal();

    QGraphicsRectItem *rect = new QGraphicsRectItem(x, y, w, h);
    if (node->type == "Window") {
        rect->setBrush(QBrush(Qt::blue));
    } else if (node->type == "Button") {
        rect->setBrush(QBrush(Qt::red));
    } else {
        rect->setBrush(QBrush(Qt::lightGray));
    }
    rect->setPen(QPen(Qt::black));
    scene->addItem(rect);

    QString text = node->properties.value("text", node->type).toString();
    QGraphicsTextItem *textItem = new QGraphicsTextItem(text, rect);
    textItem->setPos(x + 5, y + 5);

    // Children
    qreal childX = x;
    for (AngNode *child : node->children) {
        QGraphicsRectItem *childRect = renderNode(child, childX, y + h);
        childX += childRect->rect().width() + 5;
    }

    scene->setSceneRect(scene->itemsBoundingRect());
    return rect;
}

