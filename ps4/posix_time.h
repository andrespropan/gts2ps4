#pragma once
#ifndef _GNU_SOURCE
#define _GNU_SOURCE 1
#endif
#include <sys/types.h>
#include <locale.h>
#include <time.h>
#ifdef __cplusplus
extern "C" int nanosleep(const struct timespec *request, struct timespec *remaining);
#endif
