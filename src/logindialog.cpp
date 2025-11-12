#include "logindialog.hpp"
#include <QVBoxLayout>
#include <QLabel>
#include <QMessageBox>

LoginDialog::LoginDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle("Login");

    m_usernameEdit = new QLineEdit;
    m_usernameEdit->setPlaceholderText("Username");
    m_passwordEdit = new QLineEdit;
    m_passwordEdit->setPlaceholderText("Password");
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_loginButton = new QPushButton("Login");

    QVBoxLayout *layout = new QVBoxLayout;
    layout->addWidget(new QLabel("Please enter your credentials:"));
    layout->addWidget(m_usernameEdit);
    layout->addWidget(m_passwordEdit);
    layout->addWidget(m_loginButton);
    setLayout(layout);

    connect(m_loginButton, &QPushButton::clicked, this, &LoginDialog::handleLogin);
}

void LoginDialog::handleLogin() {
    if (m_usernameEdit->text() == "admin" && m_passwordEdit->text() == "admin") {
        accept();
    } else {
        QMessageBox::warning(this, "Login Failed", "Invalid username or password.");
    }
}
