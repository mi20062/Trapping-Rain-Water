#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QPainter>
#include <QInputDialog>
#include <QPushButton>
#include <QPainterPath>

#include <algorithm>
#include <cmath>
#include <cstdlib>

MainWindow::MainWindow(QWidget *parent)
    : QWidget(parent),
      ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    QPushButton *dugme = new QPushButton("Unesi novi niz", this);
    dugme->setGeometry(10, 10, 150, 30);

    // Timer za animaciju (punjenje + kiša + talasi)
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [this]()
    {
        // napredak punjenja
        animationProgress += 0.03;
        if (animationProgress >= 1.0) {
            animationProgress = 1.0;
        }

        // pomeranje talasa
        talasFaza += 0.2;

        // pomeranje kiše
        for (auto &k : kapi) {
            k.y += k.brzina;
            if (k.y > height()) {
                k.y = 0;
                k.x = std::rand() % std::max(1, width());
            }
        }

        update();
    });

    // unos novog niza
    connect(dugme, &QPushButton::clicked, this, [this]()
    {
        bool ok;
        QString text = QInputDialog::getText(
            this,
            "Unesi niz",
            "Unesi brojeve razdvojene razmakom:",
            QLineEdit::Normal,
            "",
            &ok
        );

        if (ok && !text.isEmpty())
        {
            QVector<int> noviNiz;
            for (const QString &s : text.split(' ', Qt::SkipEmptyParts))
            {
                int broj = s.toInt();
                if (broj < 0) broj = 0;   // zaštita
                noviNiz.append(broj);
            }
            setNiz(noviNiz);
        }
    });

    // inicijalne kapi (posle setupUi da width/height budu validni)
    kapi.reserve(140);
    for (int i = 0; i < 120; i++) {
        Kap k;
        k.x = std::rand() % std::max(1, width());
        k.y = std::rand() % std::max(1, height());
        k.brzina = 4 + (std::rand() % 5);
        kapi.append(k);
    }

    // start: prikaži početni niz + animacija
    setNiz(niz);
    timer->start(20); // ~50 FPS
}

MainWindow::~MainWindow()
{
    delete ui;
}

// ================================
// TWO-POINTER ALGORITAM
// ================================
static QVector<int> izracunajVodu(const QVector<int>& height, int& povrsina)
{
    int n = height.size();
    QVector<int> voda(n, 0);

    int left = 0;
    int right = n - 1;
    int leftMax = 0;
    int rightMax = 0;

    povrsina = 0;

    while (left < right)
    {
        if (height[left] < height[right])
        {
            leftMax = qMax(leftMax, height[left]);
            voda[left] = leftMax - height[left];
            povrsina += voda[left];
            left++;
        }
        else
        {
            rightMax = qMax(rightMax, height[right]);
            voda[right] = rightMax - height[right];
            povrsina += voda[right];
            right--;
        }
    }

    return voda;
}

// ================================
// CRTANJE
// ================================
void MainWindow::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, false);

    painter.fillRect(rect(), QColor(250, 250, 250));

    if (niz.isEmpty())
        return;

    int gornjaMargina = 50;
    int margina = 30;

    int dostupnaSirina  = width()  - 2 * margina;
    int dostupnaVisina  = height() - margina - gornjaMargina;

    int maksimalnaVrednost = *std::max_element(niz.begin(), niz.end());
    if (maksimalnaVrednost == 0)
        maksimalnaVrednost = 1; // zaštita od deljenja nulom

    int brojStubica = niz.size();
    int sirinaStubica = dostupnaSirina / brojStubica;
    int xPozicija = margina;
    int bazaY = height() - margina;

    // tekst gore
    painter.setPen(Qt::black);
    painter.setFont(QFont("Arial", 12, QFont::Bold));
    painter.drawText(
        QRect(0, 0, width(), gornjaMargina),
        Qt::AlignCenter,
        QString("Površina vode: %1").arg(ukupnaPovrsina)
    );

    for (int i = 0; i < brojStubica; i++)
    {
        int visinaStubica =
            (double)niz[i] / maksimalnaVrednost * dostupnaVisina;

        int visinaVode =
            (double)kolicinaVode[i] / maksimalnaVrednost * dostupnaVisina;

        int animiranaVisinaVode = visinaVode * animationProgress;

        // ===== VODA SA TALASOM =====
        if (animiranaVisinaVode > 0)
        {
            int yTop = bazaY - visinaStubica - animiranaVisinaVode;

            QPainterPath path;
            path.moveTo(xPozicija, bazaY - visinaStubica);

            // talasasta gornja ivica
            for (int dx = 0; dx <= sirinaStubica; dx++) {
                double talas = std::sin((dx * 0.15) + talasFaza) * 3.0;
                path.lineTo(xPozicija + dx, yTop + talas);
            }

            path.lineTo(xPozicija + sirinaStubica, bazaY - visinaStubica);
            path.closeSubpath();

            painter.fillPath(path, QColor(0, 140, 255, 180));
        }

        // ===== STUBIĆ =====
        if (niz[i] > 0)
        {
            QRect pravougaonikStubica(
                xPozicija,
                bazaY - visinaStubica,
                sirinaStubica,
                visinaStubica
            );

            painter.fillRect(pravougaonikStubica, Qt::black);

            // mreža kvadratića
            painter.setPen(QColor(255, 255, 255, 120));
            int visinaJednogKvadratica = visinaStubica / niz[i];

            for (int k = 0; k < niz[i]; k++)
            {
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

    // ===== KIŠA PREKO SCENE =====
    painter.setPen(QPen(QColor(0, 120, 255, 120), 2));
    for (const auto &k : kapi) {
        painter.drawLine(QPointF(k.x, k.y),
                         QPointF(k.x, k.y + 8));
    }
}

// ================================
// POSTAVLJANJE NOVOG NIZA
// ================================
void MainWindow::setNiz(const QVector<int>& noviNiz)
{
    niz = noviNiz;

    kolicinaVode = izracunajVodu(niz, ukupnaPovrsina);

    animationProgress = 0.0;
    update();
}
