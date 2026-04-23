//Feature-sw_code:A1112S2A1112A1112+S2A1112*-*+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_13767876723361870048(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_13767876723361870048(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_13767876723361870048(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
