#ifndef MESSAGE_WIDGET_HPP
#define MESSAGE_WIDGET_HPP

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QDateTime>

class MessageWidget : public QWidget {
    Q_OBJECT

public:
    explicit MessageWidget(const QString& messageId, const QString& sender,
                          const QString& content, qint64 timestamp,
                          bool isOwnMessage, QWidget* parent = nullptr);

    QString getMessageId() const { return messageId_; }

signals:
    void deleteRequested(const QString& messageId);

private slots:
    void onDeleteClicked();

private:
    QString messageId_;
    QLabel* senderLabel_;
    QLabel* contentLabel_;
    QLabel* timeLabel_;
    QPushButton* deleteButton_;
};

#endif // MESSAGE_WIDGET_HPP
