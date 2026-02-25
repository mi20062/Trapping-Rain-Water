#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include <QVector>
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

struct Kap {
    float x;
    float y;
    float brzina;
};

class MainWindow : public QWidget
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void setNiz(const QVector<int>& noviNiz);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    Ui::MainWindow *ui;

    QVector<int> niz {3, 7, 2, 9, 5, 4, 8};
    QVector<int> kolicinaVode;
    int ukupnaPovrsina = 0;

    QTimer* timer;
    double animationProgress = 0.0;

    // Kiša + talasi
    QVector<Kap> kapi;
    double talasFaza = 0.0;
};

#endif // MAINWINDOW_H
