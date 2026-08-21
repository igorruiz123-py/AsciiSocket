#include "client_session_id_t.h"

typedef enum
{
    HELP_OK,
    QUIT_OK,
    BAT_OK,
    BEAR_OK,
    BEAVER_OK,
    BIRD_OK,
    BISON_OK,
    CAMEL_OK,
    CAT_OK,
    COW_OK,
    DOG_OK,
    DOLPHIN_OK,
    ELEPHANT_OK,
    FISH_OK,
    FROG_OK,
    HORSE_OK,
    MONKEY_OK,
    RABBIT_OK,
    RHINO_OK,
    BRIDGE_OK,
    BUILDING_OK,
    CASTLE_OK,
    CHURCH_OK,
    HOUSE_OK,
    TEMPLE_OK,
    LAPTOP_OK,
    DESKTOP_OK,
    SERVER_OK,
    APPLE_OK,
    BEER_OK,
    COFFEE_OK,
    BEACH_OK,
    DESERT_OK,
    ISLAND_OK,
    MOUNTAIN_OK,
    RAIN_OK,
    AIRPLANE_OK,
    BIKE_OK,
    BOAT_OK,
    CAR_OK,
    CLEAR_OK,
    COMMAND_NOT_FOUND_OK

} command_state_t;

char* get_timestamp();

void send_prompt(int sockfd);

void run_introduce_asciisocket(int sockfd);

void run_quit_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_command_not_found_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_help_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_bat_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_bear_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_beaver_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_bird_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_bison_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_camel_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_cat_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_cow_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_dog_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_dolphin_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_elephant_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_fish_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_frog_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_horse_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_monkey_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_rabbit_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_rhino_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_bridge_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_building_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_castle_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_church_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_house_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_temple_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_laptop_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_desktop_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_server_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_apple_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_beer_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_coffee_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_beach_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_desert_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_island_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_mountain_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_rain_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_airplane_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_bike_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_boat_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_asciiart_car_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

void run_clear_command(int sockfd, FILE *server_log, client_session_id_t *client_session);

command_state_t parse_command(char *command);