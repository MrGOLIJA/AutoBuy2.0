#include "autoBuy.h"
#include "window.h"

void AutoBuy::SetAvaragePrice(int price) {
	this->averagePrice = price;
}

int AutoBuy::GetAveragePrice() {
	return this->averagePrice;
}

void AutoBuy::SetBalance(int balance) {
	this->balance = balance;
}

void AutoBuy::updateList() {

	moveAndClick({ 2049,179 });
	keybd_event(VK_RETURN, 0, 0, 0);
	keybd_event(VK_RETURN, 0, KEYEVENTF_KEYUP, 0);
}

void AutoBuy::moveAndClick(POINT pointToMove) {
	SetCursorPos(pointToMove.x, pointToMove.y);
	mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);
	mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
}

void AutoBuy::stop() {
	endFlag = true;
}

void AutoBuy::start(Window* window) {
	endFlag = false;
	window->GetBot()->onSendMessage("Автозакупка началась");
	while (balance && !endFlag) {
		RECT rectPrice = { 829,264,932,285 };
		RECT rectCount = { 966,266,1030,291 };
		this->averagePrice = ocr.readScreen(rectPrice,Type::Price);
		auto currentPrice = ocr.readScreen(rectPrice,Type::Price);
		static int i = 0;
		while ((this->averagePrice - currentPrice) < 7 && !endFlag) {
			this->averagePrice = currentPrice;
			updateList();
			emit Update(currentPrice);
			std::this_thread::sleep_for(std::chrono::milliseconds(250));
			currentPrice = ocr.readScreen(rectPrice,Type::Price);
		}
		if (endFlag) break;
		std::this_thread::sleep_for(std::chrono::milliseconds(500));
		auto count = ocr.readScreen(rectCount,Type::Count);
		auto price = ocr.readScreen(rectPrice,Type::Price);
		if ((balance - count * price) > 0) {
			buyItem(price, count);
			balance -= price * count;
			std::string message = std::format("Куплено {} по цене {}. Баланс {}", count, price, balance);
			window->GetBot()->onSendMessage(message);
			window->GetUser()->deal = { balance,price,count };
			window->GetDB()->appendUser(window->GetUser());
			std::this_thread::sleep_for(std::chrono::milliseconds(1000));
			moveAndClick({ 351,549 });
			std::this_thread::sleep_for(std::chrono::milliseconds(500));
			moveAndClick({ 2049,179 });
			std::this_thread::sleep_for(std::chrono::milliseconds(500));
			pasteText("Колокольчики 2025");
			moveAndClick({ 1824,173 });
			std::this_thread::sleep_for(std::chrono::milliseconds(250));
			moveAndClick({ 1813,324 });
			std::this_thread::sleep_for(std::chrono::milliseconds(1000));
			this->averagePrice = 0;
		}
		else {
			return;
		}
	}
}

void AutoBuy::buyItem(int price,int count) {
	moveAndClick({ 974,258 });
	std::this_thread::sleep_for(std::chrono::milliseconds(250));
	moveAndClick({ 1127,1240 });
	std::this_thread::sleep_for(std::chrono::milliseconds(250));
	pasteCount(count);
	moveAndClick({ 1277,1242 });
	std::this_thread::sleep_for(std::chrono::milliseconds(250));
	moveAndClick({ 1393,801 });
	std::this_thread::sleep_for(std::chrono::milliseconds(250));
}

void AutoBuy::pasteCount(int count) {
	keybd_event(VK_BACK, 0, 0, 0);
	keybd_event(VK_BACK, 0, KEYEVENTF_KEYUP, 0);
	auto strCount = std::to_string(count);
	for(const auto c : strCount) {
		keybd_event(static_cast<BYTE>(c), 0, 0, 0);
		std::this_thread::sleep_for(std::chrono::milliseconds(250));
		keybd_event(static_cast<BYTE>(c), 0, KEYEVENTF_KEYUP, 0);
	}
}

void AutoBuy::pasteText(const QString& text) {
	if (OpenClipboard(nullptr)) {
		EmptyClipboard();

		std::wstring wtext = text.toStdWString();
		HGLOBAL hGlobal = GlobalAlloc(GMEM_MOVEABLE, (wtext.size() + 1) * sizeof(wchar_t));
		if (hGlobal) {
			wchar_t* pGlobal = (wchar_t*)GlobalLock(hGlobal);
			wcscpy_s(pGlobal, wtext.size() + 1, wtext.c_str());
			GlobalUnlock(hGlobal);

			SetClipboardData(CF_UNICODETEXT, hGlobal);
		}
		CloseClipboard();
	}

	keybd_event(VK_CONTROL, 0, 0, 0);
	keybd_event('A', 0, 0, 0);
	std::this_thread::sleep_for(std::chrono::milliseconds(50));
	keybd_event('A', 0, KEYEVENTF_KEYUP, 0);
	keybd_event(VK_CONTROL, 0, KEYEVENTF_KEYUP, 0);
	std::this_thread::sleep_for(std::chrono::milliseconds(100));

	keybd_event(VK_CONTROL, 0, 0, 0);
	keybd_event('V', 0, 0, 0);
	std::this_thread::sleep_for(std::chrono::milliseconds(50));
	keybd_event('V', 0, KEYEVENTF_KEYUP, 0);
	keybd_event(VK_CONTROL, 0, KEYEVENTF_KEYUP, 0);
}