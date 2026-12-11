#pragma once
#ifndef _GNU_SOURCE
#define _GNU_SOURCE 1
#endif
#include <locale.h>
#ifndef __locale_t_defined
typedef void *locale_t;
#define __locale_t_defined 1
#endif
#include <time.h>
#ifdef __cplusplus
extern "C" int nanosleep(const struct timespec *request, struct timespec *remaining);
#endif
