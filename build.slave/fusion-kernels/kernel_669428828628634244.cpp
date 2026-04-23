//Feature-sw_code:A0012dzbA1112A1112-azbdxb*A1102axb*-A1102dxbA1112A1112-axbdzb*A0012azb*A0012azb*+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_669428828628634244(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_669428828628634244(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_669428828628634244(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
