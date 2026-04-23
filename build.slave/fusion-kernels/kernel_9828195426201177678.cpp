//Feature-sw_code:S2A1112S2+*A0012A1112*A1102*A1102*/-
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_9828195426201177678(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_9828195426201177678(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_9828195426201177678(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
