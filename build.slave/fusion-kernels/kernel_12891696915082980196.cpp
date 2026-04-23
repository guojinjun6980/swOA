//Feature-sw_code:A1112dyb
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_12891696915082980196(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_12891696915082980196(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_12891696915082980196(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
