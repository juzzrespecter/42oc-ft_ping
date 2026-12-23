# ifndef _PING
#  define _PING
#  include <stdbool.h>
#  include <stdio.h>
#  include <stdlib.h>
#  include <unistd.h>
#  include <string.h>
#  include <sys/socket.h>
#  include <netinet/in.h>

#  include <netinet/ip_icmp.h>
#  include <arpa/inet.h>

# define FG_STOP 0
# define FG_FLG  1
# define FG_POS  2

# define MAX_HOST 1000

# define PRELOAD_IDX 1
# define TIMEOUT_IDX 3
# define LINGER_IDX  4
# define PATTERN_IDX 5
# define SIZE_IDX    7
# define TOS_IDX     8
# define COUNT_IDX   9
# define TTL_IDX     13
# define IP_TIMESTAMP_IDX 14

typedef struct s_flag {
    char * short_flag;
    char * long_flag;
    char * arg;
    char required_arg_type;
} t_flag;

typedef struct s_ping_cfg {
    uint32_t flags;
    size_t preload_value;
    size_t timeout_value;
    size_t linger_value;
    size_t ttl_value;
    size_t size_value;
    size_t tos_value;
    size_t  count_value;
    char * pattern;
    char * ip_timestamp;

    char * host[MAX_HOST];
} t_ping_cfg;

# define ECHO 8
# define ECHO_REPLY 0

typedef struct s_icmp_hdr {
    uint8_t     type;
    uint8_t     code;
    uint16_t    chksum;
    uint16_t    id;
    uint16_t    seq;
} t_icmp_hdr;


# endif // _PING