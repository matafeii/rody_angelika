#ifndef ANGPARSER_H
#define ANGPARSER_H

#include <QFile>
#include <QIODevice>
#include "AngModel.h"

class AngParser
{
public:
    bool load(const QString &amp;fileName, AngModel *model);
    bool save(const QString &amp;fileName, AngModel *model);

private:
    AngNode* parseNode(QDataStream &amp;stream);
    void writeNode(QDataStream &amp;stream, const AngNode *node);
};

#endif // ANGPARSER_H

