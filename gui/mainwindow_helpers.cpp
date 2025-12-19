#include "mainwindow.h"
#include "ui_mainwindow.h"

using namespace std;

int MainWindow::getSelectedId()
{
    QList<QTableWidgetItem*> selected = tableWidget->selectedItems();
    if (!selected.isEmpty()) {
        int row = selected.first()->row();
        QTableWidgetItem *idItem = tableWidget->item(row, 0);
        if (idItem) {
            return idItem->text().toInt();
        }
    }
    return 0;
}

QStringList MainWindow::getTableHeaders()
{
    QStringList headers;
    for (int i = 0; i < tableWidget->columnCount(); ++i) {
        QTableWidgetItem *header = tableWidget->horizontalHeaderItem(i);
        if (header) {
            headers << header->text();
        }
    }
    return headers;
}

QString MainWindow::extractValue(const QString &line, const QString &key)
{
    if (!line.contains(key)) {
        return "";
    }
    
    int startPos = line.indexOf(key);
    if (startPos == -1) {
        return "";
    }
    
    startPos += key.length();
    QString value = line.mid(startPos).trimmed();
    
    value = value.replace("|", "").trimmed();
    
    return value;
}
