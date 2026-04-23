#include "../fortran/config.h"
module oa_test
  use iso_c_binding
  use oa_mod

contains
   ! ECNU 测试样例

   ! Stencil测试样例
   subroutine ecnu_stencil_test(my_input_i,my_input_j,my_input_k,my_input_e)
      use mpi
      implicit none
      integer,intent(in) :: my_input_i,my_input_j,my_input_k,my_input_e
      integer  :: my_input_cnt
      type(array) :: A, B, C, D, ans
      integer :: n, myid, numprocs, ierr
      !计时
      integer(8) :: comp_beg, comp_end, comp_total, &
                     run_beg, run_end, run_total, ticks_per_sec
      real(8) :: tick_rate, time
      integer :: im, jm, kb, dte, isplit, dti
      real * 8 :: rr(5),ad1(5),ad2(5)
      real(8) :: ntp
      type(array) :: mat_ones, mat_zeros, frad,z, dhf, swrad, rad, mat_zeros_im_jm_1, mat_ones_im_jm_1

   !! fabs bcond4
      type(array) :: tmp1,f,u,tmptb,dx
      ! real(kind=8) :: dti = 3.14

      comp_total=0;

      call mpi_comm_rank( MPI_COMM_WORLD, myid, ierr )
      call mpi_comm_size( MPI_COMM_WORLD, numprocs, ierr )
      !初始化计时函数
      call SYSTEM_CLOCK(count_rate=ticks_per_sec)
      tick_rate = 1.d0 / ticks_per_sec
      
      !! ==============================================
      im = my_input_i
      jm = my_input_j
      kb = my_input_k
      
      A = rands(im, jm, kb, sw = 1, dt = OA_DOUBLE)
      B = rands(im, jm, kb, sw = 1, dt = OA_DOUBLE)
      C = rands(im, jm, kb, sw = 1, dt = OA_DOUBLE)
      
      my_input_cnt = 0
      comp_total = 0
      do while(my_input_cnt < my_input_e)
         my_input_cnt = my_input_cnt + 1
         B = AXB(A)
         call SYSTEM_CLOCK(comp_beg)
         B = AXB(A)
         call SYSTEM_CLOCK(comp_end)
         comp_total = comp_total + comp_end - comp_beg
       end do
      ! comp_total = comp_end - comp_beg
      time = tick_rate * comp_total
      if(myid .eq. 0) print*, "Stencil AXB Computation time(ms):   ", time * 1000 / my_input_e
      
      my_input_cnt = 0
      comp_total = 0
      do while(my_input_cnt < my_input_e)
         my_input_cnt = my_input_cnt + 1
         B = AXF(A)
         call SYSTEM_CLOCK(comp_beg)
         B = AXF(A)
         call SYSTEM_CLOCK(comp_end)
         comp_total = comp_total + comp_end - comp_beg
       end do
      ! comp_total = comp_end - comp_beg
      time = tick_rate * comp_total
      if(myid .eq. 0) print*, "Stencil AXF Computation time(ms):   ", time * 1000 / my_input_e

      my_input_cnt = 0
      comp_total = 0
      do while(my_input_cnt < my_input_e)
         my_input_cnt = my_input_cnt + 1
         B = AYB(A)
         call SYSTEM_CLOCK(comp_beg)
         B = AYB(A)
         call SYSTEM_CLOCK(comp_end)
         comp_total = comp_total + comp_end - comp_beg
       end do
      ! comp_total = comp_end - comp_beg
      time = tick_rate * comp_total
      if(myid .eq. 0) print*, "Stencil AYB Computation time(ms):   ", time * 1000 / my_input_e

      
      my_input_cnt = 0
      comp_total = 0
      do while(my_input_cnt < my_input_e)
         my_input_cnt = my_input_cnt + 1
         B = AYF(A)
         call SYSTEM_CLOCK(comp_beg)
         B = AYF(A)
         call SYSTEM_CLOCK(comp_end)
         comp_total = comp_total + comp_end - comp_beg
       end do
      ! comp_total = comp_end - comp_beg
      time = tick_rate * comp_total
      if(myid .eq. 0) print*, "Stencil AYF Computation time(ms):   ", time * 1000 / my_input_e

      my_input_cnt = 0
      comp_total = 0
      do while(my_input_cnt < my_input_e)
         my_input_cnt = my_input_cnt + 1
         B = AZB(A)
         call SYSTEM_CLOCK(comp_beg)
         B = AZB(A)
         call SYSTEM_CLOCK(comp_end)
         comp_total = comp_total + comp_end - comp_beg
       end do
      ! comp_total = comp_end - comp_beg
      time = tick_rate * comp_total
      if(myid .eq. 0) print*, "Stencil AZB Computation time(ms):   ", time * 1000 / my_input_e

      my_input_cnt = 0
      comp_total = 0
      do while(my_input_cnt < my_input_e)
         my_input_cnt = my_input_cnt + 1
         B = AZF(A)
         call SYSTEM_CLOCK(comp_beg)
         B = AZF(A)
         call SYSTEM_CLOCK(comp_end)
         comp_total = comp_total + comp_end - comp_beg
       end do
      ! comp_total = comp_end - comp_beg
      time = tick_rate * comp_total
      if(myid .eq. 0) print*, "Stencil AZF Computation time(ms):   ", time * 1000 / my_input_e

      my_input_cnt = 0
      comp_total = 0
      do while(my_input_cnt < my_input_e)
         my_input_cnt = my_input_cnt + 1
         B = DXB(A)
         call SYSTEM_CLOCK(comp_beg)
         B = DXB(A)
         call SYSTEM_CLOCK(comp_end)
         comp_total = comp_total + comp_end - comp_beg
       end do
      ! comp_total = comp_end - comp_beg
      time = tick_rate * comp_total
      if(myid .eq. 0) print*, "Stencil DXB Computation time(ms):   ", time * 1000 / my_input_e

      my_input_cnt = 0
      comp_total = 0
      do while(my_input_cnt < my_input_e)
         my_input_cnt = my_input_cnt + 1
         B = DXF(A)
         call SYSTEM_CLOCK(comp_beg)
         B = DXF(A)
         call SYSTEM_CLOCK(comp_end)
         comp_total = comp_total + comp_end - comp_beg
       end do
      ! comp_total = comp_end - comp_beg
      time = tick_rate * comp_total
      if(myid .eq. 0) print*, "Stencil DXF Computation time(ms):   ", time * 1000 / my_input_e
      
      my_input_cnt = 0
      comp_total = 0
      do while(my_input_cnt < my_input_e)
         my_input_cnt = my_input_cnt + 1
         B = DYB(A)
         call SYSTEM_CLOCK(comp_beg)
         B = DYB(A)
         call SYSTEM_CLOCK(comp_end)
         comp_total = comp_total + comp_end - comp_beg
       end do
      ! comp_total = comp_end - comp_beg
      time = tick_rate * comp_total
      if(myid .eq. 0) print*, "Stencil DYB Computation time(ms):   ", time * 1000 / my_input_e
            
      my_input_cnt = 0
      comp_total = 0
      do while(my_input_cnt < my_input_e)
         my_input_cnt = my_input_cnt + 1
         B = DYF(A)
         call SYSTEM_CLOCK(comp_beg)
         B = DYF(A)
         call SYSTEM_CLOCK(comp_end)
         comp_total = comp_total + comp_end - comp_beg
       end do
      ! comp_total = comp_end - comp_beg
      time = tick_rate * comp_total
      if(myid .eq. 0) print*, "Stencil DYF Computation time(ms):   ", time * 1000 / my_input_e


      my_input_cnt = 0
      comp_total = 0
      do while(my_input_cnt < my_input_e)
         my_input_cnt = my_input_cnt + 1
         B = DZB(A)
         call SYSTEM_CLOCK(comp_beg)
         B = DZB(A)
         call SYSTEM_CLOCK(comp_end)
         comp_total = comp_total + comp_end - comp_beg
       end do
      ! comp_total = comp_end - comp_beg
      time = tick_rate * comp_total
      if(myid .eq. 0) print*, "Stencil DZB Computation time(ms):   ", time * 1000 / my_input_e

      my_input_cnt = 0
      comp_total = 0
      do while(my_input_cnt < my_input_e)
         my_input_cnt = my_input_cnt + 1
         B = DZF(A)
         call SYSTEM_CLOCK(comp_beg)
         B = DZF(A)
         call SYSTEM_CLOCK(comp_end)
         comp_total = comp_total + comp_end - comp_beg
       end do
      ! comp_total = comp_end - comp_beg
      time = tick_rate * comp_total
      if(myid .eq. 0) print*, "Stencil DZF Computation time(ms):   ", time * 1000 / my_input_e

   end subroutine

   ! 分布式矩阵乘测试
   subroutine ecnu_mat_mult_test()
      use mpi
      implicit none
      type(array) :: A, B, C, std_2_2_matrix
      integer :: cnt_diff, cnt_diff_max, cnt1, cnt2, cnt_rate, cnt_max
      real(kind=4) :: time
      integer :: myid, num, ierr
      integer :: M, N, K, size
      call mpi_comm_rank( MPI_COMM_WORLD, myid, ierr )
      call mpi_comm_size( MPI_COMM_WORLD, num, ierr )
      ! std_2_2_matrix = ones(2, 2, 1, 0, 1)
      ! call display(std_2_2_matrix, "std_2_2_matix = ")
      size = 4096
      M = size
      N = size
      K = size
      if (myid == 0) then
         write(*, "('Number of processes = ', I0)") num
         write(*, "('M = ', I0, ', N = ', I0, ', K = ', I0)") M, N, K
      endif

      A = rands(M, K, 1, 0, 1)
      ! call display(A, "A = ")

      B = rands(K, N, 1, 0, 1)
      ! call display(B, "B = ")

      call system_clock(cnt1, cnt_rate, cnt_max)
      C = mat_mult(A, B)
      call system_clock(cnt2)

      ! call display(C, "mat_mult(A,B) = ")
      cnt_diff = cnt2 - cnt1
      call MPI_REDUCE(cnt_diff, cnt_diff_max, 1, MPI_INT, MPI_MAX, 0, MPI_COMM_WORLD, ierr)
      if (myid == 0) then
         ! write(*, *) 'cnt1:', cnt1
         ! write(*, *) 'cnt2:', cnt2
         write(*, *) 'clock:', cnt_diff_max   !单位是毫秒
         time = real(cnt_diff_max) / cnt_rate
         write(*, *) 'time(s):', time        !单位是秒
         write(*, *) 'cnt_rate:', cnt_rate   !每秒的时钟数
         write(*, *) 'cnt_max:', cnt_max     !时钟数的最大值
      endif
   end subroutine

   ! 融合算子测试样例(自定义表达式)
   subroutine ecnu_fusion_kernel_sync_test(my_input_i,my_input_j,my_input_k,my_input_e)
      use mpi
      implicit none
      integer,intent(in) :: my_input_i,my_input_j,my_input_k,my_input_e
      integer  :: my_input_cnt
      type(array) :: A, B, C, D, ans
      integer :: n, myid, numprocs, ierr
      !计时
      integer(8) :: comp_beg, comp_end, comp_total, &
                     run_beg, run_end, run_total, ticks_per_sec
      real(8) :: tick_rate, time
      integer :: im, jm, kb, dte, isplit, dti
      real * 8 :: rr(5),ad1(5),ad2(5)
      real(8) :: ntp
      type(array) :: mat_ones, mat_zeros, frad,z, dhf, swrad, rad, mat_zeros_im_jm_1, mat_ones_im_jm_1

   !! fabs bcond4
      type(array) :: tmp1,f,u,tmptb,dx
      ! real(kind=8) :: dti = 3.14

      comp_total=0;

      call mpi_comm_rank( MPI_COMM_WORLD, myid, ierr )
      call mpi_comm_size( MPI_COMM_WORLD, numprocs, ierr )
      !初始化计时函数
      call SYSTEM_CLOCK(count_rate=ticks_per_sec)
      tick_rate = 1.d0 / ticks_per_sec
      
      !! ==============================================
      im = my_input_i
      jm = my_input_j
      kb = my_input_k
      
      A = rands(im, jm, kb, sw = 1, dt = OA_DOUBLE)
      B = rands(im, jm, kb, sw = 1, dt = OA_DOUBLE)
      C = rands(im, jm, kb, sw = 1, dt = OA_DOUBLE)

      my_input_cnt = 0
      comp_total = 0
      do while(my_input_cnt < my_input_e)
         my_input_cnt = my_input_cnt + 1
         ans = exp(A + exp(B)) + exp(C)
         call SYSTEM_CLOCK(comp_beg)
         ans = exp(A + exp(B)) + exp(C)
         call SYSTEM_CLOCK(comp_end)
         comp_total = comp_total + comp_end - comp_beg
       end do
      ! comp_total = comp_end - comp_beg
      time = tick_rate * comp_total
      if(myid .eq. 0) print*, "EXP exp(A + exp(B)) + exp(C) Fusion Kernels Computation time(ms):   ", time * 1000 / my_input_e

      my_input_cnt = 0
      comp_total = 0
      do while(my_input_cnt < my_input_e)
         my_input_cnt = my_input_cnt + 1
         ans = sin(A + sin(B)) + sin(C)
         call SYSTEM_CLOCK(comp_beg)
         ans = sin(A + sin(B)) + sin(C)
         call SYSTEM_CLOCK(comp_end)
         comp_total = comp_total + comp_end - comp_beg
       end do
      ! comp_total = comp_end - comp_beg
      time = tick_rate * comp_total
      if(myid .eq. 0) print*, "SIN sin(A + sin(B)) + sin(C) Fusion Kernels Computation time(ms):   ", time * 1000 / my_input_e

      my_input_cnt = 0
      comp_total = 0
      do while(my_input_cnt < my_input_e)
         my_input_cnt = my_input_cnt + 1
         ans = cos(A + cos(B)) + cos(C)
         call SYSTEM_CLOCK(comp_beg)
         ans = cos(A + cos(B)) + cos(C)
         call SYSTEM_CLOCK(comp_end)
         comp_total = comp_total + comp_end - comp_beg
       end do
      ! comp_total = comp_end - comp_beg
      time = tick_rate * comp_total
      if(myid .eq. 0) print*, "COS cos(A + cos(B)) + cos(C) Fusion Kernels Computation time(ms):   ", time * 1000 / my_input_e

      my_input_cnt = 0
      comp_total = 0
      do while(my_input_cnt < my_input_e)
         my_input_cnt = my_input_cnt + 1
         ans = log(A + log(B)) + log(C)
         call SYSTEM_CLOCK(comp_beg)
         ans = log(A + log(B)) + log(C)
         call SYSTEM_CLOCK(comp_end)
         comp_total = comp_total + comp_end - comp_beg
       end do
      ! comp_total = comp_end - comp_beg
      time = tick_rate * comp_total
      if(myid .eq. 0) print*, "LOG log(A + log(B)) + log(C) Fusion Kernels Computation time(ms):   ", time * 1000 / my_input_e


      my_input_cnt = 0
      comp_total = 0
      B = A
      do while(my_input_cnt < my_input_e)
         my_input_cnt = my_input_cnt + 1
         ans = sin(cos(exp(B)))
         call SYSTEM_CLOCK(comp_beg)
         ans = sin(cos(exp(B)))
         call SYSTEM_CLOCK(comp_end)
         comp_total = comp_total + comp_end - comp_beg
       end do
      ! comp_total = comp_end - comp_beg
      time = tick_rate * comp_total
      if(myid .eq. 0) print*, "sin(cos(exp(B))) Fusion Kernels Computation time(ms):   ", time * 1000 / my_input_e

      my_input_cnt = 0
      comp_total = 0
      B = A
      do while(my_input_cnt < my_input_e)
         my_input_cnt = my_input_cnt + 1
         ans = sin(B)+cos(B)+log(B)+exp(B)
         call SYSTEM_CLOCK(comp_beg)
         ans = sin(B)+cos(B)+log(B)+exp(B)
         call SYSTEM_CLOCK(comp_end)
         comp_total = comp_total + comp_end - comp_beg
       end do
      ! comp_total = comp_end - comp_beg
      time = tick_rate * comp_total
      if(myid .eq. 0) print*, "sin(B)+cos(B)+log(B)+exp(B) Fusion Kernels Computation time(ms):   ", time * 1000 / my_input_e

   
   end subroutine

   ! 融合算子测试样例(GOMO算式)
   subroutine ecnu_fusion_kernel_gomo_test(my_input_i,my_input_j,my_input_k,my_input_e)
      use mpi
      implicit none
      integer,intent(in) :: my_input_i,my_input_j,my_input_k,my_input_e
      integer  :: my_input_cnt
      type(array) :: A, B, C, D, ans
      integer :: n, myid, numprocs, ierr
      !计时
      integer(8) :: comp_beg, comp_end, comp_total, &
                     run_beg, run_end, run_total, ticks_per_sec
      real(8) :: tick_rate, time
      integer :: im, jm, kb, dte, isplit, dti
      real * 8 :: rr(5),ad1(5),ad2(5)
      real(8) :: ntp
      type(array) :: mat_ones, mat_zeros, frad,z, dhf, swrad, rad, mat_zeros_im_jm_1, mat_ones_im_jm_1

   !! fabs bcond4
      type(array) :: tmp1,f,u,tmptb,dx
      ! real(kind=8) :: dti = 3.14

      comp_total=0;

      call mpi_comm_rank( MPI_COMM_WORLD, myid, ierr )
      call mpi_comm_size( MPI_COMM_WORLD, numprocs, ierr )
      !初始化计时函数
      call SYSTEM_CLOCK(count_rate=ticks_per_sec)
      tick_rate = 1.d0 / ticks_per_sec
      
      !! ==============================================
      im = my_input_i
      jm = my_input_j
      kb = my_input_k
      rr = (/0.58d0,0.62d0,0.67d0,0.77d0,0.78d0/)
      ad1 = (/0.35d0,0.60d0,1.d0,  1.5d0, 1.4d0/)
      ad2 = (/0.23d0,20.d0 ,17.d0, 14.d0, 7.9d0/)

      mat_zeros         = zeros(im, jm, kb, sw=1, dt=2)
      mat_ones          = ones(im, jm, kb, sw=1, dt=2)
      mat_zeros_im_jm_1 = sub(mat_zeros, ':', ':', 1)
      mat_ones_im_jm_1 = sub(mat_ones, ':', ':', 1)

      dhf = mat_zeros_im_jm_1
      z = mat_ones_im_jm_1
      swrad = mat_zeros_im_jm_1
      frad = swrad
      ntp = 2

      ! bcond4
      f = zeros(im,jm,kb)
      dte = 6
      isplit = 30
      dti = dte * isplit
      u = mat_zeros
      tmptb = mat_zeros
      dx = mat_zeros_im_jm_1

      my_input_cnt = 0
      comp_total = 0
      do while(my_input_cnt < my_input_e)
         my_input_cnt = my_input_cnt + 1

         ! internal_t.F90:56
         rad = mat_ones * frad * (rr(ntp) * exp(z * dhf / ad1(ntp)) &
            + (1.d0 - rr(ntp)) * exp(z * dhf / ad2(ntp)))
         
         call SYSTEM_CLOCK(comp_beg)
   
         rad = mat_ones * frad * (rr(ntp) * exp(z * dhf / ad1(ntp)) &
            + (1.d0 - rr(ntp)) * exp(z * dhf / ad2(ntp)))
   
         call SYSTEM_CLOCK(comp_end)

         comp_total = comp_total + comp_end - comp_beg
         
       end do

      ! comp_total = comp_end - comp_beg
      time = tick_rate * comp_total
      if(myid .eq. 0) print*, "Fusion Kernels Computation time(ms):   ", time * 1000 / my_input_e
   
   end subroutine


end module
program main
   use mpi
   use oa_test
   implicit none
   integer :: step
   integer :: i, nt, nx, ny, nz,ierr
   character(len=32) arg
   integer(c_int) my_input_i,my_input_j,my_input_k,my_input_e

   ! Get input args from command line
   ! Grid(NI,NJ,NK)
   call getarg(1,arg)
   read(arg,'(i8)')my_input_i
   write(*,*)"input number my_input_i=",my_input_i

   call getarg(2,arg)
   read(arg,'(i8)')my_input_j
   write(*,*)"input number my_input_j=",my_input_j

   call getarg(3,arg)
   read(arg,'(i8)')my_input_k
   write(*,*)"input number my_input_k=",my_input_k
   
   ! EPOCH
   call getarg(4,arg)
   read(arg,'(i8)')my_input_e
   write(*,*)"input number my_input_e=",my_input_e

   ! initialize OpenArray, no split in z-direction
   call oa_init(MPI_COMM_WORLD, [-1, -1, 1])

   ! ! Stencil Test Case
   ! call ecnu_stencil_test(my_input_i,my_input_j,my_input_k,my_input_e)
   
   ! ! GEMM Test Case
   ! call ecnu_mat_mult_test()

   ! ! Fusion Kernel Test Case (GOMO Expression)
   ! call ecnu_fusion_kernel_gomo_test(my_input_i,my_input_j,my_input_k,my_input_e)
   
   ! ! Fusion Kernel Test Case (Customized Expression)
   ! call ecnu_fusion_kernel_sync_test(my_input_i,my_input_j,my_input_k,my_input_e)

   ! call show_timer()
   call oa_finalize()
end program main

