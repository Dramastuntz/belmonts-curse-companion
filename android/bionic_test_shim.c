// Android (Bionic) lock semantics over glibc: lock word and type live in the first int.
#define _GNU_SOURCE
#include <pthread.h>
#include <stdatomic.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <time.h>
#include <dlfcn.h>
#include <sys/syscall.h>
#include <linux/futex.h>
typedef struct { _Atomic unsigned st; _Atomic int owner; unsigned cnt; } M;
typedef struct { _Atomic unsigned seq; } C;
static long fx(void*a,int op,unsigned v,const struct timespec*t){return syscall(SYS_futex,a,op|FUTEX_PRIVATE_FLAG,v,t,0,~0u);}
static int self(void){static __thread int t;if(!t)t=syscall(SYS_gettid);return t;}
int pthread_mutex_lock(pthread_mutex_t*p){M*m=(M*)p;unsigned ty=m->st&0xC000;
 if(ty==0x4000&&m->owner==self()){m->cnt++;return 0;}
 if(!ty&&m->owner==self())fprintf(stderr,"DEADLOCK: thread re-locks a normal mutex %p\n",(void*)m);
 unsigned e=ty;if(!atomic_compare_exchange_strong(&m->st,&e,ty|1)){while(atomic_exchange(&m->st,ty|2)!=ty)fx(&m->st,FUTEX_WAIT,ty|2,0);}
 m->owner=self();m->cnt=0;return 0;}
int pthread_mutex_trylock(pthread_mutex_t*p){M*m=(M*)p;unsigned ty=m->st&0xC000,e=ty;if(ty==0x4000&&m->owner==self()){m->cnt++;return 0;}
 if(!atomic_compare_exchange_strong(&m->st,&e,ty|1))return EBUSY;m->owner=self();m->cnt=0;return 0;}
int pthread_mutex_unlock(pthread_mutex_t*p){M*m=(M*)p;unsigned ty=m->st&0xC000;if(ty==0x4000&&m->cnt){m->cnt--;return 0;}
 m->owner=0;if(atomic_exchange(&m->st,ty)==(ty|2))fx(&m->st,FUTEX_WAKE,1,0);return 0;}
static int cw(pthread_cond_t*c,pthread_mutex_t*m,int ck,const struct timespec*t){C*x=(C*)c;unsigned s=x->seq;pthread_mutex_unlock(m);
 long r=fx(&x->seq,FUTEX_WAIT_BITSET|(ck==CLOCK_REALTIME?FUTEX_CLOCK_REALTIME:0),s,t);int e=r<0&&errno==ETIMEDOUT?ETIMEDOUT:0;pthread_mutex_lock(m);return e;}
int pthread_cond_wait(pthread_cond_t*c,pthread_mutex_t*m){return cw(c,m,CLOCK_MONOTONIC,0);}
int pthread_cond_timedwait(pthread_cond_t*c,pthread_mutex_t*m,const struct timespec*t){return cw(c,m,CLOCK_REALTIME,t);}
int pthread_cond_clockwait(pthread_cond_t*c,pthread_mutex_t*m,clockid_t k,const struct timespec*t){return cw(c,m,k,t);}
int pthread_cond_signal(pthread_cond_t*c){((C*)c)->seq++;fx(c,FUTEX_WAKE,1,0);return 0;}
int pthread_cond_broadcast(pthread_cond_t*c){((C*)c)->seq++;fx(c,FUTEX_WAKE,0x7fffffff,0);return 0;}
int pthread_cond_destroy(pthread_cond_t*c){return 0;}
// Bionic's default thread stack is about 1 MiB, not 8
int pthread_create(pthread_t*t,const pthread_attr_t*a,void*(*f)(void*),void*u){static int(*r)(pthread_t*,const pthread_attr_t*,void*(*)(void*),void*);
 if(!r)r=dlsym(RTLD_NEXT,"pthread_create");if(a)return r(t,a,f,u);pthread_attr_t b;pthread_attr_init(&b);pthread_attr_setstacksize(&b,1008*1024);int e=r(t,&b,f,u);pthread_attr_destroy(&b);return e;}
