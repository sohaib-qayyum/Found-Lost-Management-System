#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class BrowsePage;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    // One function for each sidebar button (except Exit)
    void showDashboardPage();
    void showReportLostPage();
    void showReportFoundPage();
    void showBrowsePage();

private:
    void applyStyles();   // colours and fonts of the window

    Ui::MainWindow *ui;
    BrowsePage *browseWidget;   // the real Browse Items page
};

#endif // MAINWINDOW_H
