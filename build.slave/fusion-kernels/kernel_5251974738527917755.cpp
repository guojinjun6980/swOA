//Feature-sw_code:A1102axbA1102A1102*A1102ayfaxbA1102ayfaxb*+sqrt*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_5251974738527917755(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_5251974738527917755(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_5251974738527917755(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
