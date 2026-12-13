#include "../include/login_widget.hpp"
#include <QMessageBox>

LoginWidget::LoginWidget(Client* client, QWidget* parent)
    : QWidget(parent)
    , client_(client)
{
    setStyleSheet(
        "QWidget { background-color: #f5f5f5; }"
        "QLineEdit { padding: 8px; border: 2px solid #e0e0e0; border-radius: 4px; font-size: 14px; color: black; background-color: white; }"
        "QLineEdit:focus { border-color: #8B5CF6; }"
        "QPushButton { padding: 10px 20px; background-color: #8B5CF6; color: white; border: none; border-radius: 4px; font-size: 14px; font-weight: bold; }"
        "QPushButton:hover { background-color: #7C3AED; }"
        "QPushButton:pressed { background-color: #6D28D9; }"
        "QLabel { color: #333; }"
    );

    mainLayout_ = new QVBoxLayout(this);
    mainLayout_->setSpacing(20);
    mainLayout_->setContentsMargins(40, 40, 40, 40);

    QLabel* titleLabel = new QLabel("TCP Messenger", this);
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: #8B5CF6;");
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout_->addWidget(titleLabel);

    QFormLayout* formLayout = new QFormLayout();
    formLayout->setSpacing(15);

    usernameEdit_ = new QLineEdit(this);
    usernameEdit_->setPlaceholderText("Enter username");
    formLayout->addRow("Username:", usernameEdit_);

    passwordEdit_ = new QLineEdit(this);
    passwordEdit_->setPlaceholderText("Enter password");
    passwordEdit_->setEchoMode(QLineEdit::Password);
    formLayout->addRow("Password:", passwordEdit_);

    mainLayout_->addLayout(formLayout);

    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(10);

    loginButton_ = new QPushButton("Login", this);
    registerButton_ = new QPushButton("Register", this);

    buttonLayout->addWidget(loginButton_);
    buttonLayout->addWidget(registerButton_);

    mainLayout_->addLayout(buttonLayout);

    errorLabel_ = new QLabel(this);
    errorLabel_->setStyleSheet("color: #dc2626; padding: 8px;");
    errorLabel_->setWordWrap(true);
    errorLabel_->setAlignment(Qt::AlignCenter);
    errorLabel_->hide();
    mainLayout_->addWidget(errorLabel_);

    statusLabel_ = new QLabel("Connecting to server...", this);
    statusLabel_->setStyleSheet("color: #666; padding: 8px;");
    statusLabel_->setAlignment(Qt::AlignCenter);
    mainLayout_->addWidget(statusLabel_);

    mainLayout_->addStretch();

    connect(loginButton_, &QPushButton::clicked, this, &LoginWidget::onLoginClicked);
    connect(registerButton_, &QPushButton::clicked, this, &LoginWidget::onRegisterClicked);
    connect(client_, &Client::responseReceived, this, &LoginWidget::onResponseReceived);
    connect(client_, &Client::error, this, &LoginWidget::onError);
    connect(client_, &Client::connected, this, &LoginWidget::onConnected);
    connect(client_, &Client::disconnected, this, &LoginWidget::onDisconnected);

    if (client_->isConnected()) {
        statusLabel_->setText("Connected");
        statusLabel_->setStyleSheet("color: #10b981; padding: 8px;");
    } else {
        statusLabel_->setText("Not connected. Click 'Login' to connect.");
        statusLabel_->setStyleSheet("color: #666; padding: 8px;");
    }
}

void LoginWidget::onLoginClicked() {
    QString username = usernameEdit_->text().trimmed();
    QString password = passwordEdit_->text();

    if (username.isEmpty() || password.isEmpty()) {
        showError("Username and password cannot be empty");
        return;
    }

    clearError();
    loginButton_->setEnabled(false);
    registerButton_->setEnabled(false);

    if (!client_->isConnected()) {
        statusLabel_->setText("Connecting...");
        if (!client_->connectToServer()) {
            showError("Failed to connect to server");
            loginButton_->setEnabled(true);
            registerButton_->setEnabled(true);
            statusLabel_->setText("Not connected. Click 'Login' to connect.");
            return;
        }
    }

    statusLabel_->setText("Logging in...");
    client_->login(username, password);
}

void LoginWidget::onRegisterClicked() {
    QString username = usernameEdit_->text().trimmed();
    QString password = passwordEdit_->text();

    if (username.isEmpty() || password.isEmpty()) {
        showError("Username and password cannot be empty");
        return;
    }

    clearError();
    loginButton_->setEnabled(false);
    registerButton_->setEnabled(false);

    if (!client_->isConnected()) {
        statusLabel_->setText("Connecting...");
        if (!client_->connectToServer()) {
            showError("Failed to connect to server");
            loginButton_->setEnabled(true);
            registerButton_->setEnabled(true);
            statusLabel_->setText("Not connected. Click 'Login' to connect.");
            return;
        }
    }

    statusLabel_->setText("Registering...");
    client_->registerUser(username, password);
}

void LoginWidget::onResponseReceived(const QJsonObject& response) {
    QString type = response["type"].toString();
    bool success = response["success"].toBool(false);

    loginButton_->setEnabled(true);
    registerButton_->setEnabled(true);

    if (type == "login" && success) {
        statusLabel_->setText("Login successful!");
        statusLabel_->setStyleSheet("color: #10b981; padding: 8px;");
        emit loginSuccessful();
    } else if (type == "register" && success) {
        statusLabel_->setText("Registration successful! Please login.");
        statusLabel_->setStyleSheet("color: #10b981; padding: 8px;");
        passwordEdit_->clear();
    } else if (type == "error" || (response.contains("success") && !success)) {
        QString errorMsg = response["message"].toString();
        if (errorMsg.isEmpty()) {
            errorMsg = "Unknown error occurred";
        }
        showError(errorMsg);
        statusLabel_->setText("Ready");
        statusLabel_->setStyleSheet("color: #666; padding: 8px;");
    }
}

void LoginWidget::onError(const QString& message) {
    showError(message);
    loginButton_->setEnabled(true);
    registerButton_->setEnabled(true);
    statusLabel_->setText("Connection error");
    statusLabel_->setStyleSheet("color: #dc2626; padding: 8px;");
}

void LoginWidget::onConnected() {
    statusLabel_->setText("Connected");
    statusLabel_->setStyleSheet("color: #10b981; padding: 8px;");
}

void LoginWidget::onDisconnected() {
    statusLabel_->setText("Disconnected. Click 'Login' to reconnect.");
    statusLabel_->setStyleSheet("color: #666; padding: 8px;");
}

void LoginWidget::showError(const QString& message) {
    errorLabel_->setText(message);
    errorLabel_->show();
}

void LoginWidget::clearError() {
    errorLabel_->hide();
    errorLabel_->clear();
}

void LoginWidget::resetForm() {
    usernameEdit_->clear();
    passwordEdit_->clear();
    clearError();
    statusLabel_->setText("Ready");
    statusLabel_->setStyleSheet("color: #666; padding: 8px;");
    loginButton_->setEnabled(true);
    registerButton_->setEnabled(true);
}
