#ifndef __fusion_kernels__COMMON_H__
#define __fusion_kernels__COMMON_H__
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
typedef int oa_int3[3];
#define min(a,b) ((a)<(b))?(a):(b)
#define BLOCK_NUM 32
#define SLAVES_XYZ 32
#define SLAVES_XYO 8
#define SLAVES SLAVES_XYZ
// test code
#define TIME(a,b) (1000.0*((b).tv_sec-(a).tv_sec)+0.001*((b).tv_usec-(a).tv_usec))
// test code

#define calc_id2(i,j,k,S0,S1) ((k)*(S0)*(S1)+(j)*(S0)+(i))
#define D2_calc_id(i,j,S0) ((j)*(S0)+(i))
#define ALIGNED(addr) ((((unsigned long)(addr)>>6)+1)<<6)
typedef struct open_array {
    void **list;
    int o;
}open_array;

typedef struct copy_data{
  int type;
  void *des;
  void *src;
  long length;
}copy_data;
//static char MEM[128*1024];
/*
static inline unsigned long rpcc()
{
    unsigned long time;
    asm("rtc %0": "=r" (time) : );
    return time;
}
*/
#endif
