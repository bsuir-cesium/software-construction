#ifndef LOGIN_WIDGET_HPP
#define LOGIN_WIDGET_HPP

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include "../include/client.hpp"

class LoginWidget : public QWidget {
    Q_OBJECT

public:
    explicit LoginWidget(Client* client, QWidget* parent = nullptr);
    void resetForm();

signals:
    void loginSuccessful();

private slots:
    void onLoginClicked();
    void onRegisterClicked();
    void onResponseReceived(const QJsonObject& response);
    void onError(const QString& message);
    void onConnected();
    void onDisconnected();

private:
    void showError(const QString& message);
    void clearError();

    Client* client_;
    QLineEdit* usernameEdit_;
    QLineEdit* passwordEdit_;
    QPushButton* loginButton_;
    QPushButton* registerButton_;
    QLabel* errorLabel_;
    QLabel* statusLabel_;
    QVBoxLayout* mainLayout_;
};

#endif // LOGIN_WIDGET_HPP
