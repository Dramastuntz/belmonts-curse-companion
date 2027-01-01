// SPDX-License-Identifier: GPL-3.0-or-later
// Minimal bounds-checked LZ4 block decoder with liblz4's LZ4_decompress_safe contract.
#pragma once
#include <cstddef>
#include <cstring>
inline int LZ4_decompress_safe(const char* src, char* dst, int n, int cap) {
  if (!src || !dst || n <= 0 || cap < 0) return -1;
  const auto *s = reinterpret_cast<const unsigned char*>(src), *e = s + n;
  auto *d = reinterpret_cast<unsigned char*>(dst), *o = d, *oe = d + cap;
  for (;;) {
    if (s >= e) return -1;
    const unsigned t = *s++;
    std::size_t l = t >> 4;
    if (l == 15) for (unsigned b = 255; b == 255; l += b) { if (s >= e) return -1; b = *s++; }
    if (l > std::size_t(e - s) || l > std::size_t(oe - o)) return -1;
    std::memcpy(o, s, l); o += l; s += l;
    if (s == e) return int(o - d);
    if (e - s < 2) return -1;
    const std::size_t off = s[0] | (s[1] << 8); s += 2;
    l = t & 15;
    if (l == 15) for (unsigned b = 255; b == 255; l += b) { if (s >= e) return -1; b = *s++; }
    l += 4;
    if (!off || off > std::size_t(o - d) || l > std::size_t(oe - o)) return -1;
    const unsigned char* m = o - off;
    if (off >= l) { std::memcpy(o, m, l); o += l; }
    else while (l--) *o++ = *m++;
  }
}
