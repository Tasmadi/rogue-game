#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <ncurses.h>
#include <math.h>
#include <time.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <unistd.h>
#define MAX_USERS 1000
#define TERM_COLS COLS - 40
#define TERM_LINES LINES
#define MAX_HEARTS 15

time_t itime;
time_t current_time;
int color_pair_for_dot;
int color_pair_of_h;
int difficulty;

typedef struct { 
    char username[50];
    char password[50];
    char email[100];
    int total_points;
    int total_gold;
    int games_completed;
    time_t signup_time;
    int current_floor; 
    char floors[4][200][200];
    int check[4][200][200]; 
    int gun_dropped[4][200][200];
    int flog[4];
    int H_color;
    int dif;
    int number_of_maces;
    int mace_x[4];
    int mace_y[4];
    int number_of_daggers;
    int dagger_x[4];
    int dagger_y[4];
    int number_of_magic_wands;
    int wand_x[4];
    int wand_y[4];
    int number_of_normal_arrows;
    int arrow_x[4];
    int arrow_y[4];
    int number_of_swords;
    int sword_x[4];
    int sword_y[4];
    int number_of_health_spells;
    int hspell_x[4];
    int hspell_y[4];
    int number_of_speed_spells;
    int sspell_x[4];
    int sspell_y[4];
    int number_of_damage_spells;
    int dspell_x[4];
    int dspell_y[4];
    int number_of_normal_golds;
    int ngold_x[4];
    int ngold_y[4];
    int number_of_black_golds;
    int bgold_x[4];
    int bgold_y[4];
    int number_of_special_golds;
    int sgold_x[4];
    int sgold_y[4];
    int number_of_normal_foods;
    int nfood_x[4];
    int nfood_y[4];
    int number_of_excellent_foods;
    int efood_x[4];
    int efood_y[4];
    int number_of_magical_foods;
    int mfood_x[4];
    int mfood_y[4];
    int number_of_spoiled_foods;
    int sfood_x[4];
    int sfood_y[4];
    int regular_room_number[4][3];
    int enchant_room_number[4][2];
    int night_mare_room_number[4];
    int hearts;
    int weariness;
    int enemies_hits[4][6];
    int enemies[4][6];
    int current_spell;
    int current_gun;
    int won_or_lost_last_game;
    int hunger;
} User;

typedef struct {
    int x;
    int y;
} Pos;

typedef struct {
    Pos center;
    int len1;
    int len2;
} Room;

int compare(const void *a, const void *b);
int at_least_7(char *username);
int at_most_20(char *username);
int num_upc_lowc(char *password);
int correct_email(char *email);
User current_user;
void save_users(User *user);
int check_users(char *username, char *password);
void forgot_your_password();
void enter_as_guest();
char *random_password();
int is_username_taken(char *username);
void sign_in_page();
void sign_up_page();
void sign_in_and_sign_up();
void score_board(User *users, int user_count);
void music();
void profile(User *current_user);
void setting();
void change_color();
void pre_game_menu();
void draw_path(int x_1, int y_1, int x_2, int y_2, int count);
void random_point_on_edge_i(Room room, int *random_x_on_edge, int *random_y_on_edge, int count);
void random_point_on_edge_f(Room room, int *random_x_on_edge, int *random_y_on_edge, int count);
void draw_regular_room(Room room);
void draw_enchant_room(Room room);
void draw_night_mare_room(Room room);
int random_generator_len();
void create_room(Room *rooms, int count, int index);
void move_character(int *x, int *y, int ch);
void new_game();
void select_dificulty();
void resume_game();
void save_map(int num);
void new_floor();
void user_information();
void show_guns();
void change_gun();
void do_not_have_gun_warning(int gun_number);
void same_gun_warning(int gun_number);
void show_change_gun(int gun_number);
void using_gun(int *x, int *y);
void destroy_enemy(int *x, int *y);
void hit_enemy_message(char *enemy);
void show_foods();
void show_spells();
void show_golds();
void go_to_floor();
void back_to_floor();
void floor_1_warning();
void floor_4_warning();
void mace_warning();
void can_not_change_gun_on_gang_room();
void gang_room_press_m();
void show_room(int *x, int *y, int floor);
void render_hidden_map();
void press_m();
void press_m_baa();
void show_hearts();
void show_hunger();
void show_eat_nfood();
void show_eat_efood();
void show_eat_mfood();
void show_eat_sfood();
void gang_room();
void game_over();
void you_won();
void hitted_by_enemy();
void play_music(char *track_name);
int find_D(int *x, int *y, int *x_D, int *y_D);
int find_F(int *x, int *y, int *x_F, int *y_F);
int find_G(int *x, int *y, int *x_G, int *y_G);
int find_S(int *x, int *y, int *x_S, int *y_S);
int find_U(int *x, int *y, int *x_U, int *y_U);
void move_D(int *x, int *y, int *x_D, int *y_D);
void move_F(int *x, int *y, int *x_F, int *y_F);
void move_G(int *x, int *y, int *x_G, int *y_G);
void move_S(int *x, int *y, int *x_S, int *y_S);
void move_U(int *x, int *y, int *x_U, int *y_U);

int main() {

    setlocale(LC_ALL, "");
    initscr();
    sign_in_and_sign_up();
    getch();
    endwin();
    return 0;

}

int compare(const void *a, const void *b) {
    User *userA = (User *)a;
    User *userB = (User *)b;
    return userB->total_points - userA->total_points;
}

int at_least_7(char *username) {

    int length = strlen(username);
    if (length > 7) {
        return 1;
    }
    else {
        return 0;
    }

}

int at_most_20(char *username) {

    int length = strlen(username);
    if (length < 20) {
        return 1;
    }
    else {
        return 0;
    }

}

int num_upc_lowc(char *password) {

    int length = strlen(password);
    int halle = 0;
    for (int i = 0; i < length; i++) {
        if (password[i] >= '0' && password[i] <= '9') {
            halle++;
        }
        else if (password[i] >= 'A' && password[i] <= 'Z') {
            halle++;
        }
        else if (password[i] >= 'a' && password[i] <= 'z') {
            halle++;
        }
    }
    if (halle >= 3) {
        return 1;
    }
    else {
        return 0;
    }

}

int correct_email(char *email) {

    int length = strlen(email);
    int halle = 0;
    int test;
    int test1 = 0;
    int test2 = 0;
    int test3 = 0;
    int ii;
    int iii;
    for (int i = length - 1; i >= 0; i--) {
        if (email[i] == '.') {
            ii = i;
            for (int j = i + 1; j < length; j++) {
                if (email[j] >= 'a' && email[j] <= 'z') {
                    test1++;
                }
            }
            test = 1;
        }
        if (test == 1) {
            if (test1 == length - i - 1) {
                halle++;
            }
            test = 0;
            break;
        }
    }
    for (int i = ii - 1; i >= 0; i--) {
        if (email[i] == '@') {
            iii = i;
            for (int j = i + 1; j < ii; j++) {
                if (email[j] >= 'a' && email[j] <= 'z') {
                    test2++;
                }
            }
            test = 1;
        }
        if (test == 1) {
            if (test2 == ii - i - 1) {
                halle++;
            }
            test = 0;
            break;
        }
    }
    for (int i = iii - 1; i >= 0; i--) {
        if (email[i] != '@') {
            test3++;
        }
    }
    if (test3 == iii) {
        halle++;
    }
    if (halle == 3) {
        return 1;
    }
    else {
        return 0;
    }

}

void save_users(User *user) {

    FILE *file = fopen("userdata.dat", "ab");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    size_t result = fwrite(user, sizeof(User), 1, file);
    if (result != 1) {
        perror("Error writing to file");
    }

    fclose(file);

}

int check_users(char *username, char *password) {

    FILE *file = fopen("userdata.dat", "rb"); 
    User *user = (User *)malloc(sizeof(User));
    while (fread(user, sizeof(User), 1, file) == 1) { 
        if (strcmp(username, user->username) == 0 && strcmp(password, user->password) == 0) {
            current_user = *user;
            fclose(file);
            return 1;
        }
    }
    
    fclose(file);
    return 0; 

}

void forgot_your_password() {

    clear();
    FILE *file = fopen("userdata.dat", "rb");
    User user;
    keypad(stdscr, TRUE);
    cbreak();
    curs_set(FALSE);

    char username[50];
    char email[100];

    const char *forgotclicks[] = {
        "Enter your username:",
        "Enter your e-mail:",
        "Show password:",
        "Back"
    };

    int choice = 0;
    int check = 0;

    while (1) {
        for (int i = 0; i < 4; i++) {
            if (i == choice) {
                attron(A_REVERSE);
            }
            mvprintw(LINES / 2 - 4 + (2 * i), COLS / 2 - 27, "%s", forgotclicks[i]);
            if (i == choice) {
                attroff(A_REVERSE);
            }
        }
        refresh();

        int ch = getch();
        if (ch == KEY_UP) {
            if (choice == 0) {
                choice = 3;
            } else {
                choice--;
            }
        } else if (ch == KEY_DOWN) {
            if (choice == 3) {
                choice = 0;
            } else {
                choice++;
            }
        } else if (ch == '\n') {
            switch (choice) {
                case 0:
                    echo();
                    move(LINES / 2 - 4, COLS / 2 - 6);
                    getnstr(username, 50);
                    noecho();
                    break;
                case 1:
                    echo();
                    move(LINES / 2 - 2, COLS / 2 - 8);
                    getnstr(email, 100);
                    noecho();
                    break;
                case 2:
                    rewind(file);
                    check = 0;
                    while (fread(&user, sizeof(User), 1, file) == 1) {
                        if (strcmp(username, user.username) == 0 && strcmp(email, user.email) == 0) {
                            check = 1;
                            mvprintw(LINES / 2, COLS / 2 - 12, "Your password is %s", user.password);
                            break;
                        }
                    }
                    if (check == 0) {
                        mvprintw(LINES - 2, COLS / 2 - 18, "You don't have an account, sign up first!");
                        mvprintw(LINES - 1, COLS / 2 - 10, "Press ESC to sign up.");
                        int ch = getch();
                        if (ch == 27) {
                            fclose(file);
                            sign_up_page();
                            return;
                        }
                    }
                    fclose(file);
                    break;
                case 3:
                    sign_in_page();
                    break;
            }
        }
    }

}

void enter_as_guest() {
    clear();
    mvprintw(LINES / 2, COLS / 2, "enter as guest page");
}

char *random_password() { 

    char *password;
    char *chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    int len = strlen(chars);
    for(int i = 0; i < 14; i++){
        char temp = chars[rand() % len];
        password[i] = temp;
        //strncpy(password[i], temp, 1);
    }
    return password;

}

int is_username_taken(char *username) {

    FILE *file = fopen("userdata.dat", "rb"); 
    User user;
    while (fread(&user, sizeof(User), 1, file) == 1) {
        if (strcmp(username, user.username) == 0) {
            fclose(file);
            return 1; 
        }
    }

    fclose(file);
    return 0; 
}

void sign_in_page() {

    clear();
    keypad(stdscr, TRUE);
    cbreak();
    curs_set(FALSE);

    char username[50];
    char password[50];

    const char *signinclicks[] = {
        "Username:",
        "Password:",
        "Back",
        "Enter", 
        "Forgot your password?", 
        "Enter as guest"
        };

    int choice = 0;

    while (1) {
        for (int i = 0; i < 6; i++) {
            if (i == choice) {
                attron(A_REVERSE);
            }
            mvprintw(LINES / 2 - 8 + (2 * i), COLS / 2 - 27, "%s", signinclicks[i]);
            if (i == choice) {
                attroff(A_REVERSE);
            }
        }
        refresh();

        int ch = getch();
        if (ch == KEY_UP) {
            if (choice == 0) {
                choice = 5;
            }
            else {
                choice--;
            }
        } 
        else if (ch == KEY_DOWN) {
            if (choice == 5) {
                choice = 0;
            }
            else {
                choice++;
            }
        } 
        else if (ch == '\n') {
            switch (choice) {
                case 0:
                    echo();
                    move(LINES / 2 - 8, COLS / 2 - 17);
                    getnstr(username, 50);
                    noecho();
                    break;
                case 1:
                    noecho();
                    move(LINES / 2 - 6, COLS / 2 - 17);
                    getnstr(password, 50);
                    noecho();
                    break;
                case 2:
                    sign_in_and_sign_up();
                    break;
                case 3:
                    if (check_users(username, password)) {
                        pre_game_menu();
                    }
                    else {
                        mvprintw(LINES - 1, COLS / 2 - 14, "Invalid username or password!");
                        refresh();
                        getch();
                        sign_in_page();
                    }
                    break;
                case 4:
                    forgot_your_password();
                    break;
                case 5:
                    enter_as_guest();
                    break;
            }
        }
    }

}

void sign_up_page() {

    clear();
    keypad(stdscr, TRUE);
    cbreak();
    noecho();
    curs_set(FALSE);

    char username[50];
    char password[50];
    char email[100];
    User new_user;

    const char *signupclicks[] = {
        "Please enter your username:",
        "Your e-mail:",
        "Your password:",
        "Random password",
        "Done",
        "Back"
    };

    int choice = 0;

    while (1) {
        for (int i = 0; i < 6; i++) {
            if (i == choice) {
                attron(A_REVERSE);
            }
            mvprintw(LINES / 2 - 8 + (2 * i), COLS / 2 - 27, "%s", signupclicks[i]);
            if (i == choice) {
                attroff(A_REVERSE);
            }
        }
        refresh();

        int ch = getch();
        if (ch == KEY_UP) {
            if (choice == 0) {
                choice = 5;
            }
            else {
                choice--;
            }
        } 
        else if (ch == KEY_DOWN) {
            if (choice == 5) {
                choice = 0;
            }
            else {
                choice++;
            }
        } 
        else if (ch == '\n') {
            switch (choice) {
                case 0:
                    echo();
                    move(LINES / 2 - 8, COLS / 2 + 1);
                    getnstr(username, 50);
                    noecho();
                    break;
                case 1:
                    echo();
                    move(LINES / 2 - 6, COLS / 2 - 14);
                    getnstr(email, 100);
                    noecho();
                    break;
                case 2:
                    noecho();
                    move(LINES / 2 - 4, COLS / 2 - 12);
                    getnstr(password, 50);
                    noecho();
                    break;
                case 3:
                    strcpy(new_user.password, random_password());
                    mvprintw(LINES / 2 - 4, COLS / 2 - 12, "%s", new_user.password);
                    strcpy(password, new_user.password);
                    break;
                case 4:
                    if (!is_username_taken(username) && at_least_7(password) && at_most_20(password)
                    && num_upc_lowc(password) && correct_email(email)) {
                        strcpy(new_user.username, username);
                        strcpy(new_user.password, password);
                        strcpy(new_user.email, email);

                        new_user.total_points = 0;
                        new_user.total_gold = 0;
                        new_user.games_completed = 0;
                        new_user.current_floor = 0;
                        new_user.number_of_maces = 1;
                        new_user.number_of_daggers = 0;
                        new_user.number_of_magic_wands = 0;
                        new_user.number_of_normal_arrows = 0;
                        new_user.number_of_swords = 0;
                        new_user.number_of_health_spells = 0;
                        new_user.number_of_speed_spells = 0;
                        new_user.number_of_damage_spells = 0;
                        new_user.number_of_normal_golds = 0;
                        new_user.number_of_black_golds = 0;
                        new_user.number_of_special_golds = 0;
                        new_user.number_of_normal_foods = 0;
                        new_user.number_of_excellent_foods = 0;
                        new_user.number_of_magical_foods = 0;
                        new_user.number_of_spoiled_foods = 0;
                        new_user.H_color = 3;
                        new_user.dif = 1;
                        new_user.signup_time = time(NULL);
                        difficulty = 1;
                        color_pair_of_h = 3;
                        new_user.weariness = 0;
                        new_user.current_spell = 0;
                        new_user.current_gun = 1;
                        new_user.hunger = 100;

                        for (int f = 0; f < 4; f++) {
                            for (int i = 0; i < 6; i++) {
                                new_user.enemies_hits[f][i] = 0;
                            }
                        }

                        for (int f = 0; f < 4; f++) {
                            new_user.flog[f] = 0;
                            for (int y = 0; y < TERM_LINES; y++) {
                                for (int x = 0; x < TERM_COLS; x++) {
                                    new_user.floors[f][y][x] = ' ';
                                    new_user.check[f][y][x] = 0; 
                                    new_user.gun_dropped[f][y][x] = 0;
                                }
                            }
                        }

                        for (int f = 0; f < 4; f++) {
                            new_user.regular_room_number[f][0] = -1;
                            new_user.regular_room_number[f][1] = -1;
                            new_user.regular_room_number[f][2] = -1;
                            new_user.regular_room_number[f][3] = -1;
                            new_user.enchant_room_number[f][0] = -1;
                            new_user.enchant_room_number[f][1] = -1;
                            new_user.night_mare_room_number[f] = -1;
                        }

                        save_users(&new_user);  
                        sign_in_and_sign_up();
                    }
                    else if (is_username_taken(username)) {
                        mvprintw(LINES - 1, COLS / 2 - 15, "The username is already taken!");
                        refresh();
                        getch();
                        sign_up_page();
                    }
                    else if (!correct_email(email)) {
                        mvprintw(LINES - 1, COLS / 2 - 9, "Not a correct form!");
                        refresh();
                        getch();
                        sign_up_page();
                    }
                    else if (!at_least_7(password)) {
                        mvprintw(LINES - 1, COLS / 2 - 22, "The password must have at least 7 characters.");
                        refresh();
                        getch();
                        sign_up_page();
                    }
                    else if (!at_most_20(password)) {
                        mvprintw(LINES - 1, COLS / 2 - 21, "The password must have at most 20 characters.");
                        refresh();
                        getch();
                        sign_up_page();
                    }
                    else if (!num_upc_lowc(password)) {
                        mvprintw(LINES - 1, COLS / 2 - 39, "The password must have at least a number, an upper case character, and a lower case character.");
                        refresh();
                        getch();
                        sign_up_page();
                    }
                    break;
                case 5:
                    sign_in_and_sign_up();
                    break;
            }
        }
    }

}

void sign_in_and_sign_up() {

    clear();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
    mvprintw(LINES / 8, COLS / 2 - 12, "Welcome to rogue game :)");
    mvprintw(LINES / 4, COLS / 2 - 24, "If you have account sign in if not please sign up");
    refresh();
    const char *signinandsignup[] = {"Sign in", "Sign up"};
    int choice = 0;
    while (1) {
        for (int i = 0; i < 2; i++) {
            if (i == choice) {
                attron(A_REVERSE);
            }
            mvprintw(LINES / 2, COLS / 2 - 18 + (30 * i), "%s", signinandsignup[i]);
            if (i == choice) {
                attroff(A_REVERSE);
            }
        }

        int ch = getch();
        if (ch == KEY_RIGHT) {
            choice = 1;
        } 
        else if (ch == KEY_LEFT) {
            choice = 0;
        } else if (ch == 10) {
            break;
        }
    }

    switch (choice) {
    case 0:
        sign_in_page();
        break;
    case 1:
        sign_up_page();
        break;
    }
    clear();

}

void score_board(User *users, int user_count) {

    int page = 0;
    int ch;

    while (1) {
        clear();
        start_color();

        init_color(COLOR_YELLOW, 1000, 843, 0);
        init_color(COLOR_WHITE, 843, 843, 843); 
        init_color(COLOR_RED, 800, 498, 196);  
        init_color(COLOR_CYAN, 1000, 1000, 1000);

        init_pair(1, COLOR_BLACK, COLOR_CYAN); 
        init_pair(2, COLOR_BLACK, COLOR_YELLOW);
        init_pair(3, COLOR_BLACK, COLOR_WHITE); 
        init_pair(4, COLOR_BLACK, COLOR_RED);    
        init_pair(5, COLOR_BLACK, COLOR_WHITE); 
        init_pair(6, COLOR_WHITE, COLOR_BLACK); 

        int table_width = 100;  
        int start_col = (COLS - table_width) / 2;
        int start_row = (LINES - (user_count + 2)) / 2;

        attron(COLOR_PAIR(1));  
        attron(A_BOLD);         
        mvprintw(start_row, start_col, "%-5s %-20s %-10s %-10s %-10s %-20s", 
                 "R", "Username", "Points", "Gold", "Games", "Signup Time");
        attroff(COLOR_PAIR(1));
        attroff(A_BOLD);

        int check = 0;
        int last_row_for_top10 = 0;

        int start_index = page * 10;
        int end_index = start_index + 10;
        if (end_index > user_count) {
            end_index = user_count;
        }

        for (int i = start_index; i < end_index; i++) {
            int color_pair_index = 1;

            if (strcmp(current_user.username, users[i].username) == 0) {
                check = 1;
            }

            if (i == 0) {
                color_pair_index = 2;
            } 
            else if (i == 1) {
                color_pair_index = 3;
            } 
            else if (i == 2) {
                color_pair_index = 4;
            } 
            else {
                color_pair_index = 1;
            }

            if (strcmp(current_user.username, users[i].username) == 0) {
                attron(A_BOLD);
            }

            attron(COLOR_PAIR(color_pair_index)); 

            char signup_time_str[26];
            ctime_r(&users[i].signup_time, signup_time_str);  
            signup_time_str[strlen(signup_time_str) - 1] = '\0';  

            char rank_str[15];
            if (i == 0) {
                snprintf(rank_str, sizeof(rank_str), "🥇 %d ", i + 1);  
            } 
            else if (i == 1) {
                snprintf(rank_str, sizeof(rank_str), "🥈 %d ", i + 1);  
            } 
            else if (i == 2) {
                snprintf(rank_str, sizeof(rank_str), "🥉 %d ", i + 1);  
            } 
            else {
                snprintf(rank_str, sizeof(rank_str), "   %d", i + 1);
            }

            if (i == 0) {
                mvprintw(start_row + (i - start_index) + 2, start_col - 8, "GOAT");
            }

            mvprintw(start_row + (i - start_index) + 2, start_col, "%-5s %-20s %-10d %-10d %-10d %-20s", 
                     rank_str, users[i].username, users[i].total_points, 
                     users[i].total_gold, users[i].games_completed, 
                     signup_time_str);

            attroff(COLOR_PAIR(color_pair_index));

            if (strcmp(current_user.username, users[i].username) == 0) {
                attroff(A_BOLD);
            }

            last_row_for_top10 = start_row + (i - start_index) + 2;
        }

        if (!check && user_count <= 10) {
            int current_user_rank = -1;
            for (int i = 0; i < user_count; i++) {
                if (strcmp(current_user.username, users[i].username) == 0) {
                    current_user_rank = i + 1;
                    break;
                }
            }

            if (current_user_rank > 10) {
                int current_user_row = last_row_for_top10 + 2;
                attron(COLOR_PAIR(5));

                char current_user_signup_time_str[26];
                ctime_r(&current_user.signup_time, current_user_signup_time_str);
                current_user_signup_time_str[strlen(current_user_signup_time_str) - 1] = '\0';

                mvprintw(current_user_row, start_col, "%-5d %-20s %-10d %-10d %-10d %-20s", 
                         current_user_rank, current_user.username, current_user.total_points,
                         current_user.total_gold, current_user.games_completed, 
                         current_user_signup_time_str);

                attroff(COLOR_PAIR(5));  
            }
        }

        mvprintw(LINES - 2, COLS / 2 - 10, "Page %d", page + 1);
        mvprintw(LINES - 1, COLS / 2 - 20, "Press ESC to return, LEFT/RIGHT to switch pages");

        refresh();
        ch = getch();

        if (ch == 27) { 
            pre_game_menu();
            break;
        } 
        else if (ch == KEY_RIGHT && page < 1 && user_count > 10) {
            page++;
        } 
        else if (ch == KEY_LEFT && page > 0) {
            page--;
        }
    }

}

void music() {

    clear();
    mvprintw(LINES / 8 - 2, COLS / 2 - 3, "Music");
    const char *music_name[] = {"Song 1", "Song 2", "Song 3", "Back"};
    int choice = 0;
    while (1) {
        for (int i = 0; i < 4; i++) {
            if (i == choice) {
                attron(A_REVERSE);
            }
            mvprintw(LINES / 8 + (LINES / 12 * i), COLS / 2 - 4, "%s", music_name[i]);
            if (i == choice) {
                attroff(A_REVERSE);
            }
        }

        int ch = getch();
        if (ch == KEY_DOWN) {
            if (choice == 3) {
                choice = 0;
            }
            else {
                choice++;
            }
        }
        else if (ch == KEY_UP) {
            if (choice == 0) {
                choice = 3;
            }
            else {
                choice--;
            }
        } 
        else if (ch == 10) {
            break;
        }
        clear();
    }

    switch (choice) {
    case 0:
        play_music("song1.mp3");
        setting();
        break;
    case 1:
        play_music("song2.mp3");
        setting();
        break;
    case 2:
        play_music("song3.mp3");
        setting();
        break;
    case 3:
        setting();
        break;
    }

}

void select_dificulty() {

    clear();
    const char *select_dificulty[] = {"Easy", "Medium", "Hard", "Back"};
    int choice = 0;
    while (1) {
        for (int i = 0; i < 4; i++) {
            if (i == choice) {
                attron(A_REVERSE);
            }
            mvprintw(LINES / 8 + (LINES / 12 * i), COLS / 2 - 8, "%s", select_dificulty[i]);
            if (i == choice) {
                attroff(A_REVERSE);
            }
        }

        int ch = getch();
        if (ch == KEY_DOWN) {
            if (choice == 3) {
                choice = 0;
            }
            else {
                choice++;
            }
        }
        else if (ch == KEY_UP) {
            if (choice == 0) {
                choice = 3;
            }
            else {
                choice--;
            }
        } 
        else if (ch == 10) {
            break;
        }
        clear();
    }

    switch (choice) {
    case 0:
        difficulty = 1;
        current_user.dif = 1;
        setting();
        break;
    case 1:
        difficulty = 2;
        current_user.dif = 2;
        setting();
        break;
    case 2:
        difficulty = 3;
        current_user.dif = 3;
        setting();
        break;
    case 3:
        setting();
        break;
    }

}

void play_music(char *track_name) {

    SDL_Init(SDL_INIT_AUDIO);
    Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048);
    Mix_Music *music = Mix_LoadMUS(track_name);
    Mix_PlayMusic(music, -1);

}

void setting() {

    clear();
    const char *setting[] = {"Select dificulty", "Change color", "Music", "Back"};
    int choice = 0;
    while (1) {
        for (int i = 0; i < 4; i++) {
            if (i == choice) {
                attron(A_REVERSE);
            }
            mvprintw(LINES / 8 + (LINES / 12 * i), COLS / 2 - 8, "%s", setting[i]);
            if (i == choice) {
                attroff(A_REVERSE);
            }
        }

        int ch = getch();
        if (ch == KEY_DOWN) {
            if (choice == 3) {
                choice = 0;
            }
            else {
                choice++;
            }
        }
        else if (ch == KEY_UP) {
            if (choice == 0) {
                choice = 3;
            }
            else {
                choice--;
            }
        } 
        else if (ch == 10) {
            break;
        }
        clear();

    }

    switch (choice) {
    case 0:
        select_dificulty();
        break;
    case 1:
        change_color();
        break;
    case 2:
        music();
        break;
    case 3:
        pre_game_menu();
        break;
    }

}

void profile(User *current_user) {

    clear();
    keypad(stdscr, TRUE);
    cbreak();
    noecho();
    curs_set(FALSE);

    const char *profile_menu[] = {
        "Username: ",
        "Email: ",
        "Total Points: ",
        "Games Played: ",
        "Hours Played: ",
    };
    mvprintw(LINES / 4, COLS / 2 - 10, "%s%s", profile_menu[0], current_user->username);
    mvprintw(LINES / 4 + 1, COLS / 2 - 10, "%s%s", profile_menu[1], current_user->email);
    mvprintw(LINES / 4 + 2, COLS / 2 - 10, "%s%d", profile_menu[2], current_user->total_points);
    mvprintw(LINES / 4 + 3, COLS / 2 - 10, "%s%d", profile_menu[3], current_user->games_completed);
    mvprintw(LINES - 1, COLS / 2 - 10, "Press ESC to return.");
    int ch = getch();
    if (ch == 27) {
        pre_game_menu();
    }

}

void change_color() {
    
    clear();

    start_color();

    init_pair(1, COLOR_GREEN, COLOR_BLACK);  
    init_pair(2, COLOR_YELLOW, COLOR_BLACK); 
    init_pair(3, COLOR_CYAN, COLOR_BLACK);
    init_pair(4, COLOR_BLUE, COLOR_BLACK);  
    init_pair(5, COLOR_MAGENTA, COLOR_BLACK);   
    init_pair(6, COLOR_WHITE, COLOR_BLACK);

    keypad(stdscr, TRUE);
    cbreak();
    noecho();
    curs_set(FALSE);

    const char *colorsofh[] = {
        "Green",
        "Yellow",
        "Light blue",
        "Dark blue",
        "Purple",
        "Back"
    };

    int choice = 0;

    while (1) {
        for (int i = 0; i < 6; i++) {
            switch (i) {
                case 0: 
                    attron(COLOR_PAIR(1));  
                    break;
                case 1: 
                    attron(COLOR_PAIR(2));  
                    break;
                case 2: 
                    attron(COLOR_PAIR(3));  
                    break;
                case 3:
                    attron(COLOR_PAIR(4));  
                    break;
                case 4:
                    attron(COLOR_PAIR(5));  
                    break;
                case 5: 
                    attron(COLOR_PAIR(6));  
                    break;
            }

            if (i == choice) {
                attron(A_REVERSE);  
            }

            mvprintw(LINES / 2 - 8 + (2 * i), COLS / 2 - 3, "%s", colorsofh[i]);

            if (i == choice) {
                attroff(A_REVERSE);  
            }

            attroff(COLOR_PAIR(1));
            attroff(COLOR_PAIR(2));
            attroff(COLOR_PAIR(3));
            attroff(COLOR_PAIR(4));
            attroff(COLOR_PAIR(5));
            attroff(COLOR_PAIR(6));
        }

        refresh();

        int ch = getch();
        if (ch == KEY_UP) {
            if (choice == 0) {
                choice = 5;
            }
            else {
                choice--;
            }
        } 
        else if (ch == KEY_DOWN) {
            if (choice == 5) {
                choice = 0;
            }
            else {
                choice++;
            }
        } 
        else if (ch == '\n') {
            switch (choice) {
                case 0:
                    current_user.H_color = 5;
                    color_pair_of_h = 5;
                    setting();
                    break;
                case 1:
                    current_user.H_color = 3;
                    color_pair_of_h = 3;
                    setting();
                    break;
                case 2:
                    current_user.H_color = 8;
                    color_pair_of_h = 8;
                    setting();
                    break;
                case 3:
                    current_user.H_color = 6;
                    color_pair_of_h = 6;
                    setting();
                    break;
                case 4:
                    current_user.H_color = 7;
                    color_pair_of_h = 7;
                    setting();
                    break;
                case 5:
                    setting();
                    break;
            }
        }
    }

}

void pre_game_menu() {

    clear();
    keypad(stdscr, TRUE);
    cbreak();
    curs_set(FALSE);
    char signinandsignup[6][15] = {
        "New game",
        "Resume",
        "Score board",
        "Setting",
        "Profile",
        "Back"
    };
    int choice = 0;
    while (1) {
        for (int i = 0; i < 6; i++) {
            if (i == choice) {
                attron(A_REVERSE);
            }
            mvprintw(LINES / 8 + (LINES / 12 * i), COLS / 2 - 4, "%s", signinandsignup[i]);
            if (i == choice) {
                attroff(A_REVERSE);
            }
        }

        int ch = getch();
        if (ch == KEY_DOWN) {
            if (choice == 5) {
                choice = 0;
            }
            else {
                choice++;
            }
        } 
        else if (ch == KEY_UP) {
            if (choice == 0) {
                choice = 5;
            }
            else {
                choice--;
            }
        } 
        else if (ch == 10) {
            break;
        }
        clear();
    }

    switch (choice) {
    case 0:
        new_game();
        break;
    case 1:
        if (current_user.won_or_lost_last_game == 0) {
            resume_game();
        }
        else if (current_user.won_or_lost_last_game == 1) {
            mvprintw(LINES - 1, COLS / 2 - 14, "You won/lost your last game.");
            getch();
            pre_game_menu();
        }
        break;
    case 2:
        clear();
        User *users = (User *)malloc(1000 * sizeof(User));
        if (users == NULL) {
            perror("Memory allocation failed");
            return;
        }
        int user_count = 0;

        FILE *file = fopen("userdata.dat", "rb");
        if (file != NULL) {
            while (fread(&users[user_count], sizeof(User), 1, file) == 1) {
                user_count++;
            }
            fclose(file);
        }

        qsort(users, user_count, sizeof(User), compare); 
        score_board(users, user_count);

        free(users);
        break;
    case 3:
        setting();
        break;
    case 4:
        profile(&current_user);
        break;
    case 5:
        sign_in_page();
        break;
    }
}

void draw_path(int x_1, int y_1, int x_2, int y_2, int count) {

    attron(COLOR_PAIR(2));
    if (count == 0) {
        mvaddch(y_1, x_1 - 1, '+');
        mvaddch(y_2, x_2, '+');
        x_1--;
        int x_cm = rand() % ((x_2 - 2) - (x_1 + 2)) + (x_1 + 2);
        int x = x_1 + 1;
        int y = y_1;
        while (x <= x_cm) {
            mvaddch(y_1, x, '#');
            x++;
        }
        if (y_2 > y_1) {
            while (y <= y_2) {
                mvaddch(y, x_cm, '#');
                y++;
            }
        }
        if (y_2 < y_1) {
            while (y >= y_2) {
                mvaddch(y, x_cm, '#');
                y--;
            }
        }
        while (x <= x_2 - 1) {
            mvaddch(y_2, x, '#');
            x++;
        }
    }
    else if (count == 1) {
        mvaddch(y_1, x_1 - 1, '+');
        mvaddch(y_2, x_2, '+');
        x_1--;
        int x_cm = rand() % ((x_2 - 2) - (x_1 + 2)) + (x_1 + 2);
        int x = x_1 + 1;
        int y = y_1;
        while (x <= x_cm) {
            mvaddch(y_1, x, '#');
            x++;
        }
        if (y_2 > y_1) {
            while (y <= y_2) {
                mvaddch(y, x_cm, '#');
                y++;
            }
        }
        if (y_2 < y_1) {
            while (y >= y_2) {
                mvaddch(y, x_cm, '#');
                y--;
            }
        }
        while (x <= x_2 - 1) {
            mvaddch(y_2, x, '#');
            x++;
        }
    }
    else if (count == 2) {
        mvaddch(y_1 - 1, x_1, '+');
        mvaddch(y_2, x_2, '+');
        y_1--;
        int y_cm = rand() % ((y_2 - 2) - (y_1 + 2)) + (y_1 + 2);
        int y = y_1 + 1;
        int x = x_1;
        while (y <= y_cm) {
            mvaddch(y, x_1, '#');
            y++;
        }
        if (x_2 > x_1) {
            while (x <= x_2) {
                mvaddch(y_cm, x, '#');
                x++;
            }
        }
        if (x_2 < x_1) {
            while (x >= x_2) {
                mvaddch(y_cm, x, '#');
                x--;
            }
        }
        while (y <= y_2 - 1) {
            mvaddch(y, x_2, '#');
            y++;
        }
    }
    else if (count == 3) {
        mvaddch(y_1, x_1, '+');
        mvaddch(y_2, x_2 - 1, '+');
        x_2--;
        int x_cm = rand() % ((x_1 - 2) - (x_2 + 2)) + (x_2 + 2);
        int x = x_1 - 1;
        int y = y_1;
        while (x >= x_cm) {
            mvaddch(y_1, x, '#');
            x--;
        }
        if (y_2 > y_1) {
            while (y <= y_2) {
                mvaddch(y, x_cm, '#');
                y++;
            }
        }
        if (y_2 < y_1) {
            while (y >= y_2) {
                mvaddch(y, x_cm, '#');
                y--;
            }
        }
        while (x >= x_2 + 1) {
            mvaddch(y_2, x, '#');
            x--;
        }
    }
    else if (count == 4) {
        mvaddch(y_1, x_1, '+');
        mvaddch(y_2, x_2 - 1, '+');
        x_2--;
        int x_cm = rand() % ((x_1 - 2) - (x_2 + 2)) + (x_2 + 2);
        int x = x_1 - 1;
        int y = y_1;
        while (x >= x_cm) {
            mvaddch(y_1, x, '#');
            x--;
        }
        if (y_2 > y_1) {
            while (y <= y_2) {
                mvaddch(y, x_cm, '#');
                y++;
            }
        }
        if (y_2 < y_1) {
            while (y >= y_2) {
                mvaddch(y, x_cm, '#');
                y--;
            }
        }
        while (x >= x_2 + 1) {
            mvaddch(y_2, x, '#');
            x--;
        }
    }
    else if (count == 5) {
       mvaddch(y_1, x_1, '+');
       mvaddch(y_2 - 1, x_2, '+');
       y_2--;
       int y_cm = rand() % ((y_1 - 2) - (y_2 + 2)) + (y_2 + 2);
       int y = y_1 - 1;
       int x = x_1;
       while (y >= y_cm) {
            mvaddch(y, x_1, '#');
            y--;
       }
       if (x_2 > x_1) {
            while (x <= x_2) {
                mvaddch(y_cm, x, '#');
                x++;
            }
       }
       if (x_2 < x_1) {
            while (x >= x_2) {
                mvaddch(y_cm, x, '#');
                x--;
            }
       }
       while (y >= y_2 + 1) {
            mvaddch(y, x_2, '#');
            y--;
       }
    }
    attroff(COLOR_PAIR(2));

}

void random_point_on_edge_i(Room room, int *random_x_on_edge, int *random_y_on_edge, int count) {

    int rand1 = rand() % (room.len1 - 3) + 1;
    int rand2 = rand() % (room.len2 - 3) + 1;
    if (count == 0) {
        *random_x_on_edge = room.center.x - room.len2 / 2 + rand2;
        *random_y_on_edge = room.center.y + room.len1 / 2;
    }
    else if (count == 1) {
        *random_x_on_edge = room.center.x - room.len2 / 2;
        *random_y_on_edge = room.center.y - room.len1 / 2 + rand1;
    }
    else if (count == 2) {
        *random_x_on_edge = room.center.x - room.len2 / 2;
        *random_y_on_edge = room.center.y - room.len1 / 2 + rand1;
    }
    else if (count == 3) {
        *random_x_on_edge = room.center.x - room.len2 / 2 + rand2;
        *random_y_on_edge = room.center.y - room.len1 / 2;
    }
    else if (count == 4) {
        *random_x_on_edge = room.center.x + room.len2 / 2;
        *random_y_on_edge = room.center.y - room.len1 / 2 + rand1;
    }
    else if (count == 5) {
        *random_x_on_edge = room.center.x + room.len2 / 2;
        *random_y_on_edge = room.center.y - room.len1 / 2 + rand1;
    }

}

void random_point_on_edge_f(Room room, int *random_x_on_edge, int *random_y_on_edge, int count) {

    int rand1 = rand() % ((room.len1 - 2)) + 1;
    int rand2 = rand() % (room.len2 - 2) + 1;
    if (count == 0) {
        *random_x_on_edge = room.center.x + room.len2 / 2;
        *random_y_on_edge = room.center.y - room.len1 / 2 + rand1;
    }
    else if (count == 1) {
        *random_x_on_edge = room.center.x + room.len2 / 2;
        *random_y_on_edge = room.center.y - room.len1 / 2 + rand1;
    }
    else if (count == 2) {
        *random_x_on_edge = room.center.x - room.len2 / 2 + rand2;
        *random_y_on_edge = room.center.y + room.len1 / 2;
    }
    else if (count == 3) {
        *random_x_on_edge = room.center.x - room.len2 / 2;
        *random_y_on_edge = room.center.y - room.len1 / 2 + rand1;
    }
    else if (count == 4) {
        *random_x_on_edge = room.center.x - room.len2 / 2;
        *random_y_on_edge = room.center.y - room.len1 / 2 + rand1;
    }
    else if (count == 5) {
        *random_x_on_edge = room.center.x - room.len2 / 2 + rand2;
        *random_y_on_edge = room.center.y - room.len1 / 2;
    }

}

void draw_regular_room(Room room) {

    attron(COLOR_PAIR(1));
    for (int i = room.center.x - room.len2 / 2; i < room.center.x + room.len2 / 2; i++) {
        for (int j = room.center.y - room.len1 / 2; j < room.center.y + room.len1 / 2; j++) {
            if (((i == room.center.x - room.len2 / 2) && (j == room.center.y - room.len1 / 2)) || 
                ((i == room.center.x - room.len2 / 2) && (j == room.center.y + room.len1 / 2 - 1)) ||
                ((i == room.center.x + room.len2 / 2 - 1) && (j == room.center.y - room.len1 / 2)) ||
                ((i == room.center.x + room.len2 / 2 - 1) && (j == room.center.y + room.len1 / 2 - 1))) {
                mvprintw(j, i, "_");
            } 
            else if (i == room.center.x - room.len2 / 2 || i == room.center.x + room.len2 / 2 - 1) {
                mvprintw(j, i, "|");
            } 
            else if (j == room.center.y - room.len1 / 2 || j == room.center.y + room.len1 / 2 - 1) {
                mvprintw(j, i, "_");
            } 
            else {
                attron(COLOR_PAIR(4));
                mvprintw(j, i, ".");
                attroff(COLOR_PAIR(4));
            }
        }
    }
    attroff(COLOR_PAIR(1));

    int gun_x, gun_y, spell_x, spell_y, gold_x, gold_y, food_x, food_y, o_x, o_y;

    int o_x_2, o_y_2, o_x_3, o_y_3;

    if (difficulty == 1) {
        o_x = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        o_y = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (o_x == room.center.x && o_y == room.center.y) {
            o_x += 1;
        }
        mvaddch(o_y, o_x, 'O'); 
        o_x_2 = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        o_y_2 = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (o_x_2 == room.center.x && o_y_2 == room.center.y) {
            o_x_2 -= 1;
        }
        mvaddch(o_y, o_x, 'O'); 
        o_x_3 = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        o_y_3 = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (o_x_3 == room.center.x && o_y_3 == room.center.y) {
            o_x_3 += 1;
            o_y_3 += 1;
        }
        mvaddch(o_y, o_x, 'O'); 
    }

    if (difficulty == 2) {
        o_x = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        o_y = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (o_x == room.center.x && o_y == room.center.y) {
            o_x += 1;
        }
        mvaddch(o_y, o_x, 'O'); 
        o_x_2 = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        o_y_2 = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (o_x_2 == room.center.x && o_y_2 == room.center.y) {
            o_x_2 += 1;
        }
        mvaddch(o_y_2, o_x_2, 'O'); 
    }

    if (difficulty == 3) {
        o_x = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        o_y = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (o_x == room.center.x && o_y == room.center.y) {
            o_x += 1;
        }
        mvaddch(o_y, o_x, 'O'); 
    }

    if ((rand() % 100) > 15) {
        gun_x = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        gun_y = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (gun_x == room.center.x && gun_y == room.center.y) {
            gun_x += 1;
            gun_y -= 1;
        }
        int gun_index = rand() % 5;
        if (gun_index == 0) {
            attron(COLOR_PAIR(6));
            mvaddch(gun_y, gun_x, 'g');  
            attroff(COLOR_PAIR(6));
            current_user.mace_x[current_user.current_floor - 1] = gun_x;
            current_user.mace_y[current_user.current_floor - 1] = gun_y;
        }
        if (gun_index == 1) {
            attron(COLOR_PAIR(5));
            mvaddch(gun_y, gun_x, 'g');  
            attroff(COLOR_PAIR(5));
            current_user.dagger_x[current_user.current_floor - 1] = gun_x;
            current_user.dagger_y[current_user.current_floor - 1] = gun_y;
        }
        if (gun_index == 2) {
            attron(COLOR_PAIR(4));
            mvaddch(gun_y, gun_x, 'g');  
            attroff(COLOR_PAIR(4));
            current_user.wand_x[current_user.current_floor - 1] = gun_x;
            current_user.wand_y[current_user.current_floor - 1] = gun_y;
        }
        if (gun_index == 3) {
            attron(COLOR_PAIR(3));
            mvaddch(gun_y, gun_x, 'g');  
            attroff(COLOR_PAIR(3));
            current_user.arrow_x[current_user.current_floor - 1] = gun_x;
            current_user.arrow_y[current_user.current_floor - 1] = gun_y;
        }
        if (gun_index == 4) {
            attron(COLOR_PAIR(7));
            mvaddch(gun_y, gun_x, 'g');  
            attroff(COLOR_PAIR(7));
            current_user.sword_x[current_user.current_floor - 1] = gun_x;
            current_user.sword_y[current_user.current_floor - 1] = gun_y;
        }
    }

    if ((rand() % 100) > 15) {
        spell_x = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        spell_y = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (spell_x == room.center.x && spell_y == room.center.y) {
            spell_x += 1;
            spell_y -= 1;
        }
        int spell_index = rand() % 3;
        if (spell_index == 0) {
            attron(COLOR_PAIR(5));
            mvaddch(spell_y, spell_x, 's');  
            attroff(COLOR_PAIR(5));
            current_user.hspell_x[current_user.current_floor - 1] = spell_x;
            current_user.hspell_y[current_user.current_floor - 1] = spell_y;
        }
        if (spell_index == 1) {
            attron(COLOR_PAIR(7));
            mvaddch(spell_y, spell_x, 's');  
            attroff(COLOR_PAIR(7));
            current_user.sspell_x[current_user.current_floor - 1] = spell_x;
            current_user.sspell_y[current_user.current_floor - 1] = spell_y;
        }
        if (spell_index == 2) {
            attron(COLOR_PAIR(6));
            mvaddch(spell_y, spell_x, 's');  
            attroff(COLOR_PAIR(6));
            current_user.dspell_x[current_user.current_floor - 1] = spell_x;
            current_user.dspell_y[current_user.current_floor - 1] = spell_y;
        }
    }

    if ((rand() % 100) > 15) {
        gold_x = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        gold_y = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (gold_x == room.center.x && gold_y == room.center.y) {
            gold_x += 1;
            gold_y -= 1;
        }
        int gold_index = rand() % 3;
        if (gold_index == 0) {
            attron(COLOR_PAIR(5));
            mvaddch(gold_y, gold_x, '*');  
            attroff(COLOR_PAIR(5));
            current_user.ngold_x[current_user.current_floor - 1] = gold_x;
            current_user.ngold_y[current_user.current_floor - 1] = gold_y;
        }
        if (gold_index == 1) {
            attron(COLOR_PAIR(7));
            mvaddch(gold_y, gold_x, '*');  
            attroff(COLOR_PAIR(7));
            current_user.bgold_x[current_user.current_floor - 1] = gold_x;
            current_user.bgold_y[current_user.current_floor - 1] = gold_y;
        }
        if (gold_index == 2) {
            attron(COLOR_PAIR(6));
            mvaddch(gold_y, gold_x, '*');  
            attroff(COLOR_PAIR(6));
            current_user.sgold_x[current_user.current_floor - 1] = gold_x;
            current_user.sgold_y[current_user.current_floor - 1] = gold_y;
        }
    }

    if ((rand() % 100) > 15) {
        food_x = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        food_y = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (food_x == room.center.x && food_y == room.center.y) {
            food_x += 1;
            food_y -= 1;
        }
        int food_index = rand() % 4;
        if (food_index == 0) {
            attron(COLOR_PAIR(5));
            mvaddch(food_y, food_x, 'f');  
            attroff(COLOR_PAIR(5));
            current_user.nfood_x[current_user.current_floor - 1] = food_x;
            current_user.nfood_y[current_user.current_floor - 1] = food_y;
        }
        if (food_index == 1) {
            attron(COLOR_PAIR(7));
            mvaddch(food_y, food_x, 'f');  
            attroff(COLOR_PAIR(7));
            current_user.efood_x[current_user.current_floor - 1] = food_x;
            current_user.efood_y[current_user.current_floor - 1] = food_y;
        }
        if (food_index == 2) {
            attron(COLOR_PAIR(6));
            mvaddch(food_y, food_x, 'f');  
            attroff(COLOR_PAIR(6));
            current_user.mfood_x[current_user.current_floor - 1] = food_x;
            current_user.mfood_y[current_user.current_floor - 1] = food_y;
        }
        if (food_index == 3) {
            attron(COLOR_PAIR(3));
            mvaddch(food_y, food_x, 'f');  
            attroff(COLOR_PAIR(3));
            current_user.sfood_x[current_user.current_floor - 1] = food_x;
            current_user.sfood_y[current_user.current_floor - 1] = food_y;
        }
    }

    int rand_enemy = rand() % 5;
    if (rand_enemy == 0) {
        int random_D = rand () % 4;
        int dx, dy;
        if (random_D == 0) {
            dx = room.center.x - room.len2 / 2 + 2;
            dy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_D == 1) {
            dx = room.center.x - room.len2 / 2 + 2;
            dy = room.center.y + room.len1 / 2 - 3;
        }
        else if (random_D == 2) {
            dx = room.center.x + room.len2 / 2 - 3;
            dy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_D == 3) {
            dx = room.center.x + room.len2 / 2 - 3;
            dy = room.center.y + room.len1 / 2 - 3;
        }
        attron(COLOR_PAIR(1));
        mvaddch(dy, dx, 'D');
        attroff(COLOR_PAIR(1));
    }
    else if (rand_enemy == 1) {
        int random_F = rand () % 4;
        int fx, fy;
        if (random_F == 0) {
            fx = room.center.x - room.len2 / 2 + 2;
            fy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_F == 1) {
            fx = room.center.x - room.len2 / 2 + 2;
            fy = room.center.y + room.len1 / 2 - 3;
        }
        else if (random_F == 2) {
            fx = room.center.x + room.len2 / 2 - 3;
            fy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_F == 3) {
            fx = room.center.x + room.len2 / 2 - 3;
            fy = room.center.y + room.len1 / 2 - 3;
        }
        attron(COLOR_PAIR(1));
        mvaddch(fy, fx, 'F');
        attroff(COLOR_PAIR(1));
    }
    else if (rand_enemy == 2) {
        int random_G = rand () % 4;
        int gx, gy;
        if (random_G == 0) {
            gx = room.center.x - room.len2 / 2 + 2;
            gy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_G == 1) {
            gx = room.center.x - room.len2 / 2 + 2;
            gy = room.center.y + room.len1 / 2 - 3;
        }
        else if (random_G == 2) {
            gx = room.center.x + room.len2 / 2 - 3;
            gy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_G == 3) {
            gx = room.center.x + room.len2 / 2 - 3;
            gy = room.center.y + room.len1 / 2 - 3;
        }
        attron(COLOR_PAIR(1));
        mvaddch(gy, gx, 'G');
        attroff(COLOR_PAIR(1));
    }
    else if (rand_enemy == 3) {
        int random_S = rand () % 4;
        int sx, sy;
        if (random_S == 0) {
            sx = room.center.x - room.len2 / 2 + 2;
            sy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_S == 1) {
            sx = room.center.x - room.len2 / 2 + 2;
            sy = room.center.y + room.len1 / 2 - 3;
        }
        else if (random_S == 2) {
            sx = room.center.x + room.len2 / 2 - 3;
            sy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_S == 3) {
            sx = room.center.x + room.len2 / 2 - 3;
            sy = room.center.y + room.len1 / 2 - 3;
        }
        attron(COLOR_PAIR(1));
        mvaddch(sy, sx, 'S');
        attroff(COLOR_PAIR(1));
    }
    else if (rand_enemy == 4) {
        int random_U = rand () % 4;
        int ux, uy;
        if (random_U == 0) {
            ux = room.center.x - room.len2 / 2 + 2;
            uy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_U == 1) {
            ux = room.center.x - room.len2 / 2 + 2;
            uy = room.center.y + room.len1 / 2 - 3;
        }
        else if (random_U == 2) {
            ux = room.center.x + room.len2 / 2 - 3;
            uy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_U == 3) {
            ux = room.center.x + room.len2 / 2 - 3;
            uy = room.center.y + room.len1 / 2 - 3;
        }
        attron(COLOR_PAIR(1));
        mvaddch(uy, ux, 'U');
        attroff(COLOR_PAIR(1));
    }
    
}

void draw_enchant_room(Room room) {

    attron(COLOR_PAIR(1));
    for (int i = room.center.x - room.len2 / 2; i < room.center.x + room.len2 / 2; i++) {
        for (int j = room.center.y - room.len1 / 2; j < room.center.y + room.len1 / 2; j++) {
            if (((i == room.center.x - room.len2 / 2) && (j == room.center.y - room.len1 / 2)) || 
                ((i == room.center.x - room.len2 / 2) && (j == room.center.y + room.len1 / 2 - 1)) ||
                ((i == room.center.x + room.len2 / 2 - 1) && (j == room.center.y - room.len1 / 2)) ||
                ((i == room.center.x + room.len2 / 2 - 1) && (j == room.center.y + room.len1 / 2 - 1))) {
                mvprintw(j, i, "_");
            } 
            else if (i == room.center.x - room.len2 / 2 || i == room.center.x + room.len2 / 2 - 1) {
                mvprintw(j, i, "|");
            } 
            else if (j == room.center.y - room.len1 / 2 || j == room.center.y + room.len1 / 2 - 1) {
                mvprintw(j, i, "_");
            } 
            else {
                attron(COLOR_PAIR(7));
                mvprintw(j, i, ".");
                attroff(COLOR_PAIR(7));
            }
        }
    }
    attroff(COLOR_PAIR(1));

    int gun_x, gun_y, spell_x, spell_y, gold_x, gold_y, food_x, food_y, o_x, o_y;

    int o_x_2, o_y_2, o_x_3, o_y_3;

    if (difficulty == 1) {
        o_x = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        o_y = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (o_x == room.center.x && o_y == room.center.y) {
            o_x += 1;
        }
        mvaddch(o_y, o_x, 'O'); 
        o_x_2 = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        o_y_2 = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (o_x_2 == room.center.x && o_y_2 == room.center.y) {
            o_x_2 -= 1;
        }
        mvaddch(o_y, o_x, 'O'); 
        o_x_3 = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        o_y_3 = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (o_x_3 == room.center.x && o_y_3 == room.center.y) {
            o_x_3 += 1;
            o_y_3 += 1;
        }
        mvaddch(o_y, o_x, 'O'); 
    }

    if (difficulty == 2) {
        o_x = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        o_y = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (o_x == room.center.x && o_y == room.center.y) {
            o_x += 1;
        }
        mvaddch(o_y, o_x, 'O'); 
        o_x_2 = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        o_y_2 = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (o_x_2 == room.center.x && o_y_2 == room.center.y) {
            o_x_2 += 1;
        }
        mvaddch(o_y_2, o_x_2, 'O'); 
    }

    if (difficulty == 3) {
        o_x = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        o_y = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (o_x == room.center.x && o_y == room.center.y) {
            o_x += 1;
        }
        mvaddch(o_y, o_x, 'O'); 
    }

    o_x = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
    o_y = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
    if (o_x == room.center.x && o_y == room.center.y) {
        o_x += 1;
    }
    mvaddch(o_y, o_x, 'O'); 

    if ((rand() % 100) > 40) {
        gun_x = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        gun_y = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (gun_x == room.center.x && gun_y == room.center.y) {
            gun_x += 1;
            gun_y -= 1;
        }
        int gun_index = rand() % 5;
        if (gun_index == 0) {
            attron(COLOR_PAIR(6));
            mvaddch(gun_y, gun_x, 'g');  
            attroff(COLOR_PAIR(6));
            current_user.mace_x[current_user.current_floor - 1] = gun_x;
            current_user.mace_y[current_user.current_floor - 1] = gun_y;
        }
        if (gun_index == 1) {
            attron(COLOR_PAIR(5));
            mvaddch(gun_y, gun_x, 'g');  
            attroff(COLOR_PAIR(5));
            current_user.dagger_x[current_user.current_floor - 1] = gun_x;
            current_user.dagger_y[current_user.current_floor - 1] = gun_y;
        }
        if (gun_index == 2) {
            attron(COLOR_PAIR(4));
            mvaddch(gun_y, gun_x, 'g');  
            attroff(COLOR_PAIR(4));
            current_user.wand_x[current_user.current_floor - 1] = gun_x;
            current_user.wand_y[current_user.current_floor - 1] = gun_y;
        }
        if (gun_index == 3) {
            attron(COLOR_PAIR(3));
            mvaddch(gun_y, gun_x, 'g');  
            attroff(COLOR_PAIR(3));
            current_user.arrow_x[current_user.current_floor - 1] = gun_x;
            current_user.arrow_y[current_user.current_floor - 1] = gun_y;
        }
        if (gun_index == 4) {
            attron(COLOR_PAIR(7));
            mvaddch(gun_y, gun_x, 'g');  
            attroff(COLOR_PAIR(7));
            current_user.sword_x[current_user.current_floor - 1] = gun_x;
            current_user.sword_y[current_user.current_floor - 1] = gun_y;
        }
    }

    if ((rand() % 100) > 40) {
        spell_x = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        spell_y = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (spell_x == room.center.x && spell_y == room.center.y) {
            spell_x += 1;
            spell_y -= 1;
        }
        int spell_index = rand() % 3;
        if (spell_index == 0) {
            attron(COLOR_PAIR(5));
            mvaddch(spell_y, spell_x, 's');  
            attroff(COLOR_PAIR(5));
            current_user.hspell_x[current_user.current_floor - 1] = spell_x;
            current_user.hspell_y[current_user.current_floor - 1] = spell_y;
        }
        if (spell_index == 1) {
            attron(COLOR_PAIR(7));
            mvaddch(spell_y, spell_x, 's');  
            attroff(COLOR_PAIR(7));
            current_user.sspell_x[current_user.current_floor - 1] = spell_x;
            current_user.sspell_y[current_user.current_floor - 1] = spell_y;
        }
        if (spell_index == 2) {
            attron(COLOR_PAIR(6));
            mvaddch(spell_y, spell_x, 's');  
            attroff(COLOR_PAIR(6));
            current_user.dspell_x[current_user.current_floor - 1] = spell_x;
            current_user.dspell_y[current_user.current_floor - 1] = spell_y;
        }
    }

    if ((rand() % 100) > 40) {
        gold_x = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        gold_y = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (gold_x == room.center.x && gold_y == room.center.y) {
            gold_x += 1;
            gold_y -= 1;
        }
        int gold_index = rand() % 3;
        if (gold_index == 0) {
            attron(COLOR_PAIR(5));
            mvaddch(gold_y, gold_x, '*');  
            attroff(COLOR_PAIR(5));
            current_user.ngold_x[current_user.current_floor - 1] = gold_x;
            current_user.ngold_y[current_user.current_floor - 1] = gold_y;
        }
        if (gold_index == 1) {
            attron(COLOR_PAIR(7));
            mvaddch(gold_y, gold_x, '*');  
            attroff(COLOR_PAIR(7));
            current_user.bgold_x[current_user.current_floor - 1] = gold_x;
            current_user.bgold_y[current_user.current_floor - 1] = gold_y;
        }
        if (gold_index == 2) {
            attron(COLOR_PAIR(6));
            mvaddch(gold_y, gold_x, '*');  
            attroff(COLOR_PAIR(6));
            current_user.sgold_x[current_user.current_floor - 1] = gold_x;
            current_user.sgold_y[current_user.current_floor - 1] = gold_y;
        }
    }

    if ((rand() % 100) > 40) {
        food_x = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        food_y = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (food_x == room.center.x && food_y == room.center.y) {
            food_x += 1;
            food_y -= 1;
        }
        int food_index = rand() % 4;
        if (food_index == 0) {
            attron(COLOR_PAIR(5));
            mvaddch(food_y, food_x, 'f');  
            attroff(COLOR_PAIR(5));
            current_user.nfood_x[current_user.current_floor - 1] = food_x;
            current_user.nfood_y[current_user.current_floor - 1] = food_y;
        }
        if (food_index == 1) {
            attron(COLOR_PAIR(7));
            mvaddch(food_y, food_x, 'f');  
            attroff(COLOR_PAIR(7));
            current_user.efood_x[current_user.current_floor - 1] = food_x;
            current_user.efood_y[current_user.current_floor - 1] = food_y;
        }
        if (food_index == 2) {
            attron(COLOR_PAIR(6));
            mvaddch(food_y, food_x, 'f');  
            attroff(COLOR_PAIR(6));
            current_user.mfood_x[current_user.current_floor - 1] = food_x;
            current_user.mfood_y[current_user.current_floor - 1] = food_y;
        }
        if (food_index == 3) {
            attron(COLOR_PAIR(3));
            mvaddch(food_y, food_x, 'f');  
            attroff(COLOR_PAIR(3));
            current_user.sfood_x[current_user.current_floor - 1] = food_x;
            current_user.sfood_y[current_user.current_floor - 1] = food_y;
        }
    }

    int rand_enemy = rand() % 5;
    if (rand_enemy == 0) {
        int random_D = rand () % 4;
        int dx, dy;
        if (random_D == 0) {
            dx = room.center.x - room.len2 / 2 + 2;
            dy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_D == 1) {
            dx = room.center.x - room.len2 / 2 + 2;
            dy = room.center.y + room.len1 / 2 - 3;
        }
        else if (random_D == 2) {
            dx = room.center.x + room.len2 / 2 - 3;
            dy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_D == 3) {
            dx = room.center.x + room.len2 / 2 - 3;
            dy = room.center.y + room.len1 / 2 - 3;
        }
        attron(COLOR_PAIR(1));
        mvaddch(dy, dx, 'D');
        attroff(COLOR_PAIR(1));
    }
    else if (rand_enemy == 1) {
        int random_F = rand () % 4;
        int fx, fy;
        if (random_F == 0) {
            fx = room.center.x - room.len2 / 2 + 2;
            fy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_F == 1) {
            fx = room.center.x - room.len2 / 2 + 2;
            fy = room.center.y + room.len1 / 2 - 3;
        }
        else if (random_F == 2) {
            fx = room.center.x + room.len2 / 2 - 3;
            fy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_F == 3) {
            fx = room.center.x + room.len2 / 2 - 3;
            fy = room.center.y + room.len1 / 2 - 3;
        }
        attron(COLOR_PAIR(1));
        mvaddch(fy, fx, 'F');
        attroff(COLOR_PAIR(1));
    }
    else if (rand_enemy == 2) {
        int random_G = rand () % 4;
        int gx, gy;
        if (random_G == 0) {
            gx = room.center.x - room.len2 / 2 + 2;
            gy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_G == 1) {
            gx = room.center.x - room.len2 / 2 + 2;
            gy = room.center.y + room.len1 / 2 - 3;
        }
        else if (random_G == 2) {
            gx = room.center.x + room.len2 / 2 - 3;
            gy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_G == 3) {
            gx = room.center.x + room.len2 / 2 - 3;
            gy = room.center.y + room.len1 / 2 - 3;
        }
        attron(COLOR_PAIR(1));
        mvaddch(gy, gx, 'G');
        attroff(COLOR_PAIR(1));
    }
    else if (rand_enemy == 3) {
        int random_S = rand () % 4;
        int sx, sy;
        if (random_S == 0) {
            sx = room.center.x - room.len2 / 2 + 2;
            sy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_S == 1) {
            sx = room.center.x - room.len2 / 2 + 2;
            sy = room.center.y + room.len1 / 2 - 3;
        }
        else if (random_S == 2) {
            sx = room.center.x + room.len2 / 2 - 3;
            sy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_S == 3) {
            sx = room.center.x + room.len2 / 2 - 3;
            sy = room.center.y + room.len1 / 2 - 3;
        }
        attron(COLOR_PAIR(1));
        mvaddch(sy, sx, 'S');
        attroff(COLOR_PAIR(1));
    }
    else if (rand_enemy == 4) {
        int random_U = rand () % 4;
        int ux, uy;
        if (random_U == 0) {
            ux = room.center.x - room.len2 / 2 + 2;
            uy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_U == 1) {
            ux = room.center.x - room.len2 / 2 + 2;
            uy = room.center.y + room.len1 / 2 - 3;
        }
        else if (random_U == 2) {
            ux = room.center.x + room.len2 / 2 - 3;
            uy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_U == 3) {
            ux = room.center.x + room.len2 / 2 - 3;
            uy = room.center.y + room.len1 / 2 - 3;
        }
        attron(COLOR_PAIR(1));
        mvaddch(uy, ux, 'U');
        attroff(COLOR_PAIR(1));
    }

}

void draw_night_mare_room(Room room) {

    attron(COLOR_PAIR(1));
    for (int i = room.center.x - room.len2 / 2; i < room.center.x + room.len2 / 2; i++) {
        for (int j = room.center.y - room.len1 / 2; j < room.center.y + room.len1 / 2; j++) {
            if (((i == room.center.x - room.len2 / 2) && (j == room.center.y - room.len1 / 2)) || 
                ((i == room.center.x - room.len2 / 2) && (j == room.center.y + room.len1 / 2 - 1)) ||
                ((i == room.center.x + room.len2 / 2 - 1) && (j == room.center.y - room.len1 / 2)) ||
                ((i == room.center.x + room.len2 / 2 - 1) && (j == room.center.y + room.len1 / 2 - 1))) {
                mvprintw(j, i, "_");
            } 
            else if (i == room.center.x - room.len2 / 2 || i == room.center.x + room.len2 / 2 - 1) {
                mvprintw(j, i, "|");
            } 
            else if (j == room.center.y - room.len1 / 2 || j == room.center.y + room.len1 / 2 - 1) {
                mvprintw(j, i, "_");
            } 
            else {
                attron(COLOR_PAIR(6));
                mvprintw(j, i, ".");
                attroff(COLOR_PAIR(6));
            }
        }
    }
    attroff(COLOR_PAIR(1));

    int gun_x, gun_y, spell_x, spell_y, gold_x, gold_y, food_x, food_y, o_x, o_y;

    int o_x_2, o_y_2, o_x_3, o_y_3;

    if (difficulty == 1) {
        o_x = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        o_y = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (o_x == room.center.x && o_y == room.center.y) {
            o_x += 1;
        }
        mvaddch(o_y, o_x, 'O'); 
        o_x_2 = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        o_y_2 = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (o_x_2 == room.center.x && o_y_2 == room.center.y) {
            o_x_2 -= 1;
        }
        mvaddch(o_y, o_x, 'O'); 
        o_x_3 = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        o_y_3 = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (o_x_3 == room.center.x && o_y_3 == room.center.y) {
            o_x_3 += 1;
            o_y_3 += 1;
        }
        mvaddch(o_y, o_x, 'O'); 
    }

    if (difficulty == 2) {
        o_x = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        o_y = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (o_x == room.center.x && o_y == room.center.y) {
            o_x += 1;
        }
        mvaddch(o_y, o_x, 'O'); 
        o_x_2 = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        o_y_2 = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (o_x_2 == room.center.x && o_y_2 == room.center.y) {
            o_x_2 += 1;
        }
        mvaddch(o_y_2, o_x_2, 'O'); 
    }

    if (difficulty == 3) {
        o_x = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        o_y = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (o_x == room.center.x && o_y == room.center.y) {
            o_x += 1;
        }
        mvaddch(o_y, o_x, 'O'); 
    }

    o_x = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
    o_y = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
    if (o_x == room.center.x && o_y == room.center.y) {
        o_x += 1;
    }
    mvaddch(o_y, o_x, 'O'); 

    if ((rand() % 100) > 20) {
        gun_x = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        gun_y = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (gun_x == room.center.x && gun_y == room.center.y) {
            gun_x += 1;
            gun_y -= 1;
        }
        int gun_index = rand() % 5;
        if (gun_index == 0) {
            attron(COLOR_PAIR(6));
            mvaddch(gun_y, gun_x, 'g');  
            attroff(COLOR_PAIR(6));
            current_user.mace_x[current_user.current_floor - 1] = gun_x;
            current_user.mace_y[current_user.current_floor - 1] = gun_y;
        }
        if (gun_index == 1) {
            attron(COLOR_PAIR(5));
            mvaddch(gun_y, gun_x, 'g');  
            attroff(COLOR_PAIR(5));
            current_user.dagger_x[current_user.current_floor - 1] = gun_x;
            current_user.dagger_y[current_user.current_floor - 1] = gun_y;
        }
        if (gun_index == 2) {
            attron(COLOR_PAIR(4));
            mvaddch(gun_y, gun_x, 'g');  
            attroff(COLOR_PAIR(4));
            current_user.wand_x[current_user.current_floor - 1] = gun_x;
            current_user.wand_y[current_user.current_floor - 1] = gun_y;
        }
        if (gun_index == 3) {
            attron(COLOR_PAIR(3));
            mvaddch(gun_y, gun_x, 'g');  
            attroff(COLOR_PAIR(3));
            current_user.arrow_x[current_user.current_floor - 1] = gun_x;
            current_user.arrow_y[current_user.current_floor - 1] = gun_y;
        }
        if (gun_index == 4) {
            attron(COLOR_PAIR(7));
            mvaddch(gun_y, gun_x, 'g');  
            attroff(COLOR_PAIR(7));
            current_user.sword_x[current_user.current_floor - 1] = gun_x;
            current_user.sword_y[current_user.current_floor - 1] = gun_y;
        }
    }

    if ((rand() % 100) > 20) {
        spell_x = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        spell_y = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (spell_x == room.center.x && spell_y == room.center.y) {
            spell_x += 1;
            spell_y -= 1;
        }
        int spell_index = rand() % 3;
        if (spell_index == 0) {
            attron(COLOR_PAIR(5));
            mvaddch(spell_y, spell_x, 's');  
            attroff(COLOR_PAIR(5));
            current_user.hspell_x[current_user.current_floor - 1] = spell_x;
            current_user.hspell_y[current_user.current_floor - 1] = spell_y;
        }
        if (spell_index == 1) {
            attron(COLOR_PAIR(7));
            mvaddch(spell_y, spell_x, 's');  
            attroff(COLOR_PAIR(7));
            current_user.sspell_x[current_user.current_floor - 1] = spell_x;
            current_user.sspell_y[current_user.current_floor - 1] = spell_y;
        }
        if (spell_index == 2) {
            attron(COLOR_PAIR(6));
            mvaddch(spell_y, spell_x, 's');  
            attroff(COLOR_PAIR(6));
            current_user.dspell_x[current_user.current_floor - 1] = spell_x;
            current_user.dspell_y[current_user.current_floor - 1] = spell_y;
        }
    }

    if ((rand() % 100) > 20) {
        gold_x = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        gold_y = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (gold_x == room.center.x && gold_y == room.center.y) {
            gold_x += 1;
            gold_y -= 1;
        }
        int gold_index = rand() % 3;
        if (gold_index == 0) {
            attron(COLOR_PAIR(5));
            mvaddch(gold_y, gold_x, '*');  
            attroff(COLOR_PAIR(5));
            current_user.ngold_x[current_user.current_floor - 1] = gold_x;
            current_user.ngold_y[current_user.current_floor - 1] = gold_y;
        }
        if (gold_index == 1) {
            attron(COLOR_PAIR(7));
            mvaddch(gold_y, gold_x, '*');  
            attroff(COLOR_PAIR(7));
            current_user.bgold_x[current_user.current_floor - 1] = gold_x;
            current_user.bgold_y[current_user.current_floor - 1] = gold_y;
        }
        if (gold_index == 2) {
            attron(COLOR_PAIR(6));
            mvaddch(gold_y, gold_x, '*');  
            attroff(COLOR_PAIR(6));
            current_user.sgold_x[current_user.current_floor - 1] = gold_x;
            current_user.sgold_y[current_user.current_floor - 1] = gold_y;
        }
    }

    if ((rand() % 100) > 20) {
        food_x = room.center.x - room.len2 / 2 + 2 + (rand() % (room.len2 - 4));
        food_y = room.center.y - room.len1 / 2 + 2 + (rand() % (room.len1 - 4));
        if (food_x == room.center.x && food_y == room.center.y) {
            food_x += 1;
            food_y -= 1;
        }
        int food_index = rand() % 4;
        if (food_index == 0) {
            attron(COLOR_PAIR(5));
            mvaddch(food_y, food_x, 'f');  
            attroff(COLOR_PAIR(5));
            current_user.nfood_x[current_user.current_floor - 1] = food_x;
            current_user.nfood_y[current_user.current_floor - 1] = food_y;
        }
        if (food_index == 1) {
            attron(COLOR_PAIR(7));
            mvaddch(food_y, food_x, 'f');  
            attroff(COLOR_PAIR(7));
            current_user.efood_x[current_user.current_floor - 1] = food_x;
            current_user.efood_y[current_user.current_floor - 1] = food_y;
        }
        if (food_index == 2) {
            attron(COLOR_PAIR(6));
            mvaddch(food_y, food_x, 'f');  
            attroff(COLOR_PAIR(6));
            current_user.mfood_x[current_user.current_floor - 1] = food_x;
            current_user.mfood_y[current_user.current_floor - 1] = food_y;
        }
        if (food_index == 3) {
            attron(COLOR_PAIR(3));
            mvaddch(food_y, food_x, 'f');  
            attroff(COLOR_PAIR(3));
            current_user.sfood_x[current_user.current_floor - 1] = food_x;
            current_user.sfood_y[current_user.current_floor - 1] = food_y;
        }
    }

    int rand_enemy = rand() % 5;
    if (rand_enemy == 0) {
        int random_D = rand () % 4;
        int dx, dy;
        if (random_D == 0) {
            dx = room.center.x - room.len2 / 2 + 2;
            dy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_D == 1) {
            dx = room.center.x - room.len2 / 2 + 2;
            dy = room.center.y + room.len1 / 2 - 3;
        }
        else if (random_D == 2) {
            dx = room.center.x + room.len2 / 2 - 3;
            dy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_D == 3) {
            dx = room.center.x + room.len2 / 2 - 3;
            dy = room.center.y + room.len1 / 2 - 3;
        }
        attron(COLOR_PAIR(1));
        mvaddch(dy, dx, 'D');
        attroff(COLOR_PAIR(1));
    }
    else if (rand_enemy == 1) {
        int random_F = rand () % 4;
        int fx, fy;
        if (random_F == 0) {
            fx = room.center.x - room.len2 / 2 + 2;
            fy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_F == 1) {
            fx = room.center.x - room.len2 / 2 + 2;
            fy = room.center.y + room.len1 / 2 - 3;
        }
        else if (random_F == 2) {
            fx = room.center.x + room.len2 / 2 - 3;
            fy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_F == 3) {
            fx = room.center.x + room.len2 / 2 - 3;
            fy = room.center.y + room.len1 / 2 - 3;
        }
        attron(COLOR_PAIR(1));
        mvaddch(fy, fx, 'F');
        attroff(COLOR_PAIR(1));
    }
    else if (rand_enemy == 2) {
        int random_G = rand () % 4;
        int gx, gy;
        if (random_G == 0) {
            gx = room.center.x - room.len2 / 2 + 2;
            gy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_G == 1) {
            gx = room.center.x - room.len2 / 2 + 2;
            gy = room.center.y + room.len1 / 2 - 3;
        }
        else if (random_G == 2) {
            gx = room.center.x + room.len2 / 2 - 3;
            gy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_G == 3) {
            gx = room.center.x + room.len2 / 2 - 3;
            gy = room.center.y + room.len1 / 2 - 3;
        }
        attron(COLOR_PAIR(1));
        mvaddch(gy, gx, 'G');
        attroff(COLOR_PAIR(1));
    }
    else if (rand_enemy == 3) {
        int random_S = rand () % 4;
        int sx, sy;
        if (random_S == 0) {
            sx = room.center.x - room.len2 / 2 + 2;
            sy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_S == 1) {
            sx = room.center.x - room.len2 / 2 + 2;
            sy = room.center.y + room.len1 / 2 - 3;
        }
        else if (random_S == 2) {
            sx = room.center.x + room.len2 / 2 - 3;
            sy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_S == 3) {
            sx = room.center.x + room.len2 / 2 - 3;
            sy = room.center.y + room.len1 / 2 - 3;
        }
        attron(COLOR_PAIR(1));
        mvaddch(sy, sx, 'S');
        attroff(COLOR_PAIR(1));
    }
    else if (rand_enemy == 4) {
        int random_U = rand () % 4;
        int ux, uy;
        if (random_U == 0) {
            ux = room.center.x - room.len2 / 2 + 2;
            uy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_U == 1) {
            ux = room.center.x - room.len2 / 2 + 2;
            uy = room.center.y + room.len1 / 2 - 3;
        }
        else if (random_U == 2) {
            ux = room.center.x + room.len2 / 2 - 3;
            uy = room.center.y - room.len1 / 2 + 2;
        }
        else if (random_U == 3) {
            ux = room.center.x + room.len2 / 2 - 3;
            uy = room.center.y + room.len1 / 2 - 3;
        }
        attron(COLOR_PAIR(1));
        mvaddch(uy, ux, 'U');
        attroff(COLOR_PAIR(1));
    }

}

void render_hidden_map(int floor) {
    
    for (int y = 0; y < LINES; y++) {
        for (int x = 0; x < COLS - 41; x++) {
            attron(COLOR_PAIR(9));        
            mvaddch(y, x, current_user.floors[floor][y][x]);  
            attroff(COLOR_PAIR(9));
        }
    }

}

void show_room(int *x, int *y, int floor) {

    floor--;
    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2
    && (current_user.floors[floor][*y][*x] == '+' || current_user.floors[floor][*y][*x] == '.')) {
        if (current_user.regular_room_number[floor][0] == 0
        || current_user.regular_room_number[floor][1] == 0
        || current_user.regular_room_number[floor][2] == 0) {
            color_pair_for_dot = 4;
        }
        else if (current_user.enchant_room_number[floor][0] == 0
        || current_user.enchant_room_number[floor][1] == 0) {
            color_pair_for_dot = 7;
        }
        else if (current_user.night_mare_room_number[floor] == 0) {
            color_pair_for_dot = 6;
        }
        for (int i = 0; i < LINES / 2; i++) {
            for (int j = 0; j < (COLS - 40) / 3; j++) {
                if (current_user.floors[floor][i][j] == '.') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(color_pair_for_dot)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(color_pair_for_dot));
                }
                // else if (current_user.floors[floor][i][j] == '#') {
                //     attron(COLOR_PAIR(2)); 
                //     mvaddch(i, j, current_user.floors[floor][i][j]);
                //     attroff(COLOR_PAIR(2));
                // }
                else if (current_user.floors[floor][i][j] == 'R') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(6)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(6));
                }
                else if (current_user.floors[floor][i][j] == 'g') {
                    current_user.check[floor][i][j] = 1;
                    if (j == current_user.mace_x[floor] && i == current_user.mace_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                    if (j == current_user.dagger_x[floor] && i == current_user.dagger_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.wand_x[floor] && i == current_user.wand_y[floor]) {
                        attron(COLOR_PAIR(4));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(4));
                    }
                    if (j == current_user.arrow_x[floor] && i == current_user.arrow_y[floor]) {
                        attron(COLOR_PAIR(3));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(3));
                    }
                    if (j == current_user.sword_x[floor] && i == current_user.sword_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                }
                else if (current_user.floors[floor][i][j] == 's') {
                    current_user.check[floor][i][j] = 1;
                    if (j == current_user.hspell_x[floor] && i == current_user.hspell_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.sspell_x[floor] && i == current_user.sspell_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.dspell_x[floor] && i == current_user.dspell_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                }
                else if (current_user.floors[floor][i][j] == '*') {
                    current_user.check[floor][i][j] = 1;
                    if (j == current_user.ngold_x[floor] && i == current_user.ngold_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.bgold_x[floor] && i == current_user.bgold_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.sgold_x[floor] && i == current_user.sgold_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                }
                else if (current_user.floors[floor][i][j] == 'f') {
                    current_user.check[floor][i][j] = 1;
                    if (j == current_user.nfood_x[floor] && i == current_user.nfood_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                    if (j == current_user.efood_x[floor] && i == current_user.efood_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.mfood_x[floor] && i == current_user.mfood_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.sfood_x[floor] && i == current_user.sfood_y[floor]) {
                        attron(COLOR_PAIR(3));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(3));
                    }
                }
                else if (current_user.floors[floor][i][j] == '_') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '|') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'O') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '<') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '>') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '+') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                } 
                else if (current_user.floors[floor][i][j] == 'D') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'F') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'G') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'S') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'U') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }  
            }
        }
    }

    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2
    && (current_user.floors[floor][*y][*x] == '+' || current_user.floors[floor][*y][*x] == '.')) {
        
        if (current_user.regular_room_number[floor][0] == 1
        || current_user.regular_room_number[floor][1] == 1
        || current_user.regular_room_number[floor][2] == 1) {
            color_pair_for_dot = 4;
        }
        else if (current_user.enchant_room_number[floor][0] == 1
        || current_user.enchant_room_number[floor][1] == 1) {
            color_pair_for_dot = 7;
        }
        else if (current_user.night_mare_room_number[floor] == 1) {
            color_pair_for_dot = 6;
        }
        for (int i = 0; i < LINES / 2; i++) {
            for (int j = (COLS - 40) / 3; j < 2 * (COLS - 40) / 3; j++) {
                if (current_user.floors[floor][i][j] == '.') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(color_pair_for_dot)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(color_pair_for_dot));
                }
                // else if (current_user.floors[floor][i][j] == '#') {
                //     attron(COLOR_PAIR(2)); 
                //     mvaddch(i, j, current_user.floors[floor][i][j]);
                //     attroff(COLOR_PAIR(2));
                // }
                else if (current_user.floors[floor][i][j] == 'R') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(6)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(6));
                }
                else if (current_user.floors[floor][i][j] == 'g') {
                    current_user.check[floor][i][j] = 1;
                    if (j == current_user.mace_x[floor] && i == current_user.mace_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                    if (j == current_user.dagger_x[floor] && i == current_user.dagger_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.wand_x[floor] && i == current_user.wand_y[floor]) {
                        attron(COLOR_PAIR(4));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(4));
                    }
                    if (j == current_user.arrow_x[floor] && i == current_user.arrow_y[floor]) {
                        attron(COLOR_PAIR(3));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(3));
                    }
                    if (j == current_user.sword_x[floor] && i == current_user.sword_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                }
                else if (current_user.floors[floor][i][j] == 's') {
                    current_user.check[floor][i][j] = 1;
                    if (j == current_user.hspell_x[floor] && i == current_user.hspell_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.sspell_x[floor] && i == current_user.sspell_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.dspell_x[floor] && i == current_user.dspell_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                }
                else if (current_user.floors[floor][i][j] == '*') {
                    current_user.check[floor][i][j] = 1;
                    if (j == current_user.ngold_x[floor] && i == current_user.ngold_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.bgold_x[floor] && i == current_user.bgold_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.sgold_x[floor] && i == current_user.sgold_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                }
                else if (current_user.floors[floor][i][j] == 'f') {
                    current_user.check[floor][i][j] = 1;
                    if (j == current_user.nfood_x[floor] && i == current_user.nfood_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                    if (j == current_user.efood_x[floor] && i == current_user.efood_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.mfood_x[floor] && i == current_user.mfood_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.sfood_x[floor] && i == current_user.sfood_y[floor]) {
                        attron(COLOR_PAIR(3));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(3));
                    }
                }
                else if (current_user.floors[floor][i][j] == '_') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '|') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'O') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '<') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '>') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '+') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                } 
                else if (current_user.floors[floor][i][j] == 'D') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'F') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'G') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'S') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'U') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }   
            }
        }
    }

    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2
    && (current_user.floors[floor][*y][*x] == '+' || current_user.floors[floor][*y][*x] == '.')) {
        
        if (current_user.regular_room_number[floor][0] == 2
        || current_user.regular_room_number[floor][1] == 2
        || current_user.regular_room_number[floor][2] == 2) {
            color_pair_for_dot = 4;
        }
        else if (current_user.enchant_room_number[floor][0] == 2
        || current_user.enchant_room_number[floor][1] == 2) {
            color_pair_for_dot = 7;
        }
        else if (current_user.night_mare_room_number[floor] == 2) {
            color_pair_for_dot = 6;
        }
        for (int i = 0; i < LINES / 2; i++) {
            for (int j = 2 * (COLS - 40) / 3; j < (COLS - 40); j++) {
                if (current_user.floors[floor][i][j] == '.') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(color_pair_for_dot)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(color_pair_for_dot));
                }
                // else if (current_user.floors[floor][i][j] == '#') {
                //     attron(COLOR_PAIR(2)); 
                //     mvaddch(i, j, current_user.floors[floor][i][j]);
                //     attroff(COLOR_PAIR(2));
                // }
                else if (current_user.floors[floor][i][j] == 'R') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(6)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(6));
                }
                else if (current_user.floors[floor][i][j] == 'g') {
                    current_user.check[floor][i][j] = 1;
                    if (j == current_user.mace_x[floor] && i == current_user.mace_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                    if (j == current_user.dagger_x[floor] && i == current_user.dagger_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.wand_x[floor] && i == current_user.wand_y[floor]) {
                        attron(COLOR_PAIR(4));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(4));
                    }
                    if (j == current_user.arrow_x[floor] && i == current_user.arrow_y[floor]) {
                        attron(COLOR_PAIR(3));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(3));
                    }
                    if (j == current_user.sword_x[floor] && i == current_user.sword_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                }
                else if (current_user.floors[floor][i][j] == 's') {
                    current_user.check[floor][i][j] = 1;
                    if (j == current_user.hspell_x[floor] && i == current_user.hspell_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.sspell_x[floor] && i == current_user.sspell_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.dspell_x[floor] && i == current_user.dspell_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                }
                else if (current_user.floors[floor][i][j] == '*') {
                    current_user.check[floor][i][j] = 1;
                    if (j == current_user.ngold_x[floor] && i == current_user.ngold_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.bgold_x[floor] && i == current_user.bgold_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.sgold_x[floor] && i == current_user.sgold_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                }
                else if (current_user.floors[floor][i][j] == 'f') {
                    current_user.check[floor][i][j] = 1;
                    if (j == current_user.nfood_x[floor] && i == current_user.nfood_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                    if (j == current_user.efood_x[floor] && i == current_user.efood_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.mfood_x[floor] && i == current_user.mfood_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.sfood_x[floor] && i == current_user.sfood_y[floor]) {
                        attron(COLOR_PAIR(3));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(3));
                    }
                }
                else if (current_user.floors[floor][i][j] == '_') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '|') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'O') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '<') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '>') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '+') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }  
                else if (current_user.floors[floor][i][j] == 'D') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'F') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'G') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'S') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'U') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }  
            }
        }
    }

    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES
    && (current_user.floors[floor][*y][*x] == '+' || current_user.floors[floor][*y][*x] == '.')) {
        
        if (current_user.regular_room_number[floor][0] == 5
        || current_user.regular_room_number[floor][1] == 5
        || current_user.regular_room_number[floor][2] == 5) {
            color_pair_for_dot = 4;
        }
        else if (current_user.enchant_room_number[floor][0] == 5
        || current_user.enchant_room_number[floor][1] == 5) {
            color_pair_for_dot = 7;
        }
        else if (current_user.night_mare_room_number[floor] == 5) {
            color_pair_for_dot = 6;
        }
        for (int i = LINES / 2; i < LINES; i++) {
            for (int j = 0; j < (COLS - 40) / 3; j++) {
                if (current_user.floors[floor][i][j] == '.') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(color_pair_for_dot)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(color_pair_for_dot));
                }
                // else if (current_user.floors[floor][i][j] == '#') {
                //     attron(COLOR_PAIR(2)); 
                //     mvaddch(i, j, current_user.floors[floor][i][j]);
                //     attroff(COLOR_PAIR(2));
                // }
                else if (current_user.floors[floor][i][j] == 'R') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(6)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(6));
                }
                else if (current_user.floors[floor][i][j] == 'g') {
                    current_user.check[floor][i][j] = 1;
                    if (j == current_user.mace_x[floor] && i == current_user.mace_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                    if (j == current_user.dagger_x[floor] && i == current_user.dagger_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.wand_x[floor] && i == current_user.wand_y[floor]) {
                        attron(COLOR_PAIR(4));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(4));
                    }
                    if (j == current_user.arrow_x[floor] && i == current_user.arrow_y[floor]) {
                        attron(COLOR_PAIR(3));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(3));
                    }
                    if (j == current_user.sword_x[floor] && i == current_user.sword_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                }
                else if (current_user.floors[floor][i][j] == 's') {
                    current_user.check[floor][i][j] = 1;
                    if (j == current_user.hspell_x[floor] && i == current_user.hspell_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.sspell_x[floor] && i == current_user.sspell_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.dspell_x[floor] && i == current_user.dspell_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                }
                else if (current_user.floors[floor][i][j] == '*') {
                    current_user.check[floor][i][j] = 1;
                    if (j == current_user.ngold_x[floor] && i == current_user.ngold_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.bgold_x[floor] && i == current_user.bgold_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.sgold_x[floor] && i == current_user.sgold_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                }
                else if (current_user.floors[floor][i][j] == 'f') {
                    current_user.check[floor][i][j] = 1;
                    if (j == current_user.nfood_x[floor] && i == current_user.nfood_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                    if (j == current_user.efood_x[floor] && i == current_user.efood_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.mfood_x[floor] && i == current_user.mfood_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.sfood_x[floor] && i == current_user.sfood_y[floor]) {
                        attron(COLOR_PAIR(3));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(3));
                    }
                }
                else if (current_user.floors[floor][i][j] == '_') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '|') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'O') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '<') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '>') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '+') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }  
                else if (current_user.floors[floor][i][j] == 'D') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'F') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'G') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'S') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'U') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }  
            }
        }
    }

    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES
    && (current_user.floors[floor][*y][*x] == '+' || current_user.floors[floor][*y][*x] == '.')) {
        
        if (current_user.regular_room_number[floor][0] == 4
        || current_user.regular_room_number[floor][1] == 4
        || current_user.regular_room_number[floor][2] == 4) {
            color_pair_for_dot = 4;
        }
        else if (current_user.enchant_room_number[floor][0] == 4
        || current_user.enchant_room_number[floor][1] == 4) {
            color_pair_for_dot = 7;
        }
        else if (current_user.night_mare_room_number[floor] == 4) {
            color_pair_for_dot = 6;
        }
        for (int i = LINES / 2; i < LINES; i++) {
            for (int j = (COLS - 40) / 3; j < 2 * (COLS - 40) / 3; j++) {
                if (current_user.floors[floor][i][j] == '.') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(color_pair_for_dot)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(color_pair_for_dot));
                }
                // else if (current_user.floors[floor][i][j] == '#') {
                //     attron(COLOR_PAIR(2)); 
                //     mvaddch(i, j, current_user.floors[floor][i][j]);
                //     attroff(COLOR_PAIR(2));
                // }
                else if (current_user.floors[floor][i][j] == 'R') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(6)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(6));
                }
                else if (current_user.floors[floor][i][j] == 'g') {
                    current_user.check[floor][i][j] = 1;
                    if (j == current_user.mace_x[floor] && i == current_user.mace_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                    if (j == current_user.dagger_x[floor] && i == current_user.dagger_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.wand_x[floor] && i == current_user.wand_y[floor]) {
                        attron(COLOR_PAIR(4));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(4));
                    }
                    if (j == current_user.arrow_x[floor] && i == current_user.arrow_y[floor]) {
                        attron(COLOR_PAIR(3));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(3));
                    }
                    if (j == current_user.sword_x[floor] && i == current_user.sword_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                }
                else if (current_user.floors[floor][i][j] == 's') {
                    current_user.check[floor][i][j] = 1;
                    if (j == current_user.hspell_x[floor] && i == current_user.hspell_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.sspell_x[floor] && i == current_user.sspell_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.dspell_x[floor] && i == current_user.dspell_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                }
                else if (current_user.floors[floor][i][j] == '*') {
                    current_user.check[floor][i][j] = 1;
                    if (j == current_user.ngold_x[floor] && i == current_user.ngold_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.bgold_x[floor] && i == current_user.bgold_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.sgold_x[floor] && i == current_user.sgold_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                }
                else if (current_user.floors[floor][i][j] == 'f') {
                    current_user.check[floor][i][j] = 1;
                    if (j == current_user.nfood_x[floor] && i == current_user.nfood_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                    if (j == current_user.efood_x[floor] && i == current_user.efood_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.mfood_x[floor] && i == current_user.mfood_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.sfood_x[floor] && i == current_user.sfood_y[floor]) {
                        attron(COLOR_PAIR(3));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(3));
                    }
                }
                else if (current_user.floors[floor][i][j] == '_') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '|') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'O') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '<') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '>') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '+') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }  
                else if (current_user.floors[floor][i][j] == 'D') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'F') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'G') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'S') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'U') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }  
            }
        }
    }

    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES
    && (current_user.floors[floor][*y][*x] == '+' || current_user.floors[floor][*y][*x] == '.')) {
        
        if (current_user.regular_room_number[floor][0] == 3
        || current_user.regular_room_number[floor][1] == 3
        || current_user.regular_room_number[floor][2] == 3) {
            color_pair_for_dot = 4;
        }
        else if (current_user.enchant_room_number[floor][0] == 3
        || current_user.enchant_room_number[floor][1] == 3) {
            color_pair_for_dot = 7;
        }
        else if (current_user.night_mare_room_number[floor] == 3) {
            color_pair_for_dot = 6;
        }
        for (int i = LINES / 2; i < LINES; i++) {
            for (int j = 2 * (COLS - 40) / 3; j < (COLS - 40); j++) {
                if (current_user.floors[floor][i][j] == '.') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(color_pair_for_dot)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(color_pair_for_dot));
                }
                // else if (current_user.floors[floor][i][j] == '#') {
                //     attron(COLOR_PAIR(2)); 
                //     mvaddch(i, j, current_user.floors[floor][i][j]);
                //     attroff(COLOR_PAIR(2));
                // }
                else if (current_user.floors[floor][i][j] == 'R') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(6)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(6));
                }
                else if (current_user.floors[floor][i][j] == 'g') {
                    current_user.check[floor][i][j] = 1;
                    if (j == current_user.mace_x[floor] && i == current_user.mace_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                    if (j == current_user.dagger_x[floor] && i == current_user.dagger_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.wand_x[floor] && i == current_user.wand_y[floor]) {
                        attron(COLOR_PAIR(4));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(4));
                    }
                    if (j == current_user.arrow_x[floor] && i == current_user.arrow_y[floor]) {
                        attron(COLOR_PAIR(3));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(3));
                    }
                    if (j == current_user.sword_x[floor] && i == current_user.sword_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                }
                else if (current_user.floors[floor][i][j] == 's') {
                    current_user.check[floor][i][j] = 1;
                    if (j == current_user.hspell_x[floor] && i == current_user.hspell_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.sspell_x[floor] && i == current_user.sspell_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.dspell_x[floor] && i == current_user.dspell_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                }
                else if (current_user.floors[floor][i][j] == '*') {
                    current_user.check[floor][i][j] = 1;
                    if (j == current_user.ngold_x[floor] && i == current_user.ngold_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.bgold_x[floor] && i == current_user.bgold_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.sgold_x[floor] && i == current_user.sgold_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                }
                else if (current_user.floors[floor][i][j] == 'f') {
                    current_user.check[floor][i][j] = 1;
                    if (j == current_user.nfood_x[floor] && i == current_user.nfood_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                    if (j == current_user.efood_x[floor] && i == current_user.efood_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.mfood_x[floor] && i == current_user.mfood_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.sfood_x[floor] && i == current_user.sfood_y[floor]) {
                        attron(COLOR_PAIR(3));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(3));
                    }
                }
                else if (current_user.floors[floor][i][j] == '_') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '|') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'O') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '<') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '>') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '+') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }  
                else if (current_user.floors[floor][i][j] == 'D') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'F') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'G') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'S') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'U') {
                    current_user.check[floor][i][j] = 1;
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }  
            }
        }
    }

}

int random_generator_len() {
    return rand() % 5 + 4;
}

void create_room(Room *rooms, int count, int index) {

    Room new_room;
    new_room.len1 = 1.5 * random_generator_len();
    new_room.len2 = 3 * random_generator_len(); 

    int row, col;

    if (count == 0) {
        row = 0;
        col = 0;
    }
    else if (count == 1) {
        row = 0;
        col = 1;
    }
    else if (count == 2) {
        row = 0;
        col = 2;
    }
    else if (count == 3) {
        row = 1;
        col = 2;
    }
    else if (count == 4) {
        row = 1;
        col = 1;
    }
    else if (count == 5) {
        row = 1;
        col = 0;
    }

    int start_x = ((COLS - 40) / 3) * col;  
    int end_x = ((COLS - 40) / 3) * (col + 1);  
    int start_y = (LINES / 2) * row;           
    int end_y = (LINES / 2) * (row + 1);  

    int at_least_2 = 2; 
    int max_len_x = (end_x - start_x) - new_room.len2 - at_least_2 * 2;
    int max_len_y = (end_y - start_y) - new_room.len1 - at_least_2 * 2;

    new_room.center.x = start_x + at_least_2 + rand() % max_len_x;
    new_room.center.y = start_y + at_least_2 + rand() % max_len_y;

    if (new_room.center.x - new_room.len2 / 2 < start_x + at_least_2) {
        new_room.center.x = start_x + new_room.len2 / 2 + at_least_2;
    }
    if (new_room.center.y - new_room.len1 / 2 < start_y + at_least_2) {
        new_room.center.y = start_y + new_room.len1 / 2 + at_least_2;
    }
    if (new_room.center.x + new_room.len2 / 2 > end_x - at_least_2) {
        new_room.center.x = end_x - new_room.len2 / 2 - at_least_2;
    }
    if (new_room.center.y + new_room.len1 / 2 > end_y - at_least_2) {
        new_room.center.y = end_y - new_room.len1 / 2 - at_least_2;
    }

    rooms[count] = new_room;
    if (index == 0 || index == 1 || index == 2) {
        draw_regular_room(new_room);
    }
    else if (index == 3 || index == 4) {
        draw_enchant_room(new_room);
    }
    else {
        draw_night_mare_room(new_room);
    }

}

void move_character(int *x, int *y, int ch) {

    chtype cell1 = mvinch(*y - 1, *x + 1);
    char character1 = cell1 & A_CHARTEXT;
    chtype cell2 = mvinch(*y, *x + 1);
    char character2 = cell2 & A_CHARTEXT;
    chtype cell3 = mvinch(*y + 1, *x + 1);
    char character3 = cell3 & A_CHARTEXT;
    chtype cell4 = mvinch(*y + 1, *x);
    char character4 = cell4 & A_CHARTEXT;
    chtype cell5 = mvinch(*y + 1, *x - 1);
    char character5 = cell5 & A_CHARTEXT;
    chtype cell6 = mvinch(*y, *x - 1);
    char character6 = cell6 & A_CHARTEXT;
    chtype cell7 = mvinch(*y - 1, *x - 1);
    char character7 = cell7 & A_CHARTEXT;
    chtype cell8 = mvinch(*y - 1, *x);
    char character8 = cell8 & A_CHARTEXT;
    if (((character1 == 'D') || (character1== 'F') || (character1 == 'G') || (character1 == 'S') || (character1 == 'U'))
    || ((character2 == 'D') || (character2 == 'F') || (character2 == 'G') || (character2 == 'S') || (character2 == 'U'))
    || ((character3 == 'D') || (character3 == 'F') || (character3 == 'G') || (character3 == 'S') || (character3 == 'U'))
    || ((character4 == 'D') || (character4 == 'F') || (character4 == 'G') || (character4 == 'S') || (character4 == 'U'))
    || ((character5 == 'D') || (character5 == 'F') || (character5 == 'G') || (character5 == 'S') || (character5 == 'U'))
    || ((character6 == 'D') || (character6 == 'F') || (character6 == 'G') || (character6 == 'S') || (character6 == 'U'))
    || ((character7 == 'D') || (character7 == 'F') || (character7 == 'G') || (character7 == 'S') || (character7 == 'U'))
    || ((character8 == 'D') || (character8 == 'F') || (character8 == 'G') || (character8 == 'S') || (character8 == 'U'))) {
        current_user.hearts--;
        time(&itime);
        hitted_by_enemy();
    }
    show_hearts();

    current_user.hunger--;
    current_user.weariness++;
    if (current_user.hunger <= 0) {
        game_over();
        return;
    }
    else if (current_user.hunger < 100) {
        if (current_user.weariness >= 50) {
            if (current_user.hearts > 1) {
                current_user.hearts--;
            }
            else if (current_user.hearts == 1) {
                game_over();
                return;
            }
            show_hearts();
            current_user.weariness = 0;
        }
    }
    show_hunger();
    static char previous_char = '.';
    static int previous_color_pair = 0;

    int new_x = *x;
    int new_y = *y;
    current_user.check[current_user.current_floor - 1][new_y][new_x] = 1;

    if (ch == 'f') {

        int direction = getch();
        while (1) {
            int next_x = new_x;
            int next_y = new_y;

            switch (direction) {
                case 'w':
                    next_y--;
                    break;
                case 's':
                    next_y++;
                    break;
                case 'a':
                    next_x--;
                    break;
                case 'd':
                    next_x++;
                    break;
                default:
                    return;
            }

            char next_char = mvinch(next_y, next_x) & A_CHARTEXT;

            if (next_char == '#') {
                current_user.check[current_user.current_floor - 1][next_y][next_x] = 1;
                attron(COLOR_PAIR(2));
                mvaddch(next_y, next_x, '#');
                attroff(COLOR_PAIR(2));
            }
            else if (next_char == '+') {
                show_room(&next_x, &next_y, current_user.current_floor);
                current_user.check[current_user.current_floor - 1][next_y][next_x] = 1;
                attron(COLOR_PAIR(2));
                mvaddch(next_y, next_x, '+');
                attroff(COLOR_PAIR(2));
            }

            if (next_char == '|' || next_char == '_' || next_char == 'O' || next_char == ' ') {
                break;
            }
            new_x = next_x;
            new_y = next_y;
        }

    }

    switch (ch) {
        case 'w':
            new_y--;
            if (current_user.floors[current_user.current_floor - 1][new_y][new_x] != '_'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'O'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'D'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'F'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'G'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'S'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'U') {
                show_room(&new_x, &new_y, current_user.current_floor);
            } 
            break;
        case 's':
            new_y++;
            if (current_user.floors[current_user.current_floor - 1][new_y][new_x] != '_'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'O'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'D'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'F'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'G'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'S'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'U') {
                show_room(&new_x, &new_y, current_user.current_floor);
            } 
            break;
        case 'a':
            new_x--;
            if (current_user.floors[current_user.current_floor - 1][new_y][new_x] != '|'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'O'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'D'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'F'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'G'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'S'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'U') {
                show_room(&new_x, &new_y, current_user.current_floor);
            } 
            break;
        case 'd':
            new_x++;
            if (current_user.floors[current_user.current_floor - 1][new_y][new_x] != '|'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'O'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'D'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'F'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'G'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'S'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'U') {
                show_room(&new_x, &new_y, current_user.current_floor);
            } 
            break;
        case 'q':
            new_x--;
            new_y--;
            if (current_user.floors[current_user.current_floor - 1][new_y][new_x] != '_'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != '|'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'O'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'D'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'F'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'G'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'S'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'U') {
                show_room(&new_x, &new_y, current_user.current_floor);
            } 
            break;
        case 'e':
            new_x++;
            new_y--;
            if (current_user.floors[current_user.current_floor - 1][new_y][new_x] != '_'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != '|'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'O'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'D'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'F'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'G'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'S'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'U') {
                show_room(&new_x, &new_y, current_user.current_floor);
            } 
            break;
        case 'z':
            new_x--;
            new_y++;
            if (current_user.floors[current_user.current_floor - 1][new_y][new_x] != '_'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != '|'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'O'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'D'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'F'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'G'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'S'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'U') {
                show_room(&new_x, &new_y, current_user.current_floor);
            } 
            break;
        case 'c':
            new_x++;
            new_y++;
            if (current_user.floors[current_user.current_floor - 1][new_y][new_x] != '_'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != '|'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'O'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'D'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'F'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'G'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'S'
            && current_user.floors[current_user.current_floor - 1][new_y][new_x] != 'U') {
                show_room(&new_x, &new_y, current_user.current_floor);
            } 
            break; 
        case 'i':
            time(&itime);
            show_guns();
            break;
        case 'o':
            time(&itime);
            show_foods();
            break;
        case 't':
            time(&itime);
            show_spells();
            break;
        case 'g':
            time(&itime);
            show_golds();
            break;
        case 'm':
            if (current_user.current_floor == 5) {
                time(&itime);
                gang_room_press_m();
            }
            else {
                save_map(current_user.current_floor);
                press_m();
                int ch = getch();
                if (ch == 'm') {
                    press_m_baa();
                }
            }
            break;
        case ' ':
            using_gun(&new_x, &new_y);
            while (1) {
                int ch = getch();
                if (ch == ' ') {
                    using_gun(&new_x, &new_y);
                }
                else {
                    break;
                }
            }
            break;
        case '\n': 
            if (previous_char == 'R') {
                save_map(current_user.current_floor);
                mvaddch(*y, *x, '.'); 
                previous_char = '.';
                gang_room();
                return;
            }
            if (previous_char == '<' && (current_user.current_floor == 1
            || current_user.current_floor == 2 || current_user.current_floor == 3)) {
                if (current_user.flog[current_user.current_floor] == 0) {
                    save_map(current_user.current_floor);
                    mvaddch(*y, *x, '.'); 
                    previous_char = '.';
                    new_floor();
                    return;
                }
                else if (current_user.flog[current_user.current_floor] == 1) {
                    save_map(current_user.current_floor);
                    mvaddch(*y, *x, '>'); 
                    previous_char = '>';
                    go_to_floor();
                    return;
                }
            }
            else if (previous_char == '<' && current_user.current_floor == 4) {
                time(&itime);
                floor_4_warning();
            }
            if (previous_char == '>' && (current_user.current_floor == 2
            || current_user.current_floor == 3 || current_user.current_floor == 4)) {
                save_map(current_user.current_floor);
                mvaddch(*y, *x, '<'); 
                previous_char = '<';
                current_user.current_floor--;
                back_to_floor();
                return;
            }
            else if (previous_char == '>' && current_user.current_floor == 1) {
                time(&itime);
                floor_1_warning();
            }
            if (current_user.night_mare_room_number[current_user.current_floor - 1] == 0) {
                if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                    break;
                }
            }
            else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 1) {
                if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                    break;
                }
            }
            else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 2) {
                if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                    break;
                }
            }
            else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 5) {
                if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                    break;
                }
            }
            else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 4) {
                if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                    break;
                }
            }
            else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 3) {
                if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                    break;
                }
            }
            if (previous_char == 'g') {
                if (*x == current_user.mace_x[current_user.current_floor - 1] && *y == current_user.mace_y[current_user.current_floor - 1]) {
                    //current_user.number_of_maces++;
                    current_user.mace_x[current_user.current_floor - 1] = -1;
                    current_user.mace_y[current_user.current_floor - 1] = -1;
                    previous_char = '.';
                    attron(COLOR_PAIR(6));
                    mvaddch(*y, *x, 'g');
                    attroff(COLOR_PAIR(6));
                    time(&itime);
                    mace_warning();
                }
                if (*x == current_user.dagger_x[current_user.current_floor - 1] && *y == current_user.dagger_y[current_user.current_floor - 1]) {
                    if (current_user.gun_dropped[current_user.current_floor - 1][*y][*x] == 1) {
                        current_user.number_of_daggers++;
                    }
                    else if (current_user.gun_dropped[current_user.current_floor - 1][*y][*x] == 0) {
                        current_user.number_of_daggers += 10;
                    }
                    current_user.dagger_x[current_user.current_floor - 1] = -2;
                    current_user.dagger_y[current_user.current_floor - 1] = -2;
                    previous_char = '.';
                    mvaddch(*y, *x, '.');
                }
                if (*x == current_user.wand_x[current_user.current_floor - 1] && *y == current_user.wand_y[current_user.current_floor - 1]) {
                    if (current_user.gun_dropped[current_user.current_floor - 1][*y][*x] == 1) {
                        current_user.number_of_magic_wands++;
                    }
                    else if (current_user.gun_dropped[current_user.current_floor - 1][*y][*x] == 0) {
                        current_user.number_of_magic_wands += 8;
                    }
                    current_user.wand_x[current_user.current_floor - 1] = -3;
                    current_user.wand_y[current_user.current_floor - 1] = -3;
                    previous_char = '.';
                    mvaddch(*y, *x, '.');
                }
                if (*x == current_user.arrow_x[current_user.current_floor - 1] && *y == current_user.arrow_y[current_user.current_floor - 1]) {
                    if (current_user.gun_dropped[current_user.current_floor - 1][*y][*x] == 1) {
                        current_user.number_of_normal_arrows++;
                    }
                    else if (current_user.gun_dropped[current_user.current_floor - 1][*y][*x] == 0) {
                        current_user.number_of_normal_arrows += 20;
                    }
                    current_user.arrow_x[current_user.current_floor - 1] = -4;
                    current_user.arrow_y[current_user.current_floor - 1] = -4;
                    previous_char = '.';
                    mvaddch(*y, *x, '.');
                }
                if (*x == current_user.sword_x[current_user.current_floor - 1] && *y == current_user.sword_y[current_user.current_floor - 1]) {
                    if (current_user.number_of_swords == 0) {
                        current_user.number_of_swords++;
                    }
                    current_user.sword_x[current_user.current_floor - 1] = -5;
                    current_user.sword_y[current_user.current_floor - 1] = -5;
                    previous_char = '.';
                    mvaddch(*y, *x, '.');
                }
            }
            if (previous_char == 's') {
                if (current_user.current_floor == 5) {
                    previous_char = '.';
                    mvaddch(*y, *x, '.');
                }
                else {
                    if (*x == current_user.hspell_x[current_user.current_floor - 1] && *y == current_user.hspell_y[current_user.current_floor - 1]) {
                        current_user.hearts++;
                        current_user.number_of_health_spells++;
                        current_user.hspell_x[current_user.current_floor - 1] = -6;
                        current_user.hspell_y[current_user.current_floor - 1] = -6;
                        previous_char = '.';
                        mvaddch(*y, *x, '.');
                    }
                    if (*x == current_user.sspell_x[current_user.current_floor - 1] && *y == current_user.sspell_y[current_user.current_floor - 1]) {
                        current_user.number_of_speed_spells++;
                        current_user.sspell_x[current_user.current_floor - 1] = -7;
                        current_user.sspell_y[current_user.current_floor - 1] = -7;
                        previous_char = '.';
                        mvaddch(*y, *x, '.');
                    }
                    if (*x == current_user.dspell_x[current_user.current_floor - 1] && *y == current_user.dspell_y[current_user.current_floor - 1]) {
                        current_user.number_of_damage_spells++;
                        current_user.dspell_x[current_user.current_floor - 1] = -8;
                        current_user.dspell_y[current_user.current_floor - 1] = -8;
                        previous_char = '.';
                        mvaddch(*y, *x, '.');
                    }
                }
            }
            if (previous_char == '*') {
                if (current_user.current_floor == 5) {
                    return;
                }
                else {
                    if (*x == current_user.ngold_x[current_user.current_floor - 1] && *y == current_user.ngold_y[current_user.current_floor - 1]) {
                        current_user.number_of_normal_golds++;
                        current_user.ngold_x[current_user.current_floor - 1] = -9;
                        current_user.ngold_y[current_user.current_floor - 1] = -9;
                        previous_char = '.';
                        mvaddch(*y, *x, '.');
                    }
                    if (*x == current_user.bgold_x[current_user.current_floor - 1] && *y == current_user.bgold_y[current_user.current_floor - 1]) {
                        current_user.number_of_black_golds++;
                        current_user.bgold_x[current_user.current_floor - 1] = -10;
                        current_user.bgold_y[current_user.current_floor - 1] = -10;
                        previous_char = '.';
                        mvaddch(*y, *x, '.');
                    }
                    if (*x == current_user.sgold_x[current_user.current_floor - 1] && *y == current_user.sgold_y[current_user.current_floor - 1]) {
                        current_user.number_of_special_golds++;
                        current_user.sgold_x[current_user.current_floor - 1] = -11;
                        current_user.sgold_y[current_user.current_floor - 1] = -11;
                        previous_char = '.';
                        mvaddch(*y, *x, '.');
                    }
                }
            }
            if (previous_char == 'f') {
                if (*x == current_user.nfood_x[current_user.current_floor - 1] && *y == current_user.nfood_y[current_user.current_floor - 1]) {
                    current_user.number_of_normal_foods++;
                    current_user.hunger += 5;
                    time(&itime);
                    show_eat_nfood();
                    current_user.nfood_x[current_user.current_floor - 1] = -12;
                    current_user.nfood_y[current_user.current_floor - 1] = -12;
                    previous_char = '.';
                    mvaddch(*y, *x, '.');
                }
                if (*x == current_user.efood_x[current_user.current_floor - 1] && *y == current_user.efood_y[current_user.current_floor - 1]) {
                    current_user.number_of_excellent_foods++;
                    current_user.hunger += 10;
                    time(&itime);
                    show_eat_efood();
                    current_user.efood_x[current_user.current_floor - 1] = -13;
                    current_user.efood_x[current_user.current_floor - 1] = -13;
                    previous_char = '.';
                    mvaddch(*y, *x, '.');
                }
                if (*x == current_user.mfood_x[current_user.current_floor - 1] && *y == current_user.mfood_y[current_user.current_floor - 1]) {
                    current_user.number_of_magical_foods++;
                    current_user.hunger += 10;
                    time(&itime);
                    show_eat_mfood();
                    current_user.mfood_x[current_user.current_floor - 1] = -14;
                    current_user.mfood_y[current_user.current_floor - 1] = -14;
                    previous_char = '.';
                    mvaddch(*y, *x, '.');
                }
                if (*x == current_user.sfood_x[current_user.current_floor - 1] && *y == current_user.sfood_y[current_user.current_floor - 1]) {
                    current_user.number_of_spoiled_foods++;
                    current_user.hunger -= 10;
                    time(&itime);
                    show_eat_sfood();
                    current_user.sfood_x[current_user.current_floor - 1] = -15;
                    current_user.sfood_y[current_user.current_floor - 1] = -15;
                    previous_char = '.';
                    mvaddch(*y, *x, '.');
                }
            }
            break;
        case 27:
            if (current_user.current_floor <= 4) {
                save_map(current_user.current_floor);
                clear();
                pre_game_menu();
            }
            else if (current_user.current_floor == 5) {
                game_over();
            }
            break;
    }

    char current_char = mvinch(new_y, new_x) & A_CHARTEXT;
    int current_color_pair = mvinch(new_y, new_x) & A_COLOR;

    if ((current_char == '.' || current_char == '#' || current_char == '+' || current_char == '<'
    || current_char == '>' || current_char == 'g' || current_char == 's' || current_char == '*'
    || current_char == 'f' || current_char == 'R') && current_char != 'O' && current_char != 'D'
    && current_char != 'F' && current_char != 'G' && current_char != 'S' && current_char != 'U') {
        if (previous_char == '.') {
            if (current_user.current_floor == 5) {
                attron(COLOR_PAIR(5));
            }
            else {
                if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                    if (current_user.regular_room_number[current_user.current_floor - 1][0] == 0
                    || current_user.regular_room_number[current_user.current_floor - 1][1] == 0
                    || current_user.regular_room_number[current_user.current_floor - 1][2] == 0) {
                        color_pair_for_dot = 4;
                    }
                    else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 0
                    || current_user.enchant_room_number[current_user.current_floor - 1][1] == 0) {
                        color_pair_for_dot = 7;
                    }
                    else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 0) {
                        color_pair_for_dot = 6;
                    }
                }
                else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                    if (current_user.regular_room_number[current_user.current_floor - 1][0] == 1
                    || current_user.regular_room_number[current_user.current_floor - 1][1] == 1
                    || current_user.regular_room_number[current_user.current_floor - 1][2] == 1) {
                        color_pair_for_dot = 4;
                    }
                    else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 1
                    || current_user.enchant_room_number[current_user.current_floor - 1][1] == 1) {
                        color_pair_for_dot = 7;
                    }
                    else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 1) {
                        color_pair_for_dot = 6;
                    }
                }
                else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                    if (current_user.regular_room_number[current_user.current_floor - 1][0] == 2
                    || current_user.regular_room_number[current_user.current_floor - 1][1] == 2
                    || current_user.regular_room_number[current_user.current_floor - 1][2] == 2) {
                        color_pair_for_dot = 4;
                    }
                    else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 2
                    || current_user.enchant_room_number[current_user.current_floor - 1][1] == 2) {
                        color_pair_for_dot = 7;
                    }
                    else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 2) {
                        color_pair_for_dot = 6;
                    }
                }
                else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                    if (current_user.regular_room_number[current_user.current_floor - 1][0] == 5
                    || current_user.regular_room_number[current_user.current_floor - 1][1] == 5
                    || current_user.regular_room_number[current_user.current_floor - 1][2] == 5) {
                        color_pair_for_dot = 4;
                    }
                    else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 5
                    || current_user.enchant_room_number[current_user.current_floor - 1][1] == 5) {
                        color_pair_for_dot = 7;
                    }
                    else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 5) {
                        color_pair_for_dot = 6;
                    }
                }
                else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                    if (current_user.regular_room_number[current_user.current_floor - 1][0] == 4
                    || current_user.regular_room_number[current_user.current_floor - 1][1] == 4
                    || current_user.regular_room_number[current_user.current_floor - 1][2] == 4) {
                        color_pair_for_dot = 4;
                    }
                    else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 4
                    || current_user.enchant_room_number[current_user.current_floor - 1][1] == 4) {
                        color_pair_for_dot = 7;
                    }
                    else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 4) {
                        color_pair_for_dot = 6;
                    }
                }
                else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                    if (current_user.regular_room_number[current_user.current_floor - 1][0] == 3
                    || current_user.regular_room_number[current_user.current_floor - 1][1] == 3
                    || current_user.regular_room_number[current_user.current_floor - 1][2] == 3) {
                        color_pair_for_dot = 4;
                    }
                    else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 3
                    || current_user.enchant_room_number[current_user.current_floor - 1][1] == 3) {
                        color_pair_for_dot = 7;
                    }
                    else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 3) {
                        color_pair_for_dot = 6;
                    }
                }
                attron(COLOR_PAIR(color_pair_for_dot));
            }
        }
        else if (previous_char == '#') {
            attron(COLOR_PAIR(2));
        } 
        else if (previous_char == 'R') {
            attron(COLOR_PAIR(6));
        } 
        else if (previous_char == '+') {
            attron(COLOR_PAIR(2));
        } 
        else if (previous_char == 'g') {
            if (*x == current_user.mace_x[current_user.current_floor - 1] && *y == current_user.mace_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(6));
            }
            if (*x == current_user.dagger_x[current_user.current_floor - 1] && *y == current_user.dagger_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(5));
            }
            if (*x == current_user.wand_x[current_user.current_floor - 1] && *y == current_user.wand_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(4));
            }
            if (*x == current_user.arrow_x[current_user.current_floor - 1] && *y == current_user.arrow_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(3));
            }
            if (*x == current_user.sword_x[current_user.current_floor - 1] && *y == current_user.sword_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(7));
            }
        }
        else if (previous_char == 's') {
            if (current_user.current_floor == 5) {
                attron(COLOR_PAIR(6));
            }
            else {
                if (*x == current_user.hspell_x[current_user.current_floor - 1] && *y == current_user.hspell_y[current_user.current_floor - 1]) {
                    attron(COLOR_PAIR(5));
                }
                if (*x == current_user.sspell_x[current_user.current_floor - 1] && *y == current_user.sspell_y[current_user.current_floor - 1]) {
                    attron(COLOR_PAIR(7));
                }
                if (*x == current_user.dspell_x[current_user.current_floor - 1] && *y == current_user.dspell_y[current_user.current_floor - 1]) {
                    attron(COLOR_PAIR(6));
                }
            }
        }
        else if (previous_char == '*') {
            if (current_user.current_floor == 5) {
                attron(COLOR_PAIR(7));
            }
            else {
                if (*x == current_user.ngold_x[current_user.current_floor - 1] && *y == current_user.ngold_y[current_user.current_floor - 1]) {
                    attron(COLOR_PAIR(5));
                }
                if (*x == current_user.bgold_x[current_user.current_floor - 1] && *y == current_user.bgold_y[current_user.current_floor - 1]) {
                    attron(COLOR_PAIR(7));
                }
                if (*x == current_user.sgold_x[current_user.current_floor - 1] && *y == current_user.sgold_y[current_user.current_floor - 1]) {
                    attron(COLOR_PAIR(6));
                }
            }
        }
        else if (previous_char == 'f') {
            if (*x == current_user.nfood_x[current_user.current_floor - 1] && *y == current_user.nfood_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(6));
            }
            if (*x == current_user.efood_x[current_user.current_floor - 1] && *y == current_user.efood_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(5));
            }
            if (*x == current_user.mfood_x[current_user.current_floor - 1] && *y == current_user.mfood_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(7));
            }
            if (*x == current_user.sfood_x[current_user.current_floor - 1] && *y == current_user.sfood_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(3));
            }
        }
        else {
            attron(COLOR_PAIR(previous_color_pair));
        }
        mvaddch(*y, *x, previous_char);
        if (previous_char == '.') {
            if (current_user.current_floor == 5) {
                attroff(COLOR_PAIR(5));
            }
            else {
                if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                    if (current_user.regular_room_number[current_user.current_floor - 1][0] == 0
                    || current_user.regular_room_number[current_user.current_floor - 1][1] == 0
                    || current_user.regular_room_number[current_user.current_floor - 1][2] == 0) {
                        color_pair_for_dot = 4;
                    }
                    else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 0
                    || current_user.enchant_room_number[current_user.current_floor - 1][1] == 0) {
                        color_pair_for_dot = 7;
                    }
                    else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 0) {
                        color_pair_for_dot = 6;
                    }
                }
                else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                    if (current_user.regular_room_number[current_user.current_floor - 1][0] == 1
                    || current_user.regular_room_number[current_user.current_floor - 1][1] == 1
                    || current_user.regular_room_number[current_user.current_floor - 1][2] == 1) {
                        color_pair_for_dot = 4;
                    }
                    else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 1
                    || current_user.enchant_room_number[current_user.current_floor - 1][1] == 1) {
                        color_pair_for_dot = 7;
                    }
                    else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 1) {
                        color_pair_for_dot = 6;
                    }
                }
                else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                    if (current_user.regular_room_number[current_user.current_floor - 1][0] == 2
                    || current_user.regular_room_number[current_user.current_floor - 1][1] == 2
                    || current_user.regular_room_number[current_user.current_floor - 1][2] == 2) {
                        color_pair_for_dot = 4;
                    }
                    else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 2
                    || current_user.enchant_room_number[current_user.current_floor - 1][1] == 2) {
                        color_pair_for_dot = 7;
                    }
                    else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 2) {
                        color_pair_for_dot = 6;
                    }
                }
                else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                    if (current_user.regular_room_number[current_user.current_floor - 1][0] == 5
                    || current_user.regular_room_number[current_user.current_floor - 1][1] == 5
                    || current_user.regular_room_number[current_user.current_floor - 1][2] == 5) {
                        color_pair_for_dot = 4;
                    }
                    else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 5
                    || current_user.enchant_room_number[current_user.current_floor - 1][1] == 5) {
                        color_pair_for_dot = 7;
                    }
                    else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 5) {
                        color_pair_for_dot = 6;
                    }
                }
                else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                    if (current_user.regular_room_number[current_user.current_floor - 1][0] == 4
                    || current_user.regular_room_number[current_user.current_floor - 1][1] == 4
                    || current_user.regular_room_number[current_user.current_floor - 1][2] == 4) {
                        color_pair_for_dot = 4;
                    }
                    else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 4
                    || current_user.enchant_room_number[current_user.current_floor - 1][1] == 4) {
                        color_pair_for_dot = 7;
                    }
                    else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 4) {
                        color_pair_for_dot = 6;
                    }
                }
                else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                    if (current_user.regular_room_number[current_user.current_floor - 1][0] == 3
                    || current_user.regular_room_number[current_user.current_floor - 1][1] == 3
                    || current_user.regular_room_number[current_user.current_floor - 1][2] == 3) {
                        color_pair_for_dot = 4;
                    }
                    else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 3
                    || current_user.enchant_room_number[current_user.current_floor - 1][1] == 3) {
                        color_pair_for_dot = 7;
                    }
                    else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 3) {
                        color_pair_for_dot = 6;
                    }
                }
                attroff(COLOR_PAIR(color_pair_for_dot));
            }
        } 
        else if (previous_char == '#') {
            attroff(COLOR_PAIR(2));
        } 
        else if (previous_char == 'R') {
            attron(COLOR_PAIR(6));
        } 
        else if (previous_char == '+') {
            attroff(COLOR_PAIR(2));
        } 
        else if (previous_char == 'g') {
            if (*x == current_user.mace_x[current_user.current_floor - 1] && *y == current_user.mace_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(6));
            }
            if (*x == current_user.dagger_x[current_user.current_floor - 1] && *y == current_user.dagger_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(5));
            }
            if (*x == current_user.wand_x[current_user.current_floor - 1] && *y == current_user.wand_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(4));
            }
            if (*x == current_user.arrow_x[current_user.current_floor - 1] && *y == current_user.arrow_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(3));
            }
            if (*x == current_user.sword_x[current_user.current_floor - 1] && *y == current_user.sword_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(7));
            }
        }
        else if (previous_char == 's') {
            if (current_user.current_floor == 5) {
                attroff(COLOR_PAIR(6));
            }
            else {
                if (*x == current_user.hspell_x[current_user.current_floor - 1] && *y == current_user.hspell_y[current_user.current_floor - 1]) {
                    attroff(COLOR_PAIR(5));
                }
                if (*x == current_user.sspell_x[current_user.current_floor - 1] && *y == current_user.sspell_y[current_user.current_floor - 1]) {
                    attroff(COLOR_PAIR(7));
                }
                if (*x == current_user.dspell_x[current_user.current_floor - 1] && *y == current_user.dspell_y[current_user.current_floor - 1]) {
                    attroff(COLOR_PAIR(6));
                }
            }
        }
        else if (previous_char == '*') {
            if (current_user.current_floor == 5) {
                attroff(COLOR_PAIR(7));
            }
            else {
                if (*x == current_user.ngold_x[current_user.current_floor - 1] && *y == current_user.ngold_y[current_user.current_floor - 1]) {
                    attroff(COLOR_PAIR(5));
                }
                if (*x == current_user.bgold_x[current_user.current_floor - 1] && *y == current_user.bgold_y[current_user.current_floor - 1]) {
                    attroff(COLOR_PAIR(7));
                }
                if (*x == current_user.sgold_x[current_user.current_floor - 1] && *y == current_user.sgold_y[current_user.current_floor - 1]) {
                    attroff(COLOR_PAIR(6));
                }
            }
        }
        else if (previous_char == 'f') {
            if (*x == current_user.nfood_x[current_user.current_floor - 1] && *y == current_user.nfood_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(6));
            }
            if (*x == current_user.efood_x[current_user.current_floor - 1] && *y == current_user.efood_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(5));
            }
            if (*x == current_user.mfood_x[current_user.current_floor - 1] && *y == current_user.mfood_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(7));
            }
            if (*x == current_user.sfood_x[current_user.current_floor - 1] && *y == current_user.sfood_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(3));
            }
        }
        else {
            attroff(COLOR_PAIR(previous_color_pair));
        }

        previous_char = current_char;
        previous_color_pair = current_color_pair;

        *x = new_x;
        *y = new_y;

        attron(COLOR_PAIR(color_pair_of_h) | A_BOLD);
        mvaddch(*y, *x, 'H');
        attroff(COLOR_PAIR(color_pair_of_h) | A_BOLD);
    }
    
}

void move_D(int *x, int *y, int *x_D, int *y_D) {

    chtype hash_char_1 = mvinch(*y, *x + 1) & A_CHARTEXT;
    chtype hash_char_2 = mvinch(*y + 1, *x) & A_CHARTEXT;
    chtype hash_char_3 = mvinch(*y + 1, *x + 1) & A_CHARTEXT;
    chtype hash_char_4 = mvinch(*y + 1, *x - 1) & A_CHARTEXT;
    chtype hash_char_5 = mvinch(*y, *x - 1) & A_CHARTEXT;
    chtype hash_char_6 = mvinch(*y - 1, *x) & A_CHARTEXT;
    chtype hash_char_7 = mvinch(*y - 1, *x - 1) & A_CHARTEXT;
    chtype hash_char_8 = mvinch(*y - 1, *x + 1) & A_CHARTEXT;
    if (hash_char_1 == '#' || hash_char_2 == '#'
    || hash_char_3 == '#' || hash_char_4 == '#'
    || hash_char_5 == '#' || hash_char_6 == '#'
    || hash_char_7 == '#' || hash_char_8 == '#') {
        return;
    }

    static char previous_char = '.';
    static int previous_color_pair = 0;

    int x_H = *x;
    int y_H = *y;

    int new_x = *x_D;
    int new_y = *y_D;

    if (new_x < x_H) {
        new_x++;
    }
    else if (new_x > x_H) {
        new_x--;
    }
    else if (new_x == x_H) {
        if (new_y > y_H) {
            new_y--;
        }
        else if (new_y < y_H) {
            new_y++;
        }
    }

    char current_char = mvinch(new_y, new_x) & A_CHARTEXT;
    int current_color_pair = mvinch(new_y, new_x) & A_COLOR;

    if ((current_char == '.' || current_char == '#' || current_char == '+' || current_char == '<'
    || current_char == '>' || current_char == 'g' || current_char == 's' || current_char == '*' || current_char == 'R'
    || current_char == 'f') && current_char != 'O') {
        if (previous_char == '.') {
            if (*x_D > 0 && *y_D > 0 && *x_D < (COLS - 40) / 3 && *y_D < LINES / 2) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 0
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 0
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 0) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 0
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 0) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 0) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_D > (COLS - 40) / 3 && *y_D > 0 && *x_D < 2 * (COLS - 40) / 3 && *y_D < LINES / 2) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 1
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 1
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 1) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 1
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 1) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 1) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_D > 2 * (COLS - 40) / 3 && *y_D > 0 && *x_D < (COLS - 40) && *y_D < LINES / 2) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 2
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 2
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 2) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 2
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 2) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 2) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_D > 0 && *y_D > LINES / 2 && *x_D < (COLS - 40) / 3 && *y_D < LINES) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 5
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 5
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 5) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 5
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 5) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 5) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_D > (COLS - 40) / 3 && *y_D > LINES / 2 && *x_D < 2 * (COLS - 40) / 3 && *y_D < LINES) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 4
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 4
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 4) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 4
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 4) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 4) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_D > 2 * (COLS - 40) / 3 && *y_D > LINES / 2 && *x_D < (COLS - 40) && *y_D < LINES) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 3
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 3
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 3) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 3
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 3) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 3) {
                    color_pair_for_dot = 6;
                }
            }
            attron(COLOR_PAIR(color_pair_for_dot));
        }
        else if (previous_char == '#') {
            attron(COLOR_PAIR(2));
        } 
        else if (previous_char == 'R') {
            attron(COLOR_PAIR(6));
        } 
        else if (previous_char == '+') {
            attron(COLOR_PAIR(2));
        } 
        else if (previous_char == 'g') {
            if (*x_D == current_user.mace_x[current_user.current_floor - 1] && *y_D == current_user.mace_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(6));
            }
            if (*x_D == current_user.dagger_x[current_user.current_floor - 1] && *y_D == current_user.dagger_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(5));
            }
            if (*x_D == current_user.wand_x[current_user.current_floor - 1] && *y_D == current_user.wand_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(4));
            }
            if (*x_D == current_user.arrow_x[current_user.current_floor - 1] && *y_D == current_user.arrow_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(3));
            }
            if (*x_D == current_user.sword_x[current_user.current_floor - 1] && *y_D == current_user.sword_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(7));
            }
        }
        else if (previous_char == 's') {
            if (*x_D == current_user.hspell_x[current_user.current_floor - 1] && *y_D == current_user.hspell_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(5));
            }
            if (*x_D == current_user.sspell_x[current_user.current_floor - 1] && *y_D == current_user.sspell_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(7));
            }
            if (*x_D == current_user.dspell_x[current_user.current_floor - 1] && *y_D == current_user.dspell_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(6));
            }
        }
        else if (previous_char == '*') {
            if (*x_D == current_user.ngold_x[current_user.current_floor - 1] && *y_D == current_user.ngold_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(5));
            }
            if (*x_D == current_user.bgold_x[current_user.current_floor - 1] && *y_D == current_user.bgold_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(7));
            }
            if (*x_D == current_user.sgold_x[current_user.current_floor - 1] && *y_D == current_user.sgold_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(6));
            }
        }
        else if (previous_char == 'f') {
            if (*x_D == current_user.nfood_x[current_user.current_floor - 1] && *y_D == current_user.nfood_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(6));
            }
            if (*x_D == current_user.efood_x[current_user.current_floor - 1] && *y_D == current_user.efood_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(5));
            }
            if (*x_D == current_user.mfood_x[current_user.current_floor - 1] && *y_D == current_user.mfood_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(7));
            }
            if (*x_D == current_user.sfood_x[current_user.current_floor - 1] && *y_D == current_user.sfood_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(3));
            }
        }
        else {
            attron(COLOR_PAIR(previous_color_pair));
        }
        mvaddch(*y_D, *x_D, previous_char);
        if (previous_char == '.') {
            if (*x_D > 0 && *y_D > 0 && *x_D < (COLS - 40) / 3 && *y_D < LINES / 2) {
                
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 0
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 0
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 0) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 0
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 0) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 0) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_D > (COLS - 40) / 3 && *y_D > 0 && *x_D < 2 * (COLS - 40) / 3 && *y_D < LINES / 2) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 1
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 1
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 1) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 1
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 1) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 1) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_D > 2 * (COLS - 40) / 3 && *y_D > 0 && *x_D < (COLS - 40) && *y_D < LINES / 2) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 2
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 2
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 2) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 2
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 2) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 2) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_D > 0 && *y_D > LINES / 2 && *x_D < (COLS - 40) / 3 && *y_D < LINES) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 5
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 5
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 5) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 5
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 5) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 5) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_D > (COLS - 40) / 3 && *y_D > LINES / 2 && *x_D < 2 * (COLS - 40) / 3 && *y_D < LINES) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 4
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 4
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 4) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 4
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 4) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 4) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_D > 2 * (COLS - 40) / 3 && *y_D > LINES / 2 && *x_D < (COLS - 40) && *y_D < LINES) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 3
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 3
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 3) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 3
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 3) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 3) {
                    color_pair_for_dot = 6;
                }
            }
            attroff(COLOR_PAIR(color_pair_for_dot));
        } 
        else if (previous_char == '#') {
            attroff(COLOR_PAIR(2));
        }
        else if (previous_char == 'R') {
            attroff(COLOR_PAIR(6));
        }  
        else if (previous_char == '+') {
            attroff(COLOR_PAIR(2));
        } 
        else if (previous_char == 'g') {
            if (*x_D == current_user.mace_x[current_user.current_floor - 1] && *y_D == current_user.mace_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(6));
            }
            if (*x_D == current_user.dagger_x[current_user.current_floor - 1] && *y_D == current_user.dagger_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(5));
            }
            if (*x_D == current_user.wand_x[current_user.current_floor - 1] && *y_D == current_user.wand_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(4));
            }
            if (*x_D == current_user.arrow_x[current_user.current_floor - 1] && *y_D == current_user.arrow_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(3));
            }
            if (*x_D == current_user.sword_x[current_user.current_floor - 1] && *y_D == current_user.sword_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(7));
            }
        }
        else if (previous_char == 's') {
            if (*x_D == current_user.hspell_x[current_user.current_floor - 1] && *y_D == current_user.hspell_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(5));
            }
            if (*x_D == current_user.sspell_x[current_user.current_floor - 1] && *y_D == current_user.sspell_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(7));
            }
            if (*x_D == current_user.dspell_x[current_user.current_floor - 1] && *y_D == current_user.dspell_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(6));
            }
        }
        else if (previous_char == '*') {
            if (*x_D == current_user.ngold_x[current_user.current_floor - 1] && *y_D == current_user.ngold_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(5));
            }
            if (*x_D == current_user.bgold_x[current_user.current_floor - 1] && *y_D == current_user.bgold_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(7));
            }
            if (*x_D == current_user.sgold_x[current_user.current_floor - 1] && *y_D == current_user.sgold_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(6));
            }
        }
        else if (previous_char == 'f') {
            if (*x_D == current_user.nfood_x[current_user.current_floor - 1] && *y_D == current_user.nfood_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(6));
            }
            if (*x_D == current_user.efood_x[current_user.current_floor - 1] && *y_D == current_user.efood_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(5));
            }
            if (*x_D == current_user.mfood_x[current_user.current_floor - 1] && *y_D == current_user.mfood_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(7));
            }
            if (*x_D == current_user.sfood_x[current_user.current_floor - 1] && *y_D == current_user.sfood_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(3));
            }
        }
        else {
            attroff(COLOR_PAIR(previous_color_pair));
        }

        previous_char = current_char;
        previous_color_pair = current_color_pair;

        *x_D = new_x;
        *y_D = new_y;

        attron(COLOR_PAIR(1));
        mvaddch(*y_D, *x_D, 'D');
        attroff(COLOR_PAIR(1));
    }

}

void move_F(int *x, int *y, int *x_F, int *y_F) {

    chtype hash_char_1 = mvinch(*y, *x + 1) & A_CHARTEXT;
    chtype hash_char_2 = mvinch(*y + 1, *x) & A_CHARTEXT;
    chtype hash_char_3 = mvinch(*y + 1, *x + 1) & A_CHARTEXT;
    chtype hash_char_4 = mvinch(*y + 1, *x - 1) & A_CHARTEXT;
    chtype hash_char_5 = mvinch(*y, *x - 1) & A_CHARTEXT;
    chtype hash_char_6 = mvinch(*y - 1, *x) & A_CHARTEXT;
    chtype hash_char_7 = mvinch(*y - 1, *x - 1) & A_CHARTEXT;
    chtype hash_char_8 = mvinch(*y - 1, *x + 1) & A_CHARTEXT;
    if (hash_char_1 == '#' || hash_char_2 == '#'
    || hash_char_3 == '#' || hash_char_4 == '#'
    || hash_char_5 == '#' || hash_char_6 == '#'
    || hash_char_7 == '#' || hash_char_8 == '#') {
        return;
    }

    static char previous_char = '.';
    static int previous_color_pair = 0;

    int x_H = *x;
    int y_H = *y;

    int new_x = *x_F;
    int new_y = *y_F;

    if (new_x < x_H) {
        new_x++;
    }
    else if (new_x > x_H) {
        new_x--;
    }
    else if (new_x == x_H) {
        if (new_y > y_H) {
            new_y--;
        }
        else if (new_y < y_H) {
            new_y++;
        }
    }

    char current_char = mvinch(new_y, new_x) & A_CHARTEXT;
    int current_color_pair = mvinch(new_y, new_x) & A_COLOR;

    if ((current_char == '.' || current_char == '#' || current_char == '+' || current_char == '<' || current_char == 'R'
    || current_char == '>' || current_char == 'g' || current_char == 's' || current_char == '*'
    || current_char == 'f') && current_char != 'O') {
        if (previous_char == '.') {
            if (*x_F > 0 && *y_F > 0 && *x_F < (COLS - 40) / 3 && *y_F < LINES / 2) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 0
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 0
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 0) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 0
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 0) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 0) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_F > (COLS - 40) / 3 && *y_F > 0 && *x_F < 2 * (COLS - 40) / 3 && *y_F < LINES / 2) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 1
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 1
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 1) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 1
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 1) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 1) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_F > 2 * (COLS - 40) / 3 && *y_F > 0 && *x_F < (COLS - 40) && *y_F < LINES / 2) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 2
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 2
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 2) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 2
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 2) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 2) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_F > 0 && *y_F > LINES / 2 && *x_F < (COLS - 40) / 3 && *y_F < LINES) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 5
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 5
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 5) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 5
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 5) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 5) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_F > (COLS - 40) / 3 && *y_F > LINES / 2 && *x_F < 2 * (COLS - 40) / 3 && *y_F < LINES) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 4
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 4
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 4) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 4
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 4) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 4) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_F > 2 * (COLS - 40) / 3 && *y_F > LINES / 2 && *x_F < (COLS - 40) && *y_F < LINES) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 3
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 3
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 3) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 3
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 3) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 3) {
                    color_pair_for_dot = 6;
                }
            }
            attron(COLOR_PAIR(color_pair_for_dot));
        }
        else if (previous_char == '#') {
            attron(COLOR_PAIR(2));
        } 
        else if (previous_char == 'R') {
            attron(COLOR_PAIR(6));
        } 
        else if (previous_char == '+') {
            attron(COLOR_PAIR(2));
        } 
        else if (previous_char == 'g') {
            if (*x_F == current_user.mace_x[current_user.current_floor - 1] && *y_F == current_user.mace_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(6));
            }
            if (*x_F == current_user.dagger_x[current_user.current_floor - 1] && *y_F == current_user.dagger_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(5));
            }
            if (*x_F == current_user.wand_x[current_user.current_floor - 1] && *y_F == current_user.wand_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(4));
            }
            if (*x_F == current_user.arrow_x[current_user.current_floor - 1] && *y_F == current_user.arrow_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(3));
            }
            if (*x_F == current_user.sword_x[current_user.current_floor - 1] && *y_F == current_user.sword_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(7));
            }
        }
        else if (previous_char == 's') {
            if (*x_F == current_user.hspell_x[current_user.current_floor - 1] && *y_F == current_user.hspell_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(5));
            }
            if (*x_F == current_user.sspell_x[current_user.current_floor - 1] && *y_F == current_user.sspell_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(7));
            }
            if (*x_F == current_user.dspell_x[current_user.current_floor - 1] && *y_F == current_user.dspell_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(6));
            }
        }
        else if (previous_char == '*') {
            if (*x_F == current_user.ngold_x[current_user.current_floor - 1] && *y_F == current_user.ngold_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(5));
            }
            if (*x_F == current_user.bgold_x[current_user.current_floor - 1] && *y_F == current_user.bgold_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(7));
            }
            if (*x_F == current_user.sgold_x[current_user.current_floor - 1] && *y_F == current_user.sgold_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(6));
            }
        }
        else if (previous_char == 'f') {
            if (*x_F == current_user.nfood_x[current_user.current_floor - 1] && *y_F == current_user.nfood_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(6));
            }
            if (*x_F == current_user.efood_x[current_user.current_floor - 1] && *y_F == current_user.efood_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(5));
            }
            if (*x_F == current_user.mfood_x[current_user.current_floor - 1] && *y_F == current_user.mfood_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(7));
            }
            if (*x_F == current_user.sfood_x[current_user.current_floor - 1] && *y_F == current_user.sfood_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(3));
            }
        }
        else {
            attron(COLOR_PAIR(previous_color_pair));
        }
        mvaddch(*y_F, *x_F, previous_char);
        if (previous_char == '.') {
            if (*x_F > 0 && *y_F > 0 && *x_F < (COLS - 40) / 3 && *y_F < LINES / 2) {
                
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 0
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 0
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 0) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 0
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 0) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 0) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_F > (COLS - 40) / 3 && *y_F > 0 && *x_F < 2 * (COLS - 40) / 3 && *y_F < LINES / 2) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 1
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 1
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 1) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 1
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 1) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 1) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_F > 2 * (COLS - 40) / 3 && *y_F > 0 && *x_F < (COLS - 40) && *y_F < LINES / 2) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 2
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 2
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 2) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 2
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 2) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 2) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_F > 0 && *y_F > LINES / 2 && *x_F < (COLS - 40) / 3 && *y_F < LINES) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 5
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 5
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 5) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 5
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 5) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 5) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_F > (COLS - 40) / 3 && *y_F > LINES / 2 && *x_F < 2 * (COLS - 40) / 3 && *y_F < LINES) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 4
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 4
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 4) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 4
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 4) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 4) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_F > 2 * (COLS - 40) / 3 && *y_F > LINES / 2 && *x_F < (COLS - 40) && *y_F < LINES) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 3
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 3
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 3) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 3
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 3) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 3) {
                    color_pair_for_dot = 6;
                }
            }
            attroff(COLOR_PAIR(color_pair_for_dot));
        } 
        else if (previous_char == '#') {
            attroff(COLOR_PAIR(2));
        } 
        else if (previous_char == 'R') {
            attroff(COLOR_PAIR(6));
        } 
        else if (previous_char == '+') {
            attroff(COLOR_PAIR(2));
        } 
        else if (previous_char == 'g') {
            if (*x_F == current_user.mace_x[current_user.current_floor - 1] && *y_F == current_user.mace_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(6));
            }
            if (*x_F == current_user.dagger_x[current_user.current_floor - 1] && *y_F == current_user.dagger_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(5));
            }
            if (*x_F == current_user.wand_x[current_user.current_floor - 1] && *y_F == current_user.wand_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(4));
            }
            if (*x_F == current_user.arrow_x[current_user.current_floor - 1] && *y_F == current_user.arrow_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(3));
            }
            if (*x_F == current_user.sword_x[current_user.current_floor - 1] && *y_F == current_user.sword_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(7));
            }
        }
        else if (previous_char == 's') {
            if (*x_F == current_user.hspell_x[current_user.current_floor - 1] && *y_F == current_user.hspell_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(5));
            }
            if (*x_F == current_user.sspell_x[current_user.current_floor - 1] && *y_F == current_user.sspell_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(7));
            }
            if (*x_F == current_user.dspell_x[current_user.current_floor - 1] && *y_F == current_user.dspell_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(6));
            }
        }
        else if (previous_char == '*') {
            if (*x_F == current_user.ngold_x[current_user.current_floor - 1] && *y_F == current_user.ngold_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(5));
            }
            if (*x_F == current_user.bgold_x[current_user.current_floor - 1] && *y_F == current_user.bgold_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(7));
            }
            if (*x_F == current_user.sgold_x[current_user.current_floor - 1] && *y_F == current_user.sgold_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(6));
            }
        }
        else if (previous_char == 'f') {
            if (*x_F == current_user.nfood_x[current_user.current_floor - 1] && *y_F == current_user.nfood_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(6));
            }
            if (*x_F == current_user.efood_x[current_user.current_floor - 1] && *y_F == current_user.efood_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(5));
            }
            if (*x_F == current_user.mfood_x[current_user.current_floor - 1] && *y_F == current_user.mfood_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(7));
            }
            if (*x_F == current_user.sfood_x[current_user.current_floor - 1] && *y_F == current_user.sfood_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(3));
            }
        }
        else {
            attroff(COLOR_PAIR(previous_color_pair));
        }

        previous_char = current_char;
        previous_color_pair = current_color_pair;

        *x_F = new_x;
        *y_F = new_y;

        attron(COLOR_PAIR(1));
        mvaddch(*y_F, *x_F, 'F');
        attroff(COLOR_PAIR(1));
    }

}

void move_G(int *x, int *y, int *x_G, int *y_G) {

    chtype hash_char_1 = mvinch(*y, *x + 1) & A_CHARTEXT;
    chtype hash_char_2 = mvinch(*y + 1, *x) & A_CHARTEXT;
    chtype hash_char_3 = mvinch(*y + 1, *x + 1) & A_CHARTEXT;
    chtype hash_char_4 = mvinch(*y + 1, *x - 1) & A_CHARTEXT;
    chtype hash_char_5 = mvinch(*y, *x - 1) & A_CHARTEXT;
    chtype hash_char_6 = mvinch(*y - 1, *x) & A_CHARTEXT;
    chtype hash_char_7 = mvinch(*y - 1, *x - 1) & A_CHARTEXT;
    chtype hash_char_8 = mvinch(*y - 1, *x + 1) & A_CHARTEXT;
    if (hash_char_1 == '#' || hash_char_2 == '#'
    || hash_char_3 == '#' || hash_char_4 == '#'
    || hash_char_5 == '#' || hash_char_6 == '#'
    || hash_char_7 == '#' || hash_char_8 == '#') {
        return;
    }

    static char previous_char = '.';
    static int previous_color_pair = 0;

    int x_H = *x;
    int y_H = *y;

    int new_x = *x_G;
    int new_y = *y_G;

    if (new_x < x_H) {
        new_x++;
    }
    else if (new_x > x_H) {
        new_x--;
    }
    else if (new_x == x_H) {
        if (new_y > y_H) {
            new_y--;
        }
        else if (new_y < y_H) {
            new_y++;
        }
    }

    char current_char = mvinch(new_y, new_x) & A_CHARTEXT;
    int current_color_pair = mvinch(new_y, new_x) & A_COLOR;

        if ((current_char == '.' || current_char == '#' || current_char == '+' || current_char == '<'
    || current_char == '>' || current_char == 'g' || current_char == 's' || current_char == '*' || current_char == 'R'
    || current_char == 'f') && current_char != 'O') {
        if (previous_char == '.') {
            if (*x_G > 0 && *y_G > 0 && *x_G < (COLS - 40) / 3 && *y_G < LINES / 2) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 0
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 0
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 0) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 0
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 0) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 0) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_G > (COLS - 40) / 3 && *y_G > 0 && *x_G < 2 * (COLS - 40) / 3 && *y_G < LINES / 2) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 1
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 1
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 1) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 1
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 1) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 1) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_G > 2 * (COLS - 40) / 3 && *y_G > 0 && *x_G < (COLS - 40) && *y_G < LINES / 2) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 2
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 2
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 2) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 2
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 2) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 2) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_G > 0 && *y_G > LINES / 2 && *x_G < (COLS - 40) / 3 && *y_G < LINES) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 5
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 5
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 5) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 5
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 5) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 5) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_G > (COLS - 40) / 3 && *y_G > LINES / 2 && *x_G < 2 * (COLS - 40) / 3 && *y_G < LINES) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 4
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 4
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 4) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 4
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 4) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 4) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_G > 2 * (COLS - 40) / 3 && *y_G > LINES / 2 && *x_G < (COLS - 40) && *y_G < LINES) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 3
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 3
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 3) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 3
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 3) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 3) {
                    color_pair_for_dot = 6;
                }
            }
            attron(COLOR_PAIR(color_pair_for_dot));
        }
        else if (previous_char == '#') {
            attron(COLOR_PAIR(2));
        } 
        else if (previous_char == 'R') {
            attron(COLOR_PAIR(6));
        } 
        else if (previous_char == '+') {
            attron(COLOR_PAIR(2));
        } 
        else if (previous_char == 'g') {
            if (*x_G == current_user.mace_x[current_user.current_floor - 1] && *y_G == current_user.mace_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(6));
            }
            if (*x_G == current_user.dagger_x[current_user.current_floor - 1] && *y_G == current_user.dagger_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(5));
            }
            if (*x_G == current_user.wand_x[current_user.current_floor - 1] && *y_G == current_user.wand_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(4));
            }
            if (*x_G == current_user.arrow_x[current_user.current_floor - 1] && *y_G == current_user.arrow_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(3));
            }
            if (*x_G == current_user.sword_x[current_user.current_floor - 1] && *y_G == current_user.sword_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(7));
            }
        }
        else if (previous_char == 's') {
            if (*x_G == current_user.hspell_x[current_user.current_floor - 1] && *y_G == current_user.hspell_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(5));
            }
            if (*x_G == current_user.sspell_x[current_user.current_floor - 1] && *y_G == current_user.sspell_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(7));
            }
            if (*x_G == current_user.dspell_x[current_user.current_floor - 1] && *y_G == current_user.dspell_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(6));
            }
        }
        else if (previous_char == '*') {
            if (*x_G == current_user.ngold_x[current_user.current_floor - 1] && *y_G == current_user.ngold_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(5));
            }
            if (*x_G == current_user.bgold_x[current_user.current_floor - 1] && *y_G == current_user.bgold_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(7));
            }
            if (*x_G == current_user.sgold_x[current_user.current_floor - 1] && *y_G == current_user.sgold_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(6));
            }
        }
        else if (previous_char == 'f') {
            if (*x_G == current_user.nfood_x[current_user.current_floor - 1] && *y_G == current_user.nfood_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(6));
            }
            if (*x_G == current_user.efood_x[current_user.current_floor - 1] && *y_G == current_user.efood_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(5));
            }
            if (*x_G == current_user.mfood_x[current_user.current_floor - 1] && *y_G == current_user.mfood_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(7));
            }
            if (*x_G == current_user.sfood_x[current_user.current_floor - 1] && *y_G == current_user.sfood_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(3));
            }
        }
        else {
            attron(COLOR_PAIR(previous_color_pair));
        }
        mvaddch(*y_G, *x_G, previous_char);
        if (previous_char == '.') {
            if (*x_G > 0 && *y_G > 0 && *x_G < (COLS - 40) / 3 && *y_G < LINES / 2) {
                
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 0
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 0
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 0) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 0
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 0) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 0) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_G > (COLS - 40) / 3 && *y_G > 0 && *x_G < 2 * (COLS - 40) / 3 && *y_G < LINES / 2) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 1
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 1
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 1) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 1
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 1) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 1) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_G > 2 * (COLS - 40) / 3 && *y_G > 0 && *x_G < (COLS - 40) && *y_G < LINES / 2) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 2
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 2
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 2) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 2
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 2) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 2) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_G > 0 && *y_G > LINES / 2 && *x_G < (COLS - 40) / 3 && *y_G < LINES) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 5
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 5
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 5) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 5
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 5) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 5) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_G > (COLS - 40) / 3 && *y_G > LINES / 2 && *x_G < 2 * (COLS - 40) / 3 && *y_G < LINES) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 4
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 4
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 4) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 4
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 4) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 4) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_G > 2 * (COLS - 40) / 3 && *y_G > LINES / 2 && *x_G < (COLS - 40) && *y_G < LINES) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 3
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 3
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 3) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 3
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 3) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 3) {
                    color_pair_for_dot = 6;
                }
            }
            attroff(COLOR_PAIR(color_pair_for_dot));
        } 
        else if (previous_char == '#') {
            attroff(COLOR_PAIR(2));
        } 
        else if (previous_char == 'R') {
            attroff(COLOR_PAIR(6));
        } 
        else if (previous_char == '+') {
            attroff(COLOR_PAIR(2));
        } 
        else if (previous_char == 'g') {
            if (*x_G == current_user.mace_x[current_user.current_floor - 1] && *y_G == current_user.mace_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(6));
            }
            if (*x_G == current_user.dagger_x[current_user.current_floor - 1] && *y_G == current_user.dagger_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(5));
            }
            if (*x_G == current_user.wand_x[current_user.current_floor - 1] && *y_G == current_user.wand_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(4));
            }
            if (*x_G == current_user.arrow_x[current_user.current_floor - 1] && *y_G == current_user.arrow_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(3));
            }
            if (*x_G == current_user.sword_x[current_user.current_floor - 1] && *y_G == current_user.sword_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(7));
            }
        }
        else if (previous_char == 's') {
            if (*x_G == current_user.hspell_x[current_user.current_floor - 1] && *y_G == current_user.hspell_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(5));
            }
            if (*x_G == current_user.sspell_x[current_user.current_floor - 1] && *y_G == current_user.sspell_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(7));
            }
            if (*x_G == current_user.dspell_x[current_user.current_floor - 1] && *y_G == current_user.dspell_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(6));
            }
        }
        else if (previous_char == '*') {
            if (*x_G == current_user.ngold_x[current_user.current_floor - 1] && *y_G == current_user.ngold_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(5));
            }
            if (*x_G == current_user.bgold_x[current_user.current_floor - 1] && *y_G == current_user.bgold_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(7));
            }
            if (*x_G == current_user.sgold_x[current_user.current_floor - 1] && *y_G == current_user.sgold_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(6));
            }
        }
        else if (previous_char == 'f') {
            if (*x_G == current_user.nfood_x[current_user.current_floor - 1] && *y_G == current_user.nfood_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(6));
            }
            if (*x_G == current_user.efood_x[current_user.current_floor - 1] && *y_G == current_user.efood_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(5));
            }
            if (*x_G == current_user.mfood_x[current_user.current_floor - 1] && *y_G == current_user.mfood_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(7));
            }
            if (*x_G == current_user.sfood_x[current_user.current_floor - 1] && *y_G == current_user.sfood_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(3));
            }
        }
        else {
            attroff(COLOR_PAIR(previous_color_pair));
        }

        previous_char = current_char;
        previous_color_pair = current_color_pair;

        *x_G = new_x;
        *y_G = new_y;

        attron(COLOR_PAIR(1));
        mvaddch(*y_G, *x_G, 'G');
        attroff(COLOR_PAIR(1));
    }

}

void move_S(int *x, int *y, int *x_S, int *y_S) {

    chtype hash_char_1 = mvinch(*y, *x + 1) & A_CHARTEXT;
    chtype hash_char_2 = mvinch(*y + 1, *x) & A_CHARTEXT;
    chtype hash_char_3 = mvinch(*y + 1, *x + 1) & A_CHARTEXT;
    chtype hash_char_4 = mvinch(*y + 1, *x - 1) & A_CHARTEXT;
    chtype hash_char_5 = mvinch(*y, *x - 1) & A_CHARTEXT;
    chtype hash_char_6 = mvinch(*y - 1, *x) & A_CHARTEXT;
    chtype hash_char_7 = mvinch(*y - 1, *x - 1) & A_CHARTEXT;
    chtype hash_char_8 = mvinch(*y - 1, *x + 1) & A_CHARTEXT;
    if (hash_char_1 == '#' || hash_char_2 == '#'
    || hash_char_3 == '#' || hash_char_4 == '#'
    || hash_char_5 == '#' || hash_char_6 == '#'
    || hash_char_7 == '#' || hash_char_8 == '#') {
        return;
    }

    static char previous_char = '.';
    static int previous_color_pair = 0;

    int x_H = *x;
    int y_H = *y;

    int new_x = *x_S;
    int new_y = *y_S;

    if (new_x < x_H) {
        new_x++;
    }
    else if (new_x > x_H) {
        new_x--;
    }
    else if (new_x == x_H) {
        if (new_y > y_H) {
            new_y--;
        }
        else if (new_y < y_H) {
            new_y++;
        }
    }

    char current_char = mvinch(new_y, new_x) & A_CHARTEXT;
    int current_color_pair = mvinch(new_y, new_x) & A_COLOR;

        if ((current_char == '.' || current_char == '#' || current_char == '+' || current_char == '<'
    || current_char == '>' || current_char == 'g' || current_char == 's' || current_char == '*' || current_char == 'R'
    || current_char == 'f') && current_char != 'O') {
        if (previous_char == '.') {
            if (*x_S > 0 && *y_S > 0 && *x_S < (COLS - 40) / 3 && *y_S < LINES / 2) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 0
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 0
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 0) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 0
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 0) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 0) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_S > (COLS - 40) / 3 && *y_S > 0 && *x_S < 2 * (COLS - 40) / 3 && *y_S < LINES / 2) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 1
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 1
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 1) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 1
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 1) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 1) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_S > 2 * (COLS - 40) / 3 && *y_S > 0 && *x_S < (COLS - 40) && *y_S < LINES / 2) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 2
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 2
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 2) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 2
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 2) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 2) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_S > 0 && *y_S > LINES / 2 && *x_S < (COLS - 40) / 3 && *y_S < LINES) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 5
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 5
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 5) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 5
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 5) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 5) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_S > (COLS - 40) / 3 && *y_S > LINES / 2 && *x_S < 2 * (COLS - 40) / 3 && *y_S < LINES) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 4
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 4
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 4) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 4
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 4) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 4) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_S > 2 * (COLS - 40) / 3 && *y_S > LINES / 2 && *x_S < (COLS - 40) && *y_S < LINES) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 3
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 3
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 3) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 3
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 3) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 3) {
                    color_pair_for_dot = 6;
                }
            }
            attron(COLOR_PAIR(color_pair_for_dot));
        }
        else if (previous_char == '#') {
            attron(COLOR_PAIR(2));
        } 
        else if (previous_char == 'R') {
            attron(COLOR_PAIR(6));
        } 
        else if (previous_char == '+') {
            attron(COLOR_PAIR(2));
        } 
        else if (previous_char == 'g') {
            if (*x_S == current_user.mace_x[current_user.current_floor - 1] && *y_S == current_user.mace_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(6));
            }
            if (*x_S == current_user.dagger_x[current_user.current_floor - 1] && *y_S == current_user.dagger_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(5));
            }
            if (*x_S == current_user.wand_x[current_user.current_floor - 1] && *y_S == current_user.wand_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(4));
            }
            if (*x_S == current_user.arrow_x[current_user.current_floor - 1] && *y_S == current_user.arrow_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(3));
            }
            if (*x_S == current_user.sword_x[current_user.current_floor - 1] && *y_S == current_user.sword_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(7));
            }
        }
        else if (previous_char == 's') {
            if (*x_S == current_user.hspell_x[current_user.current_floor - 1] && *y_S == current_user.hspell_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(5));
            }
            if (*x_S == current_user.sspell_x[current_user.current_floor - 1] && *y_S == current_user.sspell_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(7));
            }
            if (*x_S == current_user.dspell_x[current_user.current_floor - 1] && *y_S == current_user.dspell_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(6));
            }
        }
        else if (previous_char == '*') {
            if (*x_S == current_user.ngold_x[current_user.current_floor - 1] && *y_S == current_user.ngold_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(5));
            }
            if (*x_S == current_user.bgold_x[current_user.current_floor - 1] && *y_S == current_user.bgold_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(7));
            }
            if (*x_S == current_user.sgold_x[current_user.current_floor - 1] && *y_S == current_user.sgold_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(6));
            }
        }
        else if (previous_char == 'f') {
            if (*x_S == current_user.nfood_x[current_user.current_floor - 1] && *y_S == current_user.nfood_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(6));
            }
            if (*x_S == current_user.efood_x[current_user.current_floor - 1] && *y_S == current_user.efood_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(5));
            }
            if (*x_S == current_user.mfood_x[current_user.current_floor - 1] && *y_S == current_user.mfood_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(7));
            }
            if (*x_S == current_user.sfood_x[current_user.current_floor - 1] && *y_S == current_user.sfood_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(3));
            }
        }
        else {
            attron(COLOR_PAIR(previous_color_pair));
        }
        mvaddch(*y_S, *x_S, previous_char);
        if (previous_char == '.') {
            if (*x_S > 0 && *y_S > 0 && *x_S < (COLS - 40) / 3 && *y_S < LINES / 2) {
                
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 0
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 0
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 0) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 0
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 0) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 0) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_S > (COLS - 40) / 3 && *y_S > 0 && *x_S < 2 * (COLS - 40) / 3 && *y_S < LINES / 2) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 1
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 1
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 1) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 1
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 1) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 1) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_S > 2 * (COLS - 40) / 3 && *y_S > 0 && *x_S < (COLS - 40) && *y_S < LINES / 2) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 2
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 2
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 2) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 2
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 2) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 2) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_S > 0 && *y_S > LINES / 2 && *x_S < (COLS - 40) / 3 && *y_S < LINES) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 5
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 5
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 5) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 5
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 5) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 5) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_S > (COLS - 40) / 3 && *y_S > LINES / 2 && *x_S < 2 * (COLS - 40) / 3 && *y_S < LINES) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 4
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 4
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 4) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 4
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 4) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 4) {
                    color_pair_for_dot = 6;
                }
            }
            else if (*x_S > 2 * (COLS - 40) / 3 && *y_S > LINES / 2 && *x_S < (COLS - 40) && *y_S < LINES) {
                if (current_user.regular_room_number[current_user.current_floor - 1][0] == 3
                || current_user.regular_room_number[current_user.current_floor - 1][1] == 3
                || current_user.regular_room_number[current_user.current_floor - 1][2] == 3) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 3
                || current_user.enchant_room_number[current_user.current_floor - 1][1] == 3) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 3) {
                    color_pair_for_dot = 6;
                }
            }
            attroff(COLOR_PAIR(color_pair_for_dot));
        } 
        else if (previous_char == '#') {
            attroff(COLOR_PAIR(2));
        } 
        else if (previous_char == 'R') {
            attroff(COLOR_PAIR(6));
        }
        else if (previous_char == '+') {
            attroff(COLOR_PAIR(2));
        } 
        else if (previous_char == 'g') {
            if (*x_S == current_user.mace_x[current_user.current_floor - 1] && *y_S == current_user.mace_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(6));
            }
            if (*x_S == current_user.dagger_x[current_user.current_floor - 1] && *y_S == current_user.dagger_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(5));
            }
            if (*x_S == current_user.wand_x[current_user.current_floor - 1] && *y_S == current_user.wand_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(4));
            }
            if (*x_S == current_user.arrow_x[current_user.current_floor - 1] && *y_S == current_user.arrow_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(3));
            }
            if (*x_S == current_user.sword_x[current_user.current_floor - 1] && *y_S == current_user.sword_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(7));
            }
        }
        else if (previous_char == 's') {
            if (*x_S == current_user.hspell_x[current_user.current_floor - 1] && *y_S == current_user.hspell_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(5));
            }
            if (*x_S == current_user.sspell_x[current_user.current_floor - 1] && *y_S == current_user.sspell_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(7));
            }
            if (*x_S == current_user.dspell_x[current_user.current_floor - 1] && *y_S == current_user.dspell_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(6));
            }
        }
        else if (previous_char == '*') {
            if (*x_S == current_user.ngold_x[current_user.current_floor - 1] && *y_S == current_user.ngold_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(5));
            }
            if (*x_S == current_user.bgold_x[current_user.current_floor - 1] && *y_S == current_user.bgold_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(7));
            }
            if (*x_S == current_user.sgold_x[current_user.current_floor - 1] && *y_S == current_user.sgold_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(6));
            }
        }
        else if (previous_char == 'f') {
            if (*x_S == current_user.nfood_x[current_user.current_floor - 1] && *y_S == current_user.nfood_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(6));
            }
            if (*x_S == current_user.efood_x[current_user.current_floor - 1] && *y_S == current_user.efood_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(5));
            }
            if (*x_S == current_user.mfood_x[current_user.current_floor - 1] && *y_S == current_user.mfood_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(7));
            }
            if (*x_S == current_user.sfood_x[current_user.current_floor - 1] && *y_S == current_user.sfood_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(3));
            }
        }
        else {
            attroff(COLOR_PAIR(previous_color_pair));
        }

        previous_char = current_char;
        previous_color_pair = current_color_pair;

        *x_S = new_x;
        *y_S = new_y;

        attron(COLOR_PAIR(1));
        mvaddch(*y_S, *x_S, 'S');
        attroff(COLOR_PAIR(1));
    }

}

void move_U(int *x, int *y, int *x_U, int *y_U) {

    chtype hash_char_1 = mvinch(*y, *x + 1) & A_CHARTEXT;
    chtype hash_char_2 = mvinch(*y + 1, *x) & A_CHARTEXT;
    chtype hash_char_3 = mvinch(*y + 1, *x + 1) & A_CHARTEXT;
    chtype hash_char_4 = mvinch(*y + 1, *x - 1) & A_CHARTEXT;
    chtype hash_char_5 = mvinch(*y, *x - 1) & A_CHARTEXT;
    chtype hash_char_6 = mvinch(*y - 1, *x) & A_CHARTEXT;
    chtype hash_char_7 = mvinch(*y - 1, *x - 1) & A_CHARTEXT;
    chtype hash_char_8 = mvinch(*y - 1, *x + 1) & A_CHARTEXT;
    if (hash_char_1 == '#' || hash_char_2 == '#'
    || hash_char_3 == '#' || hash_char_4 == '#'
    || hash_char_5 == '#' || hash_char_6 == '#'
    || hash_char_7 == '#' || hash_char_8 == '#') {
        return;
    }

    static char previous_char = '.';
    static int previous_color_pair = 0;

    int x_H = *x;
    int y_H = *y;

    int new_x = *x_U;
    int new_y = *y_U;

    if (new_x < x_H) {
        new_x++;
    }
    else if (new_x > x_H) {
        new_x--;
    }
    else if (new_x == x_H) {
        if (new_y > y_H) {
            new_y--;
        }
        else if (new_y < y_H) {
            new_y++;
        }
    }

    char current_char = mvinch(new_y, new_x) & A_CHARTEXT;
    int current_color_pair = mvinch(new_y, new_x) & A_COLOR;

    if ((current_char == '.' || current_char == '#' || current_char == '+' || current_char == '<'
    || current_char == '>' || current_char == 'g' || current_char == 's' || current_char == '*' || current_char == 'R'
    || current_char == 'f') && current_char != 'O') {
        if (previous_char == '.') {
            if (current_user.current_floor == 5) {
                attron(COLOR_PAIR(5));
            }
            else {
                if (*x_U > 0 && *y_U > 0 && *x_U < (COLS - 40) / 3 && *y_U < LINES / 2) {
                    if (current_user.regular_room_number[current_user.current_floor - 1][0] == 0
                    || current_user.regular_room_number[current_user.current_floor - 1][1] == 0
                    || current_user.regular_room_number[current_user.current_floor - 1][2] == 0) {
                        color_pair_for_dot = 4;
                    }
                    else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 0
                    || current_user.enchant_room_number[current_user.current_floor - 1][1] == 0) {
                        color_pair_for_dot = 7;
                    }
                    else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 0) {
                        color_pair_for_dot = 6;
                    }
                }
                else if (*x_U > (COLS - 40) / 3 && *y_U > 0 && *x_U < 2 * (COLS - 40) / 3 && *y_U < LINES / 2) {
                    if (current_user.regular_room_number[current_user.current_floor - 1][0] == 1
                    || current_user.regular_room_number[current_user.current_floor - 1][1] == 1
                    || current_user.regular_room_number[current_user.current_floor - 1][2] == 1) {
                        color_pair_for_dot = 4;
                    }
                    else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 1
                    || current_user.enchant_room_number[current_user.current_floor - 1][1] == 1) {
                        color_pair_for_dot = 7;
                    }
                    else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 1) {
                        color_pair_for_dot = 6;
                    }
                }
                else if (*x_U > 2 * (COLS - 40) / 3 && *y_U > 0 && *x_U < (COLS - 40) && *y_U < LINES / 2) {
                    if (current_user.regular_room_number[current_user.current_floor - 1][0] == 2
                    || current_user.regular_room_number[current_user.current_floor - 1][1] == 2
                    || current_user.regular_room_number[current_user.current_floor - 1][2] == 2) {
                        color_pair_for_dot = 4;
                    }
                    else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 2
                    || current_user.enchant_room_number[current_user.current_floor - 1][1] == 2) {
                        color_pair_for_dot = 7;
                    }
                    else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 2) {
                        color_pair_for_dot = 6;
                    }
                }
                else if (*x_U > 0 && *y_U > LINES / 2 && *x_U < (COLS - 40) / 3 && *y_U < LINES) {
                    if (current_user.regular_room_number[current_user.current_floor - 1][0] == 5
                    || current_user.regular_room_number[current_user.current_floor - 1][1] == 5
                    || current_user.regular_room_number[current_user.current_floor - 1][2] == 5) {
                        color_pair_for_dot = 4;
                    }
                    else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 5
                    || current_user.enchant_room_number[current_user.current_floor - 1][1] == 5) {
                        color_pair_for_dot = 7;
                    }
                    else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 5) {
                        color_pair_for_dot = 6;
                    }
                }
                else if (*x_U > (COLS - 40) / 3 && *y_U > LINES / 2 && *x_U < 2 * (COLS - 40) / 3 && *y_U < LINES) {
                    if (current_user.regular_room_number[current_user.current_floor - 1][0] == 4
                    || current_user.regular_room_number[current_user.current_floor - 1][1] == 4
                    || current_user.regular_room_number[current_user.current_floor - 1][2] == 4) {
                        color_pair_for_dot = 4;
                    }
                    else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 4
                    || current_user.enchant_room_number[current_user.current_floor - 1][1] == 4) {
                        color_pair_for_dot = 7;
                    }
                    else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 4) {
                        color_pair_for_dot = 6;
                    }
                }
                else if (*x_U > 2 * (COLS - 40) / 3 && *y_U > LINES / 2 && *x_U < (COLS - 40) && *y_U < LINES) {
                    if (current_user.regular_room_number[current_user.current_floor - 1][0] == 3
                    || current_user.regular_room_number[current_user.current_floor - 1][1] == 3
                    || current_user.regular_room_number[current_user.current_floor - 1][2] == 3) {
                        color_pair_for_dot = 4;
                    }
                    else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 3
                    || current_user.enchant_room_number[current_user.current_floor - 1][1] == 3) {
                        color_pair_for_dot = 7;
                    }
                    else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 3) {
                        color_pair_for_dot = 6;
                    }
                }
                attron(COLOR_PAIR(color_pair_for_dot));
            }
        }
        else if (previous_char == '#') {
            attron(COLOR_PAIR(2));
        } 
        else if (previous_char == 'R') {
            attron(COLOR_PAIR(6));
        } 
        else if (previous_char == '+') {
            attron(COLOR_PAIR(2));
        } 
        else if (previous_char == 'g') {
            if (*x_U == current_user.mace_x[current_user.current_floor - 1] && *y_U == current_user.mace_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(6));
            }
            if (*x_U == current_user.dagger_x[current_user.current_floor - 1] && *y_U == current_user.dagger_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(5));
            }
            if (*x_U == current_user.wand_x[current_user.current_floor - 1] && *y_U == current_user.wand_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(4));
            }
            if (*x_U == current_user.arrow_x[current_user.current_floor - 1] && *y_U == current_user.arrow_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(3));
            }
            if (*x_U == current_user.sword_x[current_user.current_floor - 1] && *y_U == current_user.sword_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(7));
            }
        }
        else if (previous_char == 's') {
            if (current_user.current_floor == 5) {
                attron(COLOR_PAIR(6));
            }
            else {
                if (*x_U == current_user.hspell_x[current_user.current_floor - 1] && *y_U == current_user.hspell_y[current_user.current_floor - 1]) {
                    attron(COLOR_PAIR(5));
                }
                if (*x_U == current_user.sspell_x[current_user.current_floor - 1] && *y_U == current_user.sspell_y[current_user.current_floor - 1]) {
                    attron(COLOR_PAIR(7));
                }
                if (*x_U == current_user.dspell_x[current_user.current_floor - 1] && *y_U == current_user.dspell_y[current_user.current_floor - 1]) {
                    attron(COLOR_PAIR(6));
                }
            }
        }
        else if (previous_char == '*') {
            if (current_user.current_floor == 5) {
                attron(COLOR_PAIR(7));
            }
            else {
                if (*x_U == current_user.ngold_x[current_user.current_floor - 1] && *y_U == current_user.ngold_y[current_user.current_floor - 1]) {
                    attron(COLOR_PAIR(5));
                }
                if (*x_U == current_user.bgold_x[current_user.current_floor - 1] && *y_U == current_user.bgold_y[current_user.current_floor - 1]) {
                    attron(COLOR_PAIR(7));
                }
                if (*x_U == current_user.sgold_x[current_user.current_floor - 1] && *y_U == current_user.sgold_y[current_user.current_floor - 1]) {
                    attron(COLOR_PAIR(6));
                }
            }
        }
        else if (previous_char == 'f') {
            if (*x_U == current_user.nfood_x[current_user.current_floor - 1] && *y_U == current_user.nfood_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(6));
            }
            if (*x_U == current_user.efood_x[current_user.current_floor - 1] && *y_U == current_user.efood_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(5));
            }
            if (*x_U == current_user.mfood_x[current_user.current_floor - 1] && *y_U == current_user.mfood_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(7));
            }
            if (*x_U == current_user.sfood_x[current_user.current_floor - 1] && *y_U == current_user.sfood_y[current_user.current_floor - 1]) {
                attron(COLOR_PAIR(3));
            }
        }
        else {
            attron(COLOR_PAIR(previous_color_pair));
        }
        mvaddch(*y_U, *x_U, previous_char);
        if (previous_char == '.') {
            if (current_user.current_floor == 5) {
                attroff(COLOR_PAIR(5));
            }
            else {
                if (*x_U > 0 && *y_U > 0 && *x_U < (COLS - 40) / 3 && *y_U < LINES / 2) {
                    if (current_user.regular_room_number[current_user.current_floor - 1][0] == 0
                    || current_user.regular_room_number[current_user.current_floor - 1][1] == 0
                    || current_user.regular_room_number[current_user.current_floor - 1][2] == 0) {
                        color_pair_for_dot = 4;
                    }
                    else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 0
                    || current_user.enchant_room_number[current_user.current_floor - 1][1] == 0) {
                        color_pair_for_dot = 7;
                    }
                    else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 0) {
                        color_pair_for_dot = 6;
                    }
                }
                else if (*x_U > (COLS - 40) / 3 && *y_U > 0 && *x_U < 2 * (COLS - 40) / 3 && *y_U < LINES / 2) {
                    if (current_user.regular_room_number[current_user.current_floor - 1][0] == 1
                    || current_user.regular_room_number[current_user.current_floor - 1][1] == 1
                    || current_user.regular_room_number[current_user.current_floor - 1][2] == 1) {
                        color_pair_for_dot = 4;
                    }
                    else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 1
                    || current_user.enchant_room_number[current_user.current_floor - 1][1] == 1) {
                        color_pair_for_dot = 7;
                    }
                    else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 1) {
                        color_pair_for_dot = 6;
                    }
                }
                else if (*x_U > 2 * (COLS - 40) / 3 && *y_U > 0 && *x_U < (COLS - 40) && *y_U < LINES / 2) {
                    if (current_user.regular_room_number[current_user.current_floor - 1][0] == 2
                    || current_user.regular_room_number[current_user.current_floor - 1][1] == 2
                    || current_user.regular_room_number[current_user.current_floor - 1][2] == 2) {
                        color_pair_for_dot = 4;
                    }
                    else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 2
                    || current_user.enchant_room_number[current_user.current_floor - 1][1] == 2) {
                        color_pair_for_dot = 7;
                    }
                    else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 2) {
                        color_pair_for_dot = 6;
                    }
                }
                else if (*x_U > 0 && *y_U > LINES / 2 && *x_U < (COLS - 40) / 3 && *y_U < LINES) {
                    if (current_user.regular_room_number[current_user.current_floor - 1][0] == 5
                    || current_user.regular_room_number[current_user.current_floor - 1][1] == 5
                    || current_user.regular_room_number[current_user.current_floor - 1][2] == 5) {
                        color_pair_for_dot = 4;
                    }
                    else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 5
                    || current_user.enchant_room_number[current_user.current_floor - 1][1] == 5) {
                        color_pair_for_dot = 7;
                    }
                    else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 5) {
                        color_pair_for_dot = 6;
                    }
                }
                else if (*x_U > (COLS - 40) / 3 && *y_U > LINES / 2 && *x_U < 2 * (COLS - 40) / 3 && *y_U < LINES) {
                    if (current_user.regular_room_number[current_user.current_floor - 1][0] == 4
                    || current_user.regular_room_number[current_user.current_floor - 1][1] == 4
                    || current_user.regular_room_number[current_user.current_floor - 1][2] == 4) {
                        color_pair_for_dot = 4;
                    }
                    else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 4
                    || current_user.enchant_room_number[current_user.current_floor - 1][1] == 4) {
                        color_pair_for_dot = 7;
                    }
                    else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 4) {
                        color_pair_for_dot = 6;
                    }
                }
                else if (*x_U > 2 * (COLS - 40) / 3 && *y_U > LINES / 2 && *x_U < (COLS - 40) && *y_U < LINES) {
                    if (current_user.regular_room_number[current_user.current_floor - 1][0] == 3
                    || current_user.regular_room_number[current_user.current_floor - 1][1] == 3
                    || current_user.regular_room_number[current_user.current_floor - 1][2] == 3) {
                        color_pair_for_dot = 4;
                    }
                    else if (current_user.enchant_room_number[current_user.current_floor - 1][0] == 3
                    || current_user.enchant_room_number[current_user.current_floor - 1][1] == 3) {
                        color_pair_for_dot = 7;
                    }
                    else if (current_user.night_mare_room_number[current_user.current_floor - 1] == 3) {
                        color_pair_for_dot = 6;
                    }
                }
                attroff(COLOR_PAIR(color_pair_for_dot));
            }
        } 
        else if (previous_char == '#') {
            attroff(COLOR_PAIR(2));
        } 
        else if (previous_char == 'R') {
            attroff(COLOR_PAIR(6));
        } 
        else if (previous_char == '+') {
            attroff(COLOR_PAIR(2));
        } 
        else if (previous_char == 'g') {
            if (*x_U == current_user.mace_x[current_user.current_floor - 1] && *y_U == current_user.mace_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(6));
            }
            if (*x_U == current_user.dagger_x[current_user.current_floor - 1] && *y_U == current_user.dagger_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(5));
            }
            if (*x_U == current_user.wand_x[current_user.current_floor - 1] && *y_U == current_user.wand_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(4));
            }
            if (*x_U == current_user.arrow_x[current_user.current_floor - 1] && *y_U == current_user.arrow_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(3));
            }
            if (*x_U == current_user.sword_x[current_user.current_floor - 1] && *y_U == current_user.sword_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(7));
            }
        }
        else if (previous_char == 's') {
            if (current_user.current_floor == 5) {
                attroff(COLOR_PAIR(6));
            }
            else {
                if (*x_U == current_user.hspell_x[current_user.current_floor - 1] && *y_U == current_user.hspell_y[current_user.current_floor - 1]) {
                    attroff(COLOR_PAIR(5));
                }
                if (*x_U == current_user.sspell_x[current_user.current_floor - 1] && *y_U == current_user.sspell_y[current_user.current_floor - 1]) {
                    attroff(COLOR_PAIR(7));
                }
                if (*x_U == current_user.dspell_x[current_user.current_floor - 1] && *y_U == current_user.dspell_y[current_user.current_floor - 1]) {
                    attroff(COLOR_PAIR(6));
                }
            }
        }
        else if (previous_char == '*') {
            if (current_user.current_floor == 5) {
                attroff(COLOR_PAIR(7));
            }
            else {
                if (*x_U == current_user.ngold_x[current_user.current_floor - 1] && *y_U == current_user.ngold_y[current_user.current_floor - 1]) {
                    attroff(COLOR_PAIR(5));
                }
                if (*x_U == current_user.bgold_x[current_user.current_floor - 1] && *y_U == current_user.bgold_y[current_user.current_floor - 1]) {
                    attroff(COLOR_PAIR(7));
                }
                if (*x_U == current_user.sgold_x[current_user.current_floor - 1] && *y_U == current_user.sgold_y[current_user.current_floor - 1]) {
                    attroff(COLOR_PAIR(6));
                }
            }
        }
        else if (previous_char == 'f') {
            if (*x_U == current_user.nfood_x[current_user.current_floor - 1] && *y_U == current_user.nfood_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(6));
            }
            if (*x_U == current_user.efood_x[current_user.current_floor - 1] && *y_U == current_user.efood_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(5));
            }
            if (*x_U == current_user.mfood_x[current_user.current_floor - 1] && *y_U == current_user.mfood_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(7));
            }
            if (*x_U == current_user.sfood_x[current_user.current_floor - 1] && *y_U == current_user.sfood_y[current_user.current_floor - 1]) {
                attroff(COLOR_PAIR(3));
            }
        }
        else {
            attroff(COLOR_PAIR(previous_color_pair));
        }

        previous_char = current_char;
        previous_color_pair = current_color_pair;

        *x_U = new_x;
        *y_U = new_y;

        attron(COLOR_PAIR(1));
        mvaddch(*y_U, *x_U, 'U');
        attroff(COLOR_PAIR(1));
    }

}

void new_game() {

    if (current_user.current_floor != 0) {
        current_user.current_floor = 0;
    }
    current_user.number_of_maces = 1;
    current_user.number_of_daggers = 0;
    current_user.number_of_magic_wands = 0;
    current_user.number_of_normal_arrows = 0;
    current_user.number_of_swords = 0;
    current_user.number_of_health_spells = 0;
    current_user.number_of_speed_spells = 0;
    current_user.number_of_damage_spells = 0;
    current_user.number_of_normal_golds = 0;
    current_user.number_of_black_golds = 0;
    current_user.number_of_special_golds = 0;
    current_user.number_of_normal_foods = 0;
    current_user.number_of_excellent_foods = 0;
    current_user.number_of_magical_foods = 0;
    current_user.number_of_spoiled_foods = 0;
    current_user.hearts = MAX_HEARTS;
    current_user.won_or_lost_last_game = 0;
    difficulty = current_user.dif;
    color_pair_of_h = current_user.H_color;
    current_user.hunger = 200;
    memset(current_user.floors, 0, sizeof(current_user.floors));
    for (int f = 0; f < 4; f++) {
        current_user.flog[f] = 0;
    }
    for (int f = 0; f < 4; f++) {
        for (int i = 0; i < TERM_LINES; i++) {
            for (int j = 0; j < TERM_COLS; j++) {
                current_user.check[f][i][j] = 0;
            }
        }
    }
    for (int f = 0; f < 4; f++) {
        for (int i = 0; i < 6; i++) {
            current_user.enemies_hits[f][i] = 0;
        }
    }
    new_floor(); 

}

void resume_game() {

    FILE *file = fopen("userdata.dat", "rb");

    User temp_user;
    while (fread(&temp_user, sizeof(User), 1, file)) {
        if (strcmp(temp_user.username, current_user.username) == 0 &&
            strcmp(temp_user.password, current_user.password) == 0) {
            current_user = temp_user;
            break;
        }
    }
    fclose(file);

    clear();
    user_information();
    start_color();
    init_pair(1, COLOR_WHITE, COLOR_BLACK);
    init_pair(2, COLOR_WHITE, COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);
    init_pair(4, COLOR_RED, COLOR_BLACK);
    init_pair(5, COLOR_GREEN, COLOR_BLACK);
    init_pair(6, COLOR_BLUE, COLOR_BLACK);
    init_pair(7, COLOR_MAGENTA, COLOR_BLACK);
    init_pair(8, COLOR_CYAN, COLOR_BLACK);

    int floor = current_user.current_floor - 1;

    for (int i = 0; i < TERM_LINES; i++) {
        for (int j = 0; j < TERM_COLS; j++) {
            
            if (j > 0 && i > 0 && j < (COLS - 40) / 3 && i < LINES / 2) {
                if (current_user.regular_room_number[floor][0] == 0
                || current_user.regular_room_number[floor][1] == 0
                || current_user.regular_room_number[floor][2] == 0) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 0
                || current_user.enchant_room_number[floor][1] == 0) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 0) {
                    color_pair_for_dot = 6;
                }
            }
            else if (j > (COLS - 40) / 3 && i > 0 && j < 2 * (COLS - 40) / 3 && i < LINES / 2) {
                if (current_user.regular_room_number[floor][0] == 1
                || current_user.regular_room_number[floor][1] == 1
                || current_user.regular_room_number[floor][2] == 1) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 1
                || current_user.enchant_room_number[floor][1] == 1) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 1) {
                    color_pair_for_dot = 6;
                }
            }
            else if (j > 2 * (COLS - 40) / 3 && i > 0 && j < (COLS - 40) && i < LINES / 2) {
                if (current_user.regular_room_number[floor][0] == 2
                || current_user.regular_room_number[floor][1] == 2
                || current_user.regular_room_number[floor][2] == 2) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 2
                || current_user.enchant_room_number[floor][1] == 2) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 2) {
                    color_pair_for_dot = 6;
                }
            }
            else if (j > 0 && i > LINES / 2 && j < (COLS - 40) / 3 && i < LINES) {
                if (current_user.regular_room_number[floor][0] == 5
                || current_user.regular_room_number[floor][1] == 5
                || current_user.regular_room_number[floor][2] == 5) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 5
                || current_user.enchant_room_number[floor][1] == 5) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 5) {
                    color_pair_for_dot = 6;
                }
            }
            else if (j > (COLS - 40) / 3 && i > LINES / 2 && j < 2 * (COLS - 40) / 3 && i < LINES) {
                if (current_user.regular_room_number[floor][0] == 4
                || current_user.regular_room_number[floor][1] == 4
                || current_user.regular_room_number[floor][2] == 4) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 4
                || current_user.enchant_room_number[floor][1] == 4) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 4) {
                    color_pair_for_dot = 6;
                }
            }
            else if (j > 2 * (COLS - 40) / 3 && i > LINES / 2 && j < (COLS - 40) && i < LINES) {
                if (current_user.regular_room_number[floor][0] == 3
                || current_user.regular_room_number[floor][1] == 3
                || current_user.regular_room_number[floor][2] == 3) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 3
                || current_user.enchant_room_number[floor][1] == 3) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 3) {
                    color_pair_for_dot = 6;
                }
            }
            if (current_user.check[floor][i][j] == 1) {
                if (current_user.floors[floor][i][j] == '.') {
                    attron(COLOR_PAIR(color_pair_for_dot)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(color_pair_for_dot));
                }
                else if (current_user.floors[floor][i][j] == '#') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'g') {
                    if (j == current_user.mace_x[floor] && i == current_user.mace_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                    if (j == current_user.dagger_x[floor] && i == current_user.dagger_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.wand_x[floor] && i == current_user.wand_y[floor]) {
                        attron(COLOR_PAIR(4));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(4));
                    }
                    if (j == current_user.arrow_x[floor] && i == current_user.arrow_y[floor]) {
                        attron(COLOR_PAIR(3));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(3));
                    }
                    if (j == current_user.sword_x[floor] && i == current_user.sword_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                }
                else if (current_user.floors[floor][i][j] == 's') {
                    if (j == current_user.hspell_x[floor] && i == current_user.hspell_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.sspell_x[floor] && i == current_user.sspell_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.dspell_x[floor] && i == current_user.dspell_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                }
                else if (current_user.floors[floor][i][j] == '*') {
                    if (j == current_user.ngold_x[floor] && i == current_user.ngold_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.bgold_x[floor] && i == current_user.bgold_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.sgold_x[floor] && i == current_user.sgold_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                }
                else if (current_user.floors[floor][i][j] == 'f') {
                    if (j == current_user.nfood_x[floor] && i == current_user.nfood_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                    if (j == current_user.efood_x[floor] && i == current_user.efood_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.mfood_x[floor] && i == current_user.mfood_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.sfood_x[floor] && i == current_user.sfood_y[floor]) {
                        attron(COLOR_PAIR(3));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(3));
                    }
                }
                else if (current_user.floors[floor][i][j] == '_') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '|') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'O') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '<') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '>') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '+') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                } 
                else if (current_user.floors[floor][i][j] == 'D') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'F') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'G') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'S') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'U') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }   
            }
            else {
                attron(COLOR_PAIR(9));        
                mvaddch(i, j, current_user.floors[floor][i][j]);  
                attroff(COLOR_PAIR(9));
            }
        }
    }

    int char_x = 0, char_y = 0;
    for (int i = 0; i < TERM_LINES; i++) {
        for (int j = 0; j < TERM_COLS; j++) {
            if (current_user.floors[floor][i][j] == 'H') {
                char_x = j;
                char_y = i;
                break;
            }
        }
        if (char_x || char_y) break;
    }

    attron(COLOR_PAIR(color_pair_of_h) | A_BOLD); 
    mvaddch(char_y, char_x, 'H');
    attroff(COLOR_PAIR(color_pair_of_h) | A_BOLD);

    int ch;
    keypad(stdscr, TRUE);
    while ((ch = getch()) != 'b') {
        time(&current_time);
        int x_D, y_D, x_F, y_F, x_G, y_G, x_S, y_S, x_U, y_U;
        move_character(&char_x, &char_y, ch);
        if (find_D(&char_x, &char_y, &x_D, &y_D)) move_D(&char_x, &char_y, &x_D, &y_D);
        else if (find_F(&char_x, &char_y, &x_F, &y_F)) move_F(&char_x, &char_y, &x_F, &y_F);
        else if (find_G(&char_x, &char_y, &x_G, &y_G)) move_G(&char_x, &char_y, &x_G, &y_G);
        else if (find_S(&char_x, &char_y, &x_S, &y_S)) move_S(&char_x, &char_y, &x_S, &y_S);
        else if (find_U(&char_x, &char_y, &x_U, &y_U)) move_U(&char_x, &char_y, &x_U, &y_U);
        save_map(current_user.current_floor);
        if (current_time - itime > 5) {
            for (int i = COLS - 39; i < COLS; i++) {
                for (int j = LINES - 21; j < LINES - 11; j++) {
                    mvaddch(j, i, ' ');
                }
            }
        }
    }
    
}

void save_map(int floor) {

    floor--; 
    for (int i = 0; i < TERM_LINES; i++) {
        for (int j = 0; j < TERM_COLS; j++) {
            chtype cell = mvinch(i, j);
            char character = cell & A_CHARTEXT;
            current_user.floors[floor][i][j] = character;
        }
    }
    
    FILE *file = fopen("userdata.dat", "rb+");
    if (!file) {
        perror("Error opening file for saving map");
        return;
    }

    User temp_user;
    while (fread(&temp_user, sizeof(User), 1, file)) {
        if (strcmp(temp_user.username, current_user.username) == 0) {
            fseek(file, -sizeof(User), SEEK_CUR);
            fwrite(&current_user, sizeof(User), 1, file);
            break;
        }
    }
    
    fclose(file);

}

void go_to_floor() {
    
    clear();
    start_color();
    init_pair(1, COLOR_WHITE, COLOR_BLACK);
    init_pair(2, COLOR_WHITE, COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);
    init_pair(4, COLOR_RED, COLOR_BLACK);
    init_pair(5, COLOR_GREEN, COLOR_BLACK);
    init_pair(6, COLOR_BLUE, COLOR_BLACK);
    init_pair(7, COLOR_MAGENTA, COLOR_BLACK);
    init_pair(8, COLOR_CYAN, COLOR_BLACK);

    int floor = current_user.current_floor; 
    current_user.current_floor++;

    for (int i = 0; i < TERM_LINES; i++) {
        for (int j = 0; j < TERM_COLS; j++) {
            
            if (j > 0 && i > 0 && j < (COLS - 40) / 3 && i < LINES / 2) {
                if (current_user.regular_room_number[floor][0] == 0
                || current_user.regular_room_number[floor][1] == 0
                || current_user.regular_room_number[floor][2] == 0) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 0
                || current_user.enchant_room_number[floor][1] == 0) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 0) {
                    color_pair_for_dot = 6;
                }
            }
            else if (j > (COLS - 40) / 3 && i > 0 && j < 2 * (COLS - 40) / 3 && i < LINES / 2) {
                if (current_user.regular_room_number[floor][0] == 1
                || current_user.regular_room_number[floor][1] == 1
                || current_user.regular_room_number[floor][2] == 1) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 1
                || current_user.enchant_room_number[floor][1] == 1) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 1) {
                    color_pair_for_dot = 6;
                }
            }
            else if (j > 2 * (COLS - 40) / 3 && i > 0 && j < (COLS - 40) && i < LINES / 2) {
                if (current_user.regular_room_number[floor][0] == 2
                || current_user.regular_room_number[floor][1] == 2
                || current_user.regular_room_number[floor][2] == 2) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 2
                || current_user.enchant_room_number[floor][1] == 2) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 2) {
                    color_pair_for_dot = 6;
                }
            }
            else if (j > 0 && i > LINES / 2 && j < (COLS - 40) / 3 && i < LINES) {
                if (current_user.regular_room_number[floor][0] == 5
                || current_user.regular_room_number[floor][1] == 5
                || current_user.regular_room_number[floor][2] == 5) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 5
                || current_user.enchant_room_number[floor][1] == 5) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 5) {
                    color_pair_for_dot = 6;
                }
            }
            else if (j > (COLS - 40) / 3 && i > LINES / 2 && j < 2 * (COLS - 40) / 3 && i < LINES) {
                if (current_user.regular_room_number[floor][0] == 4
                || current_user.regular_room_number[floor][1] == 4
                || current_user.regular_room_number[floor][2] == 4) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 4
                || current_user.enchant_room_number[floor][1] == 4) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 4) {
                    color_pair_for_dot = 6;
                }
            }
            else if (j > 2 * (COLS - 40) / 3 && i > LINES / 2 && j < (COLS - 40) && i < LINES) {
                if (current_user.regular_room_number[floor][0] == 3
                || current_user.regular_room_number[floor][1] == 3
                || current_user.regular_room_number[floor][2] == 3) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 3
                || current_user.enchant_room_number[floor][1] == 3) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 3) {
                    color_pair_for_dot = 6;
                }
            }
            if (current_user.check[floor][i][j] == 1) {
                if (current_user.floors[floor][i][j] == '.') {
                    attron(COLOR_PAIR(color_pair_for_dot)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(color_pair_for_dot));
                }
                else if (current_user.floors[floor][i][j] == '#') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'g') {
                    if (j == current_user.mace_x[floor] && i == current_user.mace_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                    if (j == current_user.dagger_x[floor] && i == current_user.dagger_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.wand_x[floor] && i == current_user.wand_y[floor]) {
                        attron(COLOR_PAIR(4));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(4));
                    }
                    if (j == current_user.arrow_x[floor] && i == current_user.arrow_y[floor]) {
                        attron(COLOR_PAIR(3));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(3));
                    }
                    if (j == current_user.sword_x[floor] && i == current_user.sword_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                }
                else if (current_user.floors[floor][i][j] == 's') {
                    if (j == current_user.hspell_x[floor] && i == current_user.hspell_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.sspell_x[floor] && i == current_user.sspell_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.dspell_x[floor] && i == current_user.dspell_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                }
                else if (current_user.floors[floor][i][j] == '*') {
                    if (j == current_user.ngold_x[floor] && i == current_user.ngold_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.bgold_x[floor] && i == current_user.bgold_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.sgold_x[floor] && i == current_user.sgold_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                }
                else if (current_user.floors[floor][i][j] == 'f') {
                    if (j == current_user.nfood_x[floor] && i == current_user.nfood_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                    if (j == current_user.efood_x[floor] && i == current_user.efood_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.mfood_x[floor] && i == current_user.mfood_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.sfood_x[floor] && i == current_user.sfood_y[floor]) {
                        attron(COLOR_PAIR(3));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(3));
                    }
                }
                else if (current_user.floors[floor][i][j] == '_') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '|') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'O') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '<') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '>') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '+') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }  
                else if (current_user.floors[floor][i][j] == 'D') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'F') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'G') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'S') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'U') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }  
            }
            else {
                attron(COLOR_PAIR(9));        
                mvaddch(i, j, current_user.floors[floor][i][j]);  
                attroff(COLOR_PAIR(9));
            }
        }
    }

    user_information();

    int char_x = 0, char_y = 0;
    for (int i = 0; i < TERM_LINES; i++) {
        for (int j = 0; j < TERM_COLS; j++) {
            if (current_user.floors[floor][i][j] == 'H') {
                char_x = j;
                char_y = i;
                break;
            }
        }
        if (char_x || char_y) break;
    }

    attron(COLOR_PAIR(color_pair_of_h) | A_BOLD); 
    mvaddch(char_y, char_x, 'H');
    attroff(COLOR_PAIR(color_pair_of_h) | A_BOLD);

    int ch;
    keypad(stdscr, TRUE);
    while ((ch = getch()) != 'b') {
        time(&current_time);
        int x_D, y_D, x_F, y_F, x_G, y_G, x_S, y_S, x_U, y_U;
        move_character(&char_x, &char_y, ch);
        if (find_D(&char_x, &char_y, &x_D, &y_D)) move_D(&char_x, &char_y, &x_D, &y_D);
        else if (find_F(&char_x, &char_y, &x_F, &y_F)) move_F(&char_x, &char_y, &x_F, &y_F);
        else if (find_G(&char_x, &char_y, &x_G, &y_G)) move_G(&char_x, &char_y, &x_G, &y_G);
        else if (find_S(&char_x, &char_y, &x_S, &y_S)) move_S(&char_x, &char_y, &x_S, &y_S);
        else if (find_U(&char_x, &char_y, &x_U, &y_U)) move_U(&char_x, &char_y, &x_U, &y_U);
        save_map(current_user.current_floor);
        if (current_time - itime > 5) {
            for (int i = COLS - 39; i < COLS; i++) {
                for (int j = LINES - 21; j < LINES - 11; j++) {
                    mvaddch(j, i, ' ');
                }
            }
        }
    }

}

void back_to_floor() {
    
    clear();
    start_color();
    init_pair(1, COLOR_WHITE, COLOR_BLACK);
    init_pair(2, COLOR_WHITE, COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);
    init_pair(4, COLOR_RED, COLOR_BLACK);
    init_pair(5, COLOR_GREEN, COLOR_BLACK);
    init_pair(6, COLOR_BLUE, COLOR_BLACK);
    init_pair(7, COLOR_MAGENTA, COLOR_BLACK);
    init_pair(8, COLOR_CYAN, COLOR_BLACK);

    int floor = current_user.current_floor - 1;

    for (int i = 0; i < TERM_LINES; i++) {
        for (int j = 0; j < TERM_COLS; j++) {
            
            if (j > 0 && i > 0 && j < (COLS - 40) / 3 && i < LINES / 2) {
                if (current_user.regular_room_number[floor][0] == 0
                || current_user.regular_room_number[floor][1] == 0
                || current_user.regular_room_number[floor][2] == 0) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 0
                || current_user.enchant_room_number[floor][1] == 0) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 0) {
                    color_pair_for_dot = 6;
                }
            }
            else if (j > (COLS - 40) / 3 && i > 0 && j < 2 * (COLS - 40) / 3 && i < LINES / 2) {
                if (current_user.regular_room_number[floor][0] == 1
                || current_user.regular_room_number[floor][1] == 1
                || current_user.regular_room_number[floor][2] == 1) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 1
                || current_user.enchant_room_number[floor][1] == 1) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 1) {
                    color_pair_for_dot = 6;
                }
            }
            else if (j > 2 * (COLS - 40) / 3 && i > 0 && j < (COLS - 40) && i < LINES / 2) {
                if (current_user.regular_room_number[floor][0] == 2
                || current_user.regular_room_number[floor][1] == 2
                || current_user.regular_room_number[floor][2] == 2) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 2
                || current_user.enchant_room_number[floor][1] == 2) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 2) {
                    color_pair_for_dot = 6;
                }
            }
            else if (j > 0 && i > LINES / 2 && j < (COLS - 40) / 3 && i < LINES) {
                if (current_user.regular_room_number[floor][0] == 5
                || current_user.regular_room_number[floor][1] == 5
                || current_user.regular_room_number[floor][2] == 5) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 5
                || current_user.enchant_room_number[floor][1] == 5) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 5) {
                    color_pair_for_dot = 6;
                }
            }
            else if (j > (COLS - 40) / 3 && i > LINES / 2 && j < 2 * (COLS - 40) / 3 && i < LINES) {
                if (current_user.regular_room_number[floor][0] == 4
                || current_user.regular_room_number[floor][1] == 4
                || current_user.regular_room_number[floor][2] == 4) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 4
                || current_user.enchant_room_number[floor][1] == 4) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 4) {
                    color_pair_for_dot = 6;
                }
            }
            else if (j > 2 * (COLS - 40) / 3 && i > LINES / 2 && j < (COLS - 40) && i < LINES) {
                if (current_user.regular_room_number[floor][0] == 3
                || current_user.regular_room_number[floor][1] == 3
                || current_user.regular_room_number[floor][2] == 3) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 3
                || current_user.enchant_room_number[floor][1] == 3) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 3) {
                    color_pair_for_dot = 6;
                }
            }
            if (current_user.check[floor][i][j] == 1) {
                if (current_user.floors[floor][i][j] == '.') {
                    attron(COLOR_PAIR(color_pair_for_dot)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(color_pair_for_dot));
                }
                else if (current_user.floors[floor][i][j] == '#') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'g') {
                    if (j == current_user.mace_x[floor] && i == current_user.mace_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                    if (j == current_user.dagger_x[floor] && i == current_user.dagger_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.wand_x[floor] && i == current_user.wand_y[floor]) {
                        attron(COLOR_PAIR(4));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(4));
                    }
                    if (j == current_user.arrow_x[floor] && i == current_user.arrow_y[floor]) {
                        attron(COLOR_PAIR(3));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(3));
                    }
                    if (j == current_user.sword_x[floor] && i == current_user.sword_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                }
                else if (current_user.floors[floor][i][j] == 's') {
                    if (j == current_user.hspell_x[floor] && i == current_user.hspell_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.sspell_x[floor] && i == current_user.sspell_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.dspell_x[floor] && i == current_user.dspell_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                }
                else if (current_user.floors[floor][i][j] == '*') {
                    if (j == current_user.ngold_x[floor] && i == current_user.ngold_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.bgold_x[floor] && i == current_user.bgold_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.sgold_x[floor] && i == current_user.sgold_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                }
                else if (current_user.floors[floor][i][j] == 'f') {
                    if (j == current_user.nfood_x[floor] && i == current_user.nfood_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                    if (j == current_user.efood_x[floor] && i == current_user.efood_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.mfood_x[floor] && i == current_user.mfood_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.sfood_x[floor] && i == current_user.sfood_y[floor]) {
                        attron(COLOR_PAIR(3));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(3));
                    }
                }
                else if (current_user.floors[floor][i][j] == '_') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '|') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'O') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '<') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '>') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '+') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }  
                else if (current_user.floors[floor][i][j] == 'D') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'F') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'G') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'S') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'U') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }  
            }
            else {
                attron(COLOR_PAIR(9));        
                mvaddch(i, j, current_user.floors[floor][i][j]);  
                attroff(COLOR_PAIR(9));
            }
        }
    }

    user_information();

    int char_x = 0, char_y = 0;
    for (int i = 0; i < TERM_LINES; i++) {
        for (int j = 0; j < TERM_COLS; j++) {
            if (current_user.floors[floor][i][j] == 'H') {
                char_x = j;
                char_y = i;
                break;
            }
        }
        if (char_x || char_y) break;
    }

    attron(COLOR_PAIR(color_pair_of_h) | A_BOLD); 
    mvaddch(char_y, char_x, 'H');
    attroff(COLOR_PAIR(color_pair_of_h) | A_BOLD);

    int ch;
    keypad(stdscr, TRUE);
    while ((ch = getch()) != 'b') {
        time(&current_time);
        int x_D, y_D, x_F, y_F, x_G, y_G, x_S, y_S, x_U, y_U;
        move_character(&char_x, &char_y, ch);
        if (find_D(&char_x, &char_y, &x_D, &y_D)) move_D(&char_x, &char_y, &x_D, &y_D);
        else if (find_F(&char_x, &char_y, &x_F, &y_F)) move_F(&char_x, &char_y, &x_F, &y_F);
        else if (find_G(&char_x, &char_y, &x_G, &y_G)) move_G(&char_x, &char_y, &x_G, &y_G);
        else if (find_S(&char_x, &char_y, &x_S, &y_S)) move_S(&char_x, &char_y, &x_S, &y_S);
        else if (find_U(&char_x, &char_y, &x_U, &y_U)) move_U(&char_x, &char_y, &x_U, &y_U);
        save_map(current_user.current_floor);
        if (current_time - itime > 5) {
            for (int i = COLS - 39; i < COLS; i++) {
                for (int j = LINES - 21; j < LINES - 11; j++) {
                    mvaddch(j, i, ' ');
                }
            }
        }
    }

}

void new_floor() {

    clear();
    srand(time(0)); 
    start_color();
    init_pair(1, COLOR_WHITE, COLOR_BLACK);
    init_pair(2, COLOR_WHITE, COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);
    init_pair(4, COLOR_RED, COLOR_BLACK);
    init_pair(5, COLOR_GREEN, COLOR_BLACK);
    init_pair(6, COLOR_BLUE, COLOR_BLACK);
    init_pair(7, COLOR_MAGENTA, COLOR_BLACK);
    init_pair(8, COLOR_CYAN, COLOR_BLACK);
    init_pair(9, COLOR_BLACK, COLOR_BLACK);
    noecho();
    curs_set(0);
    current_user.current_floor++;
    current_user.flog[current_user.current_floor - 1] = 1;

    Room rooms[6];
    int room_index = 0;
    int room_count_prime = 0;
    int number_of_rooms = 6;

    int numbers[6] = {0, 1, 2, 3, 4, 5}; 

    for (int i = number_of_rooms - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }

    for (int i = 0; i < 3; i++) {
        current_user.regular_room_number[current_user.current_floor - 1][i] = numbers[i];
    }
    for (int i = 0; i < 2; i++) {
        current_user.enchant_room_number[current_user.current_floor - 1][i] = numbers[i + 3];
    }
    current_user.night_mare_room_number[current_user.current_floor - 1] = numbers[5];

    while (room_index < number_of_rooms) {
        create_room(rooms, numbers[room_index], room_index);
        room_index++;
    }

    while (room_count_prime < number_of_rooms) {
        int xi, yi;
        int xf, yf;
        random_point_on_edge_f(rooms[room_count_prime % 6], &xf, &yf, room_count_prime);
        random_point_on_edge_i(rooms[(room_count_prime + 1) % 6], &xi, &yi, (room_count_prime + 1) % 6);
        draw_path(xf, yf, xi, yi, room_count_prime);
        room_count_prime++;
    }

    int fstairs_x, fstairs_y, istairs_x, istairs_y, gang_x, gang_y;

    if (current_user.current_floor <= 4) {
        int stairs_room_index = rand() % number_of_rooms;
        fstairs_x = rooms[stairs_room_index].center.x - rooms[stairs_room_index].len2 / 2 + 2 + (rand() % (rooms[stairs_room_index].len2 - 4));
        fstairs_y = rooms[stairs_room_index].center.y - rooms[stairs_room_index].len1 / 2 + 2 + (rand() % (rooms[stairs_room_index].len1 - 4));
        mvaddch(fstairs_y, fstairs_x, '<');
    }
    if (current_user.current_floor <= 4) {
        int stairs_room_index = rand() % number_of_rooms;
        istairs_x = rooms[stairs_room_index].center.x - rooms[stairs_room_index].len2 / 2 + 2 + (rand() % (rooms[stairs_room_index].len2 - 4));
        istairs_y = rooms[stairs_room_index].center.y - rooms[stairs_room_index].len1 / 2 + 2 + (rand() % (rooms[stairs_room_index].len1 - 4));
        mvaddch(istairs_y, istairs_x, '>');
    }
    if (current_user.current_floor == 4) {
        int gang_room = rand() % number_of_rooms;
        gang_x = rooms[gang_room].center.x - rooms[gang_room].len2 / 2 + 2;
        gang_y = rooms[gang_room].center.y - rooms[gang_room].len1 / 2 + 3;
        attron(COLOR_PAIR(6));
        mvaddch(gang_y, gang_x, 'R');
        attroff(COLOR_PAIR(6));
    }

    user_information();
    save_map(current_user.current_floor);
    render_hidden_map(current_user.current_floor - 1);

    int random_room_for_H_xy = rand() % number_of_rooms;
    int char_x = rooms[random_room_for_H_xy].center.x;
    int char_y = rooms[random_room_for_H_xy].center.y;
    show_room(&char_x, &char_y, current_user.current_floor);
    attron(COLOR_PAIR(color_pair_of_h) | A_BOLD);
    mvaddch(char_y, char_x, 'H');
    attroff(COLOR_PAIR(color_pair_of_h) | A_BOLD);

    int ch;
    keypad(stdscr, TRUE);
    while ((ch = getch()) != 'b') {
        time(&current_time);
        int x_D, y_D, x_F, y_F, x_G, y_G, x_S, y_S, x_U, y_U;
        move_character(&char_x, &char_y, ch);
        if (find_D(&char_x, &char_y, &x_D, &y_D)) move_D(&char_x, &char_y, &x_D, &y_D);
        else if (find_F(&char_x, &char_y, &x_F, &y_F)) move_F(&char_x, &char_y, &x_F, &y_F);
        else if (find_G(&char_x, &char_y, &x_G, &y_G)) move_G(&char_x, &char_y, &x_G, &y_G);
        else if (find_S(&char_x, &char_y, &x_S, &y_S)) move_S(&char_x, &char_y, &x_S, &y_S);
        else if (find_U(&char_x, &char_y, &x_U, &y_U)) move_U(&char_x, &char_y, &x_U, &y_U);
        save_map(current_user.current_floor);
        if (current_time - itime > 5) {
            for (int i = COLS - 39; i < COLS; i++) {
                for (int j = LINES - 21; j < LINES - 11; j++) {
                    mvaddch(j, i, ' ');
                }
            }
        }
        if (current_time - itime > 5) {
            for (int i = COLS - 39; i < COLS; i++) {
                for (int j = LINES - 9; j < LINES; j++) {
                    mvaddch(j, i, ' ');
                }
            }
        }
    }
    
}

int find_D(int *x, int *y, int *x_D, int *y_D) {

    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
        for (int i = 0; i < LINES / 2; i++) {
            for (int j = 0; j < (COLS - 40) / 3; j++) {
                chtype cell = mvinch(i, j);
                char character = cell & A_CHARTEXT;
                if (character == 'D') {
                    *x_D = j;
                    *y_D = i;
                    current_user.enemies[current_user.current_floor - 1][0] = 1;
                    return 1;
                }
            }
        }
    }
    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
        for (int i = 0; i < LINES / 2; i++) {
            for (int j = (COLS - 40) / 3; j < 2 * (COLS - 40) / 3; j++) {
                chtype cell = mvinch(i, j);
                char character = cell & A_CHARTEXT;
                if (character == 'D') {
                    *x_D = j;
                    *y_D = i;
                    current_user.enemies[current_user.current_floor - 1][1] = 1;
                    return 1;
                }
            }
        }
    }
    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
        for (int i = 0; i < LINES / 2; i++) {
            for (int j = 2 * (COLS - 40) / 3; j < (COLS - 40); j++) {
                chtype cell = mvinch(i, j);
                char character = cell & A_CHARTEXT;
                if (character == 'D') {
                    *x_D = j;
                    *y_D = i;
                    current_user.enemies[current_user.current_floor - 1][2] = 1;
                    return 1;
                }
            }
        }
    }
    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
        for (int i = LINES / 2; i < LINES; i++) {
            for (int j = 0; j < (COLS - 40) / 3; j++) {
                chtype cell = mvinch(i, j);
                char character = cell & A_CHARTEXT;
                if (character == 'D') {
                    *x_D = j;
                    *y_D = i;
                    current_user.enemies[current_user.current_floor - 1][5] = 1;
                    return 1;
                }
            }
        }
    }
    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
        for (int i = LINES / 2; i < LINES; i++) {
            for (int j = (COLS - 40) / 3; j < 2 * (COLS - 40) / 3; j++) {
                chtype cell = mvinch(i, j);
                char character = cell & A_CHARTEXT;
                if (character == 'D') {
                    *x_D = j;
                    *y_D = i;
                    current_user.enemies[current_user.current_floor - 1][4] = 1;
                    return 1;
                }
            }
        }
    }
    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
        for (int i = LINES / 2; i < LINES; i++) {
            for (int j = 2 * (COLS - 40) / 3; j < (COLS - 40); j++) {
                chtype cell = mvinch(i, j);
                char character = cell & A_CHARTEXT;
                if (character == 'D') {
                    *x_D = j;
                    *y_D = i;
                    current_user.enemies[current_user.current_floor - 1][3] = 1;
                    return 1;
                }
            }
        }
    }
    return 0;
}

int find_F(int *x, int *y, int *x_F, int *y_F) {

    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
        for (int i = 0; i < LINES / 2; i++) {
            for (int j = 0; j < (COLS - 40) / 3; j++) {
                chtype cell = mvinch(i, j);
                char character = cell & A_CHARTEXT;
                if (character == 'F') {
                    *x_F = j;
                    *y_F = i;
                    current_user.enemies[current_user.current_floor - 1][0] = 2;
                    return 1;
                }
            }
        }
    }
    else if (*x > ((COLS - 40) - 40) / 3 && *y > 0 && *x < 2 * ((COLS - 40) - 40) / 3 && *y < LINES / 2) {
        for (int i = 0; i < LINES / 2; i++) {
            for (int j = ((COLS - 40) - 40) / 3; j < 2 * ((COLS - 40) - 40) / 3; j++) {
                chtype cell = mvinch(i, j);
                char character = cell & A_CHARTEXT;
                if (character == 'F') {
                    *x_F = j;
                    *y_F = i;
                    current_user.enemies[current_user.current_floor - 1][1] = 2;
                    return 1;
                }
            }
        }
    }
    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
        for (int i = 0; i < LINES / 2; i++) {
            for (int j = 2 * (COLS - 40) / 3; j < (COLS - 40); j++) {
                chtype cell = mvinch(i, j);
                char character = cell & A_CHARTEXT;
                if (character == 'F') {
                    *x_F = j;
                    *y_F = i;
                    current_user.enemies[current_user.current_floor - 1][2] = 2;
                    return 1;
                }
            }
        }
    }
    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
        for (int i = LINES / 2; i < LINES; i++) {
            for (int j = 0; j < (COLS - 40) / 3; j++) {
                chtype cell = mvinch(i, j);
                char character = cell & A_CHARTEXT;
                if (character == 'F') {
                    *x_F = j;
                    *y_F = i;
                    current_user.enemies[current_user.current_floor - 1][5] = 2;
                    return 1;
                }
            }
        }
    }
    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
        for (int i = LINES / 2; i < LINES; i++) {
            for (int j = (COLS - 40) / 3; j < 2 * (COLS - 40) / 3; j++) {
                chtype cell = mvinch(i, j);
                char character = cell & A_CHARTEXT;
                if (character == 'F') {
                    *x_F = j;
                    *y_F = i;
                    current_user.enemies[current_user.current_floor - 1][4] = 2;
                    return 1;
                }
            }
        }
    }
    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
        for (int i = LINES / 2; i < LINES; i++) {
            for (int j = 2 * (COLS - 40) / 3; j < (COLS - 40); j++) {
                chtype cell = mvinch(i, j);
                char character = cell & A_CHARTEXT;
                if (character == 'F') {
                    *x_F = j;
                    *y_F = i;
                    current_user.enemies[current_user.current_floor - 1][3] = 2;
                    return 1;
                }
            }
        }
    }
    return 0;
}

int find_G(int *x, int *y, int *x_G, int *y_G) {

    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
        for (int i = 0; i < LINES / 2; i++) {
            for (int j = 0; j < (COLS - 40) / 3; j++) {
                chtype cell = mvinch(i, j);
                char character = cell & A_CHARTEXT;
                if (character == 'G') {
                    *x_G = j;
                    *y_G = i;
                    current_user.enemies[current_user.current_floor - 1][0] = 3;
                    return 1;
                }
            }
        }
    }
    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
        for (int i = 0; i < LINES / 2; i++) {
            for (int j = (COLS - 40) / 3; j < 2 * (COLS - 40) / 3; j++) {
                chtype cell = mvinch(i, j);
                char character = cell & A_CHARTEXT;
                if (character == 'G') {
                    *x_G = j;
                    *y_G = i;
                    current_user.enemies[current_user.current_floor - 1][1] = 3;
                    return 1;
                }
            }
        }
    }
    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
        for (int i = 0; i < LINES / 2; i++) {
            for (int j = 2 * (COLS - 40) / 3; j < (COLS - 40); j++) {
                chtype cell = mvinch(i, j);
                char character = cell & A_CHARTEXT;
                if (character == 'G') {
                    *x_G = j;
                    *y_G = i;
                    current_user.enemies[current_user.current_floor - 1][2] = 3;
                    return 1;
                }
            }
        }
    }
    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
        for (int i = LINES / 2; i < LINES; i++) {
            for (int j = 0; j < (COLS - 40) / 3; j++) {
                chtype cell = mvinch(i, j);
                char character = cell & A_CHARTEXT;
                if (character == 'G') {
                    *x_G = j;
                    *y_G = i;
                    current_user.enemies[current_user.current_floor - 1][5] = 3;
                    return 1;
                }
            }
        }
    }
    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
        for (int i = LINES / 2; i < LINES; i++) {
            for (int j = (COLS - 40) / 3; j < 2 * (COLS - 40) / 3; j++) {
                chtype cell = mvinch(i, j);
                char character = cell & A_CHARTEXT;
                if (character == 'G') {
                    *x_G = j;
                    *y_G = i;
                    current_user.enemies[current_user.current_floor - 1][4] = 3;
                    return 1;
                }
            }
        }
    }
    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
        for (int i = LINES / 2; i < LINES; i++) {
            for (int j = 2 * (COLS - 40) / 3; j < (COLS - 40); j++) {
                chtype cell = mvinch(i, j);
                char character = cell & A_CHARTEXT;
                if (character == 'G') {
                    *x_G = j;
                    *y_G = i;
                    current_user.enemies[current_user.current_floor - 1][3] = 3;
                    return 1;
                }
            }
        }
    }
    return 0;
}

int find_S(int *x, int *y, int *x_S, int *y_S) {

    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
        for (int i = 0; i < LINES / 2; i++) {
            for (int j = 0; j < (COLS - 40) / 3; j++) {
                chtype cell = mvinch(i, j);
                char character = cell & A_CHARTEXT;
                if (character == 'S') {
                    *x_S = j;
                    *y_S = i;
                    current_user.enemies[current_user.current_floor - 1][0] = 4;
                    return 1;
                }
            }
        }
    }
    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
        for (int i = 0; i < LINES / 2; i++) {
            for (int j = (COLS - 40) / 3; j < 2 * (COLS - 40) / 3; j++) {
                chtype cell = mvinch(i, j);
                char character = cell & A_CHARTEXT;
                if (character == 'S') {
                    *x_S = j;
                    *y_S = i;
                    current_user.enemies[current_user.current_floor - 1][1] = 4;
                    return 1;
                }
            }
        }
    }
    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
        for (int i = 0; i < LINES / 2; i++) {
            for (int j = 2 * (COLS - 40) / 3; j < (COLS - 40); j++) {
                chtype cell = mvinch(i, j);
                char character = cell & A_CHARTEXT;
                if (character == 'S') {
                    *x_S = j;
                    *y_S = i;
                    current_user.enemies[current_user.current_floor - 1][2] = 4;
                    return 1;
                }
            }
        }
    }
    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
        for (int i = LINES / 2; i < LINES; i++) {
            for (int j = 0; j < (COLS - 40) / 3; j++) {
                chtype cell = mvinch(i, j);
                char character = cell & A_CHARTEXT;
                if (character == 'S') {
                    *x_S = j;
                    *y_S = i;
                    current_user.enemies[current_user.current_floor - 1][5] = 4;
                    return 1;
                }
            }
        }
    }
    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
        for (int i = LINES / 2; i < LINES; i++) {
            for (int j = (COLS - 40) / 3; j < 2 * (COLS - 40) / 3; j++) {
                chtype cell = mvinch(i, j);
                char character = cell & A_CHARTEXT;
                if (character == 'S') {
                    *x_S = j;
                    *y_S = i;
                    current_user.enemies[current_user.current_floor - 1][4] = 4;
                    return 1;
                }
            }
        }
    }
    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
        for (int i = LINES / 2; i < LINES; i++) {
            for (int j = 2 * (COLS - 40) / 3; j < (COLS - 40); j++) {
                chtype cell = mvinch(i, j);
                char character = cell & A_CHARTEXT;
                if (character == 'S') {
                    *x_S = j;
                    *y_S = i;
                    current_user.enemies[current_user.current_floor - 1][3] = 4;
                    return 1;
                }
            }
        }
    }
    return 0;
}

int find_U(int *x, int *y, int *x_U, int *y_U) {

    if (current_user.current_floor == 5) {
        for (int i = 18; i < 33; i++) {
            for (int j = 34; j < 109; j++) {
                chtype cell = mvinch(i, j);
                char character = cell & A_CHARTEXT;
                if (character == 'U') {
                    *x_U = j;
                    *y_U = i;
                    return 1;
                }
            }
        }
        return 0;
    }
    else {
        if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
            for (int i = 0; i < LINES / 2; i++) {
                for (int j = 0; j < (COLS - 40) / 3; j++) {
                    chtype cell = mvinch(i, j);
                    char character = cell & A_CHARTEXT;
                    if (character == 'U') {
                        *x_U = j;
                        *y_U = i;
                        current_user.enemies[current_user.current_floor - 1][0] = 5;
                        return 1;
                    }
                }
            }
        }
        else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
            for (int i = 0; i < LINES / 2; i++) {
                for (int j = (COLS - 40) / 3; j < 2 * (COLS - 40) / 3; j++) {
                    chtype cell = mvinch(i, j);
                    char character = cell & A_CHARTEXT;
                    if (character == 'U') {
                        *x_U = j;
                        *y_U = i;
                        current_user.enemies[current_user.current_floor - 1][1] = 5;
                        return 1;
                    }
                }
            }
        }
        else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
            for (int i = 0; i < LINES / 2; i++) {
                for (int j = 2 * (COLS - 40) / 3; j < (COLS - 40); j++) {
                    chtype cell = mvinch(i, j);
                    char character = cell & A_CHARTEXT;
                    if (character == 'U') {
                        *x_U = j;
                        *y_U = i;
                        current_user.enemies[current_user.current_floor - 1][2] = 5;
                        return 1;
                    }
                }
            }
        }
        else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
            for (int i = LINES / 2; i < LINES; i++) {
                for (int j = 0; j < (COLS - 40) / 3; j++) {
                    chtype cell = mvinch(i, j);
                    char character = cell & A_CHARTEXT;
                    if (character == 'U') {
                        *x_U = j;
                        *y_U = i;
                        current_user.enemies[current_user.current_floor - 1][5] = 5;
                        return 1;
                    }
                }
            }
        }
        else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
            for (int i = LINES / 2; i < LINES; i++) {
                for (int j = (COLS - 40) / 3; j < 2 * (COLS - 40) / 3; j++) {
                    chtype cell = mvinch(i, j);
                    char character = cell & A_CHARTEXT;
                    if (character == 'U') {
                        *x_U = j;
                        *y_U = i;
                        current_user.enemies[current_user.current_floor - 1][4] = 5;
                        return 1;
                    }
                }
            }
        }
        else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
            for (int i = LINES / 2; i < LINES; i++) {
                for (int j = 2 * (COLS - 40) / 3; j < (COLS - 40); j++) {
                    chtype cell = mvinch(i, j);
                    char character = cell & A_CHARTEXT;
                    if (character == 'U') {
                        *x_U = j;
                        *y_U = i;
                        current_user.enemies[current_user.current_floor - 1][3] = 5;
                        return 1;
                    }
                }
            }
        }
        return 0;
    }
}

void press_m() {

    //clear();
    start_color();
    init_pair(1, COLOR_WHITE, COLOR_BLACK);
    init_pair(2, COLOR_WHITE, COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);
    init_pair(4, COLOR_RED, COLOR_BLACK);
    init_pair(5, COLOR_GREEN, COLOR_BLACK);
    init_pair(6, COLOR_BLUE, COLOR_BLACK);
    init_pair(7, COLOR_MAGENTA, COLOR_BLACK);
    init_pair(8, COLOR_CYAN, COLOR_BLACK);

    int floor = current_user.current_floor - 1; 

    for (int i = 0; i < TERM_LINES; i++) {
        for (int j = 0; j < TERM_COLS; j++) {
            
            if (j > 0 && i > 0 && j < (COLS - 40) / 3 && i < LINES / 2) {
                if (current_user.regular_room_number[floor][0] == 0
                || current_user.regular_room_number[floor][1] == 0
                || current_user.regular_room_number[floor][2] == 0) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 0
                || current_user.enchant_room_number[floor][1] == 0) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 0) {
                    color_pair_for_dot = 6;
                }
            }
            else if (j > (COLS - 40) / 3 && i > 0 && j < 2 * (COLS - 40) / 3 && i < LINES / 2) {
                if (current_user.regular_room_number[floor][0] == 1
                || current_user.regular_room_number[floor][1] == 1
                || current_user.regular_room_number[floor][2] == 1) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 1
                || current_user.enchant_room_number[floor][1] == 1) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 1) {
                    color_pair_for_dot = 6;
                }
            }
            else if (j > 2 * (COLS - 40) / 3 && i > 0 && j < (COLS - 40) && i < LINES / 2) {
                if (current_user.regular_room_number[floor][0] == 2
                || current_user.regular_room_number[floor][1] == 2
                || current_user.regular_room_number[floor][2] == 2) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 2
                || current_user.enchant_room_number[floor][1] == 2) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 2) {
                    color_pair_for_dot = 6;
                }
            }
            else if (j > 0 && i > LINES / 2 && j < (COLS - 40) / 3 && i < LINES) {
                if (current_user.regular_room_number[floor][0] == 5
                || current_user.regular_room_number[floor][1] == 5
                || current_user.regular_room_number[floor][2] == 5) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 5
                || current_user.enchant_room_number[floor][1] == 5) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 5) {
                    color_pair_for_dot = 6;
                }
            }
            else if (j > (COLS - 40) / 3 && i > LINES / 2 && j < 2 * (COLS - 40) / 3 && i < LINES) {
                if (current_user.regular_room_number[floor][0] == 4
                || current_user.regular_room_number[floor][1] == 4
                || current_user.regular_room_number[floor][2] == 4) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 4
                || current_user.enchant_room_number[floor][1] == 4) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 4) {
                    color_pair_for_dot = 6;
                }
            }
            else if (j > 2 * (COLS - 40) / 3 && i > LINES / 2 && j < (COLS - 40) && i < LINES) {
                if (current_user.regular_room_number[floor][0] == 3
                || current_user.regular_room_number[floor][1] == 3
                || current_user.regular_room_number[floor][2] == 3) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 3
                || current_user.enchant_room_number[floor][1] == 3) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 3) {
                    color_pair_for_dot = 6;
                }
            }
            if (current_user.floors[floor][i][j] == 'H') {
                attron(COLOR_PAIR(color_pair_of_h) | A_BOLD);
                mvaddch(i, j, current_user.floors[floor][i][j]);
                attroff(COLOR_PAIR(color_pair_of_h) | A_BOLD);
            }
            if (current_user.floors[floor][i][j] == '.') {
                attron(COLOR_PAIR(color_pair_for_dot)); 
                mvaddch(i, j, current_user.floors[floor][i][j]);
                attroff(COLOR_PAIR(color_pair_for_dot));
            }
            else if (current_user.floors[floor][i][j] == '#') {
                attron(COLOR_PAIR(2)); 
                mvaddch(i, j, current_user.floors[floor][i][j]);
                attroff(COLOR_PAIR(2));
            }
            else if (current_user.floors[floor][i][j] == 'R') {
                attron(COLOR_PAIR(6)); 
                mvaddch(i, j, current_user.floors[floor][i][j]);
                attroff(COLOR_PAIR(6));
            }
            else if (current_user.floors[floor][i][j] == 'g') {
                if (j == current_user.mace_x[floor] && i == current_user.mace_y[floor]) {
                    attron(COLOR_PAIR(6));
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(6));
                }
                if (j == current_user.dagger_x[floor] && i == current_user.dagger_y[floor]) {
                    attron(COLOR_PAIR(5));
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(5));
                }
                if (j == current_user.wand_x[floor] && i == current_user.wand_y[floor]) {
                    attron(COLOR_PAIR(4));
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(4));
                }
                if (j == current_user.arrow_x[floor] && i == current_user.arrow_y[floor]) {
                    attron(COLOR_PAIR(3));
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(3));
                }
                if (j == current_user.sword_x[floor] && i == current_user.sword_y[floor]) {
                    attron(COLOR_PAIR(7));
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(7));
                }
            }
            else if (current_user.floors[floor][i][j] == 's') {
                if (j == current_user.hspell_x[floor] && i == current_user.hspell_y[floor]) {
                    attron(COLOR_PAIR(5));
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(5));
                }
                if (j == current_user.sspell_x[floor] && i == current_user.sspell_y[floor]) {
                    attron(COLOR_PAIR(7));
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(7));
                }
                if (j == current_user.dspell_x[floor] && i == current_user.dspell_y[floor]) {
                    attron(COLOR_PAIR(6));
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(6));
                }
            }
            else if (current_user.floors[floor][i][j] == '*') {
                if (j == current_user.ngold_x[floor] && i == current_user.ngold_y[floor]) {
                    attron(COLOR_PAIR(5));
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(5));
                }
                if (j == current_user.bgold_x[floor] && i == current_user.bgold_y[floor]) {
                    attron(COLOR_PAIR(7));
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(7));
                }
                if (j == current_user.sgold_x[floor] && i == current_user.sgold_y[floor]) {
                    attron(COLOR_PAIR(6));
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(6));
                }
            }
            else if (current_user.floors[floor][i][j] == 'f') {
                if (j == current_user.nfood_x[floor] && i == current_user.nfood_y[floor]) {
                    attron(COLOR_PAIR(6));
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(6));
                }
                if (j == current_user.efood_x[floor] && i == current_user.efood_y[floor]) {
                    attron(COLOR_PAIR(5));
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(5));
                }
                if (j == current_user.mfood_x[floor] && i == current_user.mfood_y[floor]) {
                    attron(COLOR_PAIR(7));
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(7));
                }
                if (j == current_user.sfood_x[floor] && i == current_user.sfood_y[floor]) {
                    attron(COLOR_PAIR(3));
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(3));
                }
            }
            else if (current_user.floors[floor][i][j] == '_') {
                attron(COLOR_PAIR(2)); 
                mvaddch(i, j, current_user.floors[floor][i][j]);
                attroff(COLOR_PAIR(2));
            }
            else if (current_user.floors[floor][i][j] == '|') {
                attron(COLOR_PAIR(2)); 
                mvaddch(i, j, current_user.floors[floor][i][j]);
                attroff(COLOR_PAIR(2));
            }
            else if (current_user.floors[floor][i][j] == 'O') {
                attron(COLOR_PAIR(2)); 
                mvaddch(i, j, current_user.floors[floor][i][j]);
                attroff(COLOR_PAIR(2));
            }
            else if (current_user.floors[floor][i][j] == '<') {
                attron(COLOR_PAIR(2)); 
                mvaddch(i, j, current_user.floors[floor][i][j]);
                attroff(COLOR_PAIR(2));
            }
            else if (current_user.floors[floor][i][j] == '>') {
                attron(COLOR_PAIR(2)); 
                mvaddch(i, j, current_user.floors[floor][i][j]);
                attroff(COLOR_PAIR(2));
            }
            else if (current_user.floors[floor][i][j] == '+') {
                attron(COLOR_PAIR(2)); 
                mvaddch(i, j, current_user.floors[floor][i][j]);
                attroff(COLOR_PAIR(2));
            }  
            else if (current_user.floors[floor][i][j] == 'D') {
                attron(COLOR_PAIR(2)); 
                mvaddch(i, j, current_user.floors[floor][i][j]);
                attroff(COLOR_PAIR(2));
            }
            else if (current_user.floors[floor][i][j] == 'F') {
                attron(COLOR_PAIR(2)); 
                mvaddch(i, j, current_user.floors[floor][i][j]);
                attroff(COLOR_PAIR(2));
            }
            else if (current_user.floors[floor][i][j] == 'G') {
                attron(COLOR_PAIR(2)); 
                mvaddch(i, j, current_user.floors[floor][i][j]);
                attroff(COLOR_PAIR(2));
            }
            else if (current_user.floors[floor][i][j] == 'S') {
                attron(COLOR_PAIR(2)); 
                mvaddch(i, j, current_user.floors[floor][i][j]);
                attroff(COLOR_PAIR(2));
            }
            else if (current_user.floors[floor][i][j] == 'U') {
                attron(COLOR_PAIR(2)); 
                mvaddch(i, j, current_user.floors[floor][i][j]);
                attroff(COLOR_PAIR(2));
            }  
        }
    }

}

void press_m_baa() {

    //clear();
    user_information();
    start_color();
    init_pair(1, COLOR_WHITE, COLOR_BLACK);
    init_pair(2, COLOR_WHITE, COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);
    init_pair(4, COLOR_RED, COLOR_BLACK);
    init_pair(5, COLOR_GREEN, COLOR_BLACK);
    init_pair(6, COLOR_BLUE, COLOR_BLACK);
    init_pair(7, COLOR_MAGENTA, COLOR_BLACK);
    init_pair(8, COLOR_CYAN, COLOR_BLACK);

    int floor = current_user.current_floor - 1;

    for (int i = 0; i < TERM_LINES; i++) {
        for (int j = 0; j < TERM_COLS; j++) {
            
            if (j > 0 && i > 0 && j < (COLS - 40) / 3 && i < LINES / 2) {
                if (current_user.regular_room_number[floor][0] == 0
                || current_user.regular_room_number[floor][1] == 0
                || current_user.regular_room_number[floor][2] == 0) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 0
                || current_user.enchant_room_number[floor][1] == 0) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 0) {
                    color_pair_for_dot = 6;
                }
            }
            else if (j > (COLS - 40) / 3 && i > 0 && j < 2 * (COLS - 40) / 3 && i < LINES / 2) {
                if (current_user.regular_room_number[floor][0] == 1
                || current_user.regular_room_number[floor][1] == 1
                || current_user.regular_room_number[floor][2] == 1) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 1
                || current_user.enchant_room_number[floor][1] == 1) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 1) {
                    color_pair_for_dot = 6;
                }
            }
            else if (j > 2 * (COLS - 40) / 3 && i > 0 && j < (COLS - 40) && i < LINES / 2) {
                if (current_user.regular_room_number[floor][0] == 2
                || current_user.regular_room_number[floor][1] == 2
                || current_user.regular_room_number[floor][2] == 2) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 2
                || current_user.enchant_room_number[floor][1] == 2) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 2) {
                    color_pair_for_dot = 6;
                }
            }
            else if (j > 0 && i > LINES / 2 && j < (COLS - 40) / 3 && i < LINES) {
                if (current_user.regular_room_number[floor][0] == 5
                || current_user.regular_room_number[floor][1] == 5
                || current_user.regular_room_number[floor][2] == 5) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 5
                || current_user.enchant_room_number[floor][1] == 5) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 5) {
                    color_pair_for_dot = 6;
                }
            }
            else if (j > (COLS - 40) / 3 && i > LINES / 2 && j < 2 * (COLS - 40) / 3 && i < LINES) {
                if (current_user.regular_room_number[floor][0] == 4
                || current_user.regular_room_number[floor][1] == 4
                || current_user.regular_room_number[floor][2] == 4) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 4
                || current_user.enchant_room_number[floor][1] == 4) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 4) {
                    color_pair_for_dot = 6;
                }
            }
            else if (j > 2 * (COLS - 40) / 3 && i > LINES / 2 && j < (COLS - 40) && i < LINES) {
                if (current_user.regular_room_number[floor][0] == 3
                || current_user.regular_room_number[floor][1] == 3
                || current_user.regular_room_number[floor][2] == 3) {
                    color_pair_for_dot = 4;
                }
                else if (current_user.enchant_room_number[floor][0] == 3
                || current_user.enchant_room_number[floor][1] == 3) {
                    color_pair_for_dot = 7;
                }
                else if (current_user.night_mare_room_number[floor] == 3) {
                    color_pair_for_dot = 6;
                }
            }
            if (current_user.check[floor][i][j] == 1) {
                if (current_user.floors[floor][i][j] == 'H') {
                    attron(COLOR_PAIR(color_pair_of_h) | A_BOLD);
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(color_pair_of_h) | A_BOLD);
                }
                if (current_user.floors[floor][i][j] == '.') {
                    attron(COLOR_PAIR(color_pair_for_dot)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(color_pair_for_dot));
                }
                else if (current_user.floors[floor][i][j] == '#') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'R') {
                    attron(COLOR_PAIR(6)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(6));
                }
                else if (current_user.floors[floor][i][j] == 'g') {
                    if (j == current_user.mace_x[floor] && i == current_user.mace_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                    if (j == current_user.dagger_x[floor] && i == current_user.dagger_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.wand_x[floor] && i == current_user.wand_y[floor]) {
                        attron(COLOR_PAIR(4));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(4));
                    }
                    if (j == current_user.arrow_x[floor] && i == current_user.arrow_y[floor]) {
                        attron(COLOR_PAIR(3));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(3));
                    }
                    if (j == current_user.sword_x[floor] && i == current_user.sword_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                }
                else if (current_user.floors[floor][i][j] == 's') {
                    if (j == current_user.hspell_x[floor] && i == current_user.hspell_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.sspell_x[floor] && i == current_user.sspell_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.dspell_x[floor] && i == current_user.dspell_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                }
                else if (current_user.floors[floor][i][j] == '*') {
                    if (j == current_user.ngold_x[floor] && i == current_user.ngold_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.bgold_x[floor] && i == current_user.bgold_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.sgold_x[floor] && i == current_user.sgold_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                }
                else if (current_user.floors[floor][i][j] == 'f') {
                    if (j == current_user.nfood_x[floor] && i == current_user.nfood_y[floor]) {
                        attron(COLOR_PAIR(6));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(6));
                    }
                    if (j == current_user.efood_x[floor] && i == current_user.efood_y[floor]) {
                        attron(COLOR_PAIR(5));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(5));
                    }
                    if (j == current_user.mfood_x[floor] && i == current_user.mfood_y[floor]) {
                        attron(COLOR_PAIR(7));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(7));
                    }
                    if (j == current_user.sfood_x[floor] && i == current_user.sfood_y[floor]) {
                        attron(COLOR_PAIR(3));
                        mvaddch(i, j, current_user.floors[floor][i][j]);
                        attroff(COLOR_PAIR(3));
                    }
                }
                else if (current_user.floors[floor][i][j] == '_') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '|') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'O') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '<') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '>') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == '+') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }  
                else if (current_user.floors[floor][i][j] == 'D') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'F') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'G') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'S') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }
                else if (current_user.floors[floor][i][j] == 'U') {
                    attron(COLOR_PAIR(2)); 
                    mvaddch(i, j, current_user.floors[floor][i][j]);
                    attroff(COLOR_PAIR(2));
                }  
            }
            else {
                attron(COLOR_PAIR(9));        
                mvaddch(i, j, current_user.floors[floor][i][j]);  
                attroff(COLOR_PAIR(9));
            }
        }
    }

}

void floor_1_warning() {

    attron(COLOR_PAIR(4) | A_BOLD);
    mvprintw(LINES - 5, COLS - 34, "You are on the first floor!");
    attroff(COLOR_PAIR(4) | A_BOLD);

}

void floor_4_warning() {

    attron(COLOR_PAIR(4) | A_BOLD);
    mvprintw(LINES - 5, COLS - 33, "You are on the last floor!");
    attroff(COLOR_PAIR(4) | A_BOLD);

}

void user_information() {

    start_color();
    attron(COLOR_PAIR(5) | A_BOLD);
    for (int i = 0; i < LINES; i++) {
        mvaddch(i, COLS - 40, '|');
    }
    mvprintw(1, COLS - 24, "move up");
    mvprintw(2, COLS - 25, "Q   W   E");
    mvprintw(3, COLS - 25, "A       D");
    mvprintw(4, COLS - 25, "Z   S   C");
    mvprintw(3, COLS - 15, "move right");
    mvprintw(3, COLS - 35, "move left");
    mvprintw(5, COLS - 25, "move down");
    mvprintw(7, COLS - 28, "User: %s", current_user.username);
    mvprintw(9, COLS - 24, "Floor: %d", current_user.current_floor);
    mvprintw(11, COLS - 33, "Press I to see your guns.");
    mvprintw(13, COLS - 33, "Press O to see your foods.");
    mvprintw(15, COLS - 33, "Press T to see your spells.");
    mvprintw(17, COLS - 33, "Press G to see your golds.");
    mvprintw(19, COLS - 32, "Press M to see full map.");
    mvprintw(21, COLS - 30, "Press F to go long!");
    mvprintw(23, COLS - 32, "< upstairs | > downstairs");
    mvprintw(25, COLS - 38, "Hearts: ");
    attroff(COLOR_PAIR(5) | A_BOLD);
    show_hearts();
    attron(COLOR_PAIR(5) | A_BOLD);
    show_hunger();
    for (int i = COLS - 39; i < COLS; i++) {
        mvaddch(LINES - 22, i, '_');
    }
    for (int i = COLS - 39; i < COLS; i++) {
        mvaddch(LINES - 11, i, '_');
    }
    mvprintw(LINES - 10, COLS - 24, "Messages");
    attroff(COLOR_PAIR(5) | A_BOLD);

}

void show_guns() {

    attron(COLOR_PAIR(5) | A_BOLD);
    for (int i = COLS - 39; i < COLS; i++) {
        for (int j = LINES - 21; j < LINES - 11; j++) {
            mvaddch(j, i, ' ');
        }
    }
    mvprintw(LINES - 20, COLS - 38, "Number of maces ⚒ = %d", current_user.number_of_maces);
    mvprintw(LINES - 19, COLS - 38, "Number of daggers 🗡 = %d", current_user.number_of_daggers);
    mvprintw(LINES - 18, COLS - 38, "Number of magic wands ⚕ = %d", current_user.number_of_magic_wands);
    mvprintw(LINES - 17, COLS - 38, "Number of normal arrows ➳ = %d", current_user.number_of_normal_arrows);
    mvprintw(LINES - 16, COLS - 38, "Number of swords ⚔ = %d", current_user.number_of_swords);
    mvprintw(LINES - 14, COLS - 38, "Press H to change your gun.");
    char current_gun[20];

    if (current_user.current_gun == 1) {
        strcpy(current_gun, "Mace");
    }
    else if (current_user.current_gun == 2) {
        strcpy(current_gun, "Dagger");
    }
    else if (current_user.current_gun == 3) {
        strcpy(current_gun, "Magic wand");
    }
    else if (current_user.current_gun == 4) {
        strcpy(current_gun, "Normal arrow");
    }
    else if (current_user.current_gun == 5) {
        strcpy(current_gun, "Sword");
    }

    mvprintw(LINES - 12, COLS - 38, "Your currently gun is %s", current_gun);
    attroff(COLOR_PAIR(5) | A_BOLD);
    int ch = getch();
    if (ch == 'h') {
        if (current_user.current_floor == 5) {
            can_not_change_gun_on_gang_room();
        }
        else {
            change_gun();
        }
        return;
    }

}

void show_foods() {

    attron(COLOR_PAIR(5) | A_BOLD);
    for (int i = COLS - 39; i < COLS; i++) {
        for (int j = LINES - 21; j < LINES - 11; j++) {
            mvaddch(j, i, ' ');
        }
    }
    mvprintw(LINES - 19, COLS - 38, "Number of normal foods %s = %d", "⛂", current_user.number_of_normal_foods);
    mvprintw(LINES - 17, COLS - 38, "Number of exlnt foods %s = %d", "𝄿", current_user.number_of_excellent_foods);
    mvprintw(LINES - 15, COLS - 38, "Number of magical foods %s = %d", "֍", current_user.number_of_magical_foods);
    mvprintw(LINES - 13, COLS - 38, "Number of spoiled foods %s = %d", "❅", current_user.number_of_spoiled_foods);
    attroff(COLOR_PAIR(5) | A_BOLD);

}

void show_spells() {

    attron(COLOR_PAIR(5) | A_BOLD);
    for (int i = COLS - 39; i < COLS; i++) {
        for (int j = LINES - 21; j < LINES - 11; j++) {
            mvaddch(j, i, ' ');
        }
    }
    mvprintw(LINES - 18, COLS - 38, "Number of health spells %s = %d", "☺", current_user.number_of_health_spells);
    mvprintw(LINES - 16, COLS - 38, "Number of speed spells %s = %d", "☢", current_user.number_of_speed_spells);
    mvprintw(LINES - 14, COLS - 38, "Number of damage spells %s = %d", "☹", current_user.number_of_damage_spells);
    attroff(COLOR_PAIR(5) | A_BOLD);
    
}

void show_golds() {

    attron(COLOR_PAIR(5) | A_BOLD);
    for (int i = COLS - 39; i < COLS; i++) {
        for (int j = LINES - 21; j < LINES - 11; j++) {
            mvaddch(j, i, ' ');
        }
    }
    mvprintw(LINES - 18, COLS - 38, "Number of normal golds %s = %d", "✽", current_user.number_of_normal_golds);
    mvprintw(LINES - 16, COLS - 38, "Number of black golds %s = %d", "⏺", current_user.number_of_black_golds);
    mvprintw(LINES - 14, COLS - 38, "Number of special golds %s = %d", "✿", current_user.number_of_special_golds);
    attroff(COLOR_PAIR(5) | A_BOLD);
    
}

void show_hearts() {

    attron(COLOR_PAIR(4));
    for (int i = COLS - 30; i < COLS; i++) {
        mvprintw(25, i, " ");
    }
    for (int i = 0; i < current_user.hearts; i++) {
        mvprintw(25, COLS - 30 + (i * 2), "♥");
    }
    attroff(COLOR_PAIR(4));

}

void show_hunger() {

    attron(COLOR_PAIR(5) | A_BOLD);
    for (int i = COLS - 30; i < COLS; i++) {
        mvprintw(27, i, " ");
    }
    int hunger;
    if (current_user.hunger > 100) {
        hunger = 100;
    }
    else {
        hunger = current_user.hunger;
    }
    mvprintw(27, COLS - 30, "Hunger situation: %d", hunger);
    attroff(COLOR_PAIR(5) | A_BOLD);

}

void game_over() {

    clear();
    current_user.won_or_lost_last_game = 1;
    mvprintw(LINES / 2 - 2, COLS / 2 - 6, "You lost! 🕋");
    int gold = current_user.number_of_normal_golds + 2 * current_user.number_of_black_golds + 2 * current_user.number_of_special_golds;
    mvprintw(LINES / 2 + 4, COLS / 2 - 16, "Gold you earned from this game: %d", gold);
    current_user.total_gold += gold;
    mvprintw(LINES / 2 + 2, COLS / 2 - 8, "Total gold: %d", current_user.total_gold);
    current_user.total_points += 2 * gold;
    mvprintw(LINES / 2, COLS / 2 - 8, "Total points: %d", current_user.total_points);
    mvprintw(LINES - 1, COLS / 2 - 13, "Press ESC to back to menu.");
    int ch = getch();
    if (ch == 27) {
        pre_game_menu();
        return;
    }

}

void you_won() {

    clear();
    current_user.won_or_lost_last_game = 1;
    current_user.games_completed++;
    mvprintw(LINES / 2 - 2, COLS / 2 - 6, "You won! 😜");
    int gold = 2 * current_user.number_of_normal_golds + 5 * current_user.number_of_black_golds + 4 * current_user.number_of_special_golds;
    mvprintw(LINES / 2 + 4, COLS / 2 - 16, "Gold you earned from this game: %d", gold);
    current_user.total_gold += gold;
    mvprintw(LINES / 2 + 2, COLS / 2 - 8, "Total gold: %d", current_user.total_gold);
    current_user.total_points += 2 * gold;
    mvprintw(LINES / 2, COLS / 2 - 8, "Total points: %d", current_user.total_points);
    mvprintw(LINES - 1, COLS / 2 - 13, "Press ESC to back to menu.");
    int ch = getch();
    if (ch == 27) {
        pre_game_menu();
        return;
    }

}

void mace_warning() {

    attron(COLOR_PAIR(4) | A_BOLD);
    mvprintw(LINES - 5, COLS - 33, "You already have a mace!");
    attroff(COLOR_PAIR(4) | A_BOLD);

}

void change_gun() {

    for (int i = COLS - 39; i < COLS; i++) {
        for (int j = LINES - 21; j < LINES - 11; j++) {
            mvaddch(j, i, ' ');
        }
    }

    char current_gun[20];

    if (current_user.current_gun == 1) {
        strcpy(current_gun, "Mace");
    }
    else if (current_user.current_gun == 2) {
        strcpy(current_gun, "Dagger");
    }
    else if (current_user.current_gun == 3) {
        strcpy(current_gun, "Magic wand");
    }
    else if (current_user.current_gun == 4) {
        strcpy(current_gun, "Normal arrow");
    }
    else if (current_user.current_gun == 5) {
        strcpy(current_gun, "Sword");
    }

    attron(COLOR_PAIR(5) | A_BOLD);
    mvprintw(LINES - 21, COLS - 32, "name - distance - power");
    mvprintw(LINES - 19, COLS - 36, "long-range");
    mvprintw(LINES - 19, COLS - 15, "short-range");
    mvprintw(LINES - 12, COLS - 30, "Press ESC to return.");
    attroff(COLOR_PAIR(5) | A_BOLD);

    const char *left_column[] = {
        "Dagger-5-12",
        "MagicWand-10-15",
        "NrmalArrow-5-5"
    };

    const char *right_column[] = {
        "Mace-1-5",
        "Sword-1-10"
    };

    int left_count = 3; 
    int right_count = 2;
    int choice = 0;
    int column = 0; 

    while (1) {

        for (int i = 0; i < left_count; i++) {
            if (i == choice && column == 0) {
                attron(A_REVERSE);
                attron(COLOR_PAIR(5));
            }
            mvprintw(LINES - 17 + (2 * i), COLS - 36, "%s", left_column[i]);
            if (i == choice && column == 0) {
                attroff(A_REVERSE);
                attroff(COLOR_PAIR(5));
            }
        }

        for (int i = 0; i < right_count; i++) {
            if (i == choice && column == 1) {
                attron(A_REVERSE);
                attron(COLOR_PAIR(5));
            }
            mvprintw(LINES - 17 + (2 * i), COLS - 15, "%s", right_column[i]);
            if (i == choice && column == 1) {
                attroff(A_REVERSE);
                attroff(COLOR_PAIR(5));
            }
        }

        refresh();

        int ch = getch();
        if (ch == KEY_UP) {
            if (column == 0) {
                choice = (choice == 0) ? left_count - 1 : choice - 1;
            } 
            else {
                choice = (choice == 0) ? right_count - 1 : choice - 1;
            }
        } 
        else if (ch == KEY_DOWN) {
            if (column == 0) {
                choice = (choice == left_count - 1) ? 0 : choice + 1;
            } else {
                choice = (choice == right_count - 1) ? 0 : choice + 1;
            }
        } 
        else if (ch == KEY_LEFT) {
            if (column == 1) {  
                if (choice < left_count) { 
                    column = 0;
                }
            }
        } 
        else if (ch == KEY_RIGHT) {
            if (column == 0) {
                if (choice < right_count) { 
                    column = 1;
                }
            }
        }
        else if (ch == '\n') {
            if (column == 0) {
                switch (choice) {
                    case 0:
                        int gun_number1 = 2;
                        if (current_user.number_of_daggers > 0 && (strncmp(left_column[0], current_gun, 3) != 0)) {
                            show_change_gun(gun_number1);
                            current_user.current_gun = 2;
                            show_guns();
                            break;
                        }
                        else if (strncmp(left_column[0], current_gun, 3) == 0) {
                            same_gun_warning(gun_number1);
                        }
                        else if (current_user.number_of_daggers == 0) {
                            do_not_have_gun_warning(gun_number1);
                        }
                        break;
                    case 1:
                        int gun_number2 = 3;
                        if (current_user.number_of_magic_wands > 0 && (strncmp(left_column[1], current_gun, 3) != 0)) {
                            show_change_gun(gun_number2);
                            current_user.current_gun = 3;
                            show_guns();
                            break;
                        }
                        else if ((strncmp(left_column[0], current_gun, 3) == 0)) {
                            same_gun_warning(gun_number2);
                        }
                        else if (current_user.number_of_magic_wands == 0) {
                            do_not_have_gun_warning(gun_number2);
                        }
                        break;
                    case 2:
                        int gun_number3 = 4;
                        if (current_user.number_of_normal_arrows > 0 && (strncmp(left_column[2], current_gun, 3) != 0)) {
                            show_change_gun(gun_number3);
                            current_user.current_gun = 4;
                            show_guns();
                            break;
                        }
                        else if (strncmp(left_column[0], current_gun, 3) == 0) {
                            same_gun_warning(gun_number3);
                        }
                        else if (current_user.number_of_normal_arrows == 0) {
                            do_not_have_gun_warning(gun_number3);
                        }
                        break;
                }
            } 
            else { 
                switch (choice) {
                    case 0:
                        int gun_number4 = 1;
                        if (current_user.number_of_maces > 0 && (strncmp(right_column[0], current_gun, 3) != 0)) {
                            show_change_gun(gun_number4);
                            current_user.current_gun = 1;
                            show_guns();
                            break;
                        }
                        else if (strncmp(right_column[0], current_gun, 3) == 0) {
                            same_gun_warning(gun_number4);
                        }
                        else if (current_user.number_of_maces == 0) {
                            do_not_have_gun_warning(gun_number4);
                        }
                        break;
                    case 1:
                        int gun_number5 = 5;
                        if (current_user.number_of_swords > 0 && (strncmp(right_column[1], current_gun, 3) != 0)) {
                            show_change_gun(gun_number5);
                            current_user.current_gun = 5;
                            show_guns();
                            break;
                        }
                        else if (strncmp(right_column[1], current_gun, 3) == 0) {
                            same_gun_warning(gun_number5);
                        }
                        else if (current_user.number_of_swords == 0) {
                            do_not_have_gun_warning(gun_number5);
                        }
                        break;
                }
            }
        }
        else if (ch == 27) {
            show_guns();
            break;
        }
    }

}

void do_not_have_gun_warning(int gun_number) {

    for (int i = COLS - 39; i < COLS; i++) {
        for (int j = LINES - 9; j < LINES; j++) {
            mvaddch(j, i, ' ');
        }
    }

    char gun[20];

    if (gun_number == 1) {
        strcpy(gun, "Mace");
    }
    else if (gun_number == 2) {
        strcpy(gun, "Dagger");
    }
    else if (gun_number == 3) {
        strcpy(gun, "Magic wand");
    }
    else if (gun_number == 4) {
        strcpy(gun, "Normal arrow");
    }
    else if (gun_number == 5) {
        strcpy(gun, "Sword");
    }    

    attron(COLOR_PAIR(4) | A_BOLD);
    mvprintw(LINES - 6, COLS - 33, "You do not have %s,", gun);
    mvprintw(LINES - 5, COLS - 33, "select another one!");
    attroff(COLOR_PAIR(4) | A_BOLD);

}

void same_gun_warning(int gun_number) {

    for (int i = COLS - 39; i < COLS; i++) {
        for (int j = LINES - 9; j < LINES; j++) {
            mvaddch(j, i, ' ');
        }
    }

    char gun[20];

    if (gun_number == 1) {
        strcpy(gun, "Mace");
    }
    else if (gun_number == 2) {
        strcpy(gun, "Dagger");
    }
    else if (gun_number == 3) {
        strcpy(gun, "Magic wand");
    }
    else if (gun_number == 4) {
        strcpy(gun, "Normal arrow");
    }
    else if (gun_number == 5) {
        strcpy(gun, "Sword");
    }    

    attron(COLOR_PAIR(4) | A_BOLD);
    mvprintw(LINES - 5, COLS - 36, "You already have %s!!", gun);
    attroff(COLOR_PAIR(4) | A_BOLD);

}

void show_change_gun(int gun_number) {

    for (int i = COLS - 39; i < COLS; i++) {
        for (int j = LINES - 9; j < LINES; j++) {
            mvaddch(j, i, ' ');
        }
    }

    char gun[20];

    if (gun_number == 1) {
        strcpy(gun, "Mace");
    }
    else if (gun_number == 2) {
        strcpy(gun, "Dagger");
    }
    else if (gun_number == 3) {
        strcpy(gun, "Magic wand");
    }
    else if (gun_number == 4) {
        strcpy(gun, "Normal arrow");
    }
    else if (gun_number == 5) {
        strcpy(gun, "Sword");
    }    

    char current_gun[20];

    if (current_user.current_gun == 1) {
        strcpy(current_gun, "Mace");
    }
    else if (current_user.current_gun == 2) {
        strcpy(current_gun, "Dagger");
    }
    else if (current_user.current_gun == 3) {
        strcpy(current_gun, "Magic wand");
    }
    else if (current_user.current_gun == 4) {
        strcpy(current_gun, "Normal arrow");
    }
    else if (current_user.current_gun == 5) {
        strcpy(current_gun, "Sword");
    }

    attron(COLOR_PAIR(4) | A_BOLD);
    mvprintw(LINES - 6, COLS - 36, "Your weapon changed from");
    mvprintw(LINES - 5, COLS - 36, "%s to %s.", current_gun, gun);
    attroff(COLOR_PAIR(4) | A_BOLD);

}

void using_gun(int *x, int *y) {

    if (current_user.current_gun == 1) {
        int dx[] = {-1, -1, -1,  0, 0,  1, 1, 1};
        int dy[] = {-1,  0,  1, -1, 1, -1, 0, 1};
        for (int i = 0; i < 8; i++) {
            int newX = *x + dx[i];
            int newY = *y + dy[i];
            chtype cell = mvinch(newY, newX);
            char character = cell & A_CHARTEXT;
            if (character == 'D') {
                if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][0] += 5;
                }
                else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][1] += 5;
                }
                else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][2] += 5;
                }
                else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][5] += 5;
                }
                else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][4] += 5;
                }
                else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][3] += 5;
                }
                hit_enemy_message("Deamon");
                destroy_enemy(&newX, &newY);
                break;
            }
            else if (character == 'F') {
                if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][0] += 5;
                }
                else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][1] += 5;
                }
                else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][2] += 5;
                }
                else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][5] += 5;
                }
                else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][4] += 5;
                }
                else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][3] += 5;
                }
                hit_enemy_message("FBM");
                destroy_enemy(&newX, &newY);
                break;
            }
            else if (character == 'G') {
                if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][0] += 5;
                }
                else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][1] += 5;
                }
                else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][2] += 5;
                }
                else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][5] += 5;
                }
                else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][4] += 5;
                }
                else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][3] += 5;
                }
                hit_enemy_message("Giant");
                destroy_enemy(&newX, &newY);
                break;
            }
            else if (character == 'S') {
                if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][0] += 5;
                }
                else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][1] += 5;
                }
                else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][2] += 5;
                }
                else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][5] += 5;
                }
                else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][4] += 5;
                }
                else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][3] += 5;
                }
                hit_enemy_message("Snake");
                destroy_enemy(&newX, &newY);
                break;
            }
            else if (character == 'U') {
                if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][0] += 5;
                }
                else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][1] += 5;
                }
                else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][2] += 5;
                }
                else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][5] += 5;
                }
                else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][4] += 5;
                }
                else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][3] += 5;
                }
                hit_enemy_message("Undeed");
                destroy_enemy(&newX, &newY);
                break;
            }
        }
    }
    else if (current_user.current_gun == 2) {
        int ch = getch();
        if (ch == 'w') {
            for (int i = 1; i <= 5; i++) {  
                int newX = *x;
                int newY = *y - i;  
                chtype cell = mvinch(newY, newX);
                char character = cell & A_CHARTEXT;
                if (character == 'D') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 12;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 12;
                    }
                    hit_enemy_message("Deamon");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'F') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 12;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 12;
                    }
                    hit_enemy_message("FBM");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'G') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 12;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 12;
                    }
                    hit_enemy_message("Giant");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'S') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 12;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 12;
                    }
                    hit_enemy_message("Snake");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'U') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 12;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 12;
                    }
                    hit_enemy_message("Undeed");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == '_') {
                    current_user.gun_dropped[current_user.current_floor - 1][newY + 1][newX] = 1;
                    attron(COLOR_PAIR(5));
                    mvaddch(newY + 1, newX, 'g');
                    attroff(COLOR_PAIR(5));
                    break;
                }
            }
        }
        else if (ch == 's') {
            for (int i = 1; i <= 5; i++) {  
                int newX = *x;
                int newY = *y + i;  
                chtype cell = mvinch(newY, newX);
                char character = cell & A_CHARTEXT;
                if (character == 'D') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 12;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 12;
                    }
                    hit_enemy_message("Deamon");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'F') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 12;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 12;
                    }
                    hit_enemy_message("FBM");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'G') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 12;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 12;
                    }
                    hit_enemy_message("Giant");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'S') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 12;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 12;
                    }
                    hit_enemy_message("Snake");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'U') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 12;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 12;
                    }
                    hit_enemy_message("Undeed");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == '_') {
                    current_user.gun_dropped[current_user.current_floor - 1][newY - 1][newX] = 1;
                    attron(COLOR_PAIR(5));
                    mvaddch(newY - 1, newX, 'g');
                    attroff(COLOR_PAIR(5));
                    break;
                }
            }
        }
        else if (ch == 'a') {
            for (int i = 1; i <= 5; i++) {  
                int newX = *x - i;
                int newY = *y;  
                chtype cell = mvinch(newY, newX);
                char character = cell & A_CHARTEXT;
                if (character == 'D') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 12;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 12;
                    }
                    hit_enemy_message("Deamon");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'F') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 12;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 12;
                    }
                    hit_enemy_message("FBM");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'G') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 12;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 12;
                    }
                    hit_enemy_message("Giant");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'S') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 12;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 12;
                    }
                    hit_enemy_message("Snake");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'U') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 12;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 12;
                    }
                    hit_enemy_message("Undeed");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == '|') {
                    current_user.gun_dropped[current_user.current_floor - 1][newY][newX + 1] = 1;
                    attron(COLOR_PAIR(5));
                    mvaddch(newY, newX + 1, 'g');
                    attroff(COLOR_PAIR(5));
                    break;
                }
            }
        }
        else if (ch == 'd') {
            for (int i = 1; i <= 5; i++) {  
                int newX = *x + i;
                int newY = *y;  
                chtype cell = mvinch(newY, newX);
                char character = cell & A_CHARTEXT;
                if (character == 'D') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 12;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 12;
                    }
                    hit_enemy_message("Deamon");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'F') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 12;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 12;
                    }
                    hit_enemy_message("FBM");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'G') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 12;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 12;
                    }
                    hit_enemy_message("Giant");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'S') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 12;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 12;
                    }
                    hit_enemy_message("Snake");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'U') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 12;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 12;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 12;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 12;
                    }
                    hit_enemy_message("Undeed");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == '|') {
                    current_user.gun_dropped[current_user.current_floor - 1][newY][newX - 1] = 1;
                    attron(COLOR_PAIR(5));
                    mvaddch(newY, newX - 1, 'g');
                    attroff(COLOR_PAIR(5));
                    break;
                }
            }
        }
    }
    else if (current_user.current_gun == 3) {
        int ch = getch();
        if (ch == 'w') {
            for (int i = 1; i <= 10; i++) {  
                int newX = *x;
                int newY = *y - i;  
                chtype cell = mvinch(newY, newX);
                char character = cell & A_CHARTEXT;
                if (character == 'D') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 15;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 15;
                    }
                    hit_enemy_message("Deamon");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'F') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 15;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 15;
                    }
                    hit_enemy_message("FBM");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'G') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 15;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 15;
                    }
                    hit_enemy_message("Giant");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'S') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 15;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 15;
                    }
                    hit_enemy_message("Snake");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'U') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 15;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 15;
                    }
                    hit_enemy_message("Undeed");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == '_') {
                    current_user.gun_dropped[current_user.current_floor - 1][newY + 1][newX] = 1;
                    attron(COLOR_PAIR(4));
                    mvaddch(newY + 1, newX, 'g');
                    attroff(COLOR_PAIR(4));
                    break;
                }
            }
        }
        else if (ch == 's') {
            for (int i = 1; i <= 10; i++) {  
                int newX = *x;
                int newY = *y + i;  
                chtype cell = mvinch(newY, newX);
                char character = cell & A_CHARTEXT;
                if (character == 'D') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 15;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 15;
                    }
                    hit_enemy_message("Deamon");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'F') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 15;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 15;
                    }
                    hit_enemy_message("FBM");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'G') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 15;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 15;
                    }
                    hit_enemy_message("Giant");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'S') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 15;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 15;
                    }
                    hit_enemy_message("Snake");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'U') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 15;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 15;
                    }
                    hit_enemy_message("Undeed");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == '_') {
                    current_user.gun_dropped[current_user.current_floor - 1][newY - 1][newX] = 1;
                    attron(COLOR_PAIR(4));
                    mvaddch(newY - 1, newX, 'g');
                    attroff(COLOR_PAIR(4));
                    break;
                }
            }
        }
        else if (ch == 'a') {
            for (int i = 1; i <= 10; i++) {  
                int newX = *x - i;
                int newY = *y;  
                chtype cell = mvinch(newY, newX);
                char character = cell & A_CHARTEXT;
                if (character == 'D') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 15;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 15;
                    }
                    hit_enemy_message("Deamon");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'F') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 15;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 15;
                    }
                    hit_enemy_message("FBM");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'G') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 15;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 15;
                    }
                    hit_enemy_message("Giant");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'S') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 15;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 15;
                    }
                    hit_enemy_message("Snake");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'U') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 15;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 15;
                    }
                    hit_enemy_message("Undeed");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == '|') {
                    current_user.gun_dropped[current_user.current_floor - 1][newY][newX + 1] = 1;
                    attron(COLOR_PAIR(4));
                    mvaddch(newY, newX + 1, 'g');
                    attroff(COLOR_PAIR(4));
                    break;
                }
            }
        }
        else if (ch == 'd') {
            for (int i = 1; i <= 10; i++) {  
                int newX = *x + i;
                int newY = *y;  
                chtype cell = mvinch(newY, newX);
                char character = cell & A_CHARTEXT;
                if (character == 'D') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 15;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 15;
                    }
                    hit_enemy_message("Deamon");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'F') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 15;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 15;
                    }
                    hit_enemy_message("FBM");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'G') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 15;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 15;
                    }
                    hit_enemy_message("Giant");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'S') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 15;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 15;
                    }
                    hit_enemy_message("Snake");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'U') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 15;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 15;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 15;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 15;
                    }
                    hit_enemy_message("Undeed");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == '|') {
                    current_user.gun_dropped[current_user.current_floor - 1][newY][newX - 1] = 1;
                    attron(COLOR_PAIR(4));
                    mvaddch(newY, newX - 1, 'g');
                    attroff(COLOR_PAIR(4));
                    break;
                }
            }
        }
    }
    else if (current_user.current_gun == 4) {
        int ch = getch();
        if (ch == 'w') {
            for (int i = 1; i <= 5; i++) {  
                int newX = *x;
                int newY = *y - i;  
                chtype cell = mvinch(newY, newX);
                char character = cell & A_CHARTEXT;
                if (character == 'D') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 5;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 5;
                    }
                    hit_enemy_message("Deamon");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'F') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 5;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 5;
                    }
                    hit_enemy_message("FBM");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'G') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 5;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 5;
                    }
                    hit_enemy_message("Giant");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'S') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 5;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 5;
                    }
                    hit_enemy_message("Snake");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'U') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 5;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 5;
                    }
                    hit_enemy_message("Undeed");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == '_') {
                    current_user.gun_dropped[current_user.current_floor - 1][newY + 1][newX] = 1;
                    attron(COLOR_PAIR(3));
                    mvaddch(newY + 1, newX, 'g');
                    attroff(COLOR_PAIR(3));
                    break;
                }
            }
        }
        else if (ch == 's') {
            for (int i = 1; i <= 5; i++) {  
                int newX = *x;
                int newY = *y + i;  
                chtype cell = mvinch(newY, newX);
                char character = cell & A_CHARTEXT;
                if (character == 'D') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 5;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 5;
                    }
                    hit_enemy_message("Deamon");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'F') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 5;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 5;
                    }
                    hit_enemy_message("FBM");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'G') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 5;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 5;
                    }
                    hit_enemy_message("Giant");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'S') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 5;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 5;
                    }
                    hit_enemy_message("Snake");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'U') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 5;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 5;
                    }
                    hit_enemy_message("Undeed");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == '_') {
                    current_user.gun_dropped[current_user.current_floor - 1][newY - 1][newX] = 1;
                    attron(COLOR_PAIR(3));
                    mvaddch(newY - 1, newX, 'g');
                    attroff(COLOR_PAIR(3));
                    break;
                }
            }
        }
        else if (ch == 'a') {
            for (int i = 1; i <= 5; i++) {  
                int newX = *x - i;
                int newY = *y;  
                chtype cell = mvinch(newY, newX);
                char character = cell & A_CHARTEXT;
                if (character == 'D') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 5;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 5;
                    }
                    hit_enemy_message("Deamon");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'F') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 5;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 5;
                    }
                    hit_enemy_message("FBM");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'G') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 5;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 5;
                    }
                    hit_enemy_message("Giant");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'S') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 5;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 5;
                    }
                    hit_enemy_message("Snake");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'U') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 5;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 5;
                    }
                    hit_enemy_message("Undeed");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == '|') {
                    current_user.gun_dropped[current_user.current_floor - 1][newY][newX + 1] = 1;
                    attron(COLOR_PAIR(3));
                    mvaddch(newY, newX + 1, 'g');
                    attroff(COLOR_PAIR(3));
                    break;
                }
            }
        }
        else if (ch == 'd') {
            for (int i = 1; i <= 5; i++) {  
                int newX = *x + i;
                int newY = *y;  
                chtype cell = mvinch(newY, newX);
                char character = cell & A_CHARTEXT;
                if (character == 'D') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 5;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 5;
                    }
                    hit_enemy_message("Deamon");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'F') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 5;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 5;
                    }
                    hit_enemy_message("FBM");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'G') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 5;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 5;
                    }
                    hit_enemy_message("Giant");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'S') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 5;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 5;
                    }
                    hit_enemy_message("Snake");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == 'U') {
                    if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][0] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][1] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                        current_user.enemies_hits[current_user.current_floor - 1][2] += 5;
                    }
                    else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][5] += 5;
                    }
                    else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][4] += 5;
                    }
                    else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                        current_user.enemies_hits[current_user.current_floor - 1][3] += 5;
                    }
                    hit_enemy_message("Undeed");
                    destroy_enemy(&newX, &newY);
                    break;
                }
                else if (character == '|') {
                    current_user.gun_dropped[current_user.current_floor - 1][newY][newX - 1] = 1;
                    attron(COLOR_PAIR(3));
                    mvaddch(newY, newX - 1, 'g');
                    attroff(COLOR_PAIR(3));
                    break;
                }
            }
        }
    }
    else if (current_user.current_gun == 5) {
        int dx[] = {-1, -1, -1,  0, 0,  1, 1, 1};
        int dy[] = {-1,  0,  1, -1, 1, -1, 0, 1};
        for (int i = 0; i < 8; i++) {
            int newX = *x + dx[i];
            int newY = *y + dy[i];
            chtype cell = mvinch(newY, newX);
            char character = cell & A_CHARTEXT;
            if (character == 'D') {
                if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][0] += 10;
                }
                else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][1] += 10;
                }
                else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][2] += 10;
                }
                else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][5] += 10;
                }
                else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][4] += 10;
                }
                else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][3] += 10;
                }
                hit_enemy_message("Deamon");
                destroy_enemy(&newX, &newY);
                break;
            }
            else if (character == 'F') {
                if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][0] += 10;
                }
                else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][1] += 10;
                }
                else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][2] += 10;
                }
                else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][5] += 10;
                }
                else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][4] += 10;
                }
                else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][3] += 10;
                }
                hit_enemy_message("FBM");
                destroy_enemy(&newX, &newY);
                break;
            }
            else if (character == 'G') {
                if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][0] += 10;
                }
                else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][1] += 10;
                }
                else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][2] += 10;
                }
                else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][5] += 10;
                }
                else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][4] += 10;
                }
                else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][3] += 10;
                }
                hit_enemy_message("Giant");
                destroy_enemy(&newX, &newY);
                break;
            }
            else if (character == 'S') {
                if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][0] += 10;
                }
                else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][1] += 10;
                }
                else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][2] += 10;
                }
                else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][5] += 10;
                }
                else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][4] += 10;
                }
                else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][3] += 10;
                }
                hit_enemy_message("Snake");
                destroy_enemy(&newX, &newY);
                break;
            }
            else if (character == 'U') {
                if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][0] += 10;
                }
                else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][1] += 10;
                }
                else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
                    current_user.enemies_hits[current_user.current_floor - 1][2] += 10;
                }
                else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][5] += 10;
                }
                else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][4] += 10;
                }
                else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
                    current_user.enemies_hits[current_user.current_floor - 1][3] += 10;
                }
                hit_enemy_message("Undeed");
                destroy_enemy(&newX, &newY);
                break;
            }
        }
    }
    
}

void destroy_enemy(int *x, int *y) {

    int rand_x, rand_y;
    if (find_D(x, y, &rand_x, &rand_y)) {
        if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
            if (current_user.enemies_hits[current_user.current_floor - 1][0] >= 5) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][0] = 0;
            }
        }
        else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
            if (current_user.enemies_hits[current_user.current_floor - 1][1] >= 5) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][1] = 0;
            }
        }
        else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
            if (current_user.enemies_hits[current_user.current_floor - 1][2] >= 5) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][2] = 0;
            }
        }
        else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
            if (current_user.enemies_hits[current_user.current_floor - 1][5] >= 5) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][5] = 0;
            }
        }
        else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
            if (current_user.enemies_hits[current_user.current_floor - 1][4] >= 5) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][4] = 0;
            }
        }
        else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
            if (current_user.enemies_hits[current_user.current_floor - 1][3] >= 5) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][3] = 0;
            }
        }
    }
    else if (find_F(x, y, &rand_x, &rand_y)) {
        if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
            if (current_user.enemies_hits[current_user.current_floor - 1][0] >= 10) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][0] = 0;
            }
        }
        else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
            if (current_user.enemies_hits[current_user.current_floor - 1][1] >= 10) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][1] = 0;
            }
        }
        else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
            if (current_user.enemies_hits[current_user.current_floor - 1][2] >= 10) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][2] = 0;
            }
        }
        else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
            if (current_user.enemies_hits[current_user.current_floor - 1][5] >= 10) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][5] = 0;
            }
        }
        else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
            if (current_user.enemies_hits[current_user.current_floor - 1][4] >= 10) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][4] = 0;
            }
        }
        else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
            if (current_user.enemies_hits[current_user.current_floor - 1][3] >= 10) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][3] = 0;
            }
        }
    }
    else if (find_G(x, y, &rand_x, &rand_y)) {
        if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
            if (current_user.enemies_hits[current_user.current_floor - 1][0] >= 15) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][0] = 0;
            }
        }
        else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
            if (current_user.enemies_hits[current_user.current_floor - 1][1] >= 15) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][1] = 0;
            }
        }
        else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
            if (current_user.enemies_hits[current_user.current_floor - 1][2] >= 15) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][2] = 0;
            }
        }
        else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
            if (current_user.enemies_hits[current_user.current_floor - 1][5] >= 15) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][5] = 0;
            }
        }
        else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
            if (current_user.enemies_hits[current_user.current_floor - 1][4] >= 15) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][4] = 0;
            }
        }
        else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
            if (current_user.enemies_hits[current_user.current_floor - 1][3] >= 15) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][3] = 0;
            }
        }
    }
    else if (find_S(x, y, &rand_x, &rand_y)) {
        if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
            if (current_user.enemies_hits[current_user.current_floor - 1][0] >= 20) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][0] = 0;
            }
        }
        else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
            if (current_user.enemies_hits[current_user.current_floor - 1][1] >= 20) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][1] = 0;
            }
        }
        else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
            if (current_user.enemies_hits[current_user.current_floor - 1][2] >= 20) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][2] = 0;
            }
        }
        else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
            if (current_user.enemies_hits[current_user.current_floor - 1][5] >= 20) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][5] = 0;
            }
        }
        else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
            if (current_user.enemies_hits[current_user.current_floor - 1][4] >= 20) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][4] = 0;
            }
        }
        else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
            if (current_user.enemies_hits[current_user.current_floor - 1][3] >= 20) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][3] = 0;
            }
        }
    }
    else if (find_U(x, y, &rand_x, &rand_y)) {
        if (*x > 0 && *y > 0 && *x < (COLS - 40) / 3 && *y < LINES / 2) {
            if (current_user.enemies_hits[current_user.current_floor - 1][0] >= 30) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][0] = 0;
            }
        }
        else if (*x > (COLS - 40) / 3 && *y > 0 && *x < 2 * (COLS - 40) / 3 && *y < LINES / 2) {
            if (current_user.enemies_hits[current_user.current_floor - 1][1] >= 30) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][1] = 0;
            }
        }
        else if (*x > 2 * (COLS - 40) / 3 && *y > 0 && *x < (COLS - 40) && *y < LINES / 2) {
            if (current_user.enemies_hits[current_user.current_floor - 1][2] >= 30) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][2] = 0;
            }
        }
        else if (*x > 0 && *y > LINES / 2 && *x < (COLS - 40) / 3 && *y < LINES) {
            if (current_user.enemies_hits[current_user.current_floor - 1][5] >= 30) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][5] = 0;
            }
        }
        else if (*x > (COLS - 40) / 3 && *y > LINES / 2 && *x < 2 * (COLS - 40) / 3 && *y < LINES) {
            if (current_user.enemies_hits[current_user.current_floor - 1][4] >= 30) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][4] = 0;
            }
        }
        else if (*x > 2 * (COLS - 40) / 3 && *y > LINES / 2 && *x < (COLS - 40) && *y < LINES) {
            if (current_user.enemies_hits[current_user.current_floor - 1][3] >= 30) {
                mvaddch(rand_y, rand_x, '.');
                current_user.enemies_hits[current_user.current_floor - 1][3] = 0;
            }
        }
    }

}

void hit_enemy_message(char *enemy) {

    for (int i = COLS - 39; i < COLS; i++) {
        for (int j = LINES - 9; j < LINES; j++) {
            mvaddch(j, i, ' ');
        }
    }

    attron(COLOR_PAIR(4) | A_BOLD);
    mvprintw(LINES - 5, COLS - 36, "An arrow hit the %s.", enemy);
    attroff(COLOR_PAIR(4) | A_BOLD);

}

void show_eat_nfood() {

    for (int i = COLS - 39; i < COLS; i++) {
        for (int j = LINES - 9; j < LINES; j++) {
            mvaddch(j, i, ' ');
        }
    }

    attron(COLOR_PAIR(4) | A_BOLD);
    mvprintw(LINES - 5, COLS - 31, "You ate a normal food!");
    attroff(COLOR_PAIR(4) | A_BOLD);

}

void show_eat_efood() {

    for (int i = COLS - 39; i < COLS; i++) {
        for (int j = LINES - 9; j < LINES; j++) {
            mvaddch(j, i, ' ');
        }
    }

    attron(COLOR_PAIR(4) | A_BOLD);
    mvprintw(LINES - 5, COLS - 31, "You ate a excellent food!");
    attroff(COLOR_PAIR(4) | A_BOLD);

}

void show_eat_mfood() {

    for (int i = COLS - 39; i < COLS; i++) {
        for (int j = LINES - 9; j < LINES; j++) {
            mvaddch(j, i, ' ');
        }
    }

    attron(COLOR_PAIR(4) | A_BOLD);
    mvprintw(LINES - 5, COLS - 31, "You ate a magical food!");
    attroff(COLOR_PAIR(4) | A_BOLD);

}

void show_eat_sfood() {

    for (int i = COLS - 39; i < COLS; i++) {
        for (int j = LINES - 9; j < LINES; j++) {
            mvaddch(j, i, ' ');
        }
    }

    attron(COLOR_PAIR(4) | A_BOLD);
    mvprintw(LINES - 5, COLS - 31, "You ate a spoiled food!");
    attroff(COLOR_PAIR(4) | A_BOLD);

}

void gang_room() {

    clear();
    srand(time(0)); 
    start_color();
    init_pair(1, COLOR_WHITE, COLOR_BLACK);
    init_pair(2, COLOR_WHITE, COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);
    init_pair(4, COLOR_RED, COLOR_BLACK);
    init_pair(5, COLOR_GREEN, COLOR_BLACK);
    init_pair(6, COLOR_BLUE, COLOR_BLACK);
    init_pair(7, COLOR_MAGENTA, COLOR_BLACK);
    init_pair(8, COLOR_CYAN, COLOR_BLACK);
    init_pair(9, COLOR_BLACK, COLOR_BLACK);
    noecho();
    curs_set(0);
    user_information();
    current_user.current_floor++;
    attron(COLOR_PAIR(1));
    for (int i = 33; i < 110; i++) {
        for (int j = 17; j <= 33; j++) {
            if (((i == 33) && (j == 17)) || 
                ((i == 33) && (j == 33)) ||
                ((i == 109) && (j == 17)) ||
                ((i == 109) && (j == 33))) {
                mvprintw(j, i, "_");
            } 
            else if (i == 33 || i == 109) {
                mvprintw(j, i, "|");
            } 
            else if (j == 17 || j == 33) {
                mvprintw(j, i, "_");
            } 
            else {
                attron(COLOR_PAIR(5));
                mvprintw(j, i, ".");
                attroff(COLOR_PAIR(5));
            }
        }
    }
    attroff(COLOR_PAIR(1));

    int spell_x1, spell_x2, spell_x3;
    int spell_y1, spell_y2, spell_y3;
    int gold_x1, gold_x2, gold_x3, gold_x4, gold_x5;
    int gold_y1, gold_y2, gold_y3, gold_y4, gold_y5;

    spell_x1 = 34 + (rand() % (108 - 34));
    spell_y1 = 18 + (rand() % (32 - 18));
    if (spell_x1 == 70 && spell_y1 == 25) {
        spell_x1 += 1;
        spell_y1 -= 1;
    }
    attron(COLOR_PAIR(6));
    mvaddch(spell_y1, spell_x1, 's');  
    attroff(COLOR_PAIR(6));
    spell_x2 = 34 + (rand() % (108 - 34));
    spell_y2 = 18 + (rand() % (32 - 18));
    if (spell_x2 == 70 && spell_y2 == 25) {
        spell_x2 -= 1;
        spell_y2 -= 1;
    }
    attron(COLOR_PAIR(6));
    mvaddch(spell_y2, spell_x2, 's');  
    attroff(COLOR_PAIR(6));
    spell_x3 = 34 + (rand() % (108 - 34));
    spell_y3 = 18 + (rand() % (32 - 18));
    if (spell_x3 == 70 && spell_y3 == 25) {
        spell_x3 += 1;
        spell_y3 += 1;
    }
    attron(COLOR_PAIR(6));
    mvaddch(spell_y3, spell_x3, 's');  
    attroff(COLOR_PAIR(6));

    gold_x1 = 34 + (rand() % (108 - 34));
    gold_y1 = 18 + (rand() % (32 - 18));
    if (gold_x1 == 70 && gold_y1 == 25) {
        gold_x1 += 1;
        gold_y1 -= 1;
    }
    attron(COLOR_PAIR(7));
    mvaddch(gold_y1, gold_x1, '*');  
    attroff(COLOR_PAIR(7));
    gold_x2 = 34 + (rand() % (108 - 34));
    gold_y2 = 18 + (rand() % (32 - 18));
    if (gold_x2 == 70 && gold_y2 == 25) {
        gold_x2 -= 1;
        gold_y2 -= 1;
    }
    attron(COLOR_PAIR(7));
    mvaddch(gold_y2, gold_x2, '*');  
    attroff(COLOR_PAIR(7));
    gold_x3 = 34 + (rand() % (108 - 34));
    gold_y3 = 18 + (rand() % (32 - 18));
    if (gold_x3 == 70 && gold_y3 == 25) {
        gold_x3 += 1;
        gold_y3 += 1;
    }
    attron(COLOR_PAIR(7));
    mvaddch(gold_y3, gold_x3, '*');  
    attroff(COLOR_PAIR(7));
    gold_x4 = 34 + (rand() % (108 - 34));
    gold_y4 = 18 + (rand() % (32 - 18));
    if (gold_x4 == 70 && gold_y4 == 25) {
        gold_x4 -= 1;
        gold_y4 += 1;
    }
    attron(COLOR_PAIR(7));
    mvaddch(gold_y4, gold_x4, '*');  
    attroff(COLOR_PAIR(7));
    gold_x5 = 34 + (rand() % (108 - 34));
    gold_y5 = 18 + (rand() % (32 - 18));
    if (gold_x5 == 70 && gold_y5 == 25) {
        gold_x5 += 1;
        gold_y5 -= 1;
    }
    attron(COLOR_PAIR(7));
    mvaddch(gold_y5, gold_x5, '*');  
    attroff(COLOR_PAIR(7));

    int random_U = rand () % 4;
    int ux, uy;
    ux = 34 + (rand() % (108 - 34));
    uy = 18 + (rand() % (32 - 18));
    attron(COLOR_PAIR(1));
    mvaddch(uy, ux, 'U');
    attroff(COLOR_PAIR(1));

    int char_x = 73;
    int char_y = 25;
    attron(COLOR_PAIR(color_pair_of_h) | A_BOLD);
    mvaddch(char_y, char_x, 'H');
    attroff(COLOR_PAIR(color_pair_of_h) | A_BOLD);

    int ch;
    keypad(stdscr, TRUE);
    while ((ch = getch()) != 'b') {
        time(&current_time);
        int x_U, y_U;
        move_character(&char_x, &char_y, ch);
        if (find_U(&char_x, &char_y, &x_U, &y_U)) move_U(&char_x, &char_y, &x_U, &y_U);
        else if (current_user.current_floor == 5 && !find_U(&char_x, &char_y, &x_U, &y_U)) {
            you_won();
            return;
        }
        if (current_time - itime > 5) {
            for (int i = COLS - 39; i < COLS; i++) {
                for (int j = LINES - 21; j < LINES - 11; j++) {
                    mvaddch(j, i, ' ');
                }
            }
        }
        if (current_time - itime > 5) {
            for (int i = COLS - 39; i < COLS; i++) {
                for (int j = LINES - 9; j < LINES; j++) {
                    mvaddch(j, i, ' ');
                }
            }
        }
    }

}

void gang_room_press_m() {

    for (int i = COLS - 39; i < COLS; i++) {
        for (int j = LINES - 9; j < LINES; j++) {
            mvaddch(j, i, ' ');
        }
    }

    attron(COLOR_PAIR(4) | A_BOLD);
    mvprintw(LINES - 5, COLS - 34, "You are on the gang! floor.");
    attroff(COLOR_PAIR(4) | A_BOLD);

}

void can_not_change_gun_on_gang_room() {

    for (int i = COLS - 39; i < COLS; i++) {
        for (int j = LINES - 9; j < LINES; j++) {
            mvaddch(j, i, ' ');
        }
    }

    attron(COLOR_PAIR(4) | A_BOLD);
    mvprintw(LINES - 5, COLS - 35, "You can not change your gun :)");
    attroff(COLOR_PAIR(4) | A_BOLD);

}

void hitted_by_enemy() {

    for (int i = COLS - 39; i < COLS; i++) {
        for (int j = LINES - 9; j < LINES; j++) {
            mvaddch(j, i, ' ');
        }
    }

    attron(COLOR_PAIR(4) | A_BOLD);
    mvprintw(LINES - 5, COLS - 32, "You are hitted by enemy!");
    attroff(COLOR_PAIR(4) | A_BOLD);    

}