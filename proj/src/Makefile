# name of the program (Minix service)
PROG=proj 

.PATH: ${.CURDIR}/deviceDrivers/
.PATH: ${.CURDIR}/deviceDrivers/keyboard
.PATH: ${.CURDIR}/deviceDrivers/mouse
.PATH: ${.CURDIR}/deviceDrivers/timer
.PATH: ${.CURDIR}/deviceDrivers/video

# source code files to be compiled
SRCS = lab2.c lab3.c lab4.c lab5.c keyboard.c video_gr.c kbc.c timer.c mouse.c utils.c proj.c

# additional compilation flags
# "-Wall -Wextra -Werror -I . -std=c11 -Wno-unused-parameter" are already set
CFLAGS += -pedantic -D_LCOM_OPTIMIZED_

# list of library dependencies (for Lab 2, only LCF library)
DPADD += ${LIBLCF}
LDADD += -llcf -lxpm

# include LCOM's makefile that does all the "heavy lifting"
.include <minix.lcom.mk>
