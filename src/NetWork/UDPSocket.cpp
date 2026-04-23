#include "pch.h"
#include "UDPSocket.h"

namespace Sockets
{
	bool Start()
	{
		WSAData wsaData;
		return WSAStartup(MAKEWORD(2, 2), &wsaData) == 0;
	}
	void Release()
	{
		WSACleanup();
	}
	int GetError()
	{
		return WSAGetLastError();
	}
	void CloseSocket(SOCKET s)
	{
		closesocket(s);
	}
}

UDPSocket::UDPSocket()
	: mSocket(INVALID_SOCKET)
{
	ZeroMemory(&mAddr, sizeof(mAddr));

	mSocket = ::socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (mSocket == INVALID_SOCKET) {
		assert(false && "Échec création socket UDP");
	}
}

UDPSocket::~UDPSocket()
{
	if (mSocket != INVALID_SOCKET) {
		closesocket(mSocket);
		mSocket = INVALID_SOCKET;
	}
}

bool UDPSocket::Bind(const char* ipaddress, unsigned short port)
{
	if (inet_pton(AF_INET, ipaddress, &mAddr.sin_addr) <= 0)
		return false;
	mAddr.sin_family = AF_INET;
	mAddr.sin_port = htons(port);

	return bind(mSocket, reinterpret_cast<sockaddr*>(&mAddr), sizeof(mAddr)) == 0;
}

int UDPSocket::SendTo(const Bousk::uint8* data, size_t len, const char* ip, u_short port)
{
	sockaddr_in to_ = {};
	if (inet_pton(AF_INET, ip, &to_.sin_addr) <= 0)
		return SOCKET_ERROR;
	to_.sin_family = AF_INET;
	to_.sin_port = htons(port);

	int sent = sendto(mSocket, reinterpret_cast<const char*>(data), static_cast<int>(len), 0, reinterpret_cast<const sockaddr*>(&to_), sizeof(to_));
	if (sent == SOCKET_ERROR)
		return -1;
	return sent;
}

int UDPSocket::ReceiveFrom(Bousk::uint8* buffer, unsigned int len)
{
	std::string ip;
	unsigned short port = 0;
	return ReceiveFrom(buffer, len, ip, port);
}

int UDPSocket::ReceiveFrom(Bousk::uint8* buffer, unsigned int len, std::string& outIp, unsigned short& outPort)
{
	sockaddr_in from = {};
	socklen_t fromlen = sizeof(from);
	int received = recvfrom(mSocket, reinterpret_cast<char*>(buffer), static_cast<int>(len), 0, reinterpret_cast<sockaddr*>(&from), &fromlen);
	if (received == SOCKET_ERROR)
		return -1;
	char ipbuf[INET_ADDRSTRLEN] = { 0 };
	inet_ntop(AF_INET, &from.sin_addr, ipbuf, sizeof(ipbuf));
	outIp = ipbuf;
	outPort = ntohs(from.sin_port);
	return received;
}

void UDPSocket::SetNonBlocking(bool nonBlocking)
{
	u_long mode = nonBlocking ? 1ul : 0ul;
	ioctlsocket(mSocket, FIONBIO, &mode);
}