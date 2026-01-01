CLANG=clang
CC=gcc

BPF_SRC=src/xdp_drop_port.c
BPF_OBJ=src/xdp_drop_port.o
USER_SRC=userspace/loader.c
USER_BIN=loader

all: bpf user

bpf:
	$(CLANG) -O2 -g -target bpf -c $(BPF_SRC) -o $(BPF_OBJ)

user:
	$(CC) $(USER_SRC) -o $(USER_BIN) -lbpf

clean:
	rm -f $(BPF_OBJ) $(USER_BIN)
