# name of the program (Minix service)
PROG = proj

# directory containing the lab&driver sources
SRC_DIR = ../labsAndDrivers

# let make look for .c files also in SRC_DIR
VPATH = $(SRC_DIR)

# list all the .c files (make will search in VPATH *and* current dir)
SRCS = lab2.c  \
       lab3.c  \
       lab4.c  \
       lab5.c  \
       keyboard.c \
       video_gr.c \
       timer.c \
       mouse.c \
       utils.c \
       proj.c

# extra flags: pedantic + both headers dirs
CFLAGS += -pedantic -I./headers -I../headers

# link against the LCF framework (and xpm for graphics)
DPADD += ${LIBLCF}
LDADD += -llcf -lxpm

# include the LCOM “heavy-lifting” rules
.include <minix.lcom.mk>
