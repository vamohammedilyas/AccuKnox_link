#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <net/if.h>
#include <bpf/libbpf.h>

int main(int argc, char **argv)
{
    struct bpf_object *obj;
    struct bpf_program *prog;
    int prog_fd, map_fd;
    __u32 key = 0;
    __u16 port = 4040;

    if (argc > 1)
        port = atoi(argv[1]);

    obj = bpf_object__open_file("src/xdp_drop_port.o", NULL);
    if (!obj) {
        perror("bpf_object__open_file");
        return 1;
    }

    if (bpf_object__load(obj)) {
        perror("bpf_object__load");
        return 1;
    }

    prog = bpf_object__find_program_by_name(obj, "xdp_drop_tcp_port");
    prog_fd = bpf_program__fd(prog);

    map_fd = bpf_object__find_map_fd_by_name(obj, "blocked_port");
    bpf_map_update_elem(map_fd, &key, &port, BPF_ANY);

    int ifindex = if_nametoindex("eth0"); // change if needed
    bpf_set_link_xdp_fd(ifindex, prog_fd, 0);

    printf("🚫 Dropping TCP packets on port %d\n", port);
    printf("Press CTRL+C to exit\n");

    while (1)
        sleep(1);
}
