#include <iostream>
#include <string>
#include <ws2tcpip.h>

#pragma comment (lib, "ws2_32.lib")

using namespace std;

int main()
{
	WSADATA wsData;
	WORD ver = MAKEWORD(2, 2);

	int wsOk = WSAStartup(ver, &wsData);
	if (wsOk != 0)
	{
		cerr << "Can't initialize Winsock! Quitting" << endl;
		return 1;
	}

	SOCKET listening = socket(AF_INET, SOCK_STREAM, 0);
	if (listening == INVALID_SOCKET)
	{
		cerr << "Can't create a socket! Quitting" << endl;
		return 1;
	}

	sockaddr_in hint;
	hint.sin_family = AF_INET;
	hint.sin_port = htons(54000);
	hint.sin_addr.S_un.S_addr = INADDR_ANY;

	bind(listening, (sockaddr*)&hint, sizeof(hint));
	listen(listening, SOMAXCONN);

	sockaddr_in client;
	int clientSize = sizeof(client);
	SOCKET clientSocket = accept(listening, (sockaddr*)&client, &clientSize);

	char host[256];
	ZeroMemory(host, 256);
	inet_ntop(AF_INET, &client.sin_addr, host, 256);
	cout << host << " connected on port " << ntohs(client.sin_port) << endl;

	closesocket(listening);

	// выход по таймауту: 30 секунд без сообщений
	DWORD timeout = 30000;
	setsockopt(clientSocket, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));

	char buf[4096];
	while (true)
	{
		ZeroMemory(buf, 4096);
		int bytesReceived = recv(clientSocket, buf, 4096, 0);
		if (bytesReceived == SOCKET_ERROR)
		{
			if (WSAGetLastError() == WSAETIMEDOUT)
			{
				cout << "Timeout: no messages for 30 seconds" << endl;
			}
			else
			{
				cerr << "Error in recv(). Quitting" << endl;
			}
			break;
		}

		if (bytesReceived == 0)
		{
			cout << "Client disconnected" << endl;
			break;
		}

		string message(buf, 0, bytesReceived);

		// выход по спецсимволу
		if (message == "#")
		{
			cout << "Client sent #. Quitting" << endl;
			break;
		}

		cout << message << endl;
		send(clientSocket, buf, bytesReceived, 0);
	}

	closesocket(clientSocket);
	WSACleanup();
}
