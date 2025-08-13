#ifndef STOREWINDOW_H
#define STOREWINDOW_H

#include <QWidget>
#include <QTimer>
#include <string.h>

using namespace std;

namespace Ui {
class StoreWindow;
}

class StoreWindow : public QWidget
{
    Q_OBJECT

public:
    explicit StoreWindow(QWidget *parent = nullptr);
    ~StoreWindow();

    void Init();
    void OpenStore(int answer_no, int target_pos, string str[4]);
    int choice_num; //有多少个选项
    int target_pos; //商店在楼层中的位置
    int wrong_res;
    Ui::StoreWindow *ui;

protected:
    void keyPressEvent(QKeyEvent *event);

private:

    int border_color_it;
    int choose_no; //选择了第几项
    int answer_no;
    string str[4];

//    int target_pos;

    const string BorderColor[6] = {"FFFFFF", "CCCCCC", "999999", "666666", "999999", "CCCCCC"};
    QTimer* BorderColorTimer;

public slots:
    void OnColorTimerTriggered();
};

extern StoreWindow* wstore;

#endif // STOREWINDOW_H
