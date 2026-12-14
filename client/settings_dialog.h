#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QCheckBox>
#include <QComboBox>
#include <QTabWidget>
#include <QPushButton>
#include "settings_manager.h"

class SettingsDialog : public QDialog {
    Q_OBJECT
public:
    explicit SettingsDialog(SettingsManager* settings, QWidget* parent = nullptr);

private slots:
    void onAccept();

private:
    void setupNetworkTab(QWidget* tab);
    void setupAppTab(QWidget* tab);
    
    SettingsManager* m_settings;
    
    // Вкладка "Сеть"
    QLineEdit* m_editHost;
    QSpinBox* m_spinTcpPort;
    QSpinBox* m_spinUdpPort;
    QCheckBox* m_checkAutoReconnect;
    QSpinBox* m_spinTimeout;
    
    // Вкладка "Приложение"
    QComboBox* m_comboTheme;
    QCheckBox* m_checkRememberMe;
};