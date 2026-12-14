#pragma once
#include <QObject>
#include <QSettings>
#include <QString>

class SettingsManager : public QObject {
    Q_OBJECT
public:
    explicit SettingsManager(QObject* parent = nullptr);
    
    void load();
    void save();
    
    // Сеть
    QString serverHost() const { return m_serverHost; }
    void setServerHost(const QString& host);
    
    quint16 tcpPort() const { return m_tcpPort; }
    void setTcpPort(quint16 port);
    
    quint16 udpPort() const { return m_udpPort; }
    void setUdpPort(quint16 port);
    
    bool autoReconnect() const { return m_autoReconnect; }
    void setAutoReconnect(bool enabled);
    
    int reconnectTimeout() const { return m_reconnectTimeout; }
    void setReconnectTimeout(int ms);
    
    // Приложение
    QString theme() const { return m_theme; }
    void setTheme(const QString& theme);
    
    int logLevel() const { return m_logLevel; }
    void setLogLevel(int level);
    
    bool rememberMe() const { return m_rememberMe; }
    void setRememberMe(bool enabled);
    
    QString savedLogin() const;
    void setSavedLogin(const QString& login);

signals:
    void settingsChanged();

private:
    QSettings* m_settings;
    
    QString m_serverHost;
    quint16 m_tcpPort;
    quint16 m_udpPort;
    bool m_autoReconnect;
    int m_reconnectTimeout;
    QString m_theme;
    int m_logLevel;
    bool m_rememberMe;
};