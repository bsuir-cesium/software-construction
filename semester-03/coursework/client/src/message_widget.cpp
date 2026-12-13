#include "../include/message_widget.hpp"

MessageWidget::MessageWidget(const QString& messageId, const QString& sender,
                             const QString& content, qint64 timestamp,
                             bool isOwnMessage, QWidget* parent)
    : QWidget(parent)
    , messageId_(messageId)
{
    setStyleSheet(
        "QWidget { background-color: white; border-radius: 8px; padding: 10px; }"
        "QLabel { color: #333; }"
        "QPushButton { padding: 5px 10px; background-color: #dc2626; color: white; border: none; border-radius: 4px; font-size: 12px; }"
        "QPushButton:hover { background-color: #b91c1c; }"
    );

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(5);
    mainLayout->setContentsMargins(10, 10, 10, 10);

    QHBoxLayout* headerLayout = new QHBoxLayout();

    senderLabel_ = new QLabel(sender, this);
    senderLabel_->setStyleSheet("font-weight: bold; color: #8B5CF6; font-size: 14px;");
    headerLayout->addWidget(senderLabel_);

    QDateTime dateTime = QDateTime::fromSecsSinceEpoch(timestamp);
    timeLabel_ = new QLabel(dateTime.toString("hh:mm"), this);
    timeLabel_->setStyleSheet("color: #999; font-size: 12px;");
    headerLayout->addWidget(timeLabel_);
    headerLayout->addStretch();

    if (isOwnMessage) {
        deleteButton_ = new QPushButton("Delete", this);
        headerLayout->addWidget(deleteButton_);
        connect(deleteButton_, &QPushButton::clicked, this, &MessageWidget::onDeleteClicked);
    }

    mainLayout->addLayout(headerLayout);

    contentLabel_ = new QLabel(content, this);
    contentLabel_->setStyleSheet("color: #333; font-size: 14px; padding: 5px 0;");
    contentLabel_->setWordWrap(true);
    mainLayout->addWidget(contentLabel_);
}

void MessageWidget::onDeleteClicked() {
    emit deleteRequested(messageId_);
}
