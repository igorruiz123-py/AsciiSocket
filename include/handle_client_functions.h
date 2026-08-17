#include "client_session_id_t.h"

typedef enum
{
    HELP_OK,
    QUIT_OK,
    COMMAND_NOT_FOUND_OK

} command_state_t;

char* get_timestamp();

void send_prompt(int sockfd);

void run_introduce_asciisocket(int sockfd);

void run_quit_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_command_not_found_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

command_state_t parse_command(char *command);