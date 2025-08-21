#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QMenu>
#include <QAction>

class MainWindow : public QMainWindow
{
    Q_OBJECT

private slots:
    void click();
    void changeTheme();

private:
    QLabel *display;
    int clicks;
    QMenu *settingsMenu;
    QAction *changeThemeAction;
    bool isDark;
    QString dark;
    QString light;

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
};
#endif // MAINWINDOW_H
