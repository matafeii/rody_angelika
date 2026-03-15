#include "MainWindow.h"
#include "ui_MainWindow.h"
#include <QFileDialog>
#include <QMessageBox>
#include "AngParser.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    angModel = new AngModel(this);
    ui->treeView->setModel(angModel);
    renderer = new UiRenderer(ui->previewView);
    setupConnections();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupConnections()
{
    connect(ui->treeView->selectionModel(), &amp;QItemSelectionModel::currentChanged,
            this, &amp;MainWindow::on_treeView_clicked);
}

void MainWindow::on_actionOpen_triggered()
{
    QString fileName = QFileDialog::getOpenFileName(this, "Open .ang", "", "Angelica (*.ang)");
    if (!fileName.isEmpty())
        loadFile(fileName);
}

void MainWindow::loadFile(const QString &amp;fileName)
{
    AngParser parser;
    if (parser.load(fileName, angModel)) {
        currentFile = fileName;
        statusBar()->showMessage("Loaded: " + fileName);
        renderer->render(angModel);
    } else {
        QMessageBox::warning(this, "Error", "Failed to load .ang");
    }
}

void MainWindow::on_actionSave_triggered()
{
    if (currentFile.isEmpty()) {
        on_actionSave_triggered(); // Wait, save as
        return;
    }
    saveFile(currentFile);
}

void MainWindow::saveFile(const QString &amp;fileName)
{
    AngParser parser;
    if (parser.save(fileName, angModel)) {
        statusBar()->showMessage("Saved: " + fileName);
    } else {
        QMessageBox::warning(this, "Error", "Failed to save .ang");
    }
}

void MainWindow::on_treeView_clicked(const QModelIndex &amp;index)
{
    // Update property table
    // TODO: implement
    ui->propertyTable->clear();
}

