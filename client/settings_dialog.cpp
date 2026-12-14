#include "settings_dialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QMessageBox>
#include <QRegularExpression>
#include <QRegularExpressionValidator>

SettingsDialog::SettingsDialog(SettingsManager* settings, QWidget* parent)
    : QDialog(parent), m_settings(settings) {
    
    setWindowTitle("Настройки");
    setMinimumWidth(400);
    
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    QTabWidget* tabs = new QTabWidget;
    
    QWidget* networkTab = new QWidget;
    setupNetworkTab(networkTab);
    tabs->addTab(networkTab, "🌐 Сеть");
    
    QWidget* appTab = new QWidget;
    setupAppTab(appTab);
    tabs->addTab(appTab, "⚙️ Приложение");
    
    mainLayout->addWidget(tabs);
    
    QDialogButtonBox* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    connect(buttons, &QDialogButtonBox::accepted, this, &SettingsDialog::onAccept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    mainLayout->addWidget(buttons);
}

void SettingsDialog::setupNetworkTab(QWidget* tab) {
    QFormLayout* layout = new QFormLayout(tab);
    
    m_editHost = new QLineEdit(m_settings->serverHost());
    m_editHost->setPlaceholderText("127.0.0.1 или domain.com");
    layout->addRow("IP-адрес сервера:", m_editHost);
    
    m_spinTcpPort = new QSpinBox();
    m_spinTcpPort->setRange(1, 65535);
    m_spinTcpPort->setValue(m_settings->tcpPort());
    layout->addRow("TCP порт:", m_spinTcpPort);
    
    m_spinUdpPort = new QSpinBox();
    m_spinUdpPort->setRange(1, 65535);
    m_spinUdpPort->setValue(m_settings->udpPort());
    layout->addRow("UDP порт:", m_spinUdpPort);
    
    m_checkAutoReconnect = new QCheckBox("Автоматически переподключаться при разрыве");
    m_checkAutoReconnect->setChecked(m_settings->autoReconnect());
    layout->addRow(m_checkAutoReconnect);
    
    m_spinTimeout = new QSpinBox();
    m_spinTimeout->setRange(1000, 60000);
    m_spinTimeout->setSingleStep(500);
    m_spinTimeout->setSuffix(" мс");
    m_spinTimeout->setValue(m_settings->reconnectTimeout());
    layout->addRow("Таймаут переподключения:", m_spinTimeout);
}

void SettingsDialog::setupAppTab(QWidget* tab) {
    QFormLayout* layout = new QFormLayout(tab);
    
    m_comboTheme = new QComboBox();
    m_comboTheme->addItems({"Светлая", "Тёмная"});
    m_comboTheme->setCurrentText(m_settings->theme() == "dark" ? "Тёмная" : "Светлая");
    layout->addRow("Тема оформления:", m_comboTheme);
    
    m_checkRememberMe = new QCheckBox("Запомнить логин при следующем запуске");
    m_checkRememberMe->setChecked(m_settings->rememberMe());
    layout->addRow(m_checkRememberMe);
}

void SettingsDialog::onAccept() {
    QString host = m_editHost->text().trimmed();
    if (host.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "IP-адрес не может быть пустым");
        return;
    }
    
    m_settings->setServerHost(host);
    m_settings->setTcpPort(m_spinTcpPort->value());
    m_settings->setUdpPort(m_spinUdpPort->value());
    m_settings->setAutoReconnect(m_checkAutoReconnect->isChecked());
    m_settings->setReconnectTimeout(m_spinTimeout->value());
    m_settings->setTheme(m_comboTheme->currentText() == "Тёмная" ? "dark" : "light");
    m_settings->setRememberMe(m_checkRememberMe->isChecked());
    
    m_settings->save();
    accept();
}