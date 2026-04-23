//Feature-sw_code:A1112A1102*S2A1112A1112*azfdzb-A1112axbA1102axb*A1112azb*A1112axbazbA1102axb*A1112dxb*A1102*-dxf+A1112aybA1102ayb*A1112azb*A1112aybazbA1102ayb*A1112dyb*A1102*-dyf+*-A1102/
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_7338183325372557907(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_7338183325372557907(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_7338183325372557907(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
