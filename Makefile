CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -O2

SRCS = controlador_reservas.c agente_reserva.c
OBJS = $(SRCS:.c=.o)
BINS = controlador_reservas agente_reserva

.PHONY: all clean objs bins

all: objs bins

# Generar solo los .o (dos archivos, uno por cada .c)
objs: $(OBJS)

# Generar los binarios a partir de los .o
bins: $(BINS)

# Regla genérica para compilar .c -> .o
%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

controlador_reservas: controlador_reservas.o
	$(CC) $(CFLAGS) -o $@ $^

agente_reserva: agente_reserva.o
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -f $(OBJS)