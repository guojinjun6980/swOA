//Feature-sw_code:A1112azbA1112*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_16514618981259130990(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_16514618981259130990(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_16514618981259130990(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
