#ifndef _INTERPLOATIO_KERNEL_HPP_
#define _INTERPLOATION_KERNEL_HPP_

#include "../../NodePool.hpp"
#include "../../NodeDesc.hpp"
#include "../../Function.hpp"
#include "../../op_define.hpp"
#include "../../MPI.hpp"
#include "../../Function.hpp"
extern "C" {
#include "../../scalapack/pblas.h"
}

#include "../../utils/my_vector.h"

#include <sys/time.h> // ecnu
#include "ecnu_summa.h" // ecnu

typedef struct timeval TIME_T;
#define MARK_TIME(t) gettimeofday(&t, NULL)
#define DIFF_TIME(start, end) ((end.tv_sec-start.tv_sec)*1e3+(end.tv_usec-start.tv_usec)*1e-3) // ms

extern "C"{
  void blacs_pinfo_(int* iam, int* nprocs);
  void blacs_setup_(int* iam, int* nprocs);
  void blacs_get_(int* icontxt, int* what, int* val);
  void blacs_gridinit_(int* icontxt, char* layout, int* nprow, int* npcol);
  void blacs_gridinfo_(int*, int*, int*, int*, int*);
  int numroc_(int* N,int* NB, int* IPROC ,int* ISRCPROC, int* NPROCS);
  void descinit_(int* DESC, int* M, int* N, int* MB, int*NB,
		 int* IRSRC, int* ICSRC, int* ICTXT, int* LLD, int* INFO);
  void psgemm_( char* TRANSA, char* TRANSB,
  		int * M, int * N, int * K,
  		float * ALPHA,
  		float * A, int * IA, int * JA, int * DESCA,
  		float * B, int * IB, int * JB, int * DESCB,
  		float * BETA,
  		float * C, int * IC, int * JC, int * DESCC );
  void pdgemm_( char* TRANSA, char* TRANSB,
  		int * M, int * N, int * K,
  		double * ALPHA,
  		double * A, int * IA, int * JA, int * DESCA,
  		double * B, int * IB, int * JB, int * DESCB,
  		double * BETA,
  		double * C, int * IC, int * JC, int * DESCC );
  void pdlaprnt_( int * m, int * n, double * A, int * ia, int * ja,
		  int * desca, int * irprnt, int * icprn, char * cmatnm,
		  int * nout,
		  double * work, int);
  void pslaprnt_( int * m, int * n, float * A, int * ia, int * ja,
		  int * desca, int * irprnt, int * icprn, char * cmatnm,
		  int * nout,
		  float * work, int);
  void igsum2d_(int* ICTXT, char* , char*, int*, int*, int*, int*, int*, int* );
  void igebs2d_(int* ICTXT, char*, char*, int*, int*, int*, int* );
}

namespace oa {
	namespace kernel {
		template <typename TA, typename TB, typename T>
		ArrayPtr t_kernel_matrix_multiplication(vector<ArrayPtr>& ops_ap)
        {
			//单核组可以获得正确答案
			//row:x, column:y
			const ArrayPtr& A = ops_ap[0];
			const ArrayPtr& B = ops_ap[1];
			ArrayPtr transA, transB, ap;

            MPI_Comm comm = A->get_partition()->get_comm();
			int sw = 0; // ecnu
            // int sw = A->get_partition()-> get_default_stencil_width();

			Shape s_A = A->shape();
			Shape s_B = B->shape();
			Shape ps = A->get_partition()->procs_shape();
           
			//限定为二维划分
            if (ps[2] != 1) {	
                printf("z of process shape of matrix A is not 1!\n");
                return NULL;
            }

			if (s_A[1] != s_B[0]) {
                printf("y of matrix A and x of matrix B don't match!\n");
                return NULL;
            } else if (s_A[2] != s_B[2] && s_A[2] != 1 && s_B[2] != 1) {
                printf("z of two matrices don't match!\n");
                return NULL;
            }
            
			//matrix A:m*k, B:k*n
			//计算各个维度理论分块大小，维度/进程维度
			int MB_A = (s_A[0]%ps[0]==0?(s_A[0]/ps[0]):(s_A[0]/ps[0]+1));
			int NB_A = (s_A[1]%ps[1]==0?(s_A[1]/ps[1]):(s_A[1]/ps[1]+1));
			int MB_B = (s_B[0]%ps[0]==0?(s_B[0]/ps[0]):(s_B[0]/ps[0]+1));
			int NB_B = (s_B[1]%ps[1]==0?(s_B[1]/ps[1]):(s_B[1]/ps[1]+1));
            int MB_C = MB_A;
            int NB_C = NB_B;
		
			//re-partition
			vector<int> x_A = vector<int> (ps[0], MB_A);
			vector<int> y_A = vector<int> (ps[1], NB_A);
			vector<int> z_A = vector<int> (1, s_A[2]);
			vector<int> x_B = vector<int> (ps[0], MB_B);
			vector<int> y_B = vector<int> (ps[1], NB_B);
			vector<int> z_B = vector<int> (1, s_B[2]);
            //fix process partition
			// x_A[s_A[0]/MB_A] = s_A[0] % MB_A;	// 若等分会似乎会越界, e.g. 22222
            if (s_A[0] % MB_A != 0) x_A[s_A[0]/MB_A] = s_A[0] % MB_A;	// ecnu
            for (int i = s_A[0]/MB_A+1; i < ps[0]; i++)		//e.g. 33320
                x_A[i] = 0;
            if (s_A[1] % NB_A != 0) y_A[s_A[1]/NB_A] = s_A[1] % NB_A;	// ecnu
            for (int i = s_A[1]/NB_A+1; i < ps[1]; i++)
                y_A[i] = 0;
            if (s_B[0] % MB_B != 0) x_B[s_B[0]/MB_B] = s_B[0] % MB_B;	// ecnu
            for (int i = s_B[0]/MB_B+1; i < ps[0]; i++)
                x_B[i] = 0;
            if (s_B[1] % NB_B != 0) y_B[s_B[1]/NB_B] = s_B[1] % NB_B;	// ecnu
            for (int i = s_B[1]/NB_B+1; i < ps[1]; i++)
                y_B[i] = 0;

			//x_A[ps[0]-1] = s_A[0] - MB_A*(ps[0] - 1);
			//y_A[ps[1]-1] = s_A[1] - NB_A*(ps[1] - 1);
			//x_B[ps[0]-1] = s_B[0] - MB_B*(ps[0] - 1);
			//y_B[ps[1]-1] = s_B[1] - NB_B*(ps[1] - 1);


			PartitionPtr pp_A = PartitionPool::global()->get(comm, x_A, y_A, z_A, sw); 
			PartitionPtr pp_B = PartitionPool::global()->get(comm, x_B, y_B, z_B, sw);
            //PartitionPtr pp_C = PartitionPool::global()->get(comm, x_A, y_B, z_B, sw);
            
            if (std::is_same<T, double>::value) {
                ap = ArrayPool::global()->get(comm, x_A, y_B, z_A[0]>z_B[0]?z_A:z_B, sw, DATA_DOUBLE);
            } else if (std::is_same<T, float>::value) {
                ap = ArrayPool::global()->get(comm, x_A, y_B, z_A[0]>z_B[0]?z_A:z_B, sw, DATA_FLOAT);
            } else if (std::is_same<T, int>::value) {
                ap = ArrayPool::global()->get(comm, x_A, y_B, z_A[0]>z_B[0]?z_A:z_B, sw, DATA_INT);
            } else {
                printf("error: wrong data type!\n");
                return NULL;
            }
			
			//根据新划分进行转换
			transA = oa::funcs::transfer(A, pp_A);
			transB = oa::funcs::transfer(B, pp_B);

			TA* buffer_transA = (TA*)transA->get_buffer();
			TB* buffer_transB = (TB*)transB->get_buffer();
			T* buffer_ap = (T*)ap->get_buffer();

			Shape local_shape_transA = transA->buffer_shape();
			Shape local_shape_transB = transB->buffer_shape();
			Shape local_shape_ap = ap->buffer_shape();

			int rank, procs;
			int ictxt, nprocs, npcol, nprow, myrow, mycol, nprow1, npcol1;
			int info;
			int ZERO_1 = 0;
			int ONE_1 = 1;
			nprow = ps[0];
			npcol = ps[1];

			blacs_pinfo_(&rank, &procs);
			blacs_get_(&ONE_1, &ZERO_1, &ictxt);
			blacs_gridinit_(&ictxt, "C", &nprow, &npcol);
			blacs_gridinfo_(&ictxt, &nprow1, &npcol1, &myrow, &mycol);

			// if (rank == 0) printf("t_kernel_matrix_multiplication is running...\n");
			//全局矩阵尺寸
			int M = s_A[0];
			int K = s_A[1];
			int N = s_B[1];

			int descA[9], descB[9], descC[9];
			int mA = numroc_(&M, &MB_A, &myrow, &ZERO_1, &nprow);
			int nA = numroc_(&K, &NB_A, &mycol, &ZERO_1, &npcol);
			int mB = numroc_(&K, &MB_B, &myrow, &ZERO_1, &nprow);
			int nB = numroc_(&N, &NB_B, &mycol, &ZERO_1, &npcol);
			int mC = numroc_(&M, &MB_A, &myrow, &ZERO_1, &nprow);
			int nC = numroc_(&N, &NB_B, &mycol, &ZERO_1, &npcol);

			// printf("rank %d report: comm is %d\n", rank, comm);
			// printf("rank %d report: sw is %d\n", rank, sw);
			// printf("rank %d report: original shape s_A[0] is %d.\n", rank, s_A[0]);
			// printf("rank %d report: original shape s_A[1] is %d.\n", rank, s_A[1]);
			// printf("rank %d report: original shape s_B[0] is %d.\n", rank, s_B[0]);
			// printf("rank %d report: original shape s_B[1] is %d.\n", rank, s_B[1]);
			// printf("rank %d report: process shape ps[0] is %d.\n", rank, ps[0]);
			// printf("rank %d report: process shape ps[1] is %d.\n", rank, ps[1]);
			// printf("rank %d report: blocking size MB_A is %d.\n", rank, MB_A);
			// printf("rank %d report: blocking size NB_A is %d.\n", rank, NB_A);
			// printf("rank %d report: blocking size MB_B is %d.\n", rank, MB_B);
			// printf("rank %d report: blocking size NB_B is %d.\n", rank, NB_B);
			// printf("rank %d report: blocking size MB_C is %d.\n", rank, MB_C);
			// printf("rank %d report: blocking size NB_C is %d.\n", rank, NB_C);
			// printf("rank %d report: transformed shape local_shape_transA[0] is %d.\n", rank, local_shape_transA[0]);
			// printf("rank %d report: transformed shape local_shape_transA[1] is %d.\n", rank, local_shape_transA[1]);
			// printf("rank %d report: transformed shape local_shape_transA[2] is %d.\n", rank, local_shape_transA[2]);
			// printf("rank %d report: transformed shape local_shape_transB[0] is %d.\n", rank, local_shape_transB[0]);
			// printf("rank %d report: transformed shape local_shape_transB[1] is %d.\n", rank, local_shape_transB[1]);
			// printf("rank %d report: transformed shape local_shape_transB[2] is %d.\n", rank, local_shape_transB[2]);
			// printf("rank %d report: transformed shape local_shape_ap[0] is %d.\n", rank, local_shape_ap[0]);
			// printf("rank %d report: transformed shape local_shape_ap[1] is %d.\n", rank, local_shape_ap[1]);
			// printf("rank %d report: transformed shape local_shape_ap[2] is %d.\n", rank, local_shape_ap[2]);
			// printf("rank %d report: local size mA is %d.\n", rank, mA);
			// printf("rank %d report: local size nA is %d.\n", rank, nA);
			// printf("rank %d report: local size mB is %d.\n", rank, mB);
			// printf("rank %d report: local size nB is %d.\n", rank, nB);
			// printf("rank %d report: local size mC is %d.\n", rank, mC);
			// printf("rank %d report: local size nC is %d.\n", rank, nC);

			int max_1_mA = std::max(1, mA);
			int max_1_mB = std::max(1, mB);
			int max_1_mC = std::max(1, mC);
			
			descinit_(descA, &M, &K, &MB_A, &NB_A, &ZERO_1, &ZERO_1, &ictxt, &max_1_mA, &info);
			descinit_(descB, &K, &N, &MB_B, &NB_B, &ZERO_1, &ZERO_1, &ictxt, &max_1_mB, &info);
			descinit_(descC, &M, &N, &MB_C, &NB_C, &ZERO_1, &ZERO_1, &ictxt, &max_1_mC, &info);

            if (std::is_same<T, int>::value || std::is_same<T, float>::value) {
			    int i, j, k;
                float* AA, * BB, * CC;
                float alpha = 1.0, beta = 0.0;

                if (s_A[2] == s_B[2]) {
					if (sw == 0) {	// 不考虑holo区则无需拷贝数据
						// std::cout << "swScaLAPACK reports sw == 0" << std::endl;
						for(k = 0; k < local_shape_transA[2]; ++k) {
							AA = (float*)buffer_transA;
							BB = (float*)buffer_transB;
							CC = (float*)buffer_ap;
							
							// Matrix Multiplication
							MPI_Barrier(comm);
							psgemm_("N", "N", &M, &N, &K, 
										&alpha, 
										AA, &ONE_1, &ONE_1, descA, 
										BB, &ONE_1, &ONE_1, descB, 
										&beta, 
										CC, &ONE_1, &ONE_1, descC);
							MPI_Barrier(comm);
						}
					}
					else {
						AA = new float[mA*nA];
						BB = new float[mB*nB];
						CC = new float[mC*nC];
						for(k = sw; k < local_shape_transA[2] - sw; k ++)
						{
							// Extract the data from matrix A and B
							for(j = sw; j < local_shape_transA[1] - sw; j ++)
							{
								for(i = sw; i < local_shape_transA[0] - sw; i ++)
								{
									AA[(j-sw)*(local_shape_transA[0]-2*sw) + (i-sw)] = (float)buffer_transA[k*local_shape_transA[1]*local_shape_transA[0] + j*local_shape_transA[0] + i];
									// printf("rank %d report: AA[%d] is %f.\n", rank, (j-sw)*(local_shape_transA[0]-2*sw) + (i-sw), AA[(j-sw)*(local_shape_transA[0]-2*sw) + (i-sw)]);
								}
							}
							for(j = sw; j < local_shape_transB[1] - sw; j ++)
							{
								for(i = sw; i < local_shape_transB[0] - sw; i ++)
								{
									BB[(j-sw)*(local_shape_transB[0]-2*sw) + (i-sw)] = (float)buffer_transB[k*local_shape_transB[1]*local_shape_transB[0] + j*local_shape_transB[0] + i];
									// printf("rank %d report: BB[%d] is %f.\n", rank, (j-sw)*(local_shape_transB[0]-2*sw) + (i-sw), BB[(j-sw)*(local_shape_transB[0]-2*sw) + (i-sw)]);
								}
							}
							
							// Matrix Multiplication
							MPI_Barrier(comm);
							psgemm_("N", "N", &M, &N, &K, 
										&alpha, 
										AA, &ONE_1, &ONE_1, descA, 
										BB, &ONE_1, &ONE_1, descB, 
										&beta, 
										CC, &ONE_1, &ONE_1, descC);
							MPI_Barrier(comm);
						
							// Store Value to Matrix C
							for(j = sw; j < local_shape_ap[1] - sw; j ++)
							{
								for(i = sw; i < local_shape_ap[0] - sw; i ++)
								{
									buffer_ap[k*local_shape_ap[1]*local_shape_ap[0] + j*local_shape_ap[0] + i] = (T)CC[(j-sw)*(local_shape_ap[0]-2*sw) + (i-sw)];
									// printf("rank %d report: buffer_ap[%d] is %f.\n", rank, k*local_shape_ap[1]*local_shape_ap[0] + j*local_shape_ap[0] + i, buffer_ap[k*local_shape_ap[1]*local_shape_ap[0] + j*local_shape_ap[0] + i]);
								}
							}

						}
						delete[] AA;
						delete[] BB;
						delete[] CC;
					}
                } 
				else if (s_A[2] == 1) {
                    // AA is fixed
                    for(j = sw; j < local_shape_transA[1] - sw; j ++)
			        {
			        	for(i = sw; i < local_shape_transA[0] - sw; i ++)
			        	{
                            AA[(j-sw)*(local_shape_transA[0]-2*sw) + (i-sw)] = (float)buffer_transA[sw*local_shape_transA[1]*local_shape_transA[0] + j*local_shape_transA[0] + i];
			        	}
			        }
                    
                    //for z of B
                    for(k = sw; k < local_shape_transB[2] - sw; k ++)
			        {
			        	for(j = sw; j < local_shape_transB[1] - sw; j ++)
			        	{
			        		for(i = sw; i < local_shape_transB[0] - sw; i ++)
			        		{
                                BB[(j-sw)*(local_shape_transB[0]-2*sw) + (i-sw)] = (float)buffer_transB[k*local_shape_transB[1]*local_shape_transB[0] + j*local_shape_transB[0] + i];
			        		}
			        	}
                        
			        	MPI_Barrier(comm);
                        psgemm_("N", "N", &M, &N, &K, 
			        	    		&alpha, 
			        	    		AA, &ONE_1, &ONE_1, descA, 
			        	    		BB, &ONE_1, &ONE_1, descB, 
			        	    		&beta, 
			        	    		CC, &ONE_1, &ONE_1, descC);
                        MPI_Barrier(comm);
                        
                        for(j = sw; j < local_shape_ap[1] - sw; j ++)
			        	{
			        		for(i = sw; i < local_shape_ap[0] - sw; i ++)
			        		{
			        			buffer_ap[k*local_shape_ap[1]*local_shape_ap[0] + j*local_shape_ap[0] + i] = (T)CC[(j-sw)*(local_shape_ap[0]-2*sw) + (i-sw)];
			        		}
			            }
			        }
                } else if (s_B[2] == 1) {
                    // BB is fixed
                    for(j = sw; j < local_shape_transB[1] - sw; j ++)
			        {
			        	for(i = sw; i < local_shape_transB[0] - sw; i ++)
			        	{
                            BB[(j-sw)*(local_shape_transB[0]-2*sw) + (i-sw)] = (float)buffer_transB[sw*local_shape_transB[1]*local_shape_transB[0] + j*local_shape_transB[0] + i];
			        	}
			        }
                    
                    //for z of A
                    for(k = sw; k < local_shape_transA[2] - sw; k ++)
			        {
			        	for(j = sw; j < local_shape_transA[1] - sw; j ++)
			        	{
			        		for(i = sw; i < local_shape_transA[0] - sw; i ++)
			        		{
                                AA[(j-sw)*(local_shape_transA[0]-2*sw) + (i-sw)] = (float)buffer_transA[k*local_shape_transA[1]*local_shape_transA[0] + j*local_shape_transA[0] + i];
			        		}
			        	}
                        
			        	MPI_Barrier(comm);
                        psgemm_("N", "N", &M, &N, &K, 
			        	    		&alpha, 
			        	    		AA, &ONE_1, &ONE_1, descA, 
			        	    		BB, &ONE_1, &ONE_1, descB, 
			        	    		&beta, 
			        	    		CC, &ONE_1, &ONE_1, descC);
                        MPI_Barrier(comm);
                        
                        for(j = sw; j < local_shape_ap[1] - sw; j ++)
			        	{
			        		for(i = sw; i < local_shape_ap[0] - sw; i ++)
			        		{
			        			buffer_ap[k*local_shape_ap[1]*local_shape_ap[0] + j*local_shape_ap[0] + i] = (T)CC[(j-sw)*(local_shape_ap[0]-2*sw) + (i-sw)];
			        		}
			            }
			        }
                }
            } else if (std::is_same<T, double>::value) {
                int i, j, k;
                double *AA = new double[mA*nA];
			    double *BB = new double[mB*nB];
			    double *CC = new double[mC*nC];
                double alpha = 1.0, beta = 0.0;
          
                if (s_A[2] == s_B[2]) {
                    for(k = sw; k < local_shape_transA[2] - sw; k ++)
			        {
			        	for(j = sw; j < local_shape_transA[1] - sw; j ++)
			        	{
			        		for(i = sw; i < local_shape_transA[0] - sw; i ++)
			        		{
                                AA[(j-sw)*(local_shape_transA[0]-2*sw) + (i-sw)] = (double)buffer_transA[k*local_shape_transA[1]*local_shape_transA[0] + j*local_shape_transA[0] + i];
			        		}
			        	}
			        	for(j = sw; j < local_shape_transB[1] - sw; j ++)
			        	{
			        		for(i = sw; i < local_shape_transB[0] - sw; i ++)
			        		{
                                BB[(j-sw)*(local_shape_transB[0]-2*sw) + (i-sw)] = (double)buffer_transB[k*local_shape_transB[1]*local_shape_transB[0] + j*local_shape_transB[0] + i];
			        		}
			        	}

                        //int nout = 6;
                        //double WORK[10000];
                        //pdlaprnt_(&M, &K, AA, &ONE_1, &ONE_1, descA,
  	                    //    &ZERO_1, &ZERO_1,  "A",   &nout, WORK, 1);

                        //pdlaprnt_(&K, &N, BB, &ONE_1, &ONE_1, descB,
  	                    //    &ZERO_1, &ZERO_1,  "B",   &nout, WORK, 1);

                        
			        	MPI_Barrier(comm);
                        pdgemm_("N", "N", &M, &N, &K, 
			        	    		&alpha, 
			        	    		AA, &ONE_1, &ONE_1, descA, 
			        	    		BB, &ONE_1, &ONE_1, descB, 
			        	    		&beta, 
			        	    		CC, &ONE_1, &ONE_1, descC);
                        MPI_Barrier(comm);
			        	
                        for(j = sw; j < local_shape_ap[1] - sw; j ++)
			        	{
			        		for(i = sw; i < local_shape_ap[0] - sw; i ++)
			        		{
			        			buffer_ap[k*local_shape_ap[1]*local_shape_ap[0] + j*local_shape_ap[0] + i] = (T)CC[(j-sw)*(local_shape_ap[0]-2*sw) + (i-sw)];
			        		}
			        	}

			        }
                } else if (s_A[2] == 1) {
                    // AA is fixed
                    for(j = sw; j < local_shape_transA[1] - sw; j ++)
			        {
			        	for(i = sw; i < local_shape_transA[0] - sw; i ++)
			        	{
                            AA[(j-sw)*(local_shape_transA[0]-2*sw) + (i-sw)] = (double)buffer_transA[sw*local_shape_transA[1]*local_shape_transA[0] + j*local_shape_transA[0] + i];
			        	}
			        }
                    
                    //for z of B
                    for(k = sw; k < local_shape_transB[2] - sw; k ++)
			        {
			        	for(j = sw; j < local_shape_transB[1] - sw; j ++)
			        	{
			        		for(i = sw; i < local_shape_transB[0] - sw; i ++)
			        		{
                                BB[(j-sw)*(local_shape_transB[0]-2*sw) + (i-sw)] = (double)buffer_transB[k*local_shape_transB[1]*local_shape_transB[0] + j*local_shape_transB[0] + i];
			        		}
			        	}
                        
			        	MPI_Barrier(comm);
                        pdgemm_("N", "N", &M, &N, &K, 
			        	    		&alpha, 
			        	    		AA, &ONE_1, &ONE_1, descA, 
			        	    		BB, &ONE_1, &ONE_1, descB, 
			        	    		&beta, 
			        	    		CC, &ONE_1, &ONE_1, descC);
                        MPI_Barrier(comm);
                        
                        for(j = sw; j < local_shape_ap[1] - sw; j ++)
			        	{
			        		for(i = sw; i < local_shape_ap[0] - sw; i ++)
			        		{
			        			buffer_ap[k*local_shape_ap[1]*local_shape_ap[0] + j*local_shape_ap[0] + i] = (T)CC[(j-sw)*(local_shape_ap[0]-2*sw) + (i-sw)];
			        		}
			            }
			        }
                } else if (s_B[2] == 1) {
                    // BB is fixed
                    for(j = sw; j < local_shape_transB[1] - sw; j ++)
			        {
			        	for(i = sw; i < local_shape_transB[0] - sw; i ++)
			        	{
                            BB[(j-sw)*(local_shape_transB[0]-2*sw) + (i-sw)] = (double)buffer_transB[sw*local_shape_transB[1]*local_shape_transB[0] + j*local_shape_transB[0] + i];
			        	}
			        }
                    
                    //for z of A
                    for(k = sw; k < local_shape_transA[2] - sw; k ++)
			        {
			        	for(j = sw; j < local_shape_transA[1] - sw; j ++)
			        	{
			        		for(i = sw; i < local_shape_transA[0] - sw; i ++)
			        		{
                                AA[(j-sw)*(local_shape_transA[0]-2*sw) + (i-sw)] = (double)buffer_transA[k*local_shape_transA[1]*local_shape_transA[0] + j*local_shape_transA[0] + i];
			        		}
			        	}
                        
			        	MPI_Barrier(comm);
                        pdgemm_("N", "N", &M, &N, &K, 
			        	    		&alpha, 
			        	    		AA, &ONE_1, &ONE_1, descA, 
			        	    		BB, &ONE_1, &ONE_1, descB, 
			        	    		&beta, 
			        	    		CC, &ONE_1, &ONE_1, descC);
                        MPI_Barrier(comm);
                        
                        for(j = sw; j < local_shape_ap[1] - sw; j ++)
			        	{
			        		for(i = sw; i < local_shape_ap[0] - sw; i ++)
			        		{
			        			buffer_ap[k*local_shape_ap[1]*local_shape_ap[0] + j*local_shape_ap[0] + i] = (T)CC[(j-sw)*(local_shape_ap[0]-2*sw) + (i-sw)];
			        		}
			            }
			        }
                }
            } else {
                printf("data type error!\n");
                return ap;
            }
            
			return ap;
		}

		template <typename TA, typename TB, typename T>
		ArrayPtr ecnu_kernel_matrix_multiplication(vector<ArrayPtr>& ops_ap)
        {	
			TIME_T st, ed;
			MARK_TIME(st);

			// 获取矩阵A、B的相关信息
			const ArrayPtr& A = ops_ap[0];
			const ArrayPtr& B = ops_ap[1];
			// 获取进程拓扑信息
            MPI_Comm comm = A->get_partition()->get_comm();
			int rank, size;
			MPI_Comm_rank(comm, &rank);
    		MPI_Comm_size(comm, &size);
			// if (rank == 0) printf("ecnu_kernel_matrix_multiplication is running...\n");
			int sw = 0;	// 目前只针对stencil width为零进行测试
            // int sw = A->get_partition()-> get_default_stencil_width();
			Shape ps_A = A->get_partition()->procs_shape();
			Shape ps_B = B->get_partition()->procs_shape();
			// 限定为进程拓扑为二维网格
            if (ps_A[2] != 1 || ps_B[2] != 1) {	
                if (rank == 0) printf("z of process shape is not 1!\n");
                return nullptr;
            }
			int Pr_A = ps_A[0];
			int Pc_A = ps_A[1];
			int Pr_B = ps_B[0];
			int Pc_B = ps_B[1];
			
			Shape s_A = A->shape();
			Shape s_B = B->shape();
			// if (rank == 0) printf("Matrix A's size is [%d, %d, %d]\n", s_A[0], s_A[1], s_A[2]);
			// if (rank == 0) printf("Matrix B's size is [%d, %d, %d]\n", s_B[0], s_B[1], s_B[2]);
			// 限定矩阵A、B维度相匹配
			if (s_A[1] != s_B[0]) {
                if (rank == 0) printf("y of matrix A and x of matrix B don't match!\n");
                return nullptr;
			} else if (s_A[2] != 1 || s_B[2] != 1) {	// 用于测试，简化条件，暂不考虑批量矩阵乘的情况
            // } else if (s_A[2] != s_B[2] && s_A[2] != 1 && s_B[2] != 1) {
                if (rank == 0) printf("z of two matrices don't match!\n");
                return nullptr;
            }
			int M = s_A[0];
			int K = s_A[1];
			int N = s_B[1];
			// 获取矩阵C相关信息
			ArrayPtr ap;
			Shape s_C = {M, N, 1};	// 若考虑批量矩阵乘，第三维为矩阵数量
			if (std::is_same<T, double>::value) {
				ap = ArrayPool::global()->get(comm, s_C, sw, DATA_DOUBLE);
            } else if (std::is_same<T, float>::value) {
				ap = ArrayPool::global()->get(comm, s_C, sw, DATA_FLOAT);
            } else if (std::is_same<T, int>::value) {
				ap = ArrayPool::global()->get(comm, s_C, sw, DATA_INT);
            } else {
                if (rank == 0) printf("ERROR: Wrong data type!\n");
                return NULL;
            }
			T* C_local = (T*)ap->get_buffer();
			Shape ps_C = ap->get_partition()->procs_shape();
			int Pr_C = ps_C[0];
			int Pc_C = ps_C[1];

			// 以矩阵C进程拓扑为准计算各个维度分块大小
			// 注意OA默认进程排布也是列优先的形式
			int A_localM = M / Pr_C + (rank % Pr_C < M % Pr_C ? 1 : 0); 	// 核组内矩阵A的行数
			int A_localK = K / Pc_C + (rank / Pr_C < K % Pc_C ? 1 : 0);   	// 核组内矩阵A的列数
			int B_localK = K / Pr_C + (rank % Pr_C < K % Pr_C ? 1 : 0);   	// 核组内矩阵B的行数
			int B_localN = N / Pc_C + (rank / Pr_C < N % Pc_C ? 1 : 0);   	// 核组内矩阵B的列数
			int K_row_nb = K / Pr_C + (K % Pr_C == 0 ? 0 : 1);				// K维行分块大小
			int K_col_nb = K / Pc_C + (K % Pc_C == 0 ? 0 : 1);				// K维列分块大小
			TA* A_local;		// A矩阵进程局部数据
			TB* B_local;		// B矩阵进程局部数据
			ArrayPtr transA, transB;
			if (Pr_A != Pr_C || Pc_A != Pc_C) {
				vector<int> x_A = vector<int> (Pr_C, M / Pr_C);
				vector<int> y_A = vector<int> (Pc_C, K / Pc_C);
				vector<int> z_A = vector<int> (1, s_A[2]);
				for (int i = 0; i < M % Pr_C; ++i) ++x_A[i];
				for (int i = 0; i < K % Pc_C; ++i) ++y_A[i];
				PartitionPtr pp_A = PartitionPool::global()->get(comm, x_A, y_A, z_A, sw);
				transA = oa::funcs::transfer(A, pp_A);
				A_local = (TA*)transA->get_buffer();
			}
			else {
				A_local = (TA*)A->get_buffer();
			}
			if (Pr_B != Pr_C || Pc_B != Pc_C) {
				vector<int> x_B = vector<int> (Pr_C, K / Pr_C);
				vector<int> y_B = vector<int> (Pc_C, N / Pc_C);
				vector<int> z_B = vector<int> (1, s_B[2]);
				for (int i = 0; i < K % Pr_C; ++i) ++x_B[i];
				for (int i = 0; i < N % Pc_C; ++i) ++y_B[i];
				PartitionPtr pp_B = PartitionPool::global()->get(comm, x_B, y_B, z_B, sw);
				transB = oa::funcs::transfer(B, pp_B);
				B_local = (TB*)transB->get_buffer();
			}
			else {
				B_local = (TB*)B->get_buffer();
			}
			// for (int i = 0; i < size; ++i) {
			// 	MPI_Barrier(comm);
			// 	if (rank == i) {
			// 		printf("rank %d : A_localM = %d, A_localK = %d, B_localK = %d, B_localN = %d\n",
			// 				rank, A_localM, A_localK, B_localK, B_localN);
			// 		std::cout << "A_local in rank " << rank << " is : " << std::endl;
			// 		print_fmatrix(A_local, A_localM, A_localK);
			// 		std::cout << "B_local in rank " << rank << " is : " << std::endl;
			// 		print_fmatrix(B_local, B_localK, B_localN);
			// 	}
			// }
			// if (rank == 0) printf("K_col_nb = %d, K_row_nb = %d\n", K_col_nb, K_row_nb);

			/*历史修改留存

			// 计算各个维度分块大小
			// 注意OA默认进程排布也是列优先的形式
			int K_col_nb = K / Pc_A + (K % Pc_A == 0 ? 0 : 1);				// K维列分块大小
			int K_row_nb = K / Pr_B + (K % Pr_B == 0 ? 0 : 1);				// K维行分块大小
			int A_localM = M / Pr_A + (rank % Pr_A < M % Pr_A ? 1 : 0);   	// 核组内矩阵A的行数
			int A_localK = K / Pc_A + (rank / Pr_A < K % Pc_A ? 1 : 0);   	// 核组内矩阵A的列数
			int B_localK = K / Pr_B + (rank % Pr_B < K % Pr_B ? 1 : 0);   	// 核组内矩阵B的行数
			int B_localN = N / Pc_B + (rank / Pr_B < N % Pc_B ? 1 : 0);   	// 核组内矩阵B的列数
			// for (int i = 0; i < size; ++i) {
			// 	MPI_Barrier(comm);
			// 	if (rank == i) {
			// 		std::cout << "A_local in rank " << rank << " is : " << std::endl;
			// 		print_fmatrix(A_local, A_localM, A_localK);
			// 		std::cout << "B_local in rank " << rank << " is : " << std::endl;
			// 		print_fmatrix(B_local, B_localK, B_localN);
			// 	}
			// }
			// if (rank == 0) printf("K_col_nb = %d, K_row_nb = %d\n", K_col_nb, K_row_nb);
			// printf("rank %d : A_localM = %d, A_localK = %d, B_localK = %d, B_localN = %d\n",
			// 		rank, A_localM, A_localK, B_localK, B_localN);


			
			//re-partition
			int K_col_nb = K / Pc_C + (K % Pc_C == 0 ? 0 : 1);				// K维列分块大小
			int K_row_nb = K / Pr_C + (K % Pr_C == 0 ? 0 : 1);				// K维行分块大小
			int A_localM = M / Pr_C + (rank % Pr_C < M % Pr_C ? 1 : 0); 	// 核组内矩阵A的行数
			int A_localK = K / Pc_C + (rank / Pr_C < K % Pc_C ? 1 : 0);   	// 核组内矩阵A的列数
			int B_localK = K / Pr_C + (rank % Pr_C < K % Pr_C ? 1 : 0);   	// 核组内矩阵B的行数
			int B_localN = N / Pc_C + (rank / Pr_C < N % Pc_C ? 1 : 0);   	// 核组内矩阵B的列数
			vector<int> x_A = vector<int> (Pr_C, M / Pr_C);
			vector<int> y_A = vector<int> (Pc_C, K / Pc_C);
			vector<int> z_A = vector<int> (1, s_A[2]);
			vector<int> x_B = vector<int> (Pr_C, K / Pr_C);
			vector<int> y_B = vector<int> (Pc_C, N / Pc_C);
			vector<int> z_B = vector<int> (1, s_B[2]);
			for (int i = 0; i < M % Pr_C; ++i) ++x_A[i];
			for (int i = 0; i < K % Pc_C; ++i) ++y_A[i];
			for (int i = 0; i < K % Pr_C; ++i) ++x_B[i];
			for (int i = 0; i < N % Pc_C; ++i) ++y_B[i];
			PartitionPtr pp_A = PartitionPool::global()->get(comm, x_A, y_A, z_A, sw); 
			PartitionPtr pp_B = PartitionPool::global()->get(comm, x_B, y_B, z_B, sw);
			transA = oa::funcs::transfer(A, pp_A);
			transB = oa::funcs::transfer(B, pp_B);
			
			if (ps_A[0] != ps_B[0] || ps_A[0] != ps_C[0] || ps_A[1] != ps_B[1] || ps_A[1] != ps_C[1]) {	// 目前只支持矩阵A、B、C进程拓扑一致的情况
				if (rank == 0) printf("The current version only supports the same division of A, B, and C!\n");
                return NULL;
			}
			*/

			// 计算
			// if (rank == 0) printf("Preparation has done. Calling ecnu_summa ");
			int block_size = min(K_row_nb, K_col_nb);
			
			MARK_TIME(ed);
			float prep_time = DIFF_TIME(st, ed);
			MARK_TIME(st);
			
			// while (block_size >= 512) {	// 测试不同block_size大小的影响
			// if (rank == 0) printf("\n#block size = %d#\n", block_size);
			if (std::is_same<T, int>::value || std::is_same<T, float>::value) {
				// if (rank == 0) printf("int/float version.\n");
				// memset(C_local, 0, A_localM * B_localN * sizeof(float));
				summa(comm, Pr_C, Pc_C, A_localM, A_localK, B_localK, B_localN, K, K_col_nb, K_row_nb, block_size, A_local, B_local, C_local);
				// if (s_A[2] == s_B[2]) {
				// } else if (s_A[2] == 1) {
				// } else if (s_B[2] == 1) {
				// } 
			}
			else if (std::is_same<T, double>::value) {
				// if (rank == 0) printf("double version.\n");
				summa(comm, Pr_C, Pc_C, A_localM, A_localK, B_localK, B_localN, K, K_col_nb, K_row_nb, block_size, A_local, B_local, C_local);
				// if (s_A[2] == s_B[2]) {
				// } else if (s_A[2] == 1) {
				// } else if (s_B[2] == 1) {
				// } 
			}
			else {
				if (rank == 0) printf("ERROR: Wrong data type!\n");
				return nullptr;
			}

			// block_size /= 2;
			// }

			MARK_TIME(ed);
			float summa_time = DIFF_TIME(st, ed);
			float max_prep_time, max_summa_time;
			MPI_Reduce(&prep_time, &max_prep_time, 1, MPI_FLOAT, MPI_MAX, 0, comm);
			MPI_Reduce(&summa_time, &max_summa_time, 1, MPI_FLOAT, MPI_MAX, 0, comm);
			if (rank == 0) printf("In ECNU_KERNEL_MM:\n\tmax_prep_time is %.2f ms,\tmax_summa_time is %.2f ms.\n", max_prep_time, max_summa_time);

			return ap;
		}

		ArrayPtr kernel_mat_mult(vector<ArrayPtr>& ops_ap);
	}
}
#endif