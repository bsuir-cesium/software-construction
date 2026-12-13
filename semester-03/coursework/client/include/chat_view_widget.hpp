#ifndef CHAT_VIEW_WIDGET_HPP
#define CHAT_VIEW_WIDGET_HPP

#include <QWidget>
#include <QScrollArea>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QListWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include "../include/client.hpp"
#include "../include/message_widget.hpp"

class ChatViewWidget : public QWidget {
    Q_OBJECT

public:
    explicit ChatViewWidget(Client* client, QWidget* parent = nullptr);
    void setChatId(const QString& chatId, const QString& creator = QString());
    void clearChat();

signals:
    void backRequested();

private slots:
    void onSendClicked();
    void onMessageEntered();
    void onDeleteMessageRequested(const QString& messageId);
    void onLeaveChatClicked();
    void onDeleteChatClicked();
    void onResponseReceived(const QJsonObject& response);
    void onError(const QString& message);

private:
    void setupUI();
    void refreshMessages();
    void refreshMembers();
    void updateMessages(const QJsonArray& messages);
    void updateMembers(const QJsonArray& members);
    bool isChatAdmin();

    Client* client_;
    QString currentChatId_;
    QString chatCreator_;
    QWidget* messagesContainer_;
    QVBoxLayout* messagesLayout_;
    QScrollArea* scrollArea_;
    QLineEdit* messageInput_;
    QPushButton* sendButton_;
    QPushButton* leaveButton_;
    QPushButton* deleteChatButton_;
    QPushButton* backButton_;
    QListWidget* membersList_;
    QLabel* statusLabel_;
    QMap<QString, MessageWidget*> messageWidgets_;
};

#endif // CHAT_VIEW_WIDGET_HPP
