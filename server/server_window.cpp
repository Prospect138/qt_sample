#include "server_window.h"
#include "server_logic.h"
#include <qboxlayout.h>
#include <qdatetime.h>
#include <qnamespace.h>
#include <qwidget.h>

namespace ui
{
ServerWindow::ServerWindow(QWidget *parent) : QMainWindow(parent)
{
    setupUi();
    _clients_work = false;
    _server_logic = new logic::ServerLogic(this);
    // set signals from server logic to update UI
    connect(_server_logic, &logic::ServerLogic::clientsUpdated, this, &ServerWindow::updateClientsTable);
    connect(_server_logic, &logic::ServerLogic::clientsDataUpdated, this, &ServerWindow::updateClientsData);
    connect(_server_logic, &logic::ServerLogic::logMessage, this, &ServerWindow::appendLogMessage);
    // start server logic
    _server_logic->start();
}

void ServerWindow::setupUi()
{
    // set window
    this->setObjectName("ServerWindow");
    this->resize(800, 600);

    _central_widget = new QWidget(this);
    _central_widget->setObjectName("centralWidget");

    _main_layout = new QVBoxLayout(_central_widget);
    _main_layout->setObjectName("mainLayout");

    _secondary_layout = new QHBoxLayout();
    _secondary_layout->setObjectName("secondaryLayout");
    _main_layout->addLayout(_secondary_layout);

    _clients_table = new QTableWidget(0, 3, this);
    _clients_table->setObjectName("clientsTable");
    _clients_table->setHorizontalHeaderLabels({"Client ID", "IP Address", "Status"});
    _secondary_layout->addWidget(_clients_table);

    _data_table = new QTableWidget(0, 4, this);
    _data_table->setObjectName("dataTable");
    _data_table->setHorizontalHeaderLabels({"Client ID", "Data Type", "Data", "Timestamp"});
    _secondary_layout->addWidget(_data_table);

    _log_text_edit = new QTextEdit(_central_widget);
    _log_text_edit->setObjectName("logTextEdit");
    _log_text_edit->setReadOnly(true);
    _main_layout->addWidget(_log_text_edit);

    _start_stop_button = new QPushButton("Start clients", _central_widget);
    _start_stop_button->setObjectName("startStopButton");
    _main_layout->addWidget(_start_stop_button);

    this->setCentralWidget(_central_widget);

    connect(_start_stop_button, &QPushButton::clicked, this, &ServerWindow::on_startStopButton_clicked);
}

void ServerWindow::on_startStopButton_clicked()
{
    // start/stop for all connected clients.
    if (_clients_work == false)
    {
        _server_logic->startAllClients();
        _clients_work = true;
        _start_stop_button->setText("Stop clients");
    }
    else
    {
        _clients_work = false;
        _server_logic->stopAllClients();
        _start_stop_button->setText("Start clients");
    }
}

void ServerWindow::updateClientsTable(const QString &client_id, const QString &ip_address, bool is_connected)
{
    emit appendLogMessage("New client found: " + client_id);

    QList<QTableWidgetItem *> found_items = _clients_table->findItems(client_id, Qt::MatchExactly);
    // add new client
    if (found_items.isEmpty())
    {
        int row = _clients_table->rowCount();
        _clients_table->insertRow(row);
        _clients_table->setItem(row, 0, new QTableWidgetItem(client_id));
        _clients_table->setItem(row, 1, new QTableWidgetItem(ip_address));
        _clients_table->setItem(row, 2, new QTableWidgetItem("Connected"));
    }
    // or update existing
    else
    {
        for (const auto &item : found_items)
        {
            if (item->column() == 0)
            {
                int row = item->row();
                if (is_connected)
                {
                    _clients_table->setItem(row, 1, new QTableWidgetItem(ip_address));
                    _clients_table->setItem(row, 2, new QTableWidgetItem("Connected"));
                }
                else
                {
                    _clients_table->setItem(row, 2, new QTableWidgetItem("Disconnected"));
                }
                return;
            }
        }
    }
}

void ServerWindow::updateClientsData(const QString &clientId, const QString &dataType, const QString &dataContent,
                                     const QDateTime &timestamp)
{
    _data_table->insertRow(_data_table->rowCount());
    int row = _data_table->rowCount() - 1;
    _data_table->setItem(row, 0, new QTableWidgetItem(clientId));
    _data_table->setItem(row, 1, new QTableWidgetItem(dataType));
    _data_table->setItem(row, 2, new QTableWidgetItem(dataContent));
    _data_table->setItem(row, 3, new QTableWidgetItem(timestamp.toString()));
}

void ServerWindow::appendLogMessage(const QString &message)
{
    _log_text_edit->append(message);
}

ServerWindow::~ServerWindow()
{
    _server_logic->stop();
    delete _server_logic;
    delete _central_widget;
    delete _clients_table;
    delete _data_table;
    delete _log_text_edit;
    delete _start_stop_button;
}

} // namespace ui