#include <QApplication>
#include <QMainWindow>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QWidget>
#include "../include/client.hpp"
#include "../include/login_widget.hpp"
#include "../include/chat_list_widget.hpp"
#include "../include/chat_view_widget.hpp"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("TCP Messenger Client");

    QMainWindow mainWindow;
    mainWindow.setWindowTitle("TCP Messenger");
    mainWindow.setMinimumSize(800, 600);
    mainWindow.setStyleSheet("QMainWindow { background-color: #f5f5f5; }");

    QWidget* centralWidget = new QWidget(&mainWindow);
    mainWindow.setCentralWidget(centralWidget);

    QVBoxLayout* layout = new QVBoxLayout(centralWidget);
    layout->setContentsMargins(0, 0, 0, 0);

    QStackedWidget* stackedWidget = new QStackedWidget(centralWidget);
    layout->addWidget(stackedWidget);

    Client* client = new Client(&mainWindow);

    LoginWidget* loginWidget = new LoginWidget(client, stackedWidget);
    ChatListWidget* chatListWidget = new ChatListWidget(client, stackedWidget);
    ChatViewWidget* chatViewWidget = new ChatViewWidget(client, stackedWidget);

    stackedWidget->addWidget(loginWidget);
    stackedWidget->addWidget(chatListWidget);
    stackedWidget->addWidget(chatViewWidget);

    stackedWidget->setCurrentWidget(loginWidget);

    QObject::connect(loginWidget, &LoginWidget::loginSuccessful, [&]() {
        stackedWidget->setCurrentWidget(chatListWidget);
        chatListWidget->refreshChatList();
    });

    QObject::connect(chatListWidget, &ChatListWidget::chatSelected, [&](const QString& chatId, const QString& creator) {
        chatViewWidget->setChatId(chatId, creator);
        stackedWidget->setCurrentWidget(chatViewWidget);
    });

    QObject::connect(chatListWidget, &ChatListWidget::logoutRequested, [&]() {
        chatViewWidget->clearChat();
        chatListWidget->clearChatList();
        loginWidget->resetForm();
        client->disconnectFromServer();
        stackedWidget->setCurrentWidget(loginWidget);
    });

    QObject::connect(chatViewWidget, &ChatViewWidget::backRequested, [&]() {
        chatViewWidget->clearChat();
        stackedWidget->setCurrentWidget(chatListWidget);
        chatListWidget->refreshChatList();
    });

    mainWindow.show();

    return app.exec();
}
