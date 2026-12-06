#include <QApplication>
#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QPushButton>
#include <QTimer>
#include <QColor>
#include <QStackedWidget>
#include <QTableWidget>
#include <QHeaderView>
#include <QLineEdit>
#include <QMessageBox>
#include <QAbstractItemView>
#include <QSpinBox>
#include <QTextEdit>
#include <QFile>
#include <QFileInfo>
#include <QDateTime>
#include <QPainter>
#include <QDir>

#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>

#include <signal.h>
#include <unistd.h>

#include <algorithm>

#include "cpu_monitor.h"
#include "memory_monitor.h"
#include "disk_monitor.h"
#include "process_monitor.h"
#include "load_monitor.h"
#include "bottleneck_detector.h"
#include "logger.h"
#include "report_generator.h"
#include "snapshot.h"

CPUMonitor cpu;
MemoryMonitor memory;
DiskMonitor disk;
ProcessMonitor processes;
LoadMonitor loadMonitor;
BottleneckDetector detector;
Logger logger;
ReportGenerator reportGenerator;

QLabel *cpuValue, *ramValue, *diskValue;
QLabel *zombieValue;

QLabel *systemCPU, *systemRAM, *systemDisk;
QLabel *loadOne, *loadFive, *loadFifteen;

QLabel *bottleneckStatus;
QLabel *snapshotResult;

QTableWidget *processTable;
QLineEdit *searchBox;

QTextEdit *reportPreview;

QStackedWidget *pages;
QTimer *timer;

QLineSeries *cpuSeries, *ramSeries, *diskSeries;
QValueAxis *cpuX, *cpuY, *ramX, *ramY, *diskX, *diskY;

int tick = 0;
bool loggingEnabled = false;
bool snapshotCaptured = false;

double currentCPU = 0;
double currentRAM = 0;
double currentDisk = 0;

double oldCPU = 0;
double oldRAM = 0;
double oldDisk = 0;

int cpuCount = 0;
int ramCount = 0;
int diskCount = 0;

QLabel *createInfoLabel(const QString &text)
{
    QLabel *label = new QLabel(text);
    label->setStyleSheet(
        "color: #00D9FF; font-size: 23px; font-weight: bold;"
        "padding: 12px;"
    );
    return label;
}

QFrame *createCard(QString title, QLabel *&value)
{
    QFrame *card = new QFrame;

    card->setStyleSheet(
        "QFrame { background-color: #111C32;"
        "border: 1px solid #263653;"
        "border-radius: 12px; }"
    );

    QVBoxLayout *layout = new QVBoxLayout(card);

    QLabel *heading = new QLabel(title);
    heading->setStyleSheet(
        "color: #94A3B8; font-size: 16px;"
    );

    value = new QLabel("Loading...");
    value->setStyleSheet(
        "color: #00D9FF; font-size: 28px;"
        "font-weight: bold;"
    );

    layout->addWidget(heading);
    layout->addWidget(value);

    return card;
}

QChartView *createGraph(
    QString title,
    QLineSeries *&series,
    QValueAxis *&axisX,
    QValueAxis *&axisY
)
{
    series = new QLineSeries();
    series->setColor(QColor("#00D9FF"));

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle(title + " History");
    chart->setTitleBrush(QColor("#FFFFFF"));
    chart->setBackgroundBrush(QColor("#111C32"));
    chart->legend()->hide();

    axisX = new QValueAxis();
    axisX->setRange(0, 30);
    axisX->setLabelsColor(QColor("#94A3B8"));
    axisX->setGridLineColor(QColor("#263653"));

    axisY = new QValueAxis();
    axisY->setRange(0, 100);
    axisY->setLabelsColor(QColor("#94A3B8"));
    axisY->setGridLineColor(QColor("#263653"));
    axisY->setLabelFormat("%.0f%%");

    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);

    series->attachAxis(axisX);
    series->attachAxis(axisY);

    QChartView *view = new QChartView(chart);
    view->setRenderHint(QPainter::Antialiasing);
    view->setMinimumHeight(230);

    return view;
}

QPushButton *createButton(const QString &text)
{
    QPushButton *button = new QPushButton(text);

    button->setStyleSheet(
        "QPushButton { background-color: #164E63;"
        "color: white; padding: 12px;"
        "border-radius: 7px; }"
        "QPushButton:hover { background-color: #0891B2; }"
    );

    return button;
}

QLabel *createHeading(const QString &text)
{
    QLabel *label = new QLabel(text);
    label->setStyleSheet(
        "font-size: 27px; font-weight: bold; color: white;"
    );
    return label;
}

// ================= PROCESS MANAGER =================

void refreshProcesses()
{
    auto list = processes.getProcesses();

    processTable->setRowCount(0);

    for (const auto &p : list)
    {
        int row = processTable->rowCount();
        processTable->insertRow(row);

        processTable->setItem(
            row, 0, new QTableWidgetItem(QString::number(p.pid))
        );

        processTable->setItem(
            row, 1, new QTableWidgetItem(
                QString::fromStdString(p.name).trimmed()
            )
        );

        processTable->setItem(
            row, 2, new QTableWidgetItem(QString(p.state))
        );

        processTable->setItem(
            row, 3, new QTableWidgetItem(QString::number(p.memoryKB))
        );
    }

    zombieValue->setText(
        QString::number(processes.getZombieCount())
    );
}

void searchProcesses(const QString &text)
{
    for (int row = 0; row < processTable->rowCount(); row++)
    {
        bool match = false;

        for (int col = 0; col < 4; col++)
        {
            QTableWidgetItem *item = processTable->item(row, col);

            if (item && item->text().contains(
                text, Qt::CaseInsensitive))
            {
                match = true;
                break;
            }
        }

        processTable->setRowHidden(row, !match);
    }
}

void controlProcess(int signalNumber, QString action)
{
    int row = processTable->currentRow();

    if (row < 0)
    {
        QMessageBox::warning(
            nullptr, "No Process Selected",
            "Please select a process first."
        );
        return;
    }

    int pid = processTable->item(row, 0)->text().toInt();

    if (pid <= 1)
    {
        QMessageBox::warning(
            nullptr, "Invalid Process",
            "This process cannot be controlled."
        );
        return;
    }

    auto answer = QMessageBox::question(
        nullptr, "Confirm Action",
        "Do you want to " + action +
        " process PID " + QString::number(pid) + "?"
    );

    if (answer != QMessageBox::Yes)
        return;

    if (kill(pid, signalNumber) == 0)
    {
        QMessageBox::information(
            nullptr, "Success",
            "Process action completed successfully."
        );
    }
    else
    {
        QMessageBox::critical(
            nullptr, "Error",
            "Unable to control process. Check permissions or process status."
        );
    }

    refreshProcesses();
}

// ================= SYSTEM MONITORING =================

void updateMonitoring()
{
    currentCPU = cpu.getUsage();
    currentRAM = memory.getUsage();
    currentDisk = disk.getUsage();

    cpuValue->setText(QString::number(currentCPU, 'f', 2) + "%");
    ramValue->setText(QString::number(currentRAM, 'f', 2) + "%");
    diskValue->setText(QString::number(currentDisk, 'f', 2) + "%");

    systemCPU->setText(QString::number(currentCPU, 'f', 2) + "%");
    systemRAM->setText(QString::number(currentRAM, 'f', 2) + "%");
    systemDisk->setText(QString::number(currentDisk, 'f', 2) + "%");

    double one = 0, five = 0, fifteen = 0;
    loadMonitor.getLoad(one, five, fifteen);

    loadOne->setText(QString::number(one, 'f', 2));
    loadFive->setText(QString::number(five, 'f', 2));
    loadFifteen->setText(QString::number(fifteen, 'f', 2));

    // Dashboard graphs

    tick++;

    cpuSeries->append(tick, currentCPU);
    ramSeries->append(tick, currentRAM);
    diskSeries->append(tick, currentDisk);

    if (tick > 30)
    {
        cpuSeries->remove(0);
        ramSeries->remove(0);
        diskSeries->remove(0);
    }

    int start = qMax(0, tick - 30);

    cpuX->setRange(start, qMax(30, tick));
    ramX->setRange(start, qMax(30, tick));
    diskX->setRange(start, qMax(30, tick));

    // Bottleneck detection: three consecutive high samples

    cpuCount = currentCPU >= 80 ? cpuCount + 1 : 0;
    ramCount = currentRAM >= 85 ? ramCount + 1 : 0;
    diskCount = currentDisk >= 90 ? diskCount + 1 : 0;

    QStringList warnings;

    if (cpuCount >= 3)
        warnings << "High CPU usage";

    if (ramCount >= 3)
        warnings << "High RAM usage";

    if (diskCount >= 3)
        warnings << "High Disk usage";

    if (warnings.isEmpty())
    {
        bottleneckStatus->setText(
            "No bottleneck detected.\nSystem resources are within normal limits."
        );

        bottleneckStatus->setStyleSheet(
            "color: #22C55E; font-size: 17px; padding: 15px;"
        );
    }
    else
    {
        bottleneckStatus->setText(
            "WARNING!\n" + warnings.join("\n")
        );

        bottleneckStatus->setStyleSheet(
            "color: #F87171; font-size: 19px;"
            "font-weight: bold; padding: 15px;"
        );
    }

    // Backend detector also checks and prints warnings to terminal.
    detector.check(currentCPU, currentRAM, currentDisk);

    // CSV logging

    if (loggingEnabled)
        logger.log(currentCPU, currentRAM, currentDisk);
}

// ================= REPORTS =================

void generateReport()
{
    QFile csv("data/resource_history.csv");

    if (!csv.exists())
    {
        QMessageBox::warning(
            nullptr, "No Data",
            "No CSV history found. Enable CSV Logging first."
        );
        return;
    }

    reportGenerator.generate();

    QFile report("reports/performance_report.txt");

    if (!report.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QMessageBox::warning(
            nullptr, "Report Error",
            "Could not open generated report."
        );
        return;
    }

    reportPreview->setPlainText(
        QString::fromUtf8(report.readAll())
    );

    report.close();

    QMessageBox::information(
        nullptr, "Report Generated",
        "Performance report saved at:\n"
        "reports/performance_report.txt"
    );
}

// ================= SNAPSHOT =================

void captureSnapshot()
{
    oldCPU = currentCPU;
    oldRAM = currentRAM;
    oldDisk = currentDisk;

    snapshotCaptured = true;

    snapshotResult->setText(
        "Snapshot captured successfully!\n\n"
        "CPU: " + QString::number(oldCPU, 'f', 2) + "%\n"
        "RAM: " + QString::number(oldRAM, 'f', 2) + "%\n"
        "Disk: " + QString::number(oldDisk, 'f', 2) + "%\n\n"
        "Now click Compare Snapshot to compare with current usage."
    );

    snapshotResult->setStyleSheet(
        "color: #00D9FF; font-size: 17px; padding: 15px;"
    );
}

void compareSnapshot()
{
    if (!snapshotCaptured)
    {
        QMessageBox::warning(
            nullptr, "No Snapshot",
            "Capture a snapshot first."
        );
        return;
    }

    double cpuChange = currentCPU - oldCPU;
    double ramChange = currentRAM - oldRAM;
    double diskChange = currentDisk - oldDisk;

    QString mostChanged = "CPU";

    if (qAbs(ramChange) > qAbs(cpuChange) &&
        qAbs(ramChange) >= qAbs(diskChange))
        mostChanged = "RAM";
    else if (qAbs(diskChange) > qAbs(cpuChange) &&
             qAbs(diskChange) > qAbs(ramChange))
        mostChanged = "Disk";

    snapshotResult->setText(
        "SNAPSHOT COMPARISON\n\n"
        "CPU Change: " + QString::number(cpuChange, 'f', 2) + " percentage points\n"
        "RAM Change: " + QString::number(ramChange, 'f', 2) + " percentage points\n"
        "Disk Change: " + QString::number(diskChange, 'f', 2) + " percentage points\n\n"
        "Most changed resource: " + mostChanged
    );

    snapshotResult->setStyleSheet(
        "color: #00D9FF; font-size: 18px; padding: 15px;"
    );

    Snapshot::compare(
        oldCPU, oldRAM, oldDisk,
        currentCPU, currentRAM, currentDisk
    );
}

// ================= MAIN =================

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("ResourceWatch");
    window.resize(1350, 850);

    window.setStyleSheet(
        "QWidget { background-color: #0B1120; color: white; }"
    );

    QHBoxLayout *mainLayout = new QHBoxLayout(&window);

    // SIDEBAR

    QFrame *sidebar = new QFrame;
    sidebar->setFixedWidth(220);
    sidebar->setStyleSheet("background-color: #111C32;");

    QVBoxLayout *sideLayout = new QVBoxLayout(sidebar);

    QLabel *logo = new QLabel("RESOURCE\nWATCH");
    logo->setStyleSheet(
        "font-size: 23px; font-weight: bold;"
        "color: #00D9FF; padding: 10px;"
    );

    sideLayout->addWidget(logo);

    QStringList menuNames = {
        "Dashboard",
        "Processes",
        "System Resources",
        "Bottleneck Detection",
        "Reports",
        "Snapshot Comparison",
        "Settings"
    };

    QList<QPushButton*> menuButtons;

    QString buttonStyle =
        "QPushButton { text-align: left; padding: 13px;"
        "border: none; color: #CBD5E1; }"
        "QPushButton:hover { background-color: #263653;"
        "color: #00D9FF; }";

    for (const QString &name : menuNames)
    {
        QPushButton *button = new QPushButton(name);
        button->setStyleSheet(buttonStyle);
        sideLayout->addWidget(button);
        menuButtons.append(button);
    }

    sideLayout->addStretch();

    // PAGE STACK

    pages = new QStackedWidget;

    // PAGE 0: DASHBOARD

    QWidget *dashboardPage = new QWidget;
    QVBoxLayout *dashboardLayout = new QVBoxLayout(dashboardPage);

    dashboardLayout->addWidget(createHeading("System Dashboard"));

    QLabel *description =
        new QLabel("Real-time system performance overview");

    description->setStyleSheet("color: #94A3B8;");
    dashboardLayout->addWidget(description);

    QHBoxLayout *cards = new QHBoxLayout;

    cards->addWidget(createCard("CPU Usage", cpuValue));
    cards->addWidget(createCard("RAM Usage", ramValue));
    cards->addWidget(createCard("Disk Usage", diskValue));

    dashboardLayout->addLayout(cards);

    QHBoxLayout *graphs = new QHBoxLayout;

    graphs->addWidget(createGraph("CPU", cpuSeries, cpuX, cpuY));
    graphs->addWidget(createGraph("RAM", ramSeries, ramX, ramY));
    graphs->addWidget(createGraph("Disk", diskSeries, diskX, diskY));

    dashboardLayout->addLayout(graphs);

    // PAGE 1: PROCESSES

    QWidget *processPage = new QWidget;
    QVBoxLayout *processLayout = new QVBoxLayout(processPage);

    processLayout->addWidget(createHeading("Process Manager"));

    QHBoxLayout *zombieLayout = new QHBoxLayout;

    zombieLayout->addWidget(new QLabel("Zombie Processes:"));

    zombieValue = createInfoLabel("0");
    zombieLayout->addWidget(zombieValue);
    zombieLayout->addStretch();

    processLayout->addLayout(zombieLayout);

    searchBox = new QLineEdit;
    searchBox->setPlaceholderText("Search by PID or Process Name...");
    searchBox->setStyleSheet(
        "QLineEdit { background-color: #111C32; padding: 12px;"
        "border: 1px solid #263653; border-radius: 8px; }"
    );

    processLayout->addWidget(searchBox);

    processTable = new QTableWidget;
    processTable->setColumnCount(4);

    processTable->setHorizontalHeaderLabels({
        "PID", "Process Name", "State", "RAM (KB)"
    });

    processTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
    );

    processTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    processTable->setSelectionMode(QAbstractItemView::SingleSelection);
    processTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    processTable->setStyleSheet(
        "QTableWidget { background-color: #111C32;"
        "gridline-color: #263653; border: none; }"
        "QHeaderView::section { background-color: #1C2B45;"
        "color: #00D9FF; padding: 10px; border: none; }"
        "QTableWidget::item:selected { background-color: #164E63; }"
    );

    processLayout->addWidget(processTable);

    QHBoxLayout *controlLayout = new QHBoxLayout;

    QPushButton *refreshButton = createButton("Refresh");
    QPushButton *killButton = createButton("Kill");
    QPushButton *stopButton = createButton("Stop");
    QPushButton *continueButton = createButton("Continue");

    controlLayout->addWidget(refreshButton);
    controlLayout->addWidget(killButton);
    controlLayout->addWidget(stopButton);
    controlLayout->addWidget(continueButton);

    processLayout->addLayout(controlLayout);

    // PAGE 2: SYSTEM RESOURCES

    QWidget *systemPage = new QWidget;
    QVBoxLayout *systemLayout = new QVBoxLayout(systemPage);

    systemLayout->addWidget(createHeading("System Resources"));

    QHBoxLayout *systemCards = new QHBoxLayout;

    systemCards->addWidget(createCard("CPU Usage", systemCPU));
    systemCards->addWidget(createCard("RAM Usage", systemRAM));
    systemCards->addWidget(createCard("Disk Usage", systemDisk));

    systemLayout->addLayout(systemCards);

    systemLayout->addWidget(createHeading("Load Average"));

    QHBoxLayout *loadLayout = new QHBoxLayout;

    loadLayout->addWidget(createCard("1 Minute", loadOne));
    loadLayout->addWidget(createCard("5 Minutes", loadFive));
    loadLayout->addWidget(createCard("15 Minutes", loadFifteen));

    systemLayout->addLayout(loadLayout);
    systemLayout->addStretch();

    // PAGE 3: BOTTLENECK DETECTION

    QWidget *bottleneckPage = new QWidget;
    QVBoxLayout *bottleneckLayout = new QVBoxLayout(bottleneckPage);

    bottleneckLayout->addWidget(createHeading("Bottleneck Detection"));

    QLabel *thresholdInfo = new QLabel(
        "CPU threshold: 80%\n"
        "RAM threshold: 85%\n"
        "Disk threshold: 90%\n\n"
        "A warning appears after 3 consecutive high-usage samples."
    );

    thresholdInfo->setStyleSheet(
        "color: #94A3B8; font-size: 17px; padding: 15px;"
    );

    bottleneckLayout->addWidget(thresholdInfo);

    bottleneckStatus = new QLabel(
        "Waiting for monitoring data..."
    );

    bottleneckStatus->setWordWrap(true);
    bottleneckStatus->setStyleSheet(
        "color: #00D9FF; font-size: 18px; padding: 15px;"
    );

    bottleneckLayout->addWidget(bottleneckStatus);
    bottleneckLayout->addStretch();

    // PAGE 4: REPORTS

    QWidget *reportsPage = new QWidget;
    QVBoxLayout *reportsLayout = new QVBoxLayout(reportsPage);

    reportsLayout->addWidget(createHeading("Performance Reports"));

    QLabel *reportInfo = new QLabel(
        "Resource history is saved in data/resource_history.csv"
    );

    reportInfo->setStyleSheet("color: #94A3B8;");
    reportsLayout->addWidget(reportInfo);

    QPushButton *loggingButton = createButton("Start CSV Logging");
    QPushButton *generateButton = createButton("Generate Performance Report");

    reportsLayout->addWidget(loggingButton);
    reportsLayout->addWidget(generateButton);

    reportPreview = new QTextEdit;
    reportPreview->setReadOnly(true);
    reportPreview->setPlaceholderText(
        "Generated performance report will appear here..."
    );

    reportPreview->setStyleSheet(
        "background-color: #111C32; border: 1px solid #263653;"
        "padding: 10px; color: #CBD5E1;"
    );

    reportsLayout->addWidget(reportPreview);

    // PAGE 5: SNAPSHOT COMPARISON

    QWidget *snapshotPage = new QWidget;
    QVBoxLayout *snapshotLayout = new QVBoxLayout(snapshotPage);

    snapshotLayout->addWidget(createHeading("Snapshot Comparison"));

    QLabel *snapshotInfo = new QLabel(
        "Capture current resource usage. Later, compare it with live usage."
    );

    snapshotInfo->setStyleSheet("color: #94A3B8; font-size: 16px;");
    snapshotLayout->addWidget(snapshotInfo);

    QPushButton *captureButton = createButton("Capture Snapshot");
    QPushButton *compareButton = createButton("Compare Snapshot");

    snapshotLayout->addWidget(captureButton);
    snapshotLayout->addWidget(compareButton);

    snapshotResult = new QLabel("No snapshot captured yet.");
    snapshotResult->setWordWrap(true);
    snapshotResult->setStyleSheet(
        "color: #00D9FF; font-size: 17px; padding: 15px;"
    );

    snapshotLayout->addWidget(snapshotResult);
    snapshotLayout->addStretch();

    // PAGE 6: SETTINGS

    QWidget *settingsPage = new QWidget;
    QVBoxLayout *settingsLayout = new QVBoxLayout(settingsPage);

    settingsLayout->addWidget(createHeading("Settings"));

    QLabel *intervalLabel = new QLabel(
        "Monitoring Interval (milliseconds)"
    );

    intervalLabel->setStyleSheet(
        "color: #94A3B8; font-size: 17px;"
    );

    settingsLayout->addWidget(intervalLabel);

    QSpinBox *intervalSpin = new QSpinBox;
    intervalSpin->setRange(1000, 60000);
    intervalSpin->setSingleStep(1000);
    intervalSpin->setValue(2000);
    intervalSpin->setSuffix(" ms");

    intervalSpin->setStyleSheet(
        "background-color: #111C32; padding: 10px;"
        "border: 1px solid #263653;"
    );

    settingsLayout->addWidget(intervalSpin);

    QPushButton *applySettings = createButton("Apply Settings");
    settingsLayout->addWidget(applySettings);

    QLabel *settingsStatus = new QLabel(
        "Default monitoring interval: 2000 ms"
    );

    settingsStatus->setStyleSheet("color: #22C55E; padding: 10px;");
    settingsLayout->addWidget(settingsStatus);
    settingsLayout->addStretch();

    // ADD ALL PAGES

    pages->addWidget(dashboardPage);
    pages->addWidget(processPage);
    pages->addWidget(systemPage);
    pages->addWidget(bottleneckPage);
    pages->addWidget(reportsPage);
    pages->addWidget(snapshotPage);
    pages->addWidget(settingsPage);

    mainLayout->addWidget(sidebar);
    mainLayout->addWidget(pages, 1);

    // SIDEBAR NAVIGATION

    for (int i = 0; i < menuButtons.size(); i++)
    {
        QObject::connect(
            menuButtons[i],
            &QPushButton::clicked,
            [&, i]()
            {
                pages->setCurrentIndex(i);

                if (i == 1)
                    refreshProcesses();
            }
        );
    }

    // PROCESS ACTIONS

    QObject::connect(
        refreshButton, &QPushButton::clicked,
        []() {
            refreshProcesses();
            searchProcesses(searchBox->text());
        }
    );

    QObject::connect(
        searchBox, &QLineEdit::textChanged,
        searchProcesses
    );

    QObject::connect(
        killButton, &QPushButton::clicked,
        []() { controlProcess(SIGTERM, "terminate"); }
    );

    QObject::connect(
        stopButton, &QPushButton::clicked,
        []() { controlProcess(SIGSTOP, "stop"); }
    );

    QObject::connect(
        continueButton, &QPushButton::clicked,
        []() { controlProcess(SIGCONT, "continue"); }
    );

    // CSV LOGGING

    QObject::connect(
        loggingButton, &QPushButton::clicked,
        [&]()
        {
            loggingEnabled = !loggingEnabled;

            if (loggingEnabled)
            {
                QDir().mkpath("data");
                loggingButton->setText("Stop CSV Logging");

                QMessageBox::information(
                    &window, "Logging Started",
                    "CSV resource logging is now enabled."
                );
            }
            else
            {
                loggingButton->setText("Start CSV Logging");

                QMessageBox::information(
                    &window, "Logging Stopped",
                    "CSV resource logging has been stopped."
                );
            }
        }
    );

    QObject::connect(
        generateButton, &QPushButton::clicked,
        []() { generateReport(); }
    );

    // SNAPSHOT ACTIONS

    QObject::connect(
        captureButton, &QPushButton::clicked,
        []() { captureSnapshot(); }
    );

    QObject::connect(
        compareButton, &QPushButton::clicked,
        []() { compareSnapshot(); }
    );

    // SETTINGS

    QObject::connect(
        applySettings, &QPushButton::clicked,
        [=]()
        {
            timer->setInterval(intervalSpin->value());

            settingsStatus->setText(
                "Monitoring interval updated to " +
                QString::number(intervalSpin->value()) + " ms"
            );
        }
    );

    // LIVE MONITORING

    timer = new QTimer(&window);

    QObject::connect(
        timer, &QTimer::timeout,
        []() { updateMonitoring(); }
    );

    timer->start(2000);

    refreshProcesses();

    // INITIAL SAMPLE

    updateMonitoring();

    window.show();

    return app.exec();
}
