//Feature-sw_code:A1102A1112*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_14516561621248944045(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_14516561621248944045(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_14516561621248944045(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
