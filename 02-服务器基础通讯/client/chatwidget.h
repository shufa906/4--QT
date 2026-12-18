#ifndef CHATWIDGET_H
#define CHATWIDGET_H

#include <QWidget>

class QTextEdit;
class QListWidget;
class QLineEdit;
class QPushButton;

class ChatWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ChatWidget(QWidget *parent = nullptr);
};

#endif
