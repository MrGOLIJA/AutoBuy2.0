#pragma once
#include <qlineedit.h>

class ClickedLineEdit : public QLineEdit
{
	Q_OBJECT
public:
	ClickedLineEdit(QWidget* parent = nullptr) : QLineEdit(parent) {}
protected:
	void mousePressEvent(QMouseEvent* event);
};

