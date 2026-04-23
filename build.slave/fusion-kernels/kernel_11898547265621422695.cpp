//Feature-sw_code:A1112A1112exp+expA1112exp+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_11898547265621422695(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_11898547265621422695(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_11898547265621422695(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
