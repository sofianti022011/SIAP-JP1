#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlDatabase>

class QLineEdit;
class QTextEdit;
class QComboBox;
class QTableWidget;
class QPushButton;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    QSqlDatabase db;

    QLineEdit *namaInput;
    QLineEdit *kelasInput;
    QLineEdit *judulInput;

    QTextEdit *isiInput;

    QComboBox *kategoriInput;
    QTableWidget *tabel;

    QPushButton *kirimButton;
    QPushButton *adminButton;

    bool koneksiDatabase();
    void buatTabel();
    void buatTampilan();
    void tampilkanData();

private slots:
    void kirimPengaduan();
    void kelolaPengaduan();
};

#endif