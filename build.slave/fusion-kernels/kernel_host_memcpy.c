#include <stdlib.h>
#include <stdio.h>
#include <athread.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include "common.h"

extern SLAVE_FUN(sw_memcpy)(void *);
void sw_memcpy_host(void *des, void *src, long length, int type)
{
  copy_data cd;
  cd.des=des;
  cd.src=src;
  cd.length=length;
  cd.type=type;
//    printf("%s,%d\n",__FILE__,__LINE__);
  athread_spawn(sw_memcpy,&cd);//fflush(NULL);
//    printf("%s,%d\n",__FILE__,__LINE__);
  athread_join();
//    printf("%s,%d\n",__FILE__,__LINE__);
}
/*
   static inline unsigned long rpcc()
   {
   unsigned long time;
   asm("rtc %0": "=r" (time) : );
   return time;
   }
   */
