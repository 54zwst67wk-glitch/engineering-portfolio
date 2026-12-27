#ifndef SERVERBROWSERDIALOG_H
#define SERVERBROWSERDIALOG_H

#include <QDialog>
#include <QListWidget>
#include <QPushButton>
#include <QHostAddress>
#include <QMap>

class ServerBrowserDialog : public QDialog {
    Q_OBJECT

public:
    explicit ServerBrowserDialog(QWidget *parent = nullptr);
    QHostAddress getSelectedAddress() const;

public slots:
    void addHost(const QString& hostName, const QHostAddress& address);

private:
    QListWidget* m_serverList;
    QPushButton* m_joinButton;
    QPushButton* m_cancelButton;
    QMap<QString, QHostAddress> m_hosts;
};

#endif // SERVERBROWSERDIALOG_H
