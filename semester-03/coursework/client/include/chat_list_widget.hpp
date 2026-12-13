#ifndef CHAT_LIST_WIDGET_HPP
#define CHAT_LIST_WIDGET_HPP

#include <QWidget>
#include <QListWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QDialog>
#include "../include/client.hpp"

class ChatListWidget : public QWidget {
    Q_OBJECT

public:
    explicit ChatListWidget(Client* client, QWidget* parent = nullptr);

signals:
    void chatSelected(const QString& chatId, const QString& creator);
    void logoutRequested();

public slots:
    void refreshChatList();
    void clearChatList();

private slots:
    void onCreateChatClicked();
    void onJoinChatClicked();
    void onChatItemDoubleClicked(QListWidgetItem* item);
    void onResponseReceived(const QJsonObject& response);
    void onError(const QString& message);

private:
    void setupUI();
    void showCreateChatDialog();
    void showJoinChatDialog();

    Client* client_;
    QListWidget* chatList_;
    QPushButton* createButton_;
    QPushButton* joinButton_;
    QPushButton* logoutButton_;
    QLabel* statusLabel_;
    QVBoxLayout* mainLayout_;
};

#endif // CHAT_LIST_WIDGET_HPP
