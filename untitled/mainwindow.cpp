#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QPainter>
#include <algorithm>
#include <QInputDialog>
#include <QPushButton>
#include <QString>


MainWindow::MainWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    QPushButton *dugme = new QPushButton("Unesi novi niz", this);
    dugme->setGeometry(10, 10, 150, 30);

    connect(dugme, &QPushButton::clicked, this, [this]() {

        bool ok;
        QString text = QInputDialog::getText(this,
                                             "Unesi niz",
                                             "Unesi brojeve razdvojene razmakom:",
                                             QLineEdit::Normal,
                                             "",
                                             &ok);
        if (ok && !text.isEmpty()) {
            QVector<int> noviNiz;
            for (const QString &s : text.split(' ', Qt::SkipEmptyParts)) {

                noviNiz.append(s.toInt());
            }
            setNiz(noviNiz); // setuje niz i crta
        }
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}

QVector<int> izracunajVodu(const QVector<int>& h, int& povrsina)
{
    int n = h.size();
    QVector<int> voda(n, 0);
    povrsina = 0;

    if (n == 0) return voda;

    QVector<int> levoMax(n), desnoMax(n);

    levoMax[0] = h[0];
    for (int i = 1; i < n; i++)
        levoMax[i] = qMax(levoMax[i - 1], h[i]);

    desnoMax[n - 1] = h[n - 1];
    for (int i = n - 2; i >= 0; i--)
        desnoMax[i] = qMax(desnoMax[i + 1], h[i]);

    for (int i = 0; i < n; i++) {
        voda[i] = qMax(0, qMin(levoMax[i], desnoMax[i]) - h[i]);
        povrsina += voda[i];   // širina stubića = 1
    }

    return voda;
}


void MainWindow::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, false);

    painter.fillRect(rect(), QColor(250, 250, 250));

    if (niz.isEmpty()) return;

    int gornjaMargina = 50;
    int margina = 30;

    int dostupnaSirina  = width()  - 2 * margina;
    int dostupnaVisina  = height() - margina - gornjaMargina;

    int maksimalnaVrednost = *std::max_element(niz.begin(), niz.end());
    int brojStubica = niz.size();

    int sirinaStubica = dostupnaSirina / brojStubica;
    int xPozicija = margina;
    int bazaY = height() - margina;

    int povrsinaVode = 0;
    QVector<int> kolicinaVode = izracunajVodu(niz, povrsinaVode);

    // === TEKST NA VRHU ===
    painter.setPen(Qt::black);
    painter.setFont(QFont("Arial", 12, QFont::Bold));
    painter.drawText(
        QRect(0, 0, width(), gornjaMargina),
        Qt::AlignCenter,
        QString("Površina vode: %1").arg(povrsinaVode)
    );

    for (int i = 0; i < brojStubica; i++) {

        int visinaStubica = (double)niz[i] / maksimalnaVrednost * dostupnaVisina;
        int visinaVode    = (double)kolicinaVode[i] / maksimalnaVrednost * dostupnaVisina;

        // --- VODA ---
        if (visinaVode > 0) {
            QRect pravougaonikVode(   // QRect(x gornje levo teme, y gornje levo teme, širina, visina)
                xPozicija,
                bazaY - visinaStubica - visinaVode,
                sirinaStubica,
                visinaVode
            );
            painter.fillRect(pravougaonikVode, QColor(0, 140, 255, 160));

        }

        // --- STUBIĆ ---
        if (niz[i] > 0) {
            QRect pravougaonikStubica(
                xPozicija,
                bazaY - visinaStubica,
                sirinaStubica,
                visinaStubica
            );
            painter.fillRect(pravougaonikStubica, Qt::black);

            // --- OKVIRI kvadratića ---
            painter.setPen(QColor(255, 255, 255, 120)); // beli, poluprovidni okvir
            int visinaJednogKvadratica = visinaStubica / niz[i];

            for (int k = 0; k < niz[i]; k++) {
                QRect kvadratic(
                    xPozicija,
                    bazaY - (k + 1) * visinaJednogKvadratica,
                    sirinaStubica,
                    visinaJednogKvadratica
                );
                painter.drawRect(kvadratic);
            }
        }

        xPozicija += sirinaStubica;
    }
}


void MainWindow::setNiz(const QVector<int>& noviNiz)
{
    niz = noviNiz;
    update();   // ponovo crta
}
