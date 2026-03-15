#ifndef ANGMODEL_H
#define ANGMODEL_H

#include <QAbstractItemModel>
#include <QVariantMap>

class AngNode {
public:
    QString type;
    QVariantMap properties;
    QList<AngNode*> children;
};

class AngModel : public QAbstractItemModel
{
    Q_OBJECT

public:
    explicit AngModel(QObject *parent = nullptr);
    ~AngModel() override;

    QVariant data(const QModelIndex &amp;index, int role) const override;
    Qt::ItemFlags flags(const QModelIndex &amp;index) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;
    QModelIndex index(int row, int column,
                      const QModelIndex &amp;parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex &amp;index) const override;
    int rowCount(const QModelIndex &amp;parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &amp;parent = QModelIndex()) const override;
    bool setData(const QModelIndex &amp;index, const QVariant &amp;value, int role = Qt::EditRole) override;

    AngNode* getNode(const QModelIndex &amp;index) const;
    void clear();
    void setRoot(AngNode *root);

private:
    AngNode *rootItem;
};

#endif // ANGMODEL_H

