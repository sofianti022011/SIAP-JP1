#include "database.h"
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>
#include <QDebug>

static QSqlDatabase s_db;

bool Database::connect(QString *error)
{
    // Sesuaikan dengan nama instance SQL Server milikmu.
    // Pastikan ODBC Driver 18 for SQL Server sudah terpasang.
    const QString server = qEnvironmentVariable("LAPOR_DB_SERVER", "localhost\\SQLEXPRESS");
    const QString database = qEnvironmentVariable("LAPOR_DB_NAME", "LaporSekolahDB");
    const QString user = qEnvironmentVariable("LAPOR_DB_USER");
    const QString password = qEnvironmentVariable("LAPOR_DB_PASSWORD");

    if (!QSqlDatabase::isDriverAvailable("QODBC")) {
        if (error) *error = "Driver Qt QODBC tidak tersedia. Pasang Qt SQL ODBC driver dan Microsoft ODBC Driver 18 for SQL Server.";
        return false;
    }

    s_db = QSqlDatabase::addDatabase("QODBC", "lapor_connection");
    QString connection =
        "Driver={ODBC Driver 18 for SQL Server};"
        "Server=" + server + ";"
                   "Database=" + database + ";"
                     "Encrypt=yes;TrustServerCertificate=yes;";

    if (!user.isEmpty()) {
        connection += "Uid=" + user + ";Pwd=" + password + ";";
    } else {
        // Windows Integrated Authentication. Bisa berbeda menurut konfigurasi ODBC.
        connection += "Trusted_Connection=yes;";
    }

    s_db.setDatabaseName(connection);
    if (!s_db.open()) {
        if (error) *error = s_db.lastError().text();
        return false;
    }
    return true;
}

QSqlDatabase Database::db()
{
    return s_db;
}
