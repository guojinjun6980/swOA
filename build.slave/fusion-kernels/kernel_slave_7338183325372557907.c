#include <simd.h>
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "string.h"
#include "slave.h"
#include "common.h"
#include "assert.h"
#include  <math_cxl_9cg.h>

extern __thread_local  char MEM[131072];
void kernel_slave_7338183325372557907(open_array *oa) {
  int my_id;
  volatile open_array slave_oa;
  my_id = CRTS_smng_get_tid();
  CRTS_dma_get(&slave_oa, oa, sizeof(open_array));

  const double D_0 = ((double*)slave_oa.list[2])[0];

  //o = 1;//temp wangdong
  int o = slave_oa.o;
  oa_int3* oa_int3_p = (oa_int3*)(slave_oa.list[26]);
  const int S0_0 = oa_int3_p[0][0];    const int S0_1 = oa_int3_p[0][1];
  const int S1_0 = oa_int3_p[1][0];    const int S1_1 = oa_int3_p[1][1];
  const int S2_0 = oa_int3_p[2][0];    const int S2_1 = oa_int3_p[2][1];
  const int S3_0 = oa_int3_p[3][0];    const int S3_1 = oa_int3_p[3][1];
  const int S4_0 = oa_int3_p[4][0];    const int S4_1 = oa_int3_p[4][1];
  const int S5_0 = oa_int3_p[5][0];    const int S5_1 = oa_int3_p[5][1];
  const int S6_0 = oa_int3_p[6][0];    const int S6_1 = oa_int3_p[6][1];
  const int S7_0 = oa_int3_p[7][0];    const int S7_1 = oa_int3_p[7][1];
  const int S8_0 = oa_int3_p[8][0];    const int S8_1 = oa_int3_p[8][1];
  const int S9_0 = oa_int3_p[9][0];    const int S9_1 = oa_int3_p[9][1];
  const int S10_0 = oa_int3_p[10][0];    const int S10_1 = oa_int3_p[10][1];
  const int S11_0 = oa_int3_p[11][0];    const int S11_1 = oa_int3_p[11][1];
  const int S12_0 = oa_int3_p[12][0];    const int S12_1 = oa_int3_p[12][1];
  const int S13_0 = oa_int3_p[13][0];    const int S13_1 = oa_int3_p[13][1];
  const int S14_0 = oa_int3_p[14][0];    const int S14_1 = oa_int3_p[14][1];
  const int S15_0 = oa_int3_p[15][0];    const int S15_1 = oa_int3_p[15][1];
  const int S16_0 = oa_int3_p[16][0];    const int S16_1 = oa_int3_p[16][1];
  const int S17_0 = oa_int3_p[17][0];    const int S17_1 = oa_int3_p[17][1];
  const int S18_0 = oa_int3_p[18][0];    const int S18_1 = oa_int3_p[18][1];
  const int S19_0 = oa_int3_p[19][0];    const int S19_1 = oa_int3_p[19][1];
  const int S20_0 = oa_int3_p[20][0];    const int S20_1 = oa_int3_p[20][1];
  const int S21_0 = oa_int3_p[21][0];    const int S21_1 = oa_int3_p[21][1];
  const int S22_0 = oa_int3_p[22][0];    const int S22_1 = oa_int3_p[22][1];
  const int S23_0 = oa_int3_p[23][0];    const int S23_1 = oa_int3_p[23][1];
  const int S24_0 = oa_int3_p[24][0];    const int S24_1 = oa_int3_p[24][1];

  oa_int3 lbound, rbound, sp;
  lbound[0] = oa_int3_p[25][0];    lbound[1] = oa_int3_p[25][1];    lbound[2] = oa_int3_p[25][2];  
  rbound[0] = oa_int3_p[26][0];    rbound[1] = oa_int3_p[26][1];    rbound[2] = oa_int3_p[26][2];  
  sp[0] = oa_int3_p[27][0];    sp[1] = oa_int3_p[27][1];    sp[2] = oa_int3_p[27][2];  

  double *list_0;  list_0 = (double *) slave_oa.list[0];
  double *list_1;  list_1 = (double *) slave_oa.list[1];
  double *list_3;  list_3 = (double *) slave_oa.list[3];
  double *list_4;  list_4 = (double *) slave_oa.list[4];
  double *list_5;  list_5 = (double *) slave_oa.list[5];
  double *list_6;  list_6 = (double *) slave_oa.list[6];
  double *list_7;  list_7 = (double *) slave_oa.list[7];
  double *list_8;  list_8 = (double *) slave_oa.list[8];
  double *list_9;  list_9 = (double *) slave_oa.list[9];
  double *list_10;  list_10 = (double *) slave_oa.list[10];
  double *list_11;  list_11 = (double *) slave_oa.list[11];
  double *list_12;  list_12 = (double *) slave_oa.list[12];
  double *list_13;  list_13 = (double *) slave_oa.list[13];
  double *list_14;  list_14 = (double *) slave_oa.list[14];
  double *list_15;  list_15 = (double *) slave_oa.list[15];
  double *list_16;  list_16 = (double *) slave_oa.list[16];
  double *list_17;  list_17 = (double *) slave_oa.list[17];
  double *list_18;  list_18 = (double *) slave_oa.list[18];
  double *list_19;  list_19 = (double *) slave_oa.list[19];
  double *list_20;  list_20 = (double *) slave_oa.list[20];
  double *list_21;  list_21 = (double *) slave_oa.list[21];
  double *list_22;  list_22 = (double *) slave_oa.list[22];
  double *list_23;  list_23 = (double *) slave_oa.list[23];
  double *list_24;  list_24 = (double *) slave_oa.list[24];
  double *list_25;  list_25 = (double *) slave_oa.list[25];
  int ist=o ;   int ied=o + sp[0] ;
  int jst=o ;   int jed=o + sp[1] ;
  int kst=o ;   int ked=o + sp[2] ;
  int i, j, k;

// generateDeclare
  int athread_cnt_o=0; 
  int athread_cnt_j=0; 
  int athread_cnt_k=0; 
  int g_len = 0;

//  Code to fuse for(j) and for(k)
  const int cnt_jk_size = (jed-jst)*(ked-kst); 
  const int slave_size = ((jed-jst)*(ked-kst)-1)/SLAVES + 1 ;
  const int slave_left = ((jed-jst)*(ked-kst)-1)%SLAVES + 1 ;
  int slave_bgn, slave_end; 
  if(my_id < slave_left){slave_bgn = my_id*slave_size; slave_end = (my_id+1)*slave_size;} 
  else{slave_bgn = (my_id-slave_left)*(slave_size-1)+slave_left*slave_size; slave_end = (my_id-slave_left+1)*(slave_size-1)+slave_left*slave_size;} 
  const int xyo_y_bgn = slave_bgn/(ked-kst) + jst; 
  const int xyo_y_end = (slave_end-1)/(ked-kst) + jst; 
//  Finish Code to fuse for(j) and for(k)
  volatile int jj, kk, g_bgn, g_size; 
  int result_g_bgn, result_g_size; 
  int cnt_jk; 
  unsigned long ldm_occupy = 0; 
  int i_inner, i_outer, i_size;
  volatile int COMPUTE_SIZE = (127936-(0+sizeof(double)*2*o+sizeof(double)*2*o*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*(ked-kst + 2*o)+sizeof(double)*2*o+sizeof(double)*2*o*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*2*o*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)*2*o+sizeof(double)*2*o*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)*2*o*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)*2*o*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*2*o*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)*2*o*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*2*o*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)*2*o*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*2*o*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)*2*o*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)*2*o+sizeof(double)*2*o*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*2*o*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)*2*o+sizeof(double)*2*o*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)*2*o*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)*2*o*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)*2*o*(xyo_y_end-xyo_y_bgn+1)))/(sizeof(double)+sizeof(double)+sizeof(double)*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)+sizeof(double)+sizeof(double)+sizeof(double)+sizeof(double)+sizeof(double)+sizeof(double)+sizeof(double)*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)+sizeof(double)+sizeof(double)+sizeof(double)+sizeof(double)*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)+sizeof(double)*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)+sizeof(double)+sizeof(double)*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)+sizeof(double)+sizeof(double)+sizeof(double)+sizeof(double)+sizeof(double)+sizeof(double)*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)+sizeof(double)+sizeof(double)*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)+sizeof(double)*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)+sizeof(double)+sizeof(double)+sizeof(double)+sizeof(double)*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)+sizeof(double)*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)*(xyo_y_end-xyo_y_bgn+1)+sizeof(double)*(xyo_y_end-xyo_y_bgn+1));
  volatile int DMA_SIZE = 64;
  while(DMA_SIZE * 2 <= COMPUTE_SIZE){DMA_SIZE *= 2;}
  volatile const int SEG_SIZE = DMA_SIZE;
  //char MEM[128*1024];
  double* ldm_ptr_result__ = ALIGNED(MEM); 
ldm_occupy = (unsigned long)ldm_ptr_result__ - (unsigned long)MEM + sizeof(double) * (SEG_SIZE); 
  double* ldm_ptr_0 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_0 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_1 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_1 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE+2*o)*(xyo_y_end-xyo_y_bgn+1); 
  double* ldm_ptr_2 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_2 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_3 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_3 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_4 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_4 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_5 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_5 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_6 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_6 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_7 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_7 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_8 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_8 - (unsigned long)MEM + sizeof(double) * (ked-kst + 2*o); 
  double* ldm_ptr_9 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_9 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_10 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_10 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE+2*o)*(xyo_y_end-xyo_y_bgn+1); 
  double* ldm_ptr_11 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_11 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_12 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_12 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_13 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_13 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_14 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_14 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_15 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_15 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE+2*o)*(xyo_y_end-xyo_y_bgn+1); 
  double* ldm_ptr_16 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_16 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_17 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_17 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE+2*o)*(xyo_y_end-xyo_y_bgn+1); 
  double* ldm_ptr_18 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_18 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE+2*o)*(xyo_y_end-xyo_y_bgn+1); 
  double* ldm_ptr_19 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_19 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE+2*o)*(xyo_y_end-xyo_y_bgn+1); 
  double* ldm_ptr_20 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_20 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_21 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_21 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_22 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_22 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE+2*o)*(xyo_y_end-xyo_y_bgn+1); 
  double* ldm_ptr_23 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_23 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE+2*o)*(xyo_y_end-xyo_y_bgn+1); 
  double* ldm_ptr_24 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_24 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_25 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_25 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_26 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_26 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_27 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_27 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_28 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_28 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_29 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_29 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_30 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_30 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE+2*o)*(xyo_y_end-xyo_y_bgn+1); 
  double* ldm_ptr_31 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_31 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE+2*o)*(xyo_y_end-xyo_y_bgn+1); 
  double* ldm_ptr_32 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_32 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_33 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_33 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_34 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_34 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE+2*o)*(xyo_y_end-xyo_y_bgn+1); 
  double* ldm_ptr_35 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_35 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE+2*o)*(xyo_y_end-xyo_y_bgn+1); 
  double* ldm_ptr_36 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_36 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_37 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_37 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE+2*o)*(xyo_y_end-xyo_y_bgn+1); 
  double* ldm_ptr_38 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_38 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_39 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_39 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_40 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_40 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_41 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_41 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_42 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_42 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE+2*o)*(xyo_y_end-xyo_y_bgn+1); 
  double* ldm_ptr_43 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_43 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_44 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_44 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE+2*o)*(xyo_y_end-xyo_y_bgn+1); 
  double* ldm_ptr_45 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_45 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE+2*o)*(xyo_y_end-xyo_y_bgn+1); 
  double* ldm_ptr_46 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_46 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE+2*o)*(xyo_y_end-xyo_y_bgn+1); 
  double* ldm_ptr_47 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_47 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE+2*o)*(xyo_y_end-xyo_y_bgn+1); 

// Test ldm occupy
if(ldm_occupy > 128*1024){if(my_id == 0) printf("LDM_ERROR!!!, ldm_occupy = %d\n", ldm_occupy); printf("%sLine %d:", __FILE__, __LINE__);abort();} 
// Test ldm occupy. FINISH 

// Finish generateDeclare
  double* ldm_ptr_result = (double*)ldm_ptr_result__; 
for (i_outer = ist; i_outer < ied; i_outer += SEG_SIZE){
i_size = ((ied - i_outer) > SEG_SIZE) ? SEG_SIZE : (ied - i_outer);

// generateAthread --> o

  athread_cnt_o=0; 
  // TYPE xyo 
  // S = 1, S_id = 1 
  g_len = 0;
  for(jj = xyo_y_bgn; jj <= xyo_y_end; jj++){ 
  g_bgn = calc_id2(i_outer - o, jj+(0), o, S1_0, S1_1) ;
  g_size = i_size + 2*o ;
  CRTS_dma_get(ldm_ptr_1+g_len, list_1+g_bgn, sizeof(double)*(g_size)); 
  g_len += g_size;
  athread_cnt_o++; 
  } 

  // TYPE ooz 
  // S = 5, S_id = 4 
  for(kk = kst-o; kk < ked+o; kk++){ 
  ldm_ptr_8[kk] = list_5[calc_id2(o , o, kk, S4_0, S4_1)] ;
  }
  // TYPE xyo 
  // S = 7, S_id = 6 
  g_len = 0;
  for(jj = xyo_y_bgn; jj <= xyo_y_end; jj++){ 
  g_bgn = calc_id2(i_outer - o, jj+(0), o, S6_0, S6_1) ;
  g_size = i_size + 2*o ;
  CRTS_dma_get(ldm_ptr_10+g_len, list_7+g_bgn, sizeof(double)*(g_size)); 
  g_len += g_size;
  athread_cnt_o++; 
  } 

  // TYPE xyo 
  // S = 10, S_id = 9 
  g_len = 0;
  for(jj = xyo_y_bgn; jj <= xyo_y_end; jj++){ 
  g_bgn = calc_id2(i_outer - o, jj+(0), o, S9_0, S9_1) ;
  g_size = i_size + 2*o ;
  CRTS_dma_get(ldm_ptr_15+g_len, list_10+g_bgn, sizeof(double)*(g_size)); 
  g_len += g_size;
  athread_cnt_o++; 
  } 

  // TYPE xyo 
  // S = 12, S_id = 11 
  g_len = 0;
  for(jj = xyo_y_bgn; jj <= xyo_y_end; jj++){ 
  g_bgn = calc_id2(i_outer - o, jj+(0), o, S11_0, S11_1) ;
  g_size = i_size + 2*o ;
  CRTS_dma_get(ldm_ptr_17+g_len, list_12+g_bgn, sizeof(double)*(g_size)); 
  g_len += g_size;
  athread_cnt_o++; 
  } 

  // TYPE xyo 
  // S = 13, S_id = 12 
  g_len = 0;
  for(jj = xyo_y_bgn; jj <= xyo_y_end; jj++){ 
  g_bgn = calc_id2(i_outer - o, jj+(0), o, S12_0, S12_1) ;
  g_size = i_size + 2*o ;
  CRTS_dma_get(ldm_ptr_18+g_len, list_13+g_bgn, sizeof(double)*(g_size)); 
  g_len += g_size;
  athread_cnt_o++; 
  } 

  // TYPE xyo 
  // S = 14, S_id = 13 
  g_len = 0;
  for(jj = xyo_y_bgn; jj <= xyo_y_end; jj++){ 
  g_bgn = calc_id2(i_outer - o, jj+(0), o, S13_0, S13_1) ;
  g_size = i_size + 2*o ;
  CRTS_dma_get(ldm_ptr_19+g_len, list_14+g_bgn, sizeof(double)*(g_size)); 
  g_len += g_size;
  athread_cnt_o++; 
  } 

  // TYPE xyo 
  // S = 16, S_id = 15 
  g_len = 0;
  for(jj = xyo_y_bgn; jj <= xyo_y_end; jj++){ 
  g_bgn = calc_id2(i_outer - o, jj+(1), o, S15_0, S15_1) ;
  g_size = i_size + 2*o ;
  CRTS_dma_get(ldm_ptr_22+g_len, list_16+g_bgn, sizeof(double)*(g_size)); 
  g_len += g_size;
  athread_cnt_o++; 
  } 

  // TYPE xyo 
  // S = 16, S_id = 15 
  g_len = 0;
  for(jj = xyo_y_bgn; jj <= xyo_y_end; jj++){ 
  g_bgn = calc_id2(i_outer - o, jj+(0), o, S15_0, S15_1) ;
  g_size = i_size + 2*o ;
  CRTS_dma_get(ldm_ptr_23+g_len, list_16+g_bgn, sizeof(double)*(g_size)); 
  g_len += g_size;
  athread_cnt_o++; 
  } 

  // TYPE xyo 
  // S = 19, S_id = 18 
  g_len = 0;
  for(jj = xyo_y_bgn; jj <= xyo_y_end; jj++){ 
  g_bgn = calc_id2(i_outer - o, jj+(1), o, S18_0, S18_1) ;
  g_size = i_size + 2*o ;
  CRTS_dma_get(ldm_ptr_30+g_len, list_19+g_bgn, sizeof(double)*(g_size)); 
  g_len += g_size;
  athread_cnt_o++; 
  } 

  // TYPE xyo 
  // S = 19, S_id = 18 
  g_len = 0;
  for(jj = xyo_y_bgn; jj <= xyo_y_end; jj++){ 
  g_bgn = calc_id2(i_outer - o, jj+(0), o, S18_0, S18_1) ;
  g_size = i_size + 2*o ;
  CRTS_dma_get(ldm_ptr_31+g_len, list_19+g_bgn, sizeof(double)*(g_size)); 
  g_len += g_size;
  athread_cnt_o++; 
  } 

  // TYPE xyo 
  // S = 21, S_id = 20 
  g_len = 0;
  for(jj = xyo_y_bgn; jj <= xyo_y_end; jj++){ 
  g_bgn = calc_id2(i_outer - o, jj+(1), o, S20_0, S20_1) ;
  g_size = i_size + 2*o ;
  CRTS_dma_get(ldm_ptr_34+g_len, list_21+g_bgn, sizeof(double)*(g_size)); 
  g_len += g_size;
  athread_cnt_o++; 
  } 

  // TYPE xyo 
  // S = 22, S_id = 21 
  g_len = 0;
  for(jj = xyo_y_bgn; jj <= xyo_y_end; jj++){ 
  g_bgn = calc_id2(i_outer - o, jj+(1), o, S21_0, S21_1) ;
  g_size = i_size + 2*o ;
  CRTS_dma_get(ldm_ptr_35+g_len, list_22+g_bgn, sizeof(double)*(g_size)); 
  g_len += g_size;
  athread_cnt_o++; 
  } 

  // TYPE xyo 
  // S = 16, S_id = 15 
  g_len = 0;
  for(jj = xyo_y_bgn; jj <= xyo_y_end; jj++){ 
  g_bgn = calc_id2(i_outer - o, jj+(-1), o, S15_0, S15_1) ;
  g_size = i_size + 2*o ;
  CRTS_dma_get(ldm_ptr_37+g_len, list_16+g_bgn, sizeof(double)*(g_size)); 
  g_len += g_size;
  athread_cnt_o++; 
  } 

  // TYPE xyo 
  // S = 19, S_id = 18 
  g_len = 0;
  for(jj = xyo_y_bgn; jj <= xyo_y_end; jj++){ 
  g_bgn = calc_id2(i_outer - o, jj+(-1), o, S18_0, S18_1) ;
  g_size = i_size + 2*o ;
  CRTS_dma_get(ldm_ptr_42+g_len, list_19+g_bgn, sizeof(double)*(g_size)); 
  g_len += g_size;
  athread_cnt_o++; 
  } 

  // TYPE xyo 
  // S = 21, S_id = 20 
  g_len = 0;
  for(jj = xyo_y_bgn; jj <= xyo_y_end; jj++){ 
  g_bgn = calc_id2(i_outer - o, jj+(0), o, S20_0, S20_1) ;
  g_size = i_size + 2*o ;
  CRTS_dma_get(ldm_ptr_44+g_len, list_21+g_bgn, sizeof(double)*(g_size)); 
  g_len += g_size;
  athread_cnt_o++; 
  } 

  // TYPE xyo 
  // S = 22, S_id = 21 
  g_len = 0;
  for(jj = xyo_y_bgn; jj <= xyo_y_end; jj++){ 
  g_bgn = calc_id2(i_outer - o, jj+(0), o, S21_0, S21_1) ;
  g_size = i_size + 2*o ;
  CRTS_dma_get(ldm_ptr_45+g_len, list_22+g_bgn, sizeof(double)*(g_size)); 
  g_len += g_size;
  athread_cnt_o++; 
  } 

  // TYPE xyo 
  // S = 23, S_id = 22 
  g_len = 0;
  for(jj = xyo_y_bgn; jj <= xyo_y_end; jj++){ 
  g_bgn = calc_id2(i_outer - o, jj+(0), o, S22_0, S22_1) ;
  g_size = i_size + 2*o ;
  CRTS_dma_get(ldm_ptr_46+g_len, list_23+g_bgn, sizeof(double)*(g_size)); 
  g_len += g_size;
  athread_cnt_o++; 
  } 

  // TYPE xyo 
  // S = 24, S_id = 23 
  g_len = 0;
  for(jj = xyo_y_bgn; jj <= xyo_y_end; jj++){ 
  g_bgn = calc_id2(i_outer - o, jj+(0), o, S23_0, S23_1) ;
  g_size = i_size + 2*o ;
  CRTS_dma_get(ldm_ptr_47+g_len, list_24+g_bgn, sizeof(double)*(g_size)); 
  g_len += g_size;
  athread_cnt_o++; 
  } 


// Finish generateAthread --> o

  for (cnt_jk = slave_bgn; cnt_jk < slave_end; cnt_jk++) {
    j = cnt_jk/(ked-kst) + jst; 
    k = cnt_jk%(ked-kst) + kst; 
    const int cycle4xyo = (j-xyo_y_bgn)*(i_size+2*o);

// generateAthread --> j

      athread_cnt_j=0; 
      // TYPE xyz 
      // S = 0, S_id = 0 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(0), S0_0,S0_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_0, list_0+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 3, S_id = 2 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(0), S2_0,S2_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_2, list_3+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 4, S_id = 3 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(0), S3_0,S3_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_3, list_4+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 3, S_id = 2 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(1), S2_0,S2_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_4, list_3+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 4, S_id = 3 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(1), S3_0,S3_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_5, list_4+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 3, S_id = 2 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(-1), S2_0,S2_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_6, list_3+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 4, S_id = 3 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(-1), S3_0,S3_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_7, list_4+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 6, S_id = 5 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(0), S5_0,S5_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_9, list_6+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 8, S_id = 7 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(0), S7_0,S7_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_11, list_8+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 8, S_id = 7 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(-1), S7_0,S7_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_12, list_8+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 9, S_id = 8 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(0), S8_0,S8_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_13, list_9+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 9, S_id = 8 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(-1), S8_0,S8_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_14, list_9+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 11, S_id = 10 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(0), S10_0,S10_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_16, list_11+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 15, S_id = 14 
      g_bgn = calc_id2(i_outer - o, j+(1), k+(0), S14_0,S14_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_20, list_15+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 15, S_id = 14 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(0), S14_0,S14_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_21, list_15+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 17, S_id = 16 
      g_bgn = calc_id2(i_outer - o, j+(1), k+(0), S16_0,S16_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_24, list_17+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 17, S_id = 16 
      g_bgn = calc_id2(i_outer - o, j+(1), k+(-1), S16_0,S16_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_25, list_17+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 18, S_id = 17 
      g_bgn = calc_id2(i_outer - o, j+(1), k+(0), S17_0,S17_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_26, list_18+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 18, S_id = 17 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(0), S17_0,S17_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_27, list_18+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 18, S_id = 17 
      g_bgn = calc_id2(i_outer - o, j+(1), k+(-1), S17_0,S17_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_28, list_18+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 18, S_id = 17 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(-1), S17_0,S17_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_29, list_18+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 20, S_id = 19 
      g_bgn = calc_id2(i_outer - o, j+(1), k+(0), S19_0,S19_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_32, list_20+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 20, S_id = 19 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(0), S19_0,S19_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_33, list_20+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 15, S_id = 14 
      g_bgn = calc_id2(i_outer - o, j+(-1), k+(0), S14_0,S14_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_36, list_15+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 17, S_id = 16 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(0), S16_0,S16_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_38, list_17+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 17, S_id = 16 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(-1), S16_0,S16_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_39, list_17+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 18, S_id = 17 
      g_bgn = calc_id2(i_outer - o, j+(-1), k+(0), S17_0,S17_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_40, list_18+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 18, S_id = 17 
      g_bgn = calc_id2(i_outer - o, j+(-1), k+(-1), S17_0,S17_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_41, list_18+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 20, S_id = 19 
      g_bgn = calc_id2(i_outer - o, j+(-1), k+(0), S19_0,S19_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_43, list_20+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 


// Finish generateAthread --> j

      for (i_inner = 0; i_inner < i_size; i_inner++) {
        ldm_ptr_result[i_inner] = (((ldm_ptr_0[i_inner+o+(0)])*(ldm_ptr_1[i_inner+o+(0+cycle4xyo)]))-((D_0)*(((-(1.0*((0.5*(((ldm_ptr_2[i_inner+o+(0)])*(ldm_ptr_3[i_inner+o+(0)]))+((ldm_ptr_4[i_inner+o+(0)])*(ldm_ptr_5[i_inner+o+(0)]))))-(0.5*(((ldm_ptr_6[i_inner+o+(0)])*(ldm_ptr_7[i_inner+o+(0)]))+((ldm_ptr_2[i_inner+o+(0)])*(ldm_ptr_3[i_inner+o+(0)])))))/ldm_ptr_8[k+(0)]))+(1.0*(((((0.5*((ldm_ptr_9[i_inner+o+(1)])+(ldm_ptr_9[i_inner+o+(0)])))*(0.5*((ldm_ptr_10[i_inner+o+(1+cycle4xyo)])+(ldm_ptr_10[i_inner+o+(0+cycle4xyo)]))))*(0.5*((ldm_ptr_11[i_inner+o+(1)])+(ldm_ptr_12[i_inner+o+(1)]))))-((((0.5*((0.5*((ldm_ptr_13[i_inner+o+(1)])+(ldm_ptr_13[i_inner+o+(0)])))+(0.5*((ldm_ptr_14[i_inner+o+(1)])+(ldm_ptr_14[i_inner+o+(0)])))))*(0.5*((ldm_ptr_15[i_inner+o+(1+cycle4xyo)])+(ldm_ptr_15[i_inner+o+(0+cycle4xyo)]))))*(1.0*((ldm_ptr_16[i_inner+o+(1)])-(ldm_ptr_16[i_inner+o+(0)]))/ldm_ptr_17[i_inner+o+(1+cycle4xyo)]))*(ldm_ptr_18[i_inner+o+(1+cycle4xyo)])))-((((0.5*((ldm_ptr_9[i_inner+o+(0)])+(ldm_ptr_9[i_inner+o+(-1)])))*(0.5*((ldm_ptr_10[i_inner+o+(0+cycle4xyo)])+(ldm_ptr_10[i_inner+o+(-1+cycle4xyo)]))))*(0.5*((ldm_ptr_11[i_inner+o+(0)])+(ldm_ptr_12[i_inner+o+(0)]))))-((((0.5*((0.5*((ldm_ptr_13[i_inner+o+(0)])+(ldm_ptr_13[i_inner+o+(-1)])))+(0.5*((ldm_ptr_14[i_inner+o+(0)])+(ldm_ptr_14[i_inner+o+(-1)])))))*(0.5*((ldm_ptr_15[i_inner+o+(0+cycle4xyo)])+(ldm_ptr_15[i_inner+o+(-1+cycle4xyo)]))))*(1.0*((ldm_ptr_16[i_inner+o+(0)])-(ldm_ptr_16[i_inner+o+(-1)]))/ldm_ptr_17[i_inner+o+(0+cycle4xyo)]))*(ldm_ptr_18[i_inner+o+(0+cycle4xyo)]))))/ldm_ptr_19[i_inner+o+(0+cycle4xyo)]))+(1.0*(((((0.5*((ldm_ptr_20[i_inner+o+(0)])+(ldm_ptr_21[i_inner+o+(0)])))*(0.5*((ldm_ptr_22[i_inner+o+(0+cycle4xyo)])+(ldm_ptr_23[i_inner+o+(0+cycle4xyo)]))))*(0.5*((ldm_ptr_24[i_inner+o+(0)])+(ldm_ptr_25[i_inner+o+(0)]))))-((((0.5*((0.5*((ldm_ptr_26[i_inner+o+(0)])+(ldm_ptr_27[i_inner+o+(0)])))+(0.5*((ldm_ptr_28[i_inner+o+(0)])+(ldm_ptr_29[i_inner+o+(0)])))))*(0.5*((ldm_ptr_30[i_inner+o+(0+cycle4xyo)])+(ldm_ptr_31[i_inner+o+(0+cycle4xyo)]))))*(1.0*((ldm_ptr_32[i_inner+o+(0)])-(ldm_ptr_33[i_inner+o+(0)]))/ldm_ptr_34[i_inner+o+(0+cycle4xyo)]))*(ldm_ptr_35[i_inner+o+(0+cycle4xyo)])))-((((0.5*((ldm_ptr_21[i_inner+o+(0)])+(ldm_ptr_36[i_inner+o+(0)])))*(0.5*((ldm_ptr_23[i_inner+o+(0+cycle4xyo)])+(ldm_ptr_37[i_inner+o+(0+cycle4xyo)]))))*(0.5*((ldm_ptr_38[i_inner+o+(0)])+(ldm_ptr_39[i_inner+o+(0)]))))-((((0.5*((0.5*((ldm_ptr_27[i_inner+o+(0)])+(ldm_ptr_40[i_inner+o+(0)])))+(0.5*((ldm_ptr_29[i_inner+o+(0)])+(ldm_ptr_41[i_inner+o+(0)])))))*(0.5*((ldm_ptr_31[i_inner+o+(0+cycle4xyo)])+(ldm_ptr_42[i_inner+o+(0+cycle4xyo)]))))*(1.0*((ldm_ptr_33[i_inner+o+(0)])-(ldm_ptr_43[i_inner+o+(0)]))/ldm_ptr_44[i_inner+o+(0+cycle4xyo)]))*(ldm_ptr_45[i_inner+o+(0+cycle4xyo)]))))/ldm_ptr_46[i_inner+o+(0+cycle4xyo)]))))/(ldm_ptr_47[i_inner+o+(0+cycle4xyo)]);
      }

      result_g_bgn = calc_id2(i_outer, j, k, S24_0, S24_1); 
      result_g_size = i_size; 
      CRTS_dma_put(list_25+result_g_bgn, ldm_ptr_result, sizeof(double)*result_g_size); 
    }/*end for cnt_jk*/
    }/*end for outer i*/
}
