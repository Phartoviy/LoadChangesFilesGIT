#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QProcess>
#include <QStringList>
#include <QFileDialog>
#include <QMessageBox>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("Выгрузка изменений из репозитория");
    setWindowFlags(Qt::CustomizeWindowHint);
    setWindowFlag(Qt::WindowMinimizeButtonHint);
    setWindowFlag(Qt::WindowCloseButtonHint);
    setWindowIcon(QIcon(":/img/gear.svg"));
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_buttonRun_clicked()
{
    QString commit = ui->commitLine->text();
    QString pathDir = ui->dirLine->text();
    if (pathDir.isEmpty())
    {
        QMessageBox::information(this,"Ошибка","Не указана директория репозитория");
        return;
    }
    if (commit.isEmpty())
    {
        QMessageBox::information(this,"Ошибка","Не указан коммит для анализа");
        return;
    }


    QStringList changedFiles = getChangedFiles(commit,pathDir);
    ui->listCommit->clear();

    if (changedFiles.empty())
    {
        ui->listCommit->addItem("Ничего не найдено");
        return;
    }

    for (const QString &file : changedFiles) {
        ui->listCommit->addItem(file);
    }
}

QStringList MainWindow::getChangedFiles(const QString &commit, const QString &path)
{
    QProcess gitProcess;
    gitProcess.setWorkingDirectory(path);
    gitProcess.setProgram("git");
    gitProcess.setArguments({"diff-tree", "--no-commit-id", "--name-only", "-r", commit + "..HEAD"});
    gitProcess.start();
    gitProcess.waitForFinished();

    QString output = gitProcess.readAllStandardOutput();
    return output.split('\n', Qt::SkipEmptyParts);
}


void MainWindow::on_buttonClose_clicked()
{
    close();
}


void MainWindow::on_buttonClose_2_clicked()
{
    QString dir = QFileDialog::getExistingDirectory(this,"Directory",QString(),
                                                    QFileDialog::ShowDirsOnly);
    ui->dirLine->setText(dir);
}

