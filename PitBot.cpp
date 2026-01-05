#include <Windows.h>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// 所有符合要求的minecrft窗口
vector<HWND> hwnds;
// 用户启用的minecraft窗口
vector<HWND> finals;
// 本程序句柄
HWND self_hwnd = GetConsoleWindow();
// 是否启用ctrl(疾跑)
bool ctrl = 0;
// 时间调整
int down_time = 3000, up_time = 3000;

// 从所有窗口中找到mincraft窗口
BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lParam) {
	wchar_t name[256];
	GetClassName(hwnd, name, 256);
	// 通过类名匹配
	if (wstring(name) == L"LWJGL") { hwnds.push_back(hwnd); }
	return TRUE;
}

int main() {
	SetConsoleTitle(L"PitBot 2.2");
	cout << "Made by Wang125510&DYCCCC" << endl;
	cout << "请在征得服务器管理员同意后使用，使用本程序导致的所有后果，本人概不负责" << endl << endl;
	Sleep(1000);

	hwnds.clear();
	EnumWindows(EnumWindowsProc, 0);

	if (hwnds.empty()) {
		cout << "没有找到任何Minecraft窗口" << endl;
		system("pause>nul");
		return 0;
	}

	cout << "找到 " << hwnds.size() << " 个Minecraft窗口: " << endl;
	for (int i = 0; i < hwnds.size(); i++) {
		int temp;
		cout << "第" << (i + 1) << "个句柄: " << size_t(hwnds[i]) << endl;
		cout << "现在显示窗口以方便判断" << endl;
		Sleep(1000);
		SwitchToThisWindow(hwnds[i], true);
		Sleep(1000);
		SwitchToThisWindow(self_hwnd, true);
		cout << "是否启用，启用输入1，不启用输入0: " << endl;
		cin >> temp;
		if (temp) { finals.emplace_back(hwnds[i]); }
	}

	cout << "是否启用ctrl，启用输入1，不启用输入0: " << endl;
	cin >> ctrl;

	cout << "请输入按下w后多久抬起(单位毫秒，推荐2700): " << endl;
	cin >> down_time;
	cout << "请输入抬起w后多久按下(单位毫秒，推荐3000): " << endl;
	cin >> up_time;

	// 构造WM_KEYDOWN和WM_KEYUP的lParam
	WPARAM vk = 'W';
	UINT scancode = MapVirtualKey(vk, MAPVK_VK_TO_VSC);
	LPARAM lParamDown = 1 | (scancode << 16);
	LPARAM lParamUp = 1 | (scancode << 16) | (1 << 30) | (1UL << 31);

	cout << "开始自动发送W键按下和松开消息，请不要关闭此窗口" << endl;
	while (true) {
		for (HWND hwnd : finals) {
			if (ctrl) { PostMessage(hwnd, WM_KEYDOWN, VK_CONTROL, 0); }
			PostMessage(hwnd, WM_KEYDOWN, vk, lParamDown);
		}
		Sleep(down_time);
		for (HWND hwnd : finals) {
			PostMessage(hwnd, WM_KEYUP, vk, lParamUp);
		}
		Sleep(up_time);
	}
	return 0;
}