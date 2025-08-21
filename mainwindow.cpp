#include "mainwindow.h"

#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QWidget>
#include <QHBoxLayout>
#include <QMenuBar>
#include <QAction>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle("Clicker");
    setFixedSize(600, 600);

    isDark = true;

    dark = R"(
    MainWindow {
        background-color: #121212;
    }

    QLabel {
        background-color: transparent;
        color: #e0e0e0;
        font-size: 25px;
    }

    QMenuBar {
        background-color: #1e1e1e;
        color: #e0e0e0;
        border-bottom: 1px solid #2a2a2a;
        padding: 4px;
    }

    QMenuBar::item {
        background: transparent;
        padding: 8px 12px;
        margin: 2px;
        border-radius: 4px;
    }

    QMenuBar::item:selected {
        background-color: #2d2d2d;
        color: #ffffff;
    }

    QMenuBar::item:pressed {
        background-color: #3a3a3a;
    }

    QMenu {
        background-color: #252525;
        border: 1px solid #353535;
        margin: 0px;
        padding: 4px;
    }

    QMenu::item {
        padding: 6px 24px;
        color: #e0e0e0;
        background-color: transparent;
        border-radius: 4px;
    }

    QMenu::item:selected {
        background-color: #3a3a3a;
        color: #ffffff;
    }

    QMenu::item:disabled {
        color: #656565;
    }

    QMenu::separator {
        height: 1px;
        background-color: #353535;
        margin: 4px 8px;
    }

    QMenu::right-arrow {
        image: none;
        margin-right: 4px;
    }

    QPushButton {
        border: 1px solid black;
    }
    )";

    light = R"(
    MainWindow {
        background-color: white;
    }

    QLabel {
        background-color: transparent;
        color: black;
        font-size: 25px;
    }

    QMenuBar {
        background-color: white;
        color: #1A1818;
        border-bottom: 1px solid #B5AAAA;
        padding: 4px;
    }

    QMenuBar::item {
        background-color: transparent;
        padding: 8px 12px;
        margin: 2px;
        border-radius: 4px;
    }

    QMenuBar::item:selected {
        background-color: #CFC4C4;
        color: black;
    }

    QMenuBar::item:pressed {
        background-color: #CCC4C4;
    }

    QMenu {
        background-color: #D9D2D2;
        border: 1px solid #303030;
        margin: 0px;
        padding: 4px;
    }

    QMenu::item {
        padding: 6px 24px;
        color: black;
        background-color: transparent;
        border-radius: 4px;
    }

    QMenu::item:selected {
        background-color: #CCC4C4;
        color: black;
    }

    QMenu::item:disabled {
        color: #2E2D2D;
    }

    QMenu::separator {
        height: 1px;
        background-color: #2E2D2D;
        margin: 4px 8px;
    }

    QMenu::right-arrow {
        image: none;
        margin-right: 4px;
    }

    QPushButton {
        border: 1px solid white;
    }
    )";

    setStyleSheet(dark);

    clicks = 0;

    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *generalLayout = new QVBoxLayout(centralWidget);
    centralWidget->setLayout(generalLayout);
    setCentralWidget(centralWidget);

    display = new QLabel();
    display->setText("Clicks: 0");
    display->setAlignment(Qt::AlignmentFlag::AlignCenter);
    display->setFixedHeight(100);

    changeThemeAction = new QAction(tr("&Change Theme"), this);
    connect(changeThemeAction, &QAction::triggered, this, &MainWindow::changeTheme);

    QMenuBar *menu = new QMenuBar();
    menu->setFixedHeight(40);
    menu->setFixedWidth(200);
    settingsMenu = menu->addMenu(tr("&Preferences"));
    settingsMenu->addAction(changeThemeAction);

    QHBoxLayout *buttonsLayout = new QHBoxLayout();

    QPushButton *clickBtn = new QPushButton();
    clickBtn->setFixedSize(275, 275);
    clickBtn->setStyleSheet("border-radius: 50%; padding: 5px; background-color: lightgray;");

    buttonsLayout->addWidget(clickBtn);
    buttonsLayout->setAlignment(Qt::AlignmentFlag::AlignCenter);

    connect(clickBtn, &QPushButton::clicked, this, &MainWindow::click);

    generalLayout->addWidget(menu);
    generalLayout->addWidget(display);
    generalLayout->addLayout(buttonsLayout);
}

void MainWindow::click() {
    clicks++;
    display->setText(QString("Clicks: %1").arg(clicks));
}

void MainWindow::changeTheme() {
    if (isDark) {
        setStyleSheet(light);
        isDark = false;
    } else {
        setStyleSheet(dark);
        isDark = true;
    }
}

MainWindow::~MainWindow() {}
