#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int roll_dice() {             // Function to roll a dice and return a number between 1 and 6

    return (rand() % 6) + 1;   //Throws random number between 1 to 6 for a fair gameplay
}

int main() {
    int i, num_players, dice_roll;
    int player_positions[4] = {0, 0, 0, 0};
    char player_names[4][50];

    // Snakes and Ladders on the board
    int snakes[100] = {0};
    snakes[16] = 6;              // The position the snake is present and the position it takes the player
    snakes[47] = 26;
    snakes[49] = 11;
    snakes[56] = 53;
    snakes[62] = 19;
    snakes[64] = 60;
    snakes[87] = 24;
    snakes[93] = 73;
    snakes[95] = 75;
    snakes[98] = 78;

    int ladders[100] = {0};
    ladders[1] = 38;            // The position the ladder is present and the postion the position ladder takes the player
    ladders[4] = 14;
    ladders[9] = 31;
    ladders[21] = 42;
    ladders[28] = 84;
    ladders[36] = 44;
    ladders[51] = 67;
    ladders[71] = 91;
    ladders[80] = 100;

    srand(time(NULL));

    printf("Enter the number of players (2-4): ");
    scanf("%d", &num_players);

    if (num_players < 2 || num_players > 4) {
        printf("Invalid number of players. Please choose between 2 and 4.\n");
        return 1;
    }

    for (i = 0; i < num_players; i++) {
        printf("Enter the name of player %d: ", i + 1);
        scanf("%s", player_names[i]);
    }

    int current_player = 0;
    while (1) {
        printf("\n%s's turn. Press Enter to roll the dice...", player_names[current_player]);
        getchar(); // Wait for user to press Enter
        getchar(); // Consume the newline character

        dice_roll = roll_dice();
        printf("%s rolled a %d\n", player_names[current_player], dice_roll);

        player_positions[current_player] += dice_roll;

        if (player_positions[current_player] > 100) {
            player_positions[current_player] -= dice_roll;  // Player stays in the same position if the dice roll is a bit high
        } else if (player_positions[current_player] == 100) {
            printf("Congratulations %s! You won the game!\n", player_names[current_player]);
            break;
        }

        if (snakes[player_positions[current_player]] != 0) {
            printf("Oops! Snake bite at %d. You go down to %d.\n", player_positions[current_player], snakes[player_positions[current_player]]);
            player_positions[current_player] = snakes[player_positions[current_player]];
        } else if (ladders[player_positions[current_player]] != 0) {
            printf("Wow! You found a ladder at %d. You climb up to %d.\n", player_positions[current_player], ladders[player_positions[current_player]]);
            player_positions[current_player] = ladders[player_positions[current_player]];
        }

        printf("%s is now at position %d\n", player_names[current_player], player_positions[current_player]);

        current_player = (current_player + 1) % num_players;
    }

    return 0;
}


