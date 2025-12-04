#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "algo.h"
#include <cctype>
#include <algorithm>
#include <QMessageBox>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow) {
    ui->setupUi(this);
    ApplyModel();
    ApplyIterator();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::ApplyModel() {

    auto save_iterator = deque_model_.iterator;

    if(deque_model_.items.empty()){
        ui->btn_pop->setDisabled(true);
    }else{
        ui->btn_pop->setDisabled(false);
    }
    ui->list_widget->clear();
    int count =0;
    for(auto &i : deque_model_.items){
        QString text = QString::number(count) + ": " + QString::fromStdString(i);
        ui->list_widget->addItem(text);
        count++;
    }
    ui->list_widget->addItem("end");
    ui->txt_size->setText(QString::number(deque_model_.items.size()));
    deque_model_.iterator = save_iterator;
    ApplyIterator();

}


void MainWindow::ApplyIterator(){
    int dist = std::distance(deque_model_.items.begin(),deque_model_.iterator);
    ui->list_widget->setCurrentRow(dist);
    if(deque_model_.iterator == deque_model_.items.end()){
        ui->txt_elem_content->clear();
        ui->btn_edit->setDisabled(true);
        ui->btn_inc->setDisabled(true);
        ui->btn_erase->setDisabled(true);
        ui->txt_elem_content->clear();
    } else {
        ui->btn_edit->setDisabled(false);
        ui->btn_inc->setDisabled(false);
        ui->btn_erase->setDisabled(false);
        ui->txt_elem_content->setText(QString::fromStdString(*deque_model_.iterator));
    }

    if(deque_model_.iterator == deque_model_.items.begin()){
        ui->btn_dec->setDisabled(true);
    } else {
        ui->btn_dec->setDisabled(false);
    }
    if(deque_model_.items.empty()){
        ui->btn_pop_front->setDisabled(true);
    }else{
        ui->btn_pop_front->setDisabled(false);
    }
}


void MainWindow::on_btn_pop_clicked()
{
    if(!deque_model_.items.empty()){
        deque_model_.items.pop_back();
        deque_model_.iterator = deque_model_.items.begin();
        ApplyModel();
    }
}

void MainWindow::on_btn_push_clicked()
{
    QString str = ui->txt_elem_content->text();
    if(!str.isEmpty()){
        if(deque_model_.items.size()<1000){
            deque_model_.items.push_back(str.toStdString());
            deque_model_.iterator = deque_model_.items.begin();
            ApplyModel();
        }
    }
}


void MainWindow::on_btn_tea_clicked()
{
    deque_model_.items=deque_model_.tea;
    deque_model_.iterator = deque_model_.items.begin();
    ApplyModel();
}



void MainWindow::on_btn_cake_clicked()
{
    deque_model_.items=deque_model_.cakes;
    deque_model_.iterator = deque_model_.items.begin();
    ApplyModel();
}



void MainWindow::on_btn_clear_clicked()
{
   deque_model_.items.clear();
    deque_model_.iterator = deque_model_.items.begin();
    ApplyModel();
}


void MainWindow::on_btn_erase_clicked()
{
    if(deque_model_.iterator != deque_model_.items.end()){
        deque_model_.items.erase(deque_model_.iterator);
        deque_model_.iterator = deque_model_.items.begin();
        ApplyModel();
    }
}



void MainWindow::on_btn_insert_clicked()
{
    QString text = ui->txt_elem_content->text();
    if(deque_model_.items.size()<1000){
        deque_model_.items.insert(deque_model_.iterator, text.toStdString());
        deque_model_.iterator = deque_model_.items.begin();
        ApplyModel();
    }
}


void MainWindow::on_btn_dec_clicked()
{
    if(deque_model_.iterator != deque_model_.items.begin()){
        --deque_model_.iterator;
        ApplyIterator();
    }
}


void MainWindow::on_btn_inc_clicked()
{
    if(deque_model_.iterator != deque_model_.items.end()){
        ++deque_model_.iterator;
        ApplyIterator();
    }
}


void MainWindow::on_btn_begin_clicked()
{
    deque_model_.iterator=deque_model_.items.begin();
    ApplyIterator();
}


void MainWindow::on_btn_end_clicked()
{
    deque_model_.iterator=deque_model_.items.end();
    ApplyIterator();
}


void MainWindow::on_list_widget_currentRowChanged(int currentRow)
{
    if(currentRow == -1){
        deque_model_.iterator = deque_model_.items.end();
    }else if(currentRow < static_cast<int>(deque_model_.items.size())){
        deque_model_.iterator = deque_model_.items.begin() + currentRow;
    }else{
        deque_model_.iterator = deque_model_.items.end();
    }
    ApplyIterator();
}



void MainWindow::on_btn_edit_clicked()
{
    if (deque_model_.iterator != deque_model_.items.end()) {
        QString new_text = ui->txt_elem_content->text();

        if (!new_text.isEmpty()) {
            *deque_model_.iterator = new_text.toStdString();


            ApplyModel();
            ApplyIterator();
        }
    }

}

void MainWindow::on_btn_resize_clicked()
{
    QString size = ui->txt_size->text();
    bool ok;
    int num_size= size.toInt(&ok);
    if (num_size > 1000) {
        num_size = 1000;
    }
    deque_model_.items.resize(num_size);
    deque_model_.iterator = deque_model_.items.begin();
    ApplyModel();
}



void MainWindow::on_btn_min_clicked()
{
    if(!deque_model_.items.empty()){
        deque_model_.iterator = std::min_element(deque_model_.items.begin(),deque_model_.items.end());
        ApplyIterator();
    }
}


void MainWindow::on_btn_max_clicked()
{
    if(!deque_model_.items.empty()){
        deque_model_.iterator = std::max_element(deque_model_.items.begin(),deque_model_.items.end());
        ApplyIterator();
    }
}



void MainWindow::on_btn_count_clicked()
{
    QString text = ui->le_count->text();
    if(!text.isEmpty()){
        int count = std::count(deque_model_.items.begin(), deque_model_.items.end(), text.toStdString());
        ui->lbl_count->setText(QString::number(count));
    } else {
        ui->lbl_count->setText("0");
    }

}


void MainWindow::on_btn_find_clicked()
{
    QString text = ui->txt_elem_content->text();
    if(!text.isEmpty()){
        deque_model_.iterator = std::find(deque_model_.items.begin(),deque_model_.items.end(),text.toStdString());
        ApplyIterator();
    }
}

void MainWindow::on_btn_merge_sort_clicked()
{
    deque_model_.items = MergeSort(deque_model_.items, std::less<std::string>{});
    deque_model_.iterator=deque_model_.items.begin();
    ApplyModel();
}


void MainWindow::on_btn_merge_sOrT_clicked()
{
    static const auto compare_ci = [](const std::string& l, const std::string& r) {
        return QString::compare(QString::fromStdString(l), QString::fromStdString(r), Qt::CaseInsensitive) < 0;
    };
    deque_model_.items = MergeSort(deque_model_.items, compare_ci);
    deque_model_.iterator=deque_model_.items.begin();
    ApplyModel();
}



void MainWindow::on_btn_shuffle_clicked()
{
    std::shuffle(deque_model_.items.begin(),deque_model_.items.end(),random_devise_);

    ApplyModel();
}


void MainWindow::on_btn_unique_clicked()
{
    if(std::is_sorted(deque_model_.items.begin(),deque_model_.items.end())){
        auto to_del = std::unique(deque_model_.items.begin(), deque_model_.items.end());
        deque_model_.items.erase(to_del, deque_model_.items.end());
       deque_model_.iterator = deque_model_.items.begin();
        ApplyModel();
    }else{
        return;
    }

}


void MainWindow::on_btn_reverse_clicked()
{
    std::reverse(deque_model_.items.begin(),deque_model_.items.end());
    ApplyModel();
}

void MainWindow::SetRandomGen(const std::mt19937& random_gen){
    random_devise_=random_gen;
}


void MainWindow::on_btn_pop_front_clicked()
{
    if(!deque_model_.items.empty()){
        deque_model_.items.pop_front();
        deque_model_.iterator = deque_model_.items.begin();
        ApplyModel();
    }
}


void MainWindow::on_btn_push_front_clicked()
{
    QString str = ui->txt_elem_content->text();
    if(!str.isEmpty()){
        if(deque_model_.items.size()<1000){
            deque_model_.items.push_front(str.toStdString());
            deque_model_.iterator = deque_model_.items.begin();
            ApplyModel();
        }
    }
}


void MainWindow::on_btn_lower_bound_clicked()
{
    if(!std::is_sorted(deque_model_.items.begin(), deque_model_.items.end())){
        return;
    }
    QString serch_word = ui->txt_elem_content->text();
    auto it = std::lower_bound(deque_model_.items.begin(), deque_model_.items.end(), serch_word.toStdString());
    if(it != deque_model_.items.end()){
        deque_model_.iterator = it;
        ApplyIterator();
    }
}


void MainWindow::on_btn_upper_bound_clicked()
{
    if(!std::is_sorted(deque_model_.items.begin(), deque_model_.items.end())){
        return;
    }

    QString serch_word = ui->txt_elem_content->text();
    if(serch_word.isEmpty()) {
        return;
    }
    auto it = std::upper_bound(deque_model_.items.begin(), deque_model_.items.end(), serch_word.toStdString());
    deque_model_.iterator = it;
    ApplyIterator();

}

