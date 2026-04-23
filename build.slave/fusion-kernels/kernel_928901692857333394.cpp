//Feature-sw_code:A1112A1112A1112*/
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_928901692857333394(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_928901692857333394(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_928901692857333394(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
