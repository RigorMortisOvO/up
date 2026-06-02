#pragma once

#include <QLabel>
#include <QPainter>
#include <QPoint>
#include <QColor>
#include <QPen>
#include <QImage>
#include <QMutex>
#include <QPixmap>
#include <QWheelEvent>
#include "Global.h"
class ShowLabel  : public QLabel
{
	Q_OBJECT

public:
	ShowLabel(QObject *parent=nullptr);
	~ShowLabel();
protected:
	void paintEvent(QPaintEvent *event) override;

	virtual void wheelEvent(QWheelEvent *event) override;

public:

public slots:
	void updateImage(QImage image);
private:
	QPixmap m_pixmap;
	QImage m_qimage;
	QMutex m_mutex;
};
