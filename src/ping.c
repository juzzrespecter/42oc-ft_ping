#include "ping.h"

static const char usage_msg[] = 
"Usage: ping [-vfn?V] [-l NUMBER] [-w NUMBER] [-W NUMBER]\n"
"            [-p PATTERN] [-s NUMBER] [-T NUMBER] [--help] [--version] [--usage]\n"
"            [--count=NUMBER] [--preload=NUMBER] [--flood] [--preload] [--tos=NUMBER]\n"
"            [--ignore-routing] [--size=NUMBER] [--verbose] [--ip-timestamp=FLAG]\n"
"            [--ttl=NUMBER]\n";

static const char help_msg[] = 
    "Usage: ping [OPTION...] HOST ...\n"
    "Send ICMP ECHO_REQUEST packets to network hosts.\n"
    "\n"
    "  -f, --flood                flood ping (root only)\n"
    "      --ip-timestamp=FLAG    IP timestamp of type FLAG, which is one of \"tsonly\" and \"tsaddr\"\n"
    "  -l, --preload=NUMBER       send NUMBER packets as fast as possible before falling into normal mode of behavior (root only)\n"
    "  -p, --pattern=PATTERN      fill ICMP packet with given pattern (hex)\n"
    "  -w, --timeout=N            stop after N seconds\n"
    "  -W, --linger=N             number of seconds to wait for response\n"
    "  -r, --ignore-routing       send directly to a host on an attached network\n"
    "      --ttl=N                specify N as time-to-live\n"
    "  -s, --size=NUMBER          send NUMBER data octets\n"
    "  -T, --tos=NUM              set type of service (TOS) to NUM\n"
    "  -c, --count=NUMBER         stop after sending NUMBER packets\n"
    "  -v, --verbose              verbose output\n"
    "  -n, --numeric              do not resolve host addresses\n"
    "  -?, --help                 give this help list\n"
    "      --usage                give a short usage message\n"
;

static int get_option_as_flag(char *arg, int mode) {
    if (mode == FG_STOP || !strncmp(arg, "--", 3)) {
        return FG_STOP;
    }
    if (arg[0] == '-' && arg[1]) {
        return FG_FLG;
    }
    return FG_POS;
}

static long validate_num_option(const char *arg) {
    char * ptr;
    long n = strtol(arg, &ptr, 10);

    if (*ptr || n < 0 || n > __INT_MAX__) {
        fprintf(stderr, "ping: bad argument: %s\n", arg);
        exit(EXIT_FAILURE);
    }
    return n;
}

static void validate_options(t_flag opts[16], t_ping_cfg * cfg) {
    size_t num;
    char * arg;
    if (cfg->flags & (1 << 2)) {
        arg = opts[PRELOAD_IDX].arg;
        num = validate_num_option(arg);
        if (num > 255) {
            fprintf(stderr, "ping: size value too big: %ld\n", num);
            exit(EXIT_FAILURE);
        }
        cfg->preload_value = num;
    }
    if (cfg->flags & (1 << 4)) {
        arg = opts[TIMEOUT_IDX].arg;
        num = validate_num_option(arg);
        cfg->timeout_value = num;
    }
    if (cfg->flags & (1 << 5)) {
        arg = opts[LINGER_IDX].arg;
        num = validate_num_option(arg);
        cfg->linger_value = num;
    }
    if (cfg->flags & (1 << 6)) {
        //cfg->pattern = opts[PATTERN_IDX].arg;
    }
    if (cfg->flags & (1 << 8)) {
        num = validate_num_option(opts[SIZE_IDX].arg);
        cfg->size_value = num;
    }
    if (cfg->flags & (1 << 9)) {
        num = validate_num_option(opts[TOS_IDX].arg);
        cfg->tos_value = num;
    }
    if (cfg->flags & (1 << 10)) {
        num = validate_num_option(opts[COUNT_IDX].arg);
        cfg->count_value = num;
    }
    if (cfg->flags & (1 << 12)) {

    }
    if (cfg->flags & (1 << 13)) {
        
    }
    if (cfg->flags & 1 << 14) {
        
    }
    if (cfg->flags & 1 << 15) {
        
    }
    if (cfg->flags & 1 << 16) {
        write(STDOUT_FILENO, usage_msg, sizeof(usage_msg));
        exit(EXIT_SUCCESS);
    }

//            {"-w", "--timeout", NULL, 'u'}, 4
//        {"-W", "--linger", NULL,  'u'},     5
//        {"-p", "--pattern", NULL, 'c'},     6

//        {"-s", "--size", NULL,    'u'}, 8
//        {"-T", "--tos", NULL,     'u'}, 9
//        {"-c", "--count", NULL,   'u'}, 10

//        {NULL, "--ttl", NULL,     'u'}, 14
//        {NULL, "--ip-timestamp", NULL, 'c'}, 15
}

void get_options(int argc, char ** argv, t_ping_cfg * cfg) {
    t_flag opts[16] = {
        {"-f", "--flood", NULL,    0}, 
        {"-l", "--preload", NULL, 'u'}, 
        {"-n", "--numeric", NULL,  0}, 
        {"-w", "--timeout", NULL, 'u'},
        {"-W", "--linger", NULL,  'u'},
        {"-p", "--pattern", NULL, 'c'},
        {"-r", "--ignore-routing", NULL, 0},
        {"-s", "--size", NULL,    'u'},
        {"-T", "--tos", NULL,     'u'},
        {"-c", "--count", NULL,   'u'},
        {"-v", "--verbose", NULL,  0},
        {"-?", "--help", NULL,     0},
        {"-V", "--version", NULL,  0},
        {NULL, "--ttl", NULL,     'u'},
        {NULL, "--ip-timestamp", NULL, 'c'},
        {NULL, "--usage", NULL, 0}
    };
    size_t c = 0;    
    int mode = FG_FLG;

    memset(cfg, 0, sizeof(t_ping_cfg));
    for (size_t i = 0; i < (size_t)argc; i++) {
        mode = get_option_as_flag(argv[i], mode);
        if (mode == FG_STOP || mode == FG_POS) {
            // filtrar aqui marcador de fin de flags --
            cfg->host[c++] = argv[i];
            continue;
        } 
        for (size_t j = 0; j < 16 && mode == FG_FLG; j++) {
            char * short_flag = opts[i].short_flag;
            char * long_flag = opts[i].long_flag;
            size_t lf_len = strlen(long_flag);
            printf("Long flag: (%ld), short flag: (%ld)\n", sizeof(long_flag), sizeof(short_flag));
            // si es short flag -> comprobar argumento, iteramos, etc
            // si es long flag -> comprobar si argumento, extraer si procede, etc

            if (short_flag && !strncmp(argv[i], short_flag, 3)) {
                cfg->flags = cfg->flags | (1 << i);
                if (opts[i].required_arg_type) {
                    opts[j].arg = argv[++i];
                }
                goto continue_loop ;
            } else if (!strncmp(argv[i], long_flag, lf_len) && \
                       (argv[i][lf_len] == '=' || !argv[i][lf_len])) {
                    cfg->flags = cfg->flags | (1 << i);
                    if (opts[i].required_arg_type) {
                        if (argv[i][lf_len] == '=') {
                            opts->arg = strchr(argv[i], '=');
                        }                        
                    }
                goto continue_loop ;
            }
            // iteramos, si encontramos
        }
        fprintf(stderr, "ping: unrecognized option: %s\n", argv[i]);
        exit(EXIT_FAILURE);
    continue_loop:
        continue;
    }
    validate_options(opts, cfg);

}

uint16_t checksum(uint16_t * icmp, int len) {
    uint16_t cksm = 0;

    for (int i = 0; i< len; i++) {
        cksm += icmp[i];
    }
    return (~(cksm & 0xffff));
}

int main(int argc, char **argv) {
    t_ping_cfg cnf;

    if (argc < 2) {
        write(STDERR_FILENO, help_msg, sizeof(help_msg));
        exit(EXIT_FAILURE);
    }
    get_options(argc, argv, &cnf);

    int fd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (fd < 0) {
        perror("ping");
        exit(1);
    }

    t_icmp_hdr icmp = {
        .type = ICMP_ECHO,
        .code = 0,
        .chksum = 0,
        .id = 0,
        .seq = 0
    };

    icmp.chksum = checksum((uint16_t*)&icmp, sizeof icmp / sizeof(uint16_t));
    
    for (int i = 0; cnf.host[i]; i++) {
        struct sockaddr_in sin = {
            .sin_port = 0,
            .sin_family = AF_INET,
        };
        int x = inet_pton(AF_INET, cnf.host[i], &sin.sin_addr);
        if (x < 0) {
            perror("inet_pton");
            continue ;
        }

        ssize_t n = sendto(
            fd, 
            (void *)&icmp, 
            sizeof icmp, 
            0,
            (struct sockaddr *)&sin,
            sizeof sin
        );
        if (n < 0) {
            perror ("sendto");
            continue;
        }

    }
}