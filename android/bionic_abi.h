// Android keeps a mutex's type in bits 14-15 of its first word; glibc keeps it at offset 16.
#pragma once
#include <pthread.h>
#undef PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP
#define PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP { { 0x4000 } }
