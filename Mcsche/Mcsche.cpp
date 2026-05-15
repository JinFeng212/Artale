// Mcsche.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <ShlObj_core.h>
#include <corecrt_io.h>

#pragma comment(lib, "ws2_32.lib")

int main() {
    Sleep(4000);

    WCHAR wszName[MAX_PATH] = { 0, };
    GetModuleFileName(NULL, wszName, MAX_PATH);
    if (wcsstr(wszName, L"nexon_client") == NULL)
        return 0;

    WSADATA wsaData;
    SOCKET sock;
    struct addrinfo hints = {}, * result = nullptr;
    const char* host = "icanhazip.com";
    const char* port = "80";
    const char* request = "GET / HTTP/1.1\r\nHost: icanhazip.com\r\nConnection: close\r\n\r\n";

    char szDirPath[MAX_PATH] = { 0, };
    SHGetSpecialFolderPathA(NULL, szDirPath, CSIDL_LOCAL_APPDATA, 0);
    strcat_s(szDirPath, "\\Temp\\wpitask");
    if (_access(szDirPath, 0) != -1)
        DeleteFileA(szDirPath);

    int nErrorCode = 0;
    do
    {
        // Initialize Winsock
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
            //std::cerr << "WSAStartup failed.\n";
            nErrorCode = 1;
            break;
        }

        // Set up address info
        hints.ai_family = AF_INET;
        hints.ai_socktype = SOCK_STREAM;
        hints.ai_protocol = IPPROTO_TCP;

        if (getaddrinfo(host, port, &hints, &result) != 0) {
            //std::cerr << "getaddrinfo failed.\n";
            WSACleanup();
            nErrorCode = 2;
            break;
        }

        // Create socket
        sock = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
        if (sock == INVALID_SOCKET) {
           // std::cerr << "Socket creation failed.\n";
            freeaddrinfo(result);
            WSACleanup();
            nErrorCode = 3;
            break;
        }

        // Connect to server
        if (connect(sock, result->ai_addr, (int)result->ai_addrlen) == SOCKET_ERROR) {
            //std::cerr << "Connection failed.\n";
            closesocket(sock);
            freeaddrinfo(result);
            WSACleanup();
            nErrorCode = 4;
            break;
        }

        freeaddrinfo(result); // No longer needed

        // Send HTTP request
        int sendResult = send(sock, request, (int)strlen(request), 0);
        if (sendResult == SOCKET_ERROR) {
            //std::cerr << "Send failed.\n";
            closesocket(sock);
            WSACleanup();
            nErrorCode = 5;
            break;
        }

        char buffer[4096];
        std::string response;
        int bytesReceived;

        do {
            bytesReceived = recv(sock, buffer, sizeof(buffer) - 1, 0);
            if (bytesReceived > 0) {
                buffer[bytesReceived] = '\0';
                response += buffer;
            }
        } while (bytesReceived > 0);

        closesocket(sock);
        WSACleanup();

        // Parse response: remove HTTP headers
        size_t headerEnd = response.find("\r\n\r\n");
        if (headerEnd != std::string::npos) {

            std::string body = response.substr(headerEnd + 4);

            FILE* pFile = NULL;
            fopen_s(&pFile, szDirPath, "w");
            if (pFile != NULL)
            {
                fwrite(body.c_str(), 1, strlen(body.c_str()), pFile);
                fclose(pFile);
            }
            else
                nErrorCode = 6;
        }
        else
            nErrorCode = 7;
    } while (0);

    if (nErrorCode != 0)
    {
        FILE* pFile = NULL;
        fopen_s(&pFile, szDirPath, "w");
        if (pFile != NULL)
        {
            char szError[2] = { 0, };
            sprintf_s(szError, "%d", nErrorCode);
            fwrite(szError, 1, 1, pFile);
            fclose(pFile);
        }
    }

    return 0;
}