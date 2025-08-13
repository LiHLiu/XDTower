#include "total.h"

StoreWindow* wstore;

StoreWindow::StoreWindow(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::StoreWindow)
{
    ui->setupUi(this);
    Init();

    border_color_it = 0;
    choice_num = 4;
    target_pos = -1;
    choose_no = 0;
    answer_no = 0;
    wrong_res = 3;
}

void StoreWindow::Init()
{
    this->setFocusPolicy(Qt::StrongFocus);

    ui->graphicsView_2->setStyleSheet("border:3px solid #FFFFFF;");
    ui->graphicsView_2->setFocusPolicy(Qt::NoFocus);

    ui->label->setFocusPolicy(Qt::NoFocus);
    ui->label_2->setFocusPolicy(Qt::NoFocus);
    ui->label_3->setFocusPolicy(Qt::NoFocus);
    ui->label_4->setFocusPolicy(Qt::NoFocus);
    ui->label_5->setFocusPolicy(Qt::NoFocus);
    ui->label_6->setFocusPolicy(Qt::NoFocus);
    ui->label_8->setFocusPolicy(Qt::NoFocus);

    ui->label->setWordWrap(true);
    ui->label_2->setWordWrap(true);
    ui->label_3->setWordWrap(true);
    ui->label_4->setWordWrap(true);
    ui->label_5->setWordWrap(true);
    ui->label_6->setWordWrap(true);
    ui->label_8->setWordWrap(true);


    BorderColorTimer = new QTimer();
    connect(BorderColorTimer, SIGNAL(timeout()), this, SLOT(OnColorTimerTriggered()));
    BorderColorTimer->start(100);
}

void StoreWindow::OpenStore(int answer_no, int target_pos, string str[4])
{
    choose_no = 0;
    this -> answer_no = answer_no;
    this -> target_pos = target_pos;
    this -> str[0] = str[0];
    this -> str[1] = str[1];
    this -> str[2] = str[2];
    this -> str[3] = str[3];
    ui->graphicsView_2->setGeometry(20, 430, 660, 70);
}

void StoreWindow::OnColorTimerTriggered()
{
    if (border_color_it <= 4)
        border_color_it++;
    else
        border_color_it = 0;

    ui->graphicsView_2->setStyleSheet(QString::fromStdString("border:3px solid #") + QString::fromStdString(BorderColor[border_color_it]) + QString::fromStdString(";"));
}

void StoreWindow::keyPressEvent(QKeyEvent *event)
{
    if(event->key() == Qt::Key_Up){ //向上
        if (choose_no > 0)
        {
            choose_no -= 1;
            ui->graphicsView_2->setGeometry(20, 430+ 90 * choose_no, 660, 70);
        }
        else
            choose_no = 0;
    }
    else if (event->key() == Qt::Key_Down){ //向下
        if (choose_no <= choice_num - 2)
        {
            choose_no += 1;
            ui->graphicsView_2->setGeometry(20, 430 + 90 * choose_no, 660, 70);
        }
        else
            choose_no = choice_num - 1;
    }
    else if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter || event->key() == Qt::Key_Space){
        handle_store(choose_no, target_pos, answer_no);
        this->close();
        Vars.OperationStatus = 0;
    }
    else if (event->key() == Qt::Key_I){
        if (Vars.store_no == 1)
        {

            if(Braver.gold >= 30)
            {
                bool flag = false;
                if(wrong_res <= 0){
                    ui->label_8->setText("已经拿下了哦~");
                }else{
                    int r = rand()%wrong_res;
                    wrong_res--;
                    for(int i=0;i<4;i++)
                    {
                        if(i!=answer_no&&str[i]!=" ")    r--;
                        if(r==-1)
                        {
                            str[i] = ' ';
                            flag = true;
                            break;
                        }
                    }
                    if(flag == true){
                        Braver.gold -= 30;
                        ui->label_8->setText("已消耗30金币删去一个错误答案！");
                    }
                }
            }
            else
            {
                ui->label_8->setText("金币不足30，无法进行提示！");
            }

            //int store_price = ((Vars.BuyTimes + 1) * (Vars.BuyTimes + 1) - (Vars.BuyTimes + 1) + 2) * 10;
//                ui->label->setText(QString::fromStdString(que));
            ui->label_2->setText(" ");
            ui->label_7->setText(QString::fromStdWString(L"请选择正确答案"));

            ui->label_3->setText(QString::fromStdString(str[0]));
            ui->label_4->setText(QString::fromStdString(str[1]));
            ui->label_5->setText(QString::fromStdString(str[2]));
            ui->label_6->setText(QString::fromStdString(str[3]));
        }
        if (Vars.store_no >= 2) //一次性的商店。买完后窗口直接关闭
        {
            this->close();
            Vars.OperationStatus = 0; //恢复主塔操作
        }
    }
    else if(event->key() == Qt::Key_Exit){
        this->close();
        Vars.OperationStatus = 0;
    }
}

StoreWindow::~StoreWindow()
{
    delete ui;
}
