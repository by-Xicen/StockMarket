/**
 * @file        main.cpp
 * @author      Yibin Zhu
 * @date        2026-06-15
 * @brief       股市模拟系统入口
 */

#include <QApplication>
#include "MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("StockMarket");
    app.setApplicationVersion("1.0");

    MainWindow window;
    window.resize(1200, 750);
    window.show();

    return app.exec();
}
