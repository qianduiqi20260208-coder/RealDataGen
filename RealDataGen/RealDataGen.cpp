#include "RealDataGen.h"
#include <qmessagebox.h>
#include <vector>
#include <QDebug>
#include <qtablewidget.h>


//存储数据的全局数组
std::vector<std::pair<int, int>> realTimeData;

RealDataGen::RealDataGen(QWidget *parent)
    : QWidget(parent)
{
	ui.setupUi(this);
	//预先分配内存
	realTimeData.reserve(1000);

    connect(ui.genData, &QPushButton::clicked, this, &RealDataGen::onGenDataClicked);
	timer = new QTimer(this);
    connect(ui.stopGenData, &QPushButton::clicked, this, &RealDataGen::onStopClicked);
    connect(ui.resetData, &QPushButton::clicked, this, &RealDataGen::onResetClicked);
    connect(timer, &QTimer::timeout, this, &RealDataGen::showRandomData);
	
	//创建曲线图添加进布局
	ui.horizontalLayout_4->addWidget(constructChartView());
}

RealDataGen::~RealDataGen()
{}

QChartView * RealDataGen::constructChartView()
{
	// 在构造函数中初始化图表
	//用来存放折现数据的
	series = new QLineSeries();
	QChart *chart = new QChart();
	axisX = new QValueAxis();
	axisY = new QValueAxis();

	// 折线图配置
	chart->addSeries(series);
	chart->setTitle("real data curve");

	//图例的隐藏
	//chart->legend()->hide();

	// 坐标轴设置
	axisX->setTitleText("time (s)");
	axisX->setRange(1, 30);      // 默认显示30秒
	axisX->setLabelFormat("%d");

	axisY->setTitleText("data");
	axisY->setRange(0, 100);

	chart->addAxis(axisX, Qt::AlignBottom);
	chart->addAxis(axisY, Qt::AlignLeft);
	series->attachAxis(axisX);
	series->attachAxis(axisY);

	// 放到 ChartView 控件中
	QChartView *chartView = new QChartView(chart);
	chartView->setRenderHint(QPainter::Antialiasing);
	chartView->setMinimumSize(600, 400);

	return chartView;
}

int RealDataGen::genRandomData(int minVal, int maxVal)
{
	return rand() % (maxVal - minVal + 1) + minVal;;
}

void RealDataGen::onStopClicked()
{
	if (timer->isActive())
	{
		timer->stop();
		QMessageBox::information(this, "提示", "has stop generate data。");
	}
	else
	{
	}
}

void RealDataGen::onResetClicked()
{
	timer->stop();
	realTimeData.clear();

	ui.minVal->clear();
	ui.maxVal->clear();
	ui.timeInterval->clear();

	//表格中数据的清空
	int rowCount = ui.dataGenTable->rowCount();
	for (int i = rowCount - 1; i >= 0; --i) {
		ui.dataGenTable->removeRow(i);
	}

	//折线图数据的清空
	series->clear();
	axisX->setRange(0, 30);
	axisY->setRange(0, 100);

	QMessageBox::information(this, "提示", "data has reset！");
}

void RealDataGen::showRandomData()
{
	int minVal = ui.minVal->text().toInt();
	int maxVal = ui.maxVal->text().toInt();


	int randomValue = genRandomData(minVal, maxVal);
	static double currentTime = 0;
	currentTime += ui.timeInterval->text().toDouble() / 1000;

	realTimeData.push_back({ currentTime, randomValue });

	qDebug() << "gen data:" << randomValue << "current data count:" << realTimeData.size();
	//往表格中插入数据
	//插入一行数据
	int row = ui.dataGenTable->rowCount(); // 获取当前行数
	ui.dataGenTable->insertRow(row);       // 新增一行
	// 第1列（int类型）
	QTableWidgetItem* item1 = new QTableWidgetItem(QString::number(currentTime));
	ui.dataGenTable->setItem(row, 0, item1);
	// 第2列（int类型）
	QTableWidgetItem* item2 = new QTableWidgetItem(QString::number(randomValue));
	ui.dataGenTable->setItem(row, 1, item2);

	//滚动显示
	ui.dataGenTable->scrollToBottom();

	//如果时间超出范围了则开始滚动
	if (currentTime > axisX->max())
	{
		axisX->setRange(currentTime - 30, currentTime);
	}
	//往折线图中插入数据
	series->append(currentTime, randomValue);

}

void RealDataGen::onGenDataClicked()
{
	int minVal = ui.minVal->text().toInt();
	int maxVal = ui.maxVal->text().toInt();
	int genInterval = ui.timeInterval->text().toInt();

	//设置最大值和最小值
	axisY->setRange(minVal, maxVal);

	if (minVal >= maxVal || genInterval <= 0)
	{
		QMessageBox::warning(this, "input error", "please check minvalue maxvalue and time interval！");
		return;
	}

	// 启动定时器
	timer->start(genInterval);
	QMessageBox::information(this, "提示", "start generate data...");
}