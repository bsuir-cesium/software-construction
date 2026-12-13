#include "../include/chat_view_widget.hpp"
#include <QMessageBox>
#include <QScrollBar>
#include <QColor>
#include <QSet>
#include <QJsonArray>
#include <QTimer>

ChatViewWidget::ChatViewWidget(Client* client, QWidget* parent)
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
        "QListWidget { background-color: white; border: 1px solid #e0e0e0; border-radius: 4px; }"
        "QListWidget::item { color: black; }"
        "QListWidget::item:selected { background-color: #8B5CF6; color: white; }"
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

    connect(client_, &Client::responseReceived, this, &ChatViewWidget::onResponseReceived);
    connect(client_, &Client::error, this, &ChatViewWidget::onError);
}

void ChatViewWidget::setupUI() {
    QHBoxLayout* mainLayout = new QHBoxLayout(this);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(10, 10, 10, 10);

    QVBoxLayout* leftLayout = new QVBoxLayout();
    leftLayout->setSpacing(10);

    QHBoxLayout* headerLayout = new QHBoxLayout();
    backButton_ = new QPushButton("← Back", this);
    leaveButton_ = new QPushButton("Leave Chat", this);
    deleteChatButton_ = new QPushButton("Delete Chat", this);
    deleteChatButton_->setStyleSheet("background-color: #dc2626;");
    deleteChatButton_->hide();

    headerLayout->addWidget(backButton_);
    headerLayout->addStretch();
    headerLayout->addWidget(leaveButton_);
    headerLayout->addWidget(deleteChatButton_);

    leftLayout->addLayout(headerLayout);

    scrollArea_ = new QScrollArea(this);
    scrollArea_->setWidgetResizable(true);
    scrollArea_->setStyleSheet(
        "QScrollArea { border: 1px solid #e0e0e0; border-radius: 4px; background-color: white; }"
        "QScrollBar:vertical { background: #f0f0f0; width: 12px; border-radius: 6px; }"
        "QScrollBar::handle:vertical { background: #c0c0c0; min-height: 20px; border-radius: 6px; }"
        "QScrollBar::handle:vertical:hover { background: #a0a0a0; }"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0px; }"
    );

    messagesContainer_ = new QWidget();
    messagesLayout_ = new QVBoxLayout(messagesContainer_);
    messagesLayout_->setAlignment(Qt::AlignTop);
    messagesLayout_->setSpacing(10);
    messagesLayout_->setContentsMargins(15, 15, 15, 15);

    scrollArea_->setWidget(messagesContainer_);
    leftLayout->addWidget(scrollArea_);

    QHBoxLayout* inputLayout = new QHBoxLayout();
    messageInput_ = new QLineEdit(this);
    messageInput_->setPlaceholderText("Type a message...");
    sendButton_ = new QPushButton("Send", this);

    inputLayout->addWidget(messageInput_);
    inputLayout->addWidget(sendButton_);

    leftLayout->addLayout(inputLayout);

    statusLabel_ = new QLabel("", this);
    statusLabel_->setStyleSheet("color: #666; padding: 5px;");
    leftLayout->addWidget(statusLabel_);

    mainLayout->addLayout(leftLayout, 3);

    QVBoxLayout* rightLayout = new QVBoxLayout();
    QLabel* membersLabel = new QLabel("Members", this);
    membersLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #8B5CF6;");
    rightLayout->addWidget(membersLabel);

    membersList_ = new QListWidget(this);
    membersList_->setMaximumWidth(200);
    rightLayout->addWidget(membersList_);

    mainLayout->addLayout(rightLayout, 1);

    connect(backButton_, &QPushButton::clicked, this, &ChatViewWidget::backRequested);
    connect(leaveButton_, &QPushButton::clicked, this, &ChatViewWidget::onLeaveChatClicked);
    connect(deleteChatButton_, &QPushButton::clicked, this, &ChatViewWidget::onDeleteChatClicked);
    connect(sendButton_, &QPushButton::clicked, this, &ChatViewWidget::onSendClicked);
    connect(messageInput_, &QLineEdit::returnPressed, this, &ChatViewWidget::onMessageEntered);
}

void ChatViewWidget::setChatId(const QString& chatId, const QString& creator) {
    currentChatId_ = chatId;
    chatCreator_ = creator;
    clearChat();
    refreshMessages();
    refreshMembers();

    if (isChatAdmin()) {
        deleteChatButton_->show();
        leaveButton_->hide();
    } else {
        deleteChatButton_->hide();
        leaveButton_->show();
    }
}

void ChatViewWidget::clearChat() {
    qDeleteAll(messageWidgets_);
    messageWidgets_.clear();
    membersList_->clear();
    statusLabel_->setText("");
    deleteChatButton_->hide();
}

void ChatViewWidget::onSendClicked() {
    QString content = messageInput_->text().trimmed();
    if (content.isEmpty() || currentChatId_.isEmpty()) {
        return;
    }

    client_->sendMessage(currentChatId_, content);
    messageInput_->clear();
}

void ChatViewWidget::onMessageEntered() {
    onSendClicked();
}

void ChatViewWidget::onDeleteMessageRequested(const QString& messageId) {
    int ret = QMessageBox::question(this, "Delete Message",
        "Are you sure you want to delete this message?",
        QMessageBox::Yes | QMessageBox::No);

    if (ret == QMessageBox::Yes) {
        client_->deleteMessage(messageId);
    }
}

void ChatViewWidget::onLeaveChatClicked() {
    if (currentChatId_.isEmpty()) {
        return;
    }

    int ret = QMessageBox::question(this, "Leave Chat",
        "Are you sure you want to leave this chat?",
        QMessageBox::Yes | QMessageBox::No);

    if (ret == QMessageBox::Yes) {
        client_->leaveChat(currentChatId_);
    }
}

void ChatViewWidget::onDeleteChatClicked() {
    if (currentChatId_.isEmpty()) {
        return;
    }

    int ret = QMessageBox::question(this, "Delete Chat",
        "Are you sure you want to delete this chat? This action cannot be undone.",
        QMessageBox::Yes | QMessageBox::No);

    if (ret == QMessageBox::Yes) {
        client_->deleteChat(currentChatId_);
    }
}

void ChatViewWidget::refreshMessages() {
    if (currentChatId_.isEmpty()) {
        return;
    }
    client_->listMessages(currentChatId_);
}

void ChatViewWidget::refreshMembers() {
    if (currentChatId_.isEmpty()) {
        return;
    }
    client_->listMembers(currentChatId_);
}

void ChatViewWidget::onResponseReceived(const QJsonObject& response) {
    QString type = response["type"].toString();
    bool success = response["success"].toBool(false);

    if (type == "list_messages" && success) {
        QJsonArray messages = response["messages"].toArray();
        updateMessages(messages);
        statusLabel_->setText(QString("Loaded %1 message(s)").arg(messages.size()));
    } else if (type == "list_members" && success) {
        QJsonArray members = response["members"].toArray();
        updateMembers(members);
    } else if (type == "send_message" && success) {
        statusLabel_->setText("Message sent");
    } else if (type == "delete_message" && success) {
        refreshMessages();
    } else if (type == "new_message") {
        QString chatId = response["chat_id"].toString();
        if (chatId == currentChatId_) {
            QJsonObject messageObj = response["message"].toObject();
            QString messageId = messageObj["message_id"].toString();
            QString sender = messageObj["sender"].toString();
            QString content = messageObj["content"].toString();
            qint64 timestamp = messageObj["timestamp"].toVariant().toLongLong();

            if (!messageWidgets_.contains(messageId)) {
                QString currentUsername = client_->getUsername();
                bool isOwn = (sender == currentUsername);

                MessageWidget* widget = new MessageWidget(messageId, sender, content, timestamp, isOwn, messagesContainer_);
                connect(widget, &MessageWidget::deleteRequested, this, &ChatViewWidget::onDeleteMessageRequested);
                messageWidgets_[messageId] = widget;
                messagesLayout_->addWidget(widget);

                QTimer::singleShot(100, [this]() {
                    scrollArea_->verticalScrollBar()->setValue(scrollArea_->verticalScrollBar()->maximum());
                });
            }
        }
    } else if (type == "message_deleted") {
        QString chatId = response["chat_id"].toString();
        if (chatId == currentChatId_) {
            QString messageId = response["message_id"].toString();
            if (messageWidgets_.contains(messageId)) {
                MessageWidget* widget = messageWidgets_.take(messageId);
                messagesLayout_->removeWidget(widget);
                delete widget;
            }
        }
    } else if (type == "member_left") {
        QString chatId = response["chat_id"].toString();
        if (chatId == currentChatId_) {
            refreshMembers();
        }
    } else if (type == "leave_chat" && success) {
        QMessageBox::information(this, "Left Chat", "You have left the chat.");
        emit backRequested();
    } else if (type == "delete_chat" && success) {
        QMessageBox::information(this, "Chat Deleted", "The chat has been deleted.");
        emit backRequested();
    } else if (type == "error" || (response.contains("success") && !success)) {
        QString errorMsg = response["message"].toString();
        if (errorMsg.isEmpty()) {
            errorMsg = "Unknown error occurred";
        }
        statusLabel_->setText("Error: " + errorMsg);
        if (errorMsg.contains("Not a member")) {
            emit backRequested();
        }
    }
}

void ChatViewWidget::onError(const QString& message) {
    statusLabel_->setText("Error: " + message);
}

void ChatViewWidget::updateMessages(const QJsonArray& messages) {
    QString currentUsername = client_->getUsername();
    bool scrollToBottom = scrollArea_->verticalScrollBar()->value() >=
                         scrollArea_->verticalScrollBar()->maximum() - 50;

    QSet<QString> currentMessageIds;
    for (const QJsonValue& msgValue : messages) {
        QJsonObject msg = msgValue.toObject();
        QString messageId = msg["message_id"].toString();
        currentMessageIds.insert(messageId);

        if (!messageWidgets_.contains(messageId)) {
            QString sender = msg["sender"].toString();
            QString content = msg["content"].toString();
            qint64 timestamp = msg["timestamp"].toVariant().toLongLong();
            bool isOwn = (sender == currentUsername);

            MessageWidget* widget = new MessageWidget(messageId, sender, content, timestamp, isOwn, messagesContainer_);
            connect(widget, &MessageWidget::deleteRequested, this, &ChatViewWidget::onDeleteMessageRequested);
            messageWidgets_[messageId] = widget;
            messagesLayout_->addWidget(widget);
        }
    }

    QList<QString> toRemove;
    for (auto it = messageWidgets_.begin(); it != messageWidgets_.end(); ++it) {
        if (!currentMessageIds.contains(it.key())) {
            toRemove.append(it.key());
        }
    }

    for (const QString& id : toRemove) {
        MessageWidget* widget = messageWidgets_.take(id);
        messagesLayout_->removeWidget(widget);
        delete widget;
    }

    if (scrollToBottom) {
        QTimer::singleShot(100, [this]() {
            scrollArea_->verticalScrollBar()->setValue(scrollArea_->verticalScrollBar()->maximum());
        });
    }
}

void ChatViewWidget::updateMembers(const QJsonArray& members) {
    membersList_->clear();
    QString currentUsername = client_->getUsername();

    for (const QJsonValue& memberValue : members) {
        QString member = memberValue.toString();
        QString displayText = member;

        if (member == currentUsername) {
            displayText += " (You)";
        }
        if (member == chatCreator_) {
            displayText += " [Admin]";
        }

        QListWidgetItem* item = new QListWidgetItem(displayText, membersList_);

        if (member == currentUsername) {
            item->setForeground(QColor("#8B5CF6"));
        } else if (member == chatCreator_) {
            item->setForeground(QColor("#dc2626"));
        }
    }

    if (isChatAdmin()) {
        deleteChatButton_->show();
    } else {
        deleteChatButton_->hide();
    }
}

bool ChatViewWidget::isChatAdmin() {
    return chatCreator_ == client_->getUsername();
}
