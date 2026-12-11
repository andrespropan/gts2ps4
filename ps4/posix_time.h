#pragma once
#include <time.h>
#ifdef __cplusplus
extern "C" int nanosleep(const struct timespec *request, struct timespec *remaining);
#endif
