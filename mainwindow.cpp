#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "itemform.h"
#include "browsepage.h"

#include <QCloseEvent>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    applyStyles();

    // Replace the two placeholder pages with the real forms.
    // After this, the page numbers are still: 0 Dashboard, 1 Lost, 2 Found, 3 Browse
    ui->stackedWidget->removeWidget(ui->reportLostPage);
    ui->stackedWidget->removeWidget(ui->reportFoundPage);
    delete ui->reportLostPage;
    delete ui->reportFoundPage;
    lostForm  = new ItemForm(ItemForm::LostForm);
    foundForm = new ItemForm(ItemForm::FoundForm);
    ui->stackedWidget->insertWidget(1, lostForm);
    ui->stackedWidget->insertWidget(2, foundForm);

    // Replace the Browse placeholder with the real Browse page (page number 3)
    ui->stackedWidget->removeWidget(ui->browsePage);
    delete ui->browsePage;
    browseWidget = new BrowsePage;
    ui->stackedWidget->insertWidget(3, browseWidget);

    // Connect each sidebar button to the page it should open
    connect(ui->dashboardButton,   &QPushButton::clicked, this, &MainWindow::showDashboardPage);
    connect(ui->reportLostButton,  &QPushButton::clicked, this, &MainWindow::showReportLostPage);
    connect(ui->reportFoundButton, &QPushButton::clicked, this, &MainWindow::showReportFoundPage);
    connect(ui->browseButton,      &QPushButton::clicked, this, &MainWindow::showBrowsePage);

    // Exit button closes the window, which ends the program
    connect(ui->exitButton, &QPushButton::clicked, this, &QWidget::close);

    // Start on the Dashboard page
    ui->stackedWidget->setCurrentIndex(0);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// Page numbers inside the stacked widget:
// 0 = Dashboard, 1 = Report Lost, 2 = Report Found, 3 = Browse
void MainWindow::showDashboardPage()   { ui->stackedWidget->setCurrentIndex(0); }
void MainWindow::showReportLostPage()  { ui->stackedWidget->setCurrentIndex(1); }
void MainWindow::showReportFoundPage() { ui->stackedWidget->setCurrentIndex(2); }
void MainWindow::showBrowsePage()
{
    browseWidget->refresh();                 // load the newest records from the files
    ui->stackedWidget->setCurrentIndex(3);
}

void MainWindow::applyStyles()
{
    setStyleSheet(R"(
        QMainWindow, QStackedWidget, QStackedWidget > QWidget {
            background-color: #EEF4FB;
        }

        /* Left sidebar */
        QFrame#sidebarFrame {
            background-color: #0B1F4B;
        }
        QLabel#brandLabel {
            color: white;
            font-size: 34px;
            font-weight: bold;
        }
        QLabel#brandSubLabel {
            color: #9DB7E8;
            font-size: 14px;
        }

        /* Sidebar buttons */
        QFrame#sidebarFrame QPushButton {
            color: white;
            background-color: transparent;
            border: none;
            border-radius: 8px;
            text-align: left;
            padding-left: 16px;
            font-size: 14px;
        }
        QFrame#sidebarFrame QPushButton:hover {
            background-color: #1B3A7A;
        }
        QFrame#sidebarFrame QPushButton:checked {
            background-color: #2F6FED;
            font-weight: bold;
        }
        QFrame#sidebarFrame QPushButton#exitButton {
            background-color: #B3261E;
            text-align: center;
            padding-left: 0px;
        }
        QFrame#sidebarFrame QPushButton#exitButton:hover {
            background-color: #D8362D;
        }

        /* Page headings and text */
        QLabel#dashboardTitle, QLabel#reportLostTitle,
        QLabel#reportFoundTitle, QLabel#browseTitle {
            color: #0B1F4B;
            font-size: 26px;
            font-weight: bold;
        }
        QLabel#dashboardInfo, QLabel#reportLostInfo,
        QLabel#reportFoundInfo, QLabel#browseInfo {
            color: #44546F;
            font-size: 15px;
        }
    )");
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    // If a report form has text that was never submitted, ask before closing
    if (lostForm->hasUnsavedData() || foundForm->hasUnsavedData())
    {
        QMessageBox::StandardButton answer = QMessageBox::question(this, "Exit",
            "A report form contains information that has not been submitted.\n\n"
            "Exit anyway and lose it?",
            QMessageBox::Yes | QMessageBox::No, QMessageBox::No);

        if (answer != QMessageBox::Yes)
        {
            event->ignore();            // cancel the closing
            return;
        }
    }
    event->accept();                    // close the window
}
