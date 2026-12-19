#include <iostream>
#include <string>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main()
{
	WSADATA data;
	WORD ver = MAKEWORD(2, 2);

	int wsOk = WSAStartup(ver, &data);
	if (wsOk != 0)
	{
		cout << "Can't start Winsock! " << wsOk << endl;
		return 1;
	}

	sockaddr_in server;
	server.sin_family = AF_INET;
	server.sin_port = htons(12345);
	inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

	SOCKET out = socket(AF_INET, SOCK_DGRAM, 0);

	string msg;
	while (true)
	{
		msg.clear();
		getline(cin, msg);

		int sendOk = sendto(out, msg.c_str(), msg.size() + 1, 0, (sockaddr*)&server, sizeof(server));
		if (sendOk == SOCKET_ERROR)
		{
			cout << "That didn't work! " << WSAGetLastError() << endl;
		}
	}

	closesocket(out);
	WSACleanup();
}
