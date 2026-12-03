#include "mainwindow.h"

#include <QLineEdit>
#include <QTextEdit>
#include <QComboBox>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QPushButton>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QHeaderView>
#include <QDateTime>
#include <QSqlQuery>
#include <QSqlError>
#include <QInputDialog>
#include <QAbstractItemView>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Aplikasi Pengaduan Sekolah");
    resize(1000, 650);

    if (!koneksiDatabase()) {
        QMessageBox::critical(
            this,
            "Database Error",
            db.lastError().text()
            );
        return;
    }

    buatTabel();
    buatTampilan();
    tampilkanData();
}

MainWindow::~MainWindow()
{
    db.close();
}

bool MainWindow::koneksiDatabase()
{
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("lapor_sekolah.db");

    if (!db.open()) {
        return false;
    }

    return true;
}

void MainWindow::buatTabel()
{
    QSqlQuery query;

    QString sql = R"(
        CREATE TABLE IF NOT EXISTS pengaduan (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            nama TEXT NOT NULL,
            kelas TEXT NOT NULL,
            kategori TEXT NOT NULL,
            judul TEXT NOT NULL,
            isi TEXT NOT NULL,
            status TEXT DEFAULT 'Menunggu',
            tanggal TEXT NOT NULL
        )
    )";

    if (!query.exec(sql)) {
        QMessageBox::critical(
            this,
            "Database Error",
            query.lastError().text()
            );
    }
}

void MainWindow::buatTampilan()
{
    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout *layout = new QVBoxLayout(central);

    QLabel *judul = new QLabel(
        "APLIKASI PENGADUAN SEKOLAH"
        );

    judul->setAlignment(Qt::AlignCenter);
    judul->setStyleSheet(
        "font-size: 24px;"
        "font-weight: bold;"
        "color: #2457A7;"
        "padding: 15px;"
        );

    layout->addWidget(judul);

    QLabel *subjudul = new QLabel(
        "Sampaikan pengaduan dan aspirasi kamu di sini."
        );

    subjudul->setAlignment(Qt::AlignCenter);
    layout->addWidget(subjudul);

    QFormLayout *form = new QFormLayout();

    namaInput = new QLineEdit();
    namaInput->setPlaceholderText("Masukkan nama siswa");

    kelasInput = new QLineEdit();
    kelasInput->setPlaceholderText("Contoh: X RPL 1");

    kategoriInput = new QComboBox();
    kategoriInput->addItems({
        "Fasilitas Sekolah",
        "Kebersihan",
        "Perundungan",
        "Pembelajaran",
        "Pelayanan",
        "Lainnya"
    });

    judulInput = new QLineEdit();
    judulInput->setPlaceholderText("Judul pengaduan");

    isiInput = new QTextEdit();
    isiInput->setPlaceholderText(
        "Tuliskan pengaduan kamu di sini..."
        );

    form->addRow("Nama Siswa:", namaInput);
    form->addRow("Kelas:", kelasInput);
    form->addRow("Kategori:", kategoriInput);
    form->addRow("Judul:", judulInput);
    form->addRow("Isi Pengaduan:", isiInput);

    layout->addLayout(form);

    kirimButton = new QPushButton("KIRIM PENGADUAN");

    kirimButton->setStyleSheet(
        "background-color: #2457A7;"
        "color: white;"
        "font-weight: bold;"
        "padding: 10px;"
        "border-radius: 5px;"
        );

    layout->addWidget(kirimButton);

    QLabel *riwayat = new QLabel("RIWAYAT PENGADUAN");

    riwayat->setStyleSheet(
        "font-size: 18px;"
        "font-weight: bold;"
        "padding-top: 10px;"
        );

    layout->addWidget(riwayat);

    tabel = new QTableWidget();

    tabel->setColumnCount(8);

    tabel->setHorizontalHeaderLabels({
        "ID",
        "Nama",
        "Kelas",
        "Kategori",
        "Judul",
        "Isi",
        "Status",
        "Tanggal"
    });

    tabel->horizontalHeader()->setSectionResizeMode(
        QHeaderView::ResizeToContents
        );

    tabel->horizontalHeader()->setStretchLastSection(true);

    tabel->setSelectionBehavior(
        QAbstractItemView::SelectRows
        );

    tabel->setEditTriggers(
        QAbstractItemView::NoEditTriggers
        );

    layout->addWidget(tabel);

    adminButton = new QPushButton(
        "LOGIN ADMIN / GURU - KELOLA STATUS"
        );

    layout->addWidget(adminButton);

    connect(
        kirimButton,
        &QPushButton::clicked,
        this,
        &MainWindow::kirimPengaduan
        );

    connect(
        adminButton,
        &QPushButton::clicked,
        this,
        &MainWindow::kelolaPengaduan
        );
}

void MainWindow::kirimPengaduan()
{
    QString nama = namaInput->text().trimmed();
    QString kelas = kelasInput->text().trimmed();
    QString kategori = kategoriInput->currentText();
    QString judul = judulInput->text().trimmed();
    QString isi = isiInput->toPlainText().trimmed();

    if (nama.isEmpty() ||
        kelas.isEmpty() ||
        judul.isEmpty() ||
        isi.isEmpty()) {

        QMessageBox::warning(
            this,
            "Peringatan",
            "Semua kolom harus diisi!"
            );

        return;
    }

    QSqlQuery query;

    query.prepare(R"(
        INSERT INTO pengaduan
        (nama, kelas, kategori, judul, isi, status, tanggal)
        VALUES (?, ?, ?, ?, ?, ?, ?)
    )");

    query.addBindValue(nama);
    query.addBindValue(kelas);
    query.addBindValue(kategori);
    query.addBindValue(judul);
    query.addBindValue(isi);
    query.addBindValue("Menunggu");

    query.addBindValue(
        QDateTime::currentDateTime().toString(
            "dd-MM-yyyy hh:mm"
            )
        );

    if (!query.exec()) {
        QMessageBox::critical(
            this,
            "Gagal",
            query.lastError().text()
            );

        return;
    }

    QMessageBox::information(
        this,
        "Berhasil",
        "Pengaduan berhasil dikirim!"
        );

    namaInput->clear();
    kelasInput->clear();
    judulInput->clear();
    isiInput->clear();

    tampilkanData();
}

void MainWindow::tampilkanData()
{
    QSqlQuery query;

    query.prepare(
        "SELECT id, nama, kelas, kategori, "
        "judul, isi, status, tanggal "
        "FROM pengaduan ORDER BY id DESC"
        );

    if (!query.exec()) {
        QMessageBox::critical(
            this,
            "Gagal",
            query.lastError().text()
            );

        return;
    }

    tabel->setRowCount(0);

    while (query.next()) {

        int row = tabel->rowCount();

        tabel->insertRow(row);

        for (int col = 0; col < 8; col++) {

            QTableWidgetItem *item =
                new QTableWidgetItem(
                    query.value(col).toString()
                    );

            tabel->setItem(row, col, item);
        }
    }
}

void MainWindow::kelolaPengaduan()
{
    bool ok;

    QString password = QInputDialog::getText(
        this,
        "Login Admin",
        "Masukkan password admin:",
        QLineEdit::Password,
        "",
        &ok
        );

    if (!ok) {
        return;
    }

    if (password != "admin123") {
        QMessageBox::warning(
            this,
            "Login Gagal",
            "Password admin salah!"
            );

        return;
    }

    int row = tabel->currentRow();

    if (row < 0) {
        QMessageBox::warning(
            this,
            "Peringatan",
            "Pilih pengaduan yang ingin dikelola!"
            );

        return;
    }

    int id = tabel->item(row, 0)->text().toInt();

    QStringList pilihan = {
        "Menunggu",
        "Diproses",
        "Selesai"
    };

    QString status = QInputDialog::getItem(
        this,
        "Ubah Status",
        "Pilih status pengaduan:",
        pilihan,
        0,
        false,
        &ok
        );

    if (!ok) {
        return;
    }

    QSqlQuery query;

    query.prepare(
        "UPDATE pengaduan SET status = ? WHERE id = ?"
        );

    query.addBindValue(status);
    query.addBindValue(id);

    if (!query.exec()) {
        QMessageBox::critical(
            this,
            "Gagal",
            query.lastError().text()
            );

        return;
    }

    QMessageBox::information(
        this,
        "Berhasil",
        "Status pengaduan berhasil diperbarui!"
        );

    tampilkanData();
}