SWCC = swgcc

######## MINGZHEN added #########
#
OBJS = $(addsuffix .o,  $(basename $(wildcard *.c))) 	
OBJS_HOST = $(patsubst kernel_host_%.o, , ${OBJS})
OBJS_SLAVE = $(patsubst kernel_slave_%.o, , ${OBJS})

test: ${OBJS}
#echo ${OBJS_HOST}
#echo ${OBJS_SLAVE}

athread_init_halt.o: athread_init_halt.c
	${SWCC} -mhost -msimd -lm -faddress_align=64 -w -c $< -o $@ -O2 -DSUNWAY
kernel_host_%.o: kernel_host_%.c 
	${SWCC} -mhost -msimd -lm -faddress_align=64 -w -c $< -o $@ -O2 -DSUNWAY
kernel_slave_%.o: kernel_slave_%.c
	${SWCC} -mslave -msimd -lcxl_9cg -lm_slave -faddress_align=64 -w -c $< -o $@ -O2 -DSUNWAY

clean:
	rm ${OBJS_HOST}
	rm ${OBJS_SLAVE}
#
######## MINGZHEN added #########

