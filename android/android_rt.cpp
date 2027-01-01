// SPDX-License-Identifier: GPL-3.0-or-later
// Glue that lets a GNU-toolchain arm64 shared object run on Android's Bionic:
// every glibc-only symbol libstdc++/libgcc may want is defined here, privately,
// in terms of functions both C libraries export.
#include <cstddef>
#include <cstdint>
#include <exception>
#include <functional>
#include <future>
#include <new>
#include <stdexcept>
#include <system_error>
extern "C" {
[[noreturn]] void abort();
void* malloc(size_t); void free(void*);
int* __errno(); int pthread_key_create(unsigned*, void (*)(void*)); unsigned long getauxval(unsigned long); void __cxa_finalize(void*);
#define HID __attribute__((visibility("hidden")))
HID void* __dso_handle = &__dso_handle;
HID int __pthread_key_create(unsigned* k, void (*d)(void*)) { return pthread_key_create(k, d); }
HID char __libc_single_threaded = 0;
HID uintptr_t __stack_chk_guard = 0x5b1e0aff7c3d9100ull;
HID void __stack_chk_fail() { abort(); }
HID int* __errno_location() { return __errno(); }
HID unsigned long __getauxval(unsigned long t) { return getauxval(t); }
HID void __assert_fail(const char*, const char*, unsigned, const char*) { abort(); }
}
static __attribute__((destructor)) void RunStaticDestructors() { __cxa_finalize(&__dso_handle); }
namespace __cxxabiv1 { HID std::terminate_handler __terminate_handler = abort; }
namespace std {
HID void __throw_bad_alloc() { throw bad_alloc(); }
HID void __throw_bad_array_new_length() { throw bad_array_new_length(); }
HID void __throw_logic_error(const char* s) { throw logic_error(s); }
HID void __throw_length_error(const char* s) { throw length_error(s); }
HID void __throw_out_of_range(const char* s) { throw out_of_range(s); }
HID void __throw_out_of_range_fmt(const char* s, ...) { throw out_of_range(s); }
HID void __throw_invalid_argument(const char* s) { throw invalid_argument(s); }
HID void __throw_runtime_error(const char* s) { throw runtime_error(s); }
HID void __throw_system_error(int) { throw runtime_error("system error"); }
HID void __throw_bad_cast() { throw bad_cast(); }
}
HID void* operator new(size_t n) { if (void* p = malloc(n ? n : 1)) return p; throw std::bad_alloc(); }
HID void* operator new(size_t n, const std::nothrow_t&) noexcept { return malloc(n ? n : 1); }
HID void* operator new[](size_t n) { return operator new(n); }
HID void operator delete(void* p) noexcept { free(p); }
HID void operator delete(void* p, size_t) noexcept { free(p); }
HID void operator delete[](void* p) noexcept { free(p); }
HID void operator delete[](void* p, size_t) noexcept { free(p); }
