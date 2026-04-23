//Feature-sw_code:A1112S2*A1112*A1112+S2*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_11734272273339620725(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_11734272273339620725(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_11734272273339620725(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
