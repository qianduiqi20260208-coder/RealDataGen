#pragma once

#include <QtWidgets/QWidget>
#include "ui_RealDataGen.h"
#include <QTimer>
#include <QElapsedTimer>
#include <QtCharts/QValueAxis>
#include <QtCharts/QLineSeries>
#include <QtCharts/QChartView>


class RealDataGen : public QWidget
{
	
    Q_OBJECT

public:
    RealDataGen(QWidget *parent = nullptr);
    ~RealDataGen();

private:
    Ui::RealDataGen ui;
	QTimer *timer;

	//需要根据输入的数据来设置x,y轴的范围
	QValueAxis *axisX;
	QValueAxis *axisY;
	QLineSeries *series;

	//可以复用的轮子
	QChartView* constructChartView();
	int genRandomData(int min,int max);

private slots:
	void onGenDataClicked();   // 生成数据
	void onStopClicked();      // 停止生成
	void onResetClicked();     // 重置
	void showRandomData(); // 定时生成数据
};

