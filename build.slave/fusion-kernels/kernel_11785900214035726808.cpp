//Feature-sw_code:A1112A1112+S2A1112*-A0012*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_11785900214035726808(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_11785900214035726808(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_11785900214035726808(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
