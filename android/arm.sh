#!/bin/bash
# Builds and self-checks the Android arm64 module on an arm64 Linux host (GCC 11+).
set -e; cd "$(dirname "$0")/.."; mkdir -p a; M=native/modules
C="-std=c++20 -ffp-contract=off -ffixed-x18 -include android/bionic_abi.h -O2 -fPIC -fvisibility=hidden -fvisibility-inlines-hidden -ffunction-sections -fdata-sections -fno-gnu-unique -fno-stack-protector -mno-outline-atomics -U_FORTIFY_SOURCE -DNDEBUG -D_GLIBCXX_EXTERN_TEMPLATE=0 -ffile-prefix-map=$PWD=modules -Iinc -Iandroid/bc -Ishim -I$M"
S="0100BA4026E94000 belmont_assets belmont_map_assets belmont_map_tiles belmont_map_fog belmont_map_render belmont_world_map belmont_map_labels belmont_map_landmarks belmont_equipment_assets belmont_landmark_render belmont_objective_labels chained_echoes_unity"
for s in $S; do [ a/$s.o -nt $M/$s.cpp ] || echo "g++ $C -c $M/$s.cpp -o a/$s.o"; done | xargs -P3 -I{} sh -c "{}"
g++ $C -w -c android/bc/bc_decoder.cpp -o a/bc.o; g++ $C -w -c android/android_rt.cpp -o a/rt.o
O=$(for s in $S bc rt; do echo a/$s.o; done)
L="-shared -nostdlib -nostartfiles -Wl,-soname,0100BA4026E94000.so -Wl,--gc-sections -Wl,-Bsymbolic -Wl,--hash-style=both -Wl,-z,max-page-size=16384 -Wl,-z,relro,-z,now -Wl,--eh-frame-hdr -Wl,--version-script=exports.map -Wl,--build-id=none"
X="-Wl,--start-group $(g++ -print-file-name=libstdc++.a) $(g++ -print-file-name=libgcc.a) $(g++ -print-file-name=libgcc_eh.a) -Wl,--end-group"
# pass 1: what must the system C library supply?
g++ $L $O $X -Wl,--unresolved-symbols=ignore-all -o a/p1.so
nm -D --undefined-only a/p1.so | awk '{print $2}' | sort -u > a/need.txt; cat a/need.txt | tr '\n' ' '; echo
MATH='^(ceilf?|floorf?|fmaxf?|fminf?|fmodf?|hypotf?|ldexpf?|ll?roundf?|nearbyintf?|powf?|roundf?|rintf?|truncf?|sqrtf?|expf?|exp2f?|logf?|sinf?|cosf?|sincosf?|tanf?|atan2?f?|acosf?|asinf?)$'
grep -E "$MATH" a/need.txt > a/m.txt || true; grep -vE "$MATH" a/need.txt | grep -v dl_iterate_phdr > a/c.txt; echo dl_iterate_phdr > a/d.txt
stub(){ sed 's/.*/void &(void){}/' $1 > a/$2.c; gcc -w -fno-builtin -shared -nostdlib -Wl,-soname,$2.so -o a/$2.so a/$2.c; }
stub a/c.txt libc; stub a/m.txt libm; stub a/d.txt libdl
g++ $L $O $X a/libc.so a/libm.so a/libdl.so -Wl,--no-undefined -o a/0100BA4026E94000.so
strip --strip-all a/0100BA4026E94000.so; ls -la a/0100BA4026E94000.so
readelf -d a/0100BA4026E94000.so | grep -E 'NEEDED|SONAME|TEXTREL|FLAGS'; readelf -V a/0100BA4026E94000.so | head -5; readelf -lW a/0100BA4026E94000.so | grep -E 'LOAD|TLS|EH_FRAME|INTERP'; readelf -rW a/0100BA4026E94000.so | awk '{print $3}' | grep R_ | sort | uniq -c; nm -D --defined-only a/0100BA4026E94000.so
