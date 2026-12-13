#include "../include/chat_list_widget.hpp"
#include <QMessageBox>
#include <QInputDialog>
#include <QDateTime>
#include <QJsonArray>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>

ChatListWidget::ChatListWidget(Client* client, QWidget* parent)
    : QWidget(parent)
    , client_(client)
{
    setStyleSheet(
        "QWidget { background-color: #f5f5f5; }"
        "QListWidget { background-color: white; border: 1px solid #e0e0e0; border-radius: 4px; padding: 5px; }"
        "QListWidget::item { padding: 12px; border-bottom: 1px solid #f0f0f0; color: black; }"
        "QListWidget::item:hover { background-color: #f9f9f9; }"
        "QListWidget::item:selected { background-color: #8B5CF6; color: white; }"
        "QPushButton { padding: 10px 20px; background-color: #8B5CF6; color: white; border: none; border-radius: 4px; font-size: 14px; font-weight: bold; }"
        "QPushButton:hover { background-color: #7C3AED; }"
        "QPushButton:pressed { background-color: #6D28D9; }"
        "QLabel { color: #333; }"
        "QScrollBar:vertical { background: #f0f0f0; width: 12px; border-radius: 6px; }"
        "QScrollBar::handle:vertical { background: #c0c0c0; min-height: 20px; border-radius: 6px; }"
        "QScrollBar::handle:vertical:hover { background: #a0a0a0; }"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0px; }"
        "QScrollBar:horizontal { background: #f0f0f0; height: 12px; border-radius: 6px; }"
        "QScrollBar::handle:horizontal { background: #c0c0c0; min-width: 20px; border-radius: 6px; }"
        "QScrollBar::handle:horizontal:hover { background: #a0a0a0; }"
        "QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal { width: 0px; }"
    );

    setupUI();

    connect(client_, &Client::responseReceived, this, &ChatListWidget::onResponseReceived);
    connect(client_, &Client::error, this, &ChatListWidget::onError);
}

void ChatListWidget::setupUI() {
    mainLayout_ = new QVBoxLayout(this);
    mainLayout_->setSpacing(15);
    mainLayout_->setContentsMargins(20, 20, 20, 20);

    QLabel* titleLabel = new QLabel("Your Chats", this);
    titleLabel->setStyleSheet("font-size: 20px; font-weight: bold; color: #8B5CF6;");
    mainLayout_->addWidget(titleLabel);

    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(10);

    createButton_ = new QPushButton("Create Chat", this);
    joinButton_ = new QPushButton("Join Chat", this);
    logoutButton_ = new QPushButton("Logout", this);

    buttonLayout->addWidget(createButton_);
    buttonLayout->addWidget(joinButton_);
    buttonLayout->addStretch();
    buttonLayout->addWidget(logoutButton_);

    mainLayout_->addLayout(buttonLayout);

    chatList_ = new QListWidget(this);
    chatList_->setAlternatingRowColors(true);
    mainLayout_->addWidget(chatList_);

    statusLabel_ = new QLabel("", this);
    statusLabel_->setStyleSheet("color: #666; padding: 5px;");
    mainLayout_->addWidget(statusLabel_);

    connect(createButton_, &QPushButton::clicked, this, &ChatListWidget::onCreateChatClicked);
    connect(joinButton_, &QPushButton::clicked, this, &ChatListWidget::onJoinChatClicked);
    connect(logoutButton_, &QPushButton::clicked, this, &ChatListWidget::logoutRequested);
    connect(chatList_, &QListWidget::itemDoubleClicked, this, &ChatListWidget::onChatItemDoubleClicked);
}

void ChatListWidget::refreshChatList() {
    if (!client_->isConnected()) {
        statusLabel_->setText("Not connected to server");
        return;
    }
    statusLabel_->setText("Loading chats...");
    client_->listChats();
}

void ChatListWidget::clearChatList() {
    chatList_->clear();
    statusLabel_->setText("");
}

void ChatListWidget::onCreateChatClicked() {
    showCreateChatDialog();
}

void ChatListWidget::onJoinChatClicked() {
    showJoinChatDialog();
}

void ChatListWidget::onChatItemDoubleClicked(QListWidgetItem* item) {
    QString chatId = item->data(Qt::UserRole).toString();
    QString creator = item->data(Qt::UserRole + 1).toString();
    if (!chatId.isEmpty()) {
        emit chatSelected(chatId, creator);
    }
}

void ChatListWidget::onResponseReceived(const QJsonObject& response) {
    QString type = response["type"].toString();
    bool success = response["success"].toBool(false);

    if (type == "list_chats" && success) {
        chatList_->clear();
        QJsonArray chats = response["chats"].toArray();

        if (chats.isEmpty()) {
            statusLabel_->setText("No chats yet. Create or join a chat to get started.");
        } else {
            statusLabel_->setText(QString("Found %1 chat(s)").arg(chats.size()));

            for (const QJsonValue& chatValue : chats) {
                QJsonObject chat = chatValue.toObject();
                QString chatId = chat["chat_id"].toString();
                QString secretCode = chat["secret_code"].toString();
                QString creator = chat["creator"].toString();
                qint64 createdAt = chat["created_at"].toVariant().toLongLong();

                QDateTime dateTime = QDateTime::fromSecsSinceEpoch(createdAt);
                QString dateStr = dateTime.toString("yyyy-MM-dd hh:mm");

                QString itemText = QString("Chat: %1\nCreator: %2 | Created: %3")
                                  .arg(secretCode)
                                  .arg(creator)
                                  .arg(dateStr);

                QListWidgetItem* item = new QListWidgetItem(itemText, chatList_);
                item->setData(Qt::UserRole, chatId);
                item->setData(Qt::UserRole + 1, creator);
            }
        }
    } else if (type == "create_chat" && success) {
        QJsonObject data = response["data"].toObject();
        QString chatId = data["chat_id"].toString();
        QString secretCode = data["secret_code"].toString();

        QMessageBox::information(this, "Chat Created",
            QString("Chat created successfully!\n\nSecret Code: %1\n\nShare this code with others to join the chat.")
            .arg(secretCode));
        refreshChatList();
    } else if (type == "join_chat" && success) {
        QMessageBox::information(this, "Joined Chat", "Successfully joined the chat!");
        refreshChatList();
    } else if (type == "error" || (response.contains("success") && !success)) {
        QString errorMsg = response["message"].toString();
        if (errorMsg.isEmpty()) {
            errorMsg = "Unknown error occurred";
        }
        QMessageBox::warning(this, "Error", errorMsg);
        statusLabel_->setText("Error: " + errorMsg);
    }
}

void ChatListWidget::onError(const QString& message) {
    if (isVisible()) {
        QMessageBox::critical(this, "Connection Error", message);
    }
    statusLabel_->setText("Connection error: " + message);
}

void ChatListWidget::showCreateChatDialog() {
    client_->createChat();
}

void ChatListWidget::showJoinChatDialog() {
    QDialog dialog(this);
    dialog.setWindowTitle("Join Chat");
    dialog.setStyleSheet(
        "QDialog { background-color: #f5f5f5; }"
        "QLabel { color: #333; }"
        "QLineEdit { padding: 8px; border: 2px solid #e0e0e0; border-radius: 4px; font-size: 14px; color: black; background-color: white; }"
        "QLineEdit:focus { border-color: #8B5CF6; }"
        "QPushButton { padding: 8px 16px; background-color: #8B5CF6; color: white; border: none; border-radius: 4px; font-size: 14px; font-weight: bold; }"
        "QPushButton:hover { background-color: #7C3AED; }"
        "QPushButton:pressed { background-color: #6D28D9; }"
    );

    QFormLayout layout(&dialog);
    QLineEdit* input = new QLineEdit(&dialog);
    input->setPlaceholderText("Enter secret code");
    layout.addRow("Secret code:", input);

    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    layout.addRow(&buttonBox);

    if (dialog.exec() == QDialog::Accepted) {
        QString secretCode = input->text().trimmed();
        if (secretCode.isEmpty()) {
            QMessageBox::warning(this, "Invalid Code", "Secret code cannot be empty.");
        } else {
            client_->joinChat(secretCode);
        }
    }
}
