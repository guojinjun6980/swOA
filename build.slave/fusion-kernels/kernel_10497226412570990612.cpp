//Feature-sw_code:A1112S2A1112A1112+S2A1112*-A1102-*+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_10497226412570990612(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_10497226412570990612(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_10497226412570990612(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
