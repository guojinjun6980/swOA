#include <stdio.h>
#include <math.h>
#include <string.h>
#include <crts.h>
#include "common.h"
__thread_local volatile unsigned long start,end;

__thread_local int my_id;

// __thread_local  char MEM[2];             // ecnu
// __thread_local  char MEM[8];        // 1B ecnu
// __thread_local  char MEM[65536];    // 64KB ecnu
// __thread_local  char MEM[131072];   // 128KB  ecnu
__thread_local  char MEM[196608];   //192KB

void sw_memcpy(copy_data *cd)
{
  int i,j;
  volatile copy_data slave_cd;
  long length;
  long local_length;
  long this_length;
  long start;
  long uplength;
  int type;
  void *des,*src;

  my_id = CRTS_smng_get_tid ();

  CRTS_dma_get(&slave_cd,cd,sizeof(copy_data));
  length=slave_cd.length;
  type=slave_cd.type;
  des=slave_cd.des;
  src=slave_cd.src;

  local_length=length/SLAVES;
  start = local_length * my_id;
  if(length%SLAVES!=0 ){
    if( my_id<length%SLAVES){
      local_length++;
      start+=my_id;
    }else{
      start+=length%SLAVES;
    }
  }
  if(type==2) uplength=24576;
  if(type==1) uplength=49152;
  if(type==0) uplength=49152;
  for(i=0;;i++)
  {

    this_length=local_length-i*uplength;
    if(this_length<=0)break;
    if(this_length>=uplength)this_length=uplength;

    if(type == 2){//double
      CRTS_dma_get(&MEM[0],(double *)(src)+start+i*uplength,this_length*sizeof(double));
      CRTS_dma_put((double *)(des)+start+i*uplength,&MEM[0],this_length*sizeof(double));
    }
    if(type == 1){//float
      CRTS_dma_get(&MEM[0],(float *)(src)+start+i*uplength,this_length*sizeof(float));
      CRTS_dma_put((float *)(des)+start+i*uplength,&MEM[0],this_length*sizeof(float));
    }
    if(type == 0){//int
      CRTS_dma_get(&MEM[0],(int *)(src)+start+i*uplength,this_length*sizeof(int));
      CRTS_dma_put((int *)(des)+start+i*uplength,&MEM[0],this_length*sizeof(int));
    }
  }
}
