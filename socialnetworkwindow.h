#ifndef SOCIALNETWORKWINDOW_H
#define SOCIALNETWORKWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include "network.h"
#include "post.h"
#include "user.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class SocialNetworkWindow;
}
QT_END_NAMESPACE

class SocialNetworkWindow : public QMainWindow
{
    Q_OBJECT

public:
    SocialNetworkWindow(QWidget *parent = nullptr);
    ~SocialNetworkWindow();

private slots:
    void onLoginPressed();
    void onFriendCellPressed(int row, int column);
    void onMyProfilePressed();
    void onAddFriendPressed();
    void onPostButtonPressed();
    void onLikeButtonPressed(int i);
    void onBackButtonPressed();
    void onSearchButtonPressed();
private:
    Ui::SocialNetworkWindow *ui;

    Network network;

    User* loggedIn = nullptr;

    User* current = nullptr;

    User* prev = nullptr;

    void display();

    QVector<QPushButton*> likeButtons;

    std::vector<Post*> recentPostsVector;
};
#endif // SOCIALNETWORKWINDOW_H
