//Feature-sw_code:A1112axf
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_12223826140193127571(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_12223826140193127571(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_12223826140193127571(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
