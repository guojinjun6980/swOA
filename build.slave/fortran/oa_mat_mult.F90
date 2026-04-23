#include "config.h"
 !
module oa_mat_mult
  use iso_c_binding
  use oa_type
  interface mat_mult
     module procedure mat_mult_node_node
     module procedure mat_mult_array_node
     module procedure mat_mult_node_array
     module procedure mat_mult_array_array
  end interface mat_mult
!  use iso_c_binding
!  use oa_type
!  interface mat_mult
!     module procedure ops_array_mat_mult_array
!     module procedure ops_array_mat_mult_node
!     module procedure ops_node_mat_mult_array
!     module procedure ops_node_mat_mult_node
!  end interface mat_mult
contains

  function mat_mult_node_node(A, B) result(C)
    implicit none
    type(node) :: A
    type(node) :: B
    type(node)::C
     integer:: id_a, id_b

    call c_new_node_op2_simple(TYPE_MAT_MULT, C%id, A%id, B%id)
  end function
 
  function mat_mult_node_array(A, B) result(C)
    implicit none
    type(node) :: A
    type(array) :: B
    type(node)::C
     integer:: id_a, id_b

    call c_new_node_array_simple(B%ptr, id_b)
    call c_new_node_op2_simple(TYPE_MAT_MULT, C%id, A%id, id_b)

  end function
 
  function mat_mult_array_node(A, B) result(C)
    implicit none
    type(array) :: A
    type(node) :: B
    type(node)::C
     integer:: id_a, id_b

    call c_new_node_array_simple(A%ptr,id_a)
    call c_new_node_op2_simple(TYPE_MAT_MULT, C%id, id_a, B%id)

  end function
 
  function mat_mult_array_array(A, B) result(C)
    implicit none
    type(array) :: A
    type(array) :: B
    type(node)::C
     integer:: id_a, id_b

    call c_new_node_array_simple(A%ptr, id_a)
    call c_new_node_array_simple(B%ptr, id_b)
    call c_new_node_op2_simple(TYPE_MAT_MULT, C%id, id_a, id_b)

  end function
!
!  function ops_array_mat_mult_array(A, B) &
!       result(res)
!    implicit none
!    ! xiaogang
!    interface
!       subroutine c_new_node_mat_mult_simple(id_res, id1, id2) &
!            bind(C, name='c_new_node_mat_mult_simple')
!         use iso_c_binding
!         implicit none
!        integer :: id_res, id1, id2
!       end subroutine
!    end interface
!    type(array), intent(in) :: A
!    type(array), intent(in) :: B
!    type(node) :: res
!    integer::id_a, id_b
!
!    call c_new_node_array_simple(A%ptr, id_a)
!
!    call c_new_node_array_simple(B%ptr, id_b) ! xiaogang
!    ! xiaogang
!    call c_new_node_mat_mult_simple(res%id, id_a, id_b)
!          
!  end function
!
!  function ops_array_mat_mult_node(A, B) &
!       result(res)
!    implicit none
!    ! xiaogang
!    interface
!       subroutine c_new_node_mat_mult_simple(id_res, id1, id2) &
!            bind(C, name='c_new_node_mat_mult_simple')
!         use iso_c_binding
!         implicit none
!        integer :: id_res, id1, id2
!       end subroutine
!    end interface
!    type(array), intent(in) :: A
!    type(node), intent(in) :: B
!    type(node) :: res
!    integer::id_a, id_b
!
!    call c_new_node_array_simple(A%ptr, id_a)
!
!    id_b = B % id
!    ! xiaogang
!    call c_new_node_mat_mult_simple(res%id, id_a, id_b)
!          
!  end function
!
!  function ops_node_mat_mult_array(A, B) &
!       result(res)
!    implicit none
!    ! xiaogang
!    interface
!       subroutine c_new_node_mat_mult_simple(id_res, id1, id2) &
!            bind(C, name='c_new_node_mat_mult_simple')
!         use iso_c_binding
!         implicit none
!        integer :: id_res, id1, id2
!       end subroutine
!    end interface
!    type(node), intent(in) :: A
!    type(array), intent(in) :: B
!    type(node) :: res
!    integer::id_a, id_b
!
!    id_a = A%id
!
!    call c_new_node_array_simple(B%ptr, id_b) ! xiaogang
!    ! xiaogang
!    call c_new_node_mat_mult_simple(res%id, id_a, id_b)
!          
!  end function
!
!  function ops_node_mat_mult_node(A, B) &
!       result(res)
!    implicit none
!    ! xiaogang
!    interface
!       subroutine c_new_node_mat_mult_simple(id_res, id1, id2) &
!            bind(C, name='c_new_node_mat_mult_simple')
!         use iso_c_binding
!         implicit none
!        integer :: id_res, id1, id2
!       end subroutine
!    end interface
!    type(node), intent(in) :: A
!    type(node), intent(in) :: B
!    type(node) :: res
!    integer::id_a, id_b
!
!    id_a = A%id
!
!    id_b = B % id
!    ! xiaogang
!    call c_new_node_mat_mult_simple(res%id, id_a, id_b)
!          
!  end function
 ! 
 ! function mat_mult_node_node(A, B) result(res)
 !   implicit none
 !   type(node) :: A, B
 !   type(node) :: res
 !
 !   call c_new_node_op2(res%ptr, TYPE_MAT_MULT, A%ptr, B%ptr)    
 !
 !   call set_rvalue(res)
 !   call try_destroy(A)
 !   call try_destroy(B)
 ! end function
 !
 ! function mat_mult_array_node(A, B) result(res)
 !   implicit none
 !   type(array) :: A
 !   type(node) :: B
 !   type(node) :: res
 !   type(node) :: NA
 !
 !   call c_new_node_array(NA%ptr, A%ptr)
 !   call c_new_node_op2(res%ptr, TYPE_MAT_MULT, NA%ptr, B%ptr)    
 !
 !   call set_rvalue(res)
 !   call try_destroy(A)
 !   call try_destroy(B)
 !   call destroy(NA)
 ! end function
 !
 ! function mat_mult_node_array(A, B) result(res)
 !   implicit none
 !   type(node) :: A
 !   type(array) :: B
 !   type(node) :: res
 !   type(node) :: NB
 !
 !   call c_new_node_array(NB%ptr, B%ptr)
 !   call c_new_node_op2(res%ptr, TYPE_MAT_MULT, A%ptr, NB%ptr)    
 !
 !   call set_rvalue(res)
 !   call try_destroy(A)
 !   call try_destroy(B)
 !   call destroy(NB)
 ! end function
 !
 ! function mat_mult_array_array(A, B) result(res)
 !   implicit none
 !   type(array) :: A
 !   type(array) :: B
 !   type(node) :: res
 !   type(node) :: ND, NA
 !
 !   call c_new_node_array(NA%ptr, A%ptr)
 !   call c_new_node_array(ND%ptr, B%ptr)
 !   call c_new_node_op2(res%ptr, TYPE_MAT_MULT, NA%ptr, ND%ptr)    
 !
 !   call set_rvalue(res)
 !   call try_destroy(A)
 !   call try_destroy(B)
 !   call destroy(NA)
 !   call destroy(ND)
 ! end function
end module
