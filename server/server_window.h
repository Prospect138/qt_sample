#ifndef SERVERWINDOW_H
#define SERVERWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QTableWidget>
#include <QTextEdit>
#include <QVBoxLayout>
#include <qobject.h>
#include <qtablewidget.h>

#include "server_logic.h"

namespace ui
{
class ServerWindow : public QMainWindow
{
    Q_OBJECT

  public:
    explicit ServerWindow(QWidget *parent = nullptr);
    void setupUi();
    ~ServerWindow();

  private slots:
    void on_startStopButton_clicked();
    void updateClientsTable(const QString &clientId, const QString &ipAddress, bool isConnected);
    void updateClientsData(const QString &clientId, const QString &dataType, const QString &dataContent,
                           const QDateTime &timestamp);
    void appendLogMessage(const QString &message);

  private:
    logic::ServerLogic *_server_logic;
    // all widgets
    QWidget *_central_widget;
    QVBoxLayout *_main_layout;
    QHBoxLayout *_secondary_layout;
    QTableWidget *_clients_table;
    QTableWidget *_data_table;
    QTextEdit *_log_text_edit;
    QPushButton *_start_stop_button;
    // button status
    bool _clients_work;
    const int MAX_ROWS = 300;
};
} // namespace ui
#endif // SERVERWINDOW_H