#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"
#include <string.h>

extern "C" {
  void sw_memcpy_host(void *des, void *src, long length, int type);
}
void sw_memcpy(void *des, void *src, long length, int type) {
//printf("this is sw_memcpy\n");
  sw_memcpy_host(des, src, length, type);
//if(type==0) memcpy(des,src,length*sizeof(int));
//if(type==1) memcpy(des,src,length*sizeof(float));
//if(type==2) memcpy(des,src,length*sizeof(double));
}

