#pragma once
#include <winsock.h>

namespace Sockets
{
	bool Start();
	void Release();
	int GetError();
	void CloseSocket(SOCKET s);
}

class UDPSocket
{
public:
	UDPSocket();
	~UDPSocket();

	bool Bind(const char* ipaddress, unsigned short port);
	int SendTo(const Bousk::uint8* data, size_t len, const char* ip, u_short port);
	int ReceiveFrom(Bousk::uint8* buffer, unsigned int len);
	int ReceiveFrom(Bousk::uint8* buffer, unsigned int len, std::string& outIp, unsigned short& outPort);

	void SetNonBlocking(bool nonBlocking);

private:
	SOCKET mSocket;

	sockaddr_in mAddr;
};
