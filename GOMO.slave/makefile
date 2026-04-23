OPEN_ARRAY=/home/export/online1/mdt00/shisuan/swliuyao/oa/hzy/openarray-ecnu/build.slave/

SRCDIR           = ./src/
OBJDIR           = ./lib
BINDIR           = ./bin
TIMDIR			 = ./sampling/timer

EXE              = GOMO
#FC	         = mpif90
#FLINKER     = mpif90 
CC			 = mpicc -O2 -g -w -mieee -faddress_align=64
FC	         = mpif90 -O2 -g -w -mieee -faddress_align=64
FLINKER      = mpif90 -O2 -g -w -mieee -faddress_align=64 
CFLAGS	     =
FFLAGS	     =-Wno-tabs  \
		-J ${OBJDIR} -I${OPEN_ARRAY} \
		-fbacktrace -ffree-line-length-0 \
		-g -finstrument-functions
CPPFLAGS         =
FPPFLAGS         =
CLEANFILES       = GOMO *.o *.mod *.nc
NP               = 1

OOO              = \
		print_section.o read_var.o \
		dens.o baropg.o bottom_friction.o lateral_bc.o \
		get_time.o advct.o advt2.o lateral_viscosity.o \
		advave.o bcond1.o smoth_update.o smol_adif.o\
		bcond2_ua.o bcond2_va.o external_el.o \
		external_ua.o external_va.o external_update.o \
		bcond3_u.o bcond3_v.o bcond4.o bcond6.o \
		internal_q.o adjust_uv.o adjust_ufvf.o \
		mode_interaction.o internal_t.o internal_u.o \
		internal_v.o internal_w.o \
		internal_update.o \
		surface_forcing.o update_initial.o \
		oa_kernels.o


#		bcond6.o smoth_update.o\

OBJ	= ${addprefix ${OBJDIR}/, config.o \
		variables.o dens.o read_init.o  \
		init_fields.o update_initial.o \
		bottom_friction.o get_time.o \
		read_var.o surface_forcing.o \
		lateral_bc.o advct.o baropg.o \
		lateral_viscosity.o advave.o \
		mode_interaction.o bcond1.o \
		external_el.o bcond2_ua.o \
		external_ua.o external_va.o \
		bcond2_va.o external_update.o \
		adjust_uv.o internal_w.o\
		internal_q.o internal_update.o \
		bcond6.o smoth_update.o \
		advt2.o bcond4.o internal_t.o \
		smol_adif.o bcond3_u.o bcond3_v.o \
		internal_u.o internal_v.o print_section.o \
		adjust_ufvf.o gomo.o}

TIMEROBJ = ${addprefix ${OBJDIR}/, \
		  mpiwrapper_f.o mpiwrapper.o timer.o}

OBJMAIN	= ${OBJ}

${OBJDIR}/%.o: ${SRCDIR}/%.F90
	-${FC} ${FFLAGS} -c -o $@ $<


%.o: %.mod

# ${EXE}: ${OBJ}
# 	-${FLINKER} -o ${BINDIR}/${EXE} ${OBJ} \
# 	${EXT_LIB} -I${OPEN_ARRAY} -L${OPEN_ARRAY} \
# 	-lopenarray -lm -ldl -lstdc++ \
#  	-L/usr/sw/yyzlib/pnetcdf/lib -I./timer -lpnetcdf  -lm_slave 

${EXE}: ${OBJ} ${TIMEROBJ}
	-${FLINKER} -o ${BINDIR}/${EXE} ${OBJ} ${TIMEROBJ}\
	${EXT_LIB} -I${OPEN_ARRAY} -L${OPEN_ARRAY} \
	-lopenarray -lm -ldl -lstdc++ \
	-L/usr/sw/yyzlib/pnetcdf/lib -I${TIMDIR} -lpnetcdf  -lm_slave -Wl,-Map=mymap.txt \
	-lm -lcxl_9cg -lm_slave -lswscalapack -lswlapack -lswblas -lgfortran ${LIBS}
 	

${OBJDIR}/mpiwrapper.o: ${TIMDIR}/mpiwrapper.c
	-${CC} ${CFLAGS} -g -finstrument-functions -I./timer -c -o $@ $<

${OBJDIR}/mpiwrapper_f.o: ${TIMDIR}/mpiwrapper_f.c
	-${CC} ${CFLAGS} -g -finstrument-functions -I./timer -c -o $@ $<

${OBJDIR}/%.o: ${TIMDIR}/%.c
	-${CC} ${CFLAGS} -I./timer -c -o $@ $<

	
clean ::
	-rm lib/*.o
	-rm bin/${EXE}

check :
	-echo ${OBJ}
	-echo ${DM}

.PHONY:run
run:
	@cd bin && sh run.sh