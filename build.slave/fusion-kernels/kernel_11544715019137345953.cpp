//Feature-sw_code:A1112A1102-A1102A1102+S2A1102axb*/+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_11544715019137345953(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_11544715019137345953(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_11544715019137345953(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
