//Feature-sw_code:A1102axfA1102axf*A1102ayfA1102ayf*+sqrt
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_11180554648481108675(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_11180554648481108675(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_11180554648481108675(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
