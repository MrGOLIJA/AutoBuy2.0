#include "autoBuy.h"
#include "window.h"
#include <qapplication.h>

int main(int argc, char** argv) {
	QApplication app(argc, argv);
	QFont font("Arial", 10);
	QApplication::setFont(font);
	Window wnd;
	wnd.setFixedSize(500, 500);
	wnd.show();
	return app.exec();
}