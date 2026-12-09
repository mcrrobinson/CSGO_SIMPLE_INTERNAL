#pragma once
#include <Windows.h>

#define LOG_FILE L"C:\\Users\\Squash\\Desktop\\MyLogFile.txt"
class Logger
{
public:
	Logger();
	void WriteToFile(char* text);
	~Logger();

private:
	HANDLE hfile;
	DWORD written;
};

Logger::Logger()
{
	hfile = CreateFileW(LOG_FILE, GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
}

inline void Logger::WriteToFile(char* text)
{
	WriteFile(hfile, text, strlen(text), &written, NULL);
	WriteFile(hfile, "\r\n", 2, &written, NULL);
}

Logger::~Logger()
{
	CloseHandle(hfile);
}
