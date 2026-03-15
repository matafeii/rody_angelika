#include "AngModel.h"
#include <QDebug>

AngModel::AngModel(QObject *parent)
    : QAbstractItemModel(parent), rootItem(nullptr)
{
}

AngModel::~AngModel()
{
    delete rootItem;
}

QVariant AngModel::data(const QModelIndex &amp;index, int role) const
{
    if (!index.isValid())
        return QVariant();

    if (role != Qt::DisplayRole)
        return QVariant();

    AngNode *node = static_cast<AngNode*>(index.internalPointer());

    if (index.column() == 0)
        return node->type;
    else if (index.column() == 1)
        return node->properties.value("name", "").toString();

    return QVariant();
}

Qt::ItemFlags AngModel::flags(const QModelIndex &amp;index) const
{
    if (!index.isValid())
        return Qt::NoItemFlags;

    return QAbstractItemModel::flags(index) | Qt::ItemIsEditable;
}

QVariant AngModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Horizontal &amp;&amp; role == Qt::DisplayRole) {
        switch (section) {
        case 0: return "Type";
        case 1: return "Name";
        default: return QVariant();
        }
    }
    return QVariant();
}

QModelIndex AngModel::index(int row, int column, const QModelIndex &amp;parent) const
{
    if (!hasIndex(row, column, parent))
        return QModelIndex();

    AngNode *parentNode = rootItem;
    if (parent.isValid())
        parentNode = static_cast<AngNode*>(parent.internalPointer());

    AngNode *child = row < parentNode->children.size() ? parentNode->children[row] : nullptr;
    if (child)
        return createIndex(row, column, child);

    return QModelIndex();
}

QModelIndex AngModel::parent(const QModelIndex &amp;index) const
{
    if (!index.isValid())
        return QModelIndex();

    AngNode *child = static_cast<AngNode*>(index.internalPointer());
    AngNode *parentNode = rootItem; // Simplified; implement proper parent ptr if needed

    // For now, assume flat
    return QModelIndex();
}

int AngModel::rowCount(const QModelIndex &amp;parent) const
{
    AngNode *parentNode = rootItem;
    if (parent.isValid())
        parentNode = static_cast<AngNode*>(parent.internalPointer());

    return parentNode ? parentNode->children.size() : 0;
}

int AngModel::columnCount(const QModelIndex&amp;) const
{
    return 2;
}

bool AngModel::setData(const QModelIndex &amp;index, const QVariant &amp;value, int role)
{
    if (role != Qt::EditRole)
        return false;

    AngNode *node = static_cast<AngNode*>(index.internalPointer());
    if (index.column() == 0)
        node->type = value.toString();
    else if (index.column() == 1)
        node->properties["name"] = value;

    emit dataChanged(index, index, {Qt::DisplayRole, Qt::EditRole});
    return true;
}

AngNode* AngModel::getNode(const QModelIndex &amp;index) const
{
    return index.isValid() ? static_cast<AngNode*>(index.internalPointer()) : nullptr;
}

void AngModel::clear()
{
    beginResetModel();
    delete rootItem;
    rootItem = nullptr;
    endResetModel();
}

void AngModel::setRoot(AngNode *root)
{
    beginResetModel();
    rootItem = root;
    endResetModel();
}

