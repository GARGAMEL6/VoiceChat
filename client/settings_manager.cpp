#include "settings_manager.h"
#include <QCoreApplication>
#include <QDir>
#include <QDebug>

SettingsManager::SettingsManager(QObject* parent) 
    : QObject(parent) {
    // Используем INI-файл рядом с exe (кроссплатформенно)
    QString configPath = QDir::cleanPath(
        QCoreApplication::applicationDirPath() + "/settings.ini"
    );
    m_settings = new QSettings(configPath, QSettings::IniFormat, this);
}

void SettingsManager::load() {
    m_serverHost = m_settings->value("network/host", "127.0.0.1").toString();
    m_tcpPort = m_settings->value("network/tcp_port", 9000).toUInt();
    m_udpPort = m_settings->value("network/udp_port", 9001).toUInt();
    m_autoReconnect = m_settings->value("network/auto_reconnect", true).toBool();
    m_reconnectTimeout = m_settings->value("network/reconnect_timeout", 5000).toInt();
    
    m_theme = m_settings->value("app/theme", "light").toString();
    m_logLevel = m_settings->value("app/log_level", 1).toInt();
    m_rememberMe = m_settings->value("app/remember_me", false).toBool();
    
    qDebug() << "[SETTINGS] Loaded: host=" << m_serverHost 
             << "tcp=" << m_tcpPort << "udp=" << m_udpPort;
}

void SettingsManager::save() {
    m_settings->setValue("network/host", m_serverHost);
    m_settings->setValue("network/tcp_port", m_tcpPort);
    m_settings->setValue("network/udp_port", m_udpPort);
    m_settings->setValue("network/auto_reconnect", m_autoReconnect);
    m_settings->setValue("network/reconnect_timeout", m_reconnectTimeout);
    
    m_settings->setValue("app/theme", m_theme);
    m_settings->setValue("app/log_level", m_logLevel);
    m_settings->setValue("app/remember_me", m_rememberMe);
    
    m_settings->sync();
    emit settingsChanged();
}

void SettingsManager::setServerHost(const QString& host) { m_serverHost = host; }
void SettingsManager::setTcpPort(quint16 port) { m_tcpPort = port; }
void SettingsManager::setUdpPort(quint16 port) { m_udpPort = port; }
void SettingsManager::setAutoReconnect(bool enabled) { m_autoReconnect = enabled; }
void SettingsManager::setReconnectTimeout(int ms) { m_reconnectTimeout = ms; }
void SettingsManager::setTheme(const QString& theme) { m_theme = theme; }
void SettingsManager::setLogLevel(int level) { m_logLevel = level; }
void SettingsManager::setRememberMe(bool enabled) { m_rememberMe = enabled; }

QString SettingsManager::savedLogin() const {
    return m_settings->value("app/saved_login", "").toString();
}

void SettingsManager::setSavedLogin(const QString& login) {
    m_settings->setValue("app/saved_login", login);
    m_settings->sync();
}