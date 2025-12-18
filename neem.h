#pragma once
#include <stdio.h>
#include <stdarg.h>

void logger(const char *fmt, ...)
{
	char buf[256];
	va_list args;
	va_start(args, fmt);
	vsnprintf(buf, 256, fmt, args);
	va_end(args);
	printf("%s\n", buf);
}