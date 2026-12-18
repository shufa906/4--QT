#ifndef SERVERWINDOW_H
#define SERVERWINDOW_H

#include <QMainWindow>

class QPushButton;
class QTextEdit;

class ServerWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit ServerWindow(QWidget *parent = nullptr);

private slots:
    void onToggleServer();

private:
    void appendLog(const QString &line);

    QPushButton *btnToggle;
    QTextEdit *logView;
    bool listening = false;
};

#endif
