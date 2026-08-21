#define PORT "5050"

#define BACKLOG 10

#define SERVER_LOG_PATH "logs/server_trail.log"

int create_server_socket(const char *port, FILE *server_log);