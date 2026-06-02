#include "ShowLabel.h"


ShowLabel::ShowLabel(QObject *parent/*=nullptr*/)
{

}

ShowLabel::~ShowLabel()
{}

void ShowLabel::paintEvent(QPaintEvent *event)
{
	QLabel::paintEvent(event);//必须有，才能让背景图片显示出来
	QPainter painter(this);
	//painter.translate(move_pt); // 平移
	//painter.translate(x_move, y_move); // 平移
	//painter.scale(m_scale, m_scale); // 缩放

	// 绘制
	m_mutex.lock();
	QImage show_image = m_qimage.scaled(this->size(), Qt::KeepAspectRatio);
	m_mutex.unlock();
	QRect m_rect(0, 0, this->width(), this->height());
	painter.drawImage(m_rect, show_image);
}

void ShowLabel::wheelEvent(QWheelEvent *event)
{
	double numDegrees = event->angleDelta().y() / 180.0;

	if (numDegrees > 0)
	{
		m_scale *= 1.1;
	}
	else
	{
		m_scale *= 0.9;
	}
	update();
}

void ShowLabel::updateImage(QImage image)
{
	m_qimage = image;
	/*float h = this->height();
	float w = this->width();
	m_scale = std::min(h / m_qimage.height(), w / m_qimage.width());*/
	update();
}
