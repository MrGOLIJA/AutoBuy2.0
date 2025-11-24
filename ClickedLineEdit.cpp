#include "ClickedLineEdit.h"


void ClickedLineEdit::mousePressEvent(QMouseEvent* event) {
	QLineEdit::mousePressEvent(event);
	setText("");
}