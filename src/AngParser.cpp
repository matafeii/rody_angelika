#include "AngParser.h"
#include <QDataStream>
#include <QDebug>
#include <QUuid>

bool AngParser::load(const QString &amp;fileName, AngModel *model)
{
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly))
        return false;

    QDataStream stream(&amp;file);
    stream.setByteOrder(QDataStream::LittleEndian);

    quint32 magic;
    stream >> magic;
    if (magic != 0x314E4741) { // 'ANG1' le
        qDebug() << "Invalid magic:" << magic;
        return false;
    }

    model->clear();

    // Simplified: parse one root node
    AngNode *root = parseNode(stream);
    if (root) {
        model->setRoot(root);
        return true;
    }
    return false;
}

AngNode* AngParser::parseNode(QDataStream &amp;stream)
{
    quint32 typeId;
    stream >> typeId;
    if (stream.status() != QDataStream::Ok)
        return nullptr;

    AngNode *node = new AngNode();
    // Map typeId to name (dummy)
    node->type = (typeId == 1) ? "Window" : (typeId == 2) ? "Button" : "Panel";

    // Props: dummy
    node->properties["x"] = 10;
    node->properties["y"] = 10;
    node->properties["width"] = 100;
    node->properties["height"] = 50;
    node->properties["text"] = "Sample";

    quint16 childCount;
    stream >> childCount;
    for (int i = 0; i < childCount &amp;&amp; stream.status() == QDataStream::Ok; ++i) {
        AngNode *child = parseNode(stream);
        if (child)
            node->children.append(child);
    }

    return node;
}

bool AngParser::save(const QString &amp;fileName, AngModel *model)
{
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly))
        return false;

    QDataStream stream(&amp;file);
    stream.setByteOrder(QDataStream::LittleEndian);

    stream << quint32(0x314E4741); // 'ANG1'

    AngNode *root = model->getNode(model->index(0,0));
    if (root)
        writeNode(stream, root);

    return stream.status() == QDataStream::Ok;
}

void AngParser::writeNode(QDataStream &amp;stream, const AngNode *node)
{
    // Dummy typeId
    quint32 typeId = (node->type == "Window") ? 1 : (node->type == "Button") ? 2 : 3;
    stream << typeId;

    // Skip props for simple

    quint16 childCount = node->children.size();
    stream << childCount;
    for (const AngNode *child : node->children)
        writeNode(stream, child);
}

