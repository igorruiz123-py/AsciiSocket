#include "headers.h"
#include "handle_client_functions.h"
#include "server_functions.h"
#include "asciiart.h"
#include "info_messages.h"
#include "error_messages.h"

command_state_t parse_command(char *command)
{
    char *tokens[10];
    int ntokens = 0;

    char *token = strtok(command, " ");

    while (token != NULL && ntokens < 10)
    {
        tokens[ntokens++] = token;
        token = strtok(NULL, " ");
    }

    if (ntokens == 1)
    {
        if (strcmp("help", tokens[0]) == 0)
        {
            return HELP_OK;
        }

        else if (strcmp("close", tokens[0]) == 0)
        {
            return QUIT_OK;
        }

        else if (strcmp("clear", tokens[0]) == 0)
        {
            return CLEAR_OK;
        }
        
        else
        {
            return COMMAND_NOT_FOUND_OK;
        }
    }

    else if (ntokens == 2)
    {
        if (strcmp("asciisocket", tokens[0]) == 0)
        {
            if (strcmp("bat", tokens[1]) == 0)
            {
                return BAT_OK;
            }

            else if (strcmp("bear", tokens[1]) == 0)
            {
                return BEAR_OK;
            }

            else if (strcmp("beaver", tokens[1]) == 0)
            {
                return BEAVER_OK;
            }

            else if (strcmp("bird", tokens[1]) == 0)
            {
                return BIRD_OK;
            }

            else if (strcmp("bison", tokens[1]) == 0)
            {
                return BISON_OK;
            }

            else if (strcmp("camel", tokens[1]) == 0)
            {
                return CAMEL_OK;
            }

            else if (strcmp("cat", tokens[1]) == 0)
            {
                return CAT_OK;
            }

            else if (strcmp("cow", tokens[1]) == 0)
            {
                return COW_OK;
            }

            else if (strcmp("dog", tokens[1]) == 0)
            {
                return DOG_OK;
            }

            else if (strcmp("dolphin", tokens[1]) == 0)
            {
                return DOLPHIN_OK;
            }

            else if (strcmp("elephant", tokens[1]) == 0)
            {
                return ELEPHANT_OK;
            }

            else if (strcmp("fish", tokens[1]) == 0)
            {
                return FISH_OK;
            }

            else if (strcmp("frog", tokens[1]) == 0)
            {
                return FROG_OK;
            }

            else if (strcmp("horse", tokens[1]) == 0)
            {
                return HORSE_OK;
            }

            else if (strcmp("monkey", tokens[1]) == 0)
            {
                return MONKEY_OK;
            }

            else if (strcmp("rabbit", tokens[1]) == 0)
            {
                return RABBIT_OK;
            }

            else if (strcmp("rhino", tokens[1]) == 0)
            {
                return RHINO_OK;
            }

            else if (strcmp("bridge", tokens[1]) == 0)
            {
                return BRIDGE_OK;
            }

            else if (strcmp("building", tokens[1]) == 0)
            {
                return BUILDING_OK;
            }

            else if (strcmp("castle", tokens[1]) == 0)
            {
                return CASTLE_OK;
            }

            else if (strcmp("church", tokens[1]) == 0)
            {
                return CHURCH_OK;
            }

            else if (strcmp("house", tokens[1]) == 0)
            {
                return HOUSE_OK;
            }

            else if (strcmp("temple", tokens[1]) == 0)
            {
                return TEMPLE_OK;
            }

            else if (strcmp("laptop", tokens[1]) == 0)
            {
                return LAPTOP_OK;
            }

            else if (strcmp("desktop", tokens[1]) == 0)
            {
                return DESKTOP_OK;
            }

            else if (strcmp("server", tokens[1]) == 0)
            {
                return SERVER_OK;
            }

            else if (strcmp("apple", tokens[1]) == 0)
            {
                return APPLE_OK;
            }

            else if (strcmp("beer", tokens[1]) == 0)
            {
                return BEER_OK;
            }

            else if (strcmp("coffee", tokens[1]) == 0)
            {
                return COFFEE_OK;
            }

            else if (strcmp("beach", tokens[1]) == 0)
            {
                return BEACH_OK;
            }

            else if (strcmp("desert", tokens[1]) == 0)
            {
                return DESERT_OK;
            }

            else if (strcmp("island", tokens[1]) == 0)
            {
                return ISLAND_OK;
            }

            else if (strcmp("mountain", tokens[1]) == 0)
            {
                return MOUNTAIN_OK;
            }

            else if (strcmp("rain", tokens[1]) == 0)
            {
                return RAIN_OK;
            }

            else if (strcmp("airplane", tokens[1]) == 0)
            {
                return AIRPLANE_OK;
            }

            else if (strcmp("bike", tokens[1]) == 0)
            {
                return BIKE_OK;
            }

            else if (strcmp("boat", tokens[1]) == 0)
            {
                return BOAT_OK;
            }

            else if (strcmp("car", tokens[1]) == 0)
            {
                return CAR_OK;
            }

            else
            {
                return COMMAND_NOT_FOUND_OK;
            }
        }

        else
        {
            return COMMAND_NOT_FOUND_OK;
        }
    }

    else
    {
        return COMMAND_NOT_FOUND_OK;
    }
}

char* get_timestamp() {
    static char buffer[30];
    time_t now;
    struct tm *local;

    time(&now);
    local = localtime(&now);

    strftime(buffer, sizeof(buffer), "%d/%m/%Y - %H:%M:%S", local);

    return buffer;
}

void send_prompt(int sockfd)
{
    char prompt[64];

    snprintf(prompt, sizeof(prompt), "AsciiSocket@user $ ");

    send(sockfd, prompt, strlen(prompt), 0);    
}

void run_introduce_asciisocket(int sockfd)
{
    send(sockfd, INTRODUCE_ASCII_SOCKET, strlen(INTRODUCE_ASCII_SOCKET), 0);
}

void run_quit_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' CLOSED SESSION SUCCESSFULLY\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(INFO_QUIT_MESSAGE));
    send(sockfd, INFO_QUIT_MESSAGE, strlen(INFO_QUIT_MESSAGE), 0);
}

void run_command_not_found_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [WARN] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' COMMAND NOT FOUND\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ERROR_COMMAND_NOT_FOUND));
    send(sockfd, ERROR_COMMAND_NOT_FOUND, strlen(ERROR_COMMAND_NOT_FOUND), 0);
}

void run_help_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' HELP MESSAGE SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(HELP_MESSAGE));
    send(sockfd, HELP_MESSAGE, strlen(HELP_MESSAGE), 0);
}

void run_asciiart_bat_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' BAT ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_BAT));
    send(sockfd, ASCII_BAT, strlen(ASCII_BAT), 0);
}

void run_asciiart_bear_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' BEAR ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_BEAR));
    send(sockfd, ASCII_BEAR, strlen(ASCII_BEAR), 0);
}

void run_asciiart_beaver_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' BEAVER ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_BEAVER));
    send(sockfd, ASCII_BEAVER, strlen(ASCII_BEAVER), 0);
}

void run_asciiart_bird_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' BIRD ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_BIRD));
    send(sockfd, ASCII_BIRD, strlen(ASCII_BIRD), 0);
}

void run_asciiart_bison_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' BISON ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_BISON));
    send(sockfd, ASCII_BISON, strlen(ASCII_BISON), 0);
}

void run_asciiart_camel_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' CAMEL ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_CAMEL));
    send(sockfd, ASCII_CAMEL, strlen(ASCII_CAMEL), 0);
}

void run_asciiart_cat_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' CAT ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_CAT));
    send(sockfd, ASCII_CAT, strlen(ASCII_CAT), 0);
}

void run_asciiart_cow_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' COW ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_COW));
    send(sockfd, ASCII_COW, strlen(ASCII_COW), 0);
}

void run_asciiart_deer_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' DEER ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_DEER));
    send(sockfd, ASCII_DEER, strlen(ASCII_DEER), 0);
}

void run_asciiart_dog_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' DOG ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_DOG));
    send(sockfd, ASCII_DOG, strlen(ASCII_DOG), 0);
}

void run_asciiart_dolphin_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' DOLPHIN ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_DOLPHIN));
    send(sockfd, ASCII_DOLPHIN, strlen(ASCII_DOLPHIN), 0);
}

void run_asciiart_elephant_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' ELEPHANT ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_ELEPHANT));
    send(sockfd, ASCII_ELEPHANT, strlen(ASCII_ELEPHANT), 0);
}

void run_asciiart_fish_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' FISH ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_FISH));
    send(sockfd, ASCII_FISH, strlen(ASCII_FISH), 0);
}

void run_asciiart_frog_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' FROG ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_FROG));
    send(sockfd, ASCII_FROG, strlen(ASCII_FROG), 0);
}

void run_asciiart_horse_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' HORSE ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_HORSE));
    send(sockfd, ASCII_HORSE, strlen(ASCII_HORSE), 0);
}

void run_asciiart_monkey_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' MONKEY ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_MONKEY));
    send(sockfd, ASCII_MONKEY, strlen(ASCII_MONKEY), 0);
}

void run_asciiart_rabbit_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' RABBIT ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_RABBIT));
    send(sockfd, ASCII_RABBIT, strlen(ASCII_RABBIT), 0);
}

void run_asciiart_rhino_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' RHINO ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_RHINO));
    send(sockfd, ASCII_RHINO, strlen(ASCII_RHINO), 0);
}

void run_asciiart_bridge_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' BRIDGE ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_BRIDGE));
    send(sockfd, ASCII_BRIDGE, strlen(ASCII_BRIDGE), 0);
}

void run_asciiart_building_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' BULDING ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_BUILDING));
    send(sockfd, ASCII_BUILDING, strlen(ASCII_BUILDING), 0);
}

void run_asciiart_castle_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' CASTLE ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_CASTLE));
    send(sockfd, ASCII_CASTLE, strlen(ASCII_CASTLE), 0);
}

void run_asciiart_church_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' CHURCH ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_CHURCH));
    send(sockfd, ASCII_CHURCH, strlen(ASCII_CHURCH), 0);
}

void run_asciiart_house_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' HOUSE ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_HOUSE));
    send(sockfd, ASCII_HOUSE, strlen(ASCII_HOUSE), 0);
}

void run_asciiart_temple_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' TEMPLE ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_TEMPLE));
    send(sockfd, ASCII_TEMPLE, strlen(ASCII_TEMPLE), 0);
}

void run_asciiart_laptop_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' LAPTOP ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_LAPTOP));
    send(sockfd, ASCII_LAPTOP, strlen(ASCII_LAPTOP), 0);
}

void run_asciiart_desktop_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' DESKTOP ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_DESKTOP));
    send(sockfd, ASCII_DESKTOP, strlen(ASCII_DESKTOP), 0);
}

void run_asciiart_server_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' SERVER ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_SERVER));
    send(sockfd, ASCII_SERVER, strlen(ASCII_SERVER), 0);
}

void run_asciiart_apple_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' APPLE ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_APPLE));
    send(sockfd, ASCII_APPLE, strlen(ASCII_APPLE), 0);
}

void run_asciiart_beer_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' BEER ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_BEER));
    send(sockfd, ASCII_BEER, strlen(ASCII_BEER), 0);
}

void run_asciiart_coffee_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' COFFEE ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_COFFEE));
    send(sockfd, ASCII_COFFEE, strlen(ASCII_COFFEE), 0);
}

void run_asciiart_beach_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' BEACH ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_BEACH));
    send(sockfd, ASCII_BEACH, strlen(ASCII_BEACH), 0);
}

void run_asciiart_desert_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' DESERT ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_DESERT));
    send(sockfd, ASCII_DESERT, strlen(ASCII_DESERT), 0);
}

void run_asciiart_island_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' ISLAND ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_ISLAND));
    send(sockfd, ASCII_DESERT, strlen(ASCII_ISLAND), 0);
}

void run_asciiart_mountain_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' MOUNTAIN ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_MOUNTAIN));
    send(sockfd, ASCII_MOUNTAIN, strlen(ASCII_MOUNTAIN), 0);
}

void run_asciiart_rain_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' RAIN ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_RAIN));
    send(sockfd, ASCII_RAIN, strlen(ASCII_RAIN), 0);
}

void run_asciiart_airplane_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' AIRPLANE ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_AIRPLANE));
    send(sockfd, ASCII_AIRPLANE, strlen(ASCII_AIRPLANE), 0);
}

void run_asciiart_bike_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' BIKE ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_BIKE));
    send(sockfd, ASCII_BIKE, strlen(ASCII_BIKE), 0);
}

void run_asciiart_boat_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' BOAT ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_BOAT));
    send(sockfd, ASCII_BOAT, strlen(ASCII_BOAT), 0);
}

void run_asciiart_car_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' CAR ASCIIART SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ASCII_CAR));
    send(sockfd, ASCII_CAR, strlen(ASCII_CAR), 0);
}

void run_clear_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    static char clear[] = "\033[2J\033[H";

    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' CLEAR COMMAND SENT\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(clear));

    send(sockfd, clear, strlen(clear), 0);
}