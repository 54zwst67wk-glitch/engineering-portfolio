#include "serverbrowserdialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QListWidgetItem>

ServerBrowserDialog::ServerBrowserDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle("Join Game");
    setMinimumSize(400, 300);

    m_serverList = new QListWidget(this);
    m_joinButton = new QPushButton("Join", this);
    m_cancelButton = new QPushButton("Cancel", this);
    m_joinButton->setEnabled(false);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(m_serverList);

    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    buttonLayout->addWidget(m_joinButton);
    buttonLayout->addWidget(m_cancelButton);
    mainLayout->addLayout(buttonLayout);

    connect(m_cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_joinButton, &QPushButton::clicked, this, &QDialog::accept);
    connect(m_serverList, &QListWidget::currentItemChanged, [this](QListWidgetItem* current){
        m_joinButton->setEnabled(current != nullptr);
    });
}

void ServerBrowserDialog::addHost(const QString& hostName, const QHostAddress& address) {
    QString itemText = QString("%1 (%2)").arg(hostName).arg(address.toString());
    if (!m_hosts.contains(itemText)) {
        m_hosts.insert(itemText, address);
        m_serverList->addItem(itemText);
    }
}

QHostAddress ServerBrowserDialog::getSelectedAddress() const {
    QListWidgetItem* item = m_serverList->currentItem();
    return item ? m_hosts.value(item->text()) : QHostAddress();
}
