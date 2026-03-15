#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTreeView>
#include <QTableWidget>
#include <QGraphicsView>
#include "AngModel.h"
#include "UiRenderer.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_actionOpen_triggered();
    void on_actionSave_triggered();
    void on_treeView_clicked(const QModelIndex &amp;index);

private:
    Ui::MainWindow *ui;
    AngModel *angModel;
    UiRenderer *renderer;
    QString currentFile;
    void loadFile(const QString &amp;fileName);
    void saveFile(const QString &amp;fileName);
    void setupConnections();
};

#endif // MAINWINDOW_H

