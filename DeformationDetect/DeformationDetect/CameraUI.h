#pragma once

#include <QMainWindow>
#include "ui_CameraUI.h"

class CameraUI : public QMainWindow
{
	Q_OBJECT

public:
	CameraUI(QWidget *parent = nullptr);
	~CameraUI();

	void InitWidget();

private:
	Ui::CameraUIClass ui;
};
