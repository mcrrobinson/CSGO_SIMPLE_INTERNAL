#pragma once
#include "logger.h"

void Logger::WriteToFile(char* text)
{
	WriteFile(hfile, text, strlen(text), &written, NULL);
	WriteFile(hfile, "\r\n", 2, &written, NULL);
}