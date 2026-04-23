//Feature-sw_code:A1112A1112cos+cosA1112cos+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_10484618917739937341(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_10484618917739937341(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_10484618917739937341(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
