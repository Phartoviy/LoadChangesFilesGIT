#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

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
    void on_buttonRun_clicked();

    void on_buttonClose_clicked();

    void on_buttonClose_2_clicked();

private:
    Ui::MainWindow *ui;
    QStringList getChangedFiles(const QString &commit, const QString &path);
};
#endif // MAINWINDOW_H
