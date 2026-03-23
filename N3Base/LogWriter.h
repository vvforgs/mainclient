#pragma once

#include <string>
#include <fstream>

class CLogWriter
{
public:
	static void Open(const std::string& szFN);
	static void Close();
	static void Write(const char *lpszFormat, ...);

protected:
	static std::string s_szFileName;

	CLogWriter();
	virtual ~CLogWriter();
};
