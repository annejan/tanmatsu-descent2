// SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Build: gcc -O2 -shared -fPIC -o probe.so host-probe.c -ldl; run the host
// d2x-rebirth with LD_PRELOAD=probe.so and send SIGUSR1.
// LD_PRELOAD probe for the host scout: on SIGUSR1, print heap in use, peak
// heap, frames (SDL_Flip calls) and CPU time to stderr.
#define _GNU_SOURCE
#include <dlfcn.h>
#include <malloc.h>
#include <signal.h>
#include <stdio.h>
#include <time.h>
#include <sys/resource.h>
static unsigned long frames; static size_t peak;
static void sample(void){ struct mallinfo2 m = mallinfo2(); size_t u = m.uordblks + m.hblkhd; if (u > peak) peak = u; }
static void on_usr1(int s){ (void)s; struct mallinfo2 m = mallinfo2(); struct rusage r; getrusage(RUSAGE_SELF,&r);
  fprintf(stderr,"PROBE heap_in_use=%zu peak_sampled=%zu frames=%lu cpu_ms=%ld\n", (size_t)(m.uordblks+m.hblkhd), peak, frames,
  (long)(r.ru_utime.tv_sec*1000+r.ru_utime.tv_usec/1000+r.ru_stime.tv_sec*1000+r.ru_stime.tv_usec/1000)); }
__attribute__((constructor)) static void init(void){ signal(SIGUSR1,on_usr1); }
int SDL_Flip(void* s){ static int (*real)(void*); if(!real) real = dlsym(RTLD_NEXT,"SDL_Flip"); frames++; if ((frames & 15) == 0) sample(); return real(s); }
#include <execinfo.h>
#include <unistd.h>
#include <string.h>
extern void* __libc_malloc(size_t); extern void* __libc_calloc(size_t,size_t);
static __thread int inside;
static void big(size_t n){ if (inside) return; inside = 1; void* bt[12]; int k = backtrace(bt, 12); char b[64]; int l = snprintf(b,sizeof b,"PROBE big alloc %zu\n", n); write(2,b,l); backtrace_symbols_fd(bt+2, k-2, 2); inside = 0; }
void* malloc(size_t n){ if (n >= 200000) big(n); return __libc_malloc(n); }
void* calloc(size_t a, size_t b){ if (a*b >= 200000) big(a*b); return __libc_calloc(a,b); }
