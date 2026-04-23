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
void kernel_slave_2077031470031862986(open_array *oa) {
  int my_id;
  volatile open_array slave_oa;
  my_id = CRTS_smng_get_tid();
  CRTS_dma_get(&slave_oa, oa, sizeof(open_array));

  const double D_0 = ((double*)slave_oa.list[1])[0];
  const double D_1 = ((double*)slave_oa.list[2])[0];
  const double D_2 = ((double*)slave_oa.list[4])[0];
  const double D_3 = ((double*)slave_oa.list[6])[0];
  const double D_4 = ((double*)slave_oa.list[8])[0];
  const double D_5 = ((double*)slave_oa.list[11])[0];
  const double D_6 = ((double*)slave_oa.list[12])[0];
  const double D_7 = ((double*)slave_oa.list[14])[0];
  const double D_8 = ((double*)slave_oa.list[17])[0];
  const double D_9 = ((double*)slave_oa.list[18])[0];

  //o = 1;//temp wangdong
  int o = slave_oa.o;
  oa_int3* oa_int3_p = (oa_int3*)(slave_oa.list[22]);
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

  oa_int3 lbound, rbound, sp;
  lbound[0] = oa_int3_p[12][0];    lbound[1] = oa_int3_p[12][1];    lbound[2] = oa_int3_p[12][2];  
  rbound[0] = oa_int3_p[13][0];    rbound[1] = oa_int3_p[13][1];    rbound[2] = oa_int3_p[13][2];  
  sp[0] = oa_int3_p[14][0];    sp[1] = oa_int3_p[14][1];    sp[2] = oa_int3_p[14][2];  

  double *list_0;  list_0 = (double *) slave_oa.list[0];
  double *list_3;  list_3 = (double *) slave_oa.list[3];
  double *list_5;  list_5 = (double *) slave_oa.list[5];
  double *list_7;  list_7 = (double *) slave_oa.list[7];
  double *list_9;  list_9 = (double *) slave_oa.list[9];
  double *list_10;  list_10 = (double *) slave_oa.list[10];
  double *list_13;  list_13 = (double *) slave_oa.list[13];
  double *list_15;  list_15 = (double *) slave_oa.list[15];
  double *list_16;  list_16 = (double *) slave_oa.list[16];
  double *list_19;  list_19 = (double *) slave_oa.list[19];
  double *list_20;  list_20 = (double *) slave_oa.list[20];
  double *list_21;  list_21 = (double *) slave_oa.list[21];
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
  volatile int COMPUTE_SIZE = (130304-(0+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*2*o+sizeof(double)*2*o))/(sizeof(double)+sizeof(double)+sizeof(double)+sizeof(double)+sizeof(double)+sizeof(double)+sizeof(double)+sizeof(double)+sizeof(double)+sizeof(double)+sizeof(double)+sizeof(double));
  volatile int DMA_SIZE = 64;
  while(DMA_SIZE * 2 <= COMPUTE_SIZE){DMA_SIZE *= 2;}
  volatile const int SEG_SIZE = DMA_SIZE;
  //char MEM[128*1024];
  double* ldm_ptr_result__ = ALIGNED(MEM); 
ldm_occupy = (unsigned long)ldm_ptr_result__ - (unsigned long)MEM + sizeof(double) * (SEG_SIZE); 
  double* ldm_ptr_0 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_0 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_1 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_1 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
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
ldm_occupy = (unsigned long)ldm_ptr_8 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_9 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_9 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 
  double* ldm_ptr_10 = ALIGNED(MEM + ldm_occupy); 
ldm_occupy = (unsigned long)ldm_ptr_10 - (unsigned long)MEM + sizeof(double) * (SEG_SIZE + 2*o); 

// Test ldm occupy
if(ldm_occupy > 128*1024){if(my_id == 0) printf("LDM_ERROR!!!, ldm_occupy = %d\n", ldm_occupy); printf("%sLine %d:", __FILE__, __LINE__);abort();} 
// Test ldm occupy. FINISH 

// Finish generateDeclare
  double* ldm_ptr_result = (double*)ldm_ptr_result__; 
for (i_outer = ist; i_outer < ied; i_outer += SEG_SIZE){
i_size = ((ied - i_outer) > SEG_SIZE) ? SEG_SIZE : (ied - i_outer);

// generateAthread --> o

  athread_cnt_o=0; 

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
      // S = 3, S_id = 1 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(0), S1_0,S1_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_1, list_3+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 5, S_id = 2 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(0), S2_0,S2_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_2, list_5+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 7, S_id = 3 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(0), S3_0,S3_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_3, list_7+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 9, S_id = 4 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(0), S4_0,S4_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_4, list_9+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 10, S_id = 5 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(0), S5_0,S5_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_5, list_10+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 13, S_id = 6 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(0), S6_0,S6_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_6, list_13+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 15, S_id = 7 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(0), S7_0,S7_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_7, list_15+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 16, S_id = 8 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(0), S8_0,S8_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_8, list_16+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 19, S_id = 9 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(0), S9_0,S9_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_9, list_19+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 

      // TYPE xyz 
      // S = 20, S_id = 10 
      g_bgn = calc_id2(i_outer - o, j+(0), k+(0), S10_0,S10_1) ;
      g_size = i_size + 2*o ;
      CRTS_dma_get(ldm_ptr_10, list_20+g_bgn, sizeof(double)*(g_size)); 
      athread_cnt_j++; 


// Finish generateAthread --> j

      for (i_inner = 0; i_inner < i_size; i_inner++) {
        ldm_ptr_result[i_inner] = (((ldm_ptr_0[i_inner+o+(0)])+((((((D_0)-((D_1)*(ldm_ptr_1[i_inner+o+(0)])))+((D_2)*(ldm_ptr_2[i_inner+o+(0)])))-((D_3)*(ldm_ptr_3[i_inner+o+(0)])))+((D_4)*(ldm_ptr_4[i_inner+o+(0)])))*(ldm_ptr_5[i_inner+o+(0)])))+((((D_5)+((D_6)*(ldm_ptr_6[i_inner+o+(0)])))-((D_7)*(ldm_ptr_7[i_inner+o+(0)])))*(pow(fabs(ldm_ptr_8[i_inner+o+(0)]),D_8))))+(((D_9)*(ldm_ptr_9[i_inner+o+(0)]))*(ldm_ptr_10[i_inner+o+(0)]));
      }

      result_g_bgn = calc_id2(i_outer, j, k, S11_0, S11_1); 
      result_g_size = i_size; 
      CRTS_dma_put(list_21+result_g_bgn, ldm_ptr_result, sizeof(double)*result_g_size); 
    }/*end for cnt_jk*/
    }/*end for outer i*/
}
