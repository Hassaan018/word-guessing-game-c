#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#ifdef _WIN32
#include <windows.h>
#define CLEAR_SCREEN "cls"
#else
#define CLEAR_SCREEN "clear"
#endif

#define MAX_WORDS 15000  
#define WORD_LENGTH 5   
#define MAX_ATTEMPTS 6  
#define MAX_NAME_LENGTH 50

// ANSI Color Codes
#define RESET "\033[0m"
#define GREEN "\033[1;42m\033[97m"
#define YELLOW "\033[1;43m\033[30m"
#define GRAY "\033[1;100m\033[97m"
#define RED "\033[1;91m"
#define CYAN "\033[1;96m"
#define MAGENTA "\033[1;95m"
#define BOLD "\033[1;97m"
#define BLUE "\033[1;94m"
#define WHITE "\033[97m"
#define WHITE_BG "\033[107m\033[30m"

// Structures
typedef struct {
    char name[MAX_NAME_LENGTH];
    int totalGames;
    int totalWins;
    double winPercentage;
    int currentStreak;
    int longestStreak;
} PlayerStats;

typedef struct {
    char letter;
    int status; // 0 = unused, 1 = gray, 2 = yellow, 3 = green
} LetterStatus;

// Function Prototypes
void clearScreen();
void displayWelcomeBanner();
void displayGameRules();
void displayKeyboard(LetterStatus keyboard[26]);
void displayGuessHistory(char guesses[][WORD_LENGTH + 1], int guessFeedback[][WORD_LENGTH], int currentGuess);
void displayVictoryAnimation();
void displayDefeatAnimation();
void displayThinkingAnimation();
int loadWordsFromFile(const char *filename, char words[][WORD_LENGTH + 1]);
void selectRandomWord(char words[][WORD_LENGTH + 1], int wordCount, char *selectedWord);
void selectDailyWord(char words[][WORD_LENGTH + 1], int wordCount, char *selectedWord);
int isValidGuess(char *guess, char allowedWords[][WORD_LENGTH + 1], int wordCount);
void processGuess(char *guess, char *target, int feedback[WORD_LENGTH]);
void updateKeyboard(char *guess, int feedback[WORD_LENGTH], LetterStatus keyboard[26]);
void loadPlayerStats(const char *playerName, PlayerStats *stats);
void savePlayerStats(PlayerStats *stats);
void displayStats(PlayerStats *stats);
void displayLeaderboard();
void playGame(char *playerName, int gameMode, char solutions[][WORD_LENGTH + 1], int solutionCount, 
              char allowed[][WORD_LENGTH + 1], int allowedCount);
void displayProgressBar(int current, int total);
void toUpperCase(char *str);
void toLowerCase(char *str);
void normalizePlayerName(char *name);

// Main Function
int main() {
    char playerName[MAX_NAME_LENGTH];  // Stores player name
    int gameMode;  // daily / unlimited
    char solutions[MAX_WORDS][WORD_LENGTH + 1];  
    char allowedGuesses[MAX_WORDS][WORD_LENGTH + 1];
    int solutionCount = 0;
    int allowedCount = 0;
    
    srand(time(NULL));
    
    clearScreen();
    displayWelcomeBanner();
    
    printf("\n%s||||||||||||||||||||||||||||||||||||||||||||||%s\n", CYAN, RESET);
    printf("%s|| Enter your name: %s", CYAN, RESET);
    fgets(playerName, MAX_NAME_LENGTH, stdin); // Reads name safely (allows spaces)
    playerName[strcspn(playerName, "\n")] = 0;  // Removes newline \n
    normalizePlayerName(playerName);
    printf("%s||||||||||||||||||||||||||||||||||||||||||||||%s\n", CYAN, RESET);
    
    printf("\n%sLoading word lists...%s\n", MAGENTA, RESET);
    
    // Create sample word files if they don't exist
    FILE *solFile = fopen("solutions.txt", "r"); // Tries to open words file
    if (!solFile) {  // If file doesn’t exist
        solFile = fopen("solutions.txt", "w");  // Create it
        fprintf(solFile, "about\nabove\nabuse\nacorn\nactor\nacute\nadmit\nadopt\nadult\nagent\n");
        fprintf(solFile, "agree\nalert\nalien\nallow\nalone\nalong\nanger\nangle\nangry\napple\n");
        fprintf(solFile, "apply\narena\nargue\narise\narray\naside\nasset\naudio\navoid\nawake\n");
        fprintf(solFile, "award\naware\nbacon\nbadge\nbaker\nballs\nbands\nbanks\nbased\nbasis\n");
        fprintf(solFile, "beach\nbear\nbeat\nbegan\nbegin\nbegun\nbeing\nbench\nbelly\nbelow\n");
        fclose(solFile);
    } else {
        fclose(solFile);
    }
    
    solutionCount = loadWordsFromFile("solutions.txt", solutions);
    allowedCount = loadWordsFromFile("solutions.txt", allowedGuesses);
    
    if (solutionCount == 0) {
        printf("%sError: Could not load word lists!%s\n", RED, RESET);
        return 1;
    }
    
    printf("%s? Loaded %d solution words%s\n", GREEN, solutionCount, RESET);
    printf("%s? Loaded %d allowed guesses%s\n", GREEN, allowedCount, RESET);
    
    displayGameRules();
    
    int menuChoice = 0;
    while (menuChoice != 4) {
        printf("\n%s||||||||||||||||||||||||||||||||||||||||||||||||%s\n", CYAN, RESET);
        printf("%s||  %sSelect Option:%s                            ||%s\n", CYAN, WHITE, CYAN, RESET);
        printf("%s||  %s[1] Daily Challenge%s                       ||%s\n", CYAN, WHITE, CYAN, RESET);
        printf("%s||  %s[2] Unlimited Practice%s                    ||%s\n", CYAN, WHITE, CYAN, RESET);
        printf("%s||  %s[3] View Leaderboard%s                      ||%s\n", CYAN, WHITE, CYAN, RESET);
        printf("%s||  %s[4] Exit Game%s                             ||%s\n", CYAN, WHITE, CYAN, RESET);
        printf("%s||||||||||||||||||||||||||||||||||||||||||||||||%s\n", CYAN, RESET);
        printf("\n%sEnter choice (1-4): %s", BOLD, RESET);
        scanf("%d", &menuChoice);
        getchar();
        
        while (menuChoice < 1 || menuChoice > 4) {
            printf("%sInvalid choice! Please enter 1-4: %s", RED, RESET);
            scanf("%d", &menuChoice);
            getchar();
        }
        
        if (menuChoice == 4) {
            clearScreen();
            printf("\n%s|||||||||||||||||||||||||||||||||||||||||||||||%s\n", MAGENTA, RESET);
            printf("%s||   %sThanks for playing, %-20s%s||%s\n", MAGENTA, WHITE, playerName, MAGENTA, RESET);
            printf("%s||   %sSee you next time!%s                      ||%s\n", MAGENTA, WHITE, MAGENTA, RESET);
            printf("%s|||||||||||||||||||||||||||||||||||||||||||||||%s\n\n", MAGENTA, RESET);
            return 0;
        }
        
        if (menuChoice == 3) {
            clearScreen();
            displayLeaderboard();
            printf("\n%sPress Enter to return to menu...%s", BOLD, RESET);
            getchar();
            clearScreen();
            displayWelcomeBanner();
            continue;
        }
        
        gameMode = menuChoice;
        break;
    }
    
    char playAgain;
    do {
        playGame(playerName, gameMode, solutions, solutionCount, allowedGuesses, allowedCount);
        
        if (gameMode == 2) {
            printf("\n%s|||||||||||||||||||||||||||||||||||||||||||||||||%s\n", CYAN, RESET);
            printf("%s||  %s[1] Play Again%s                             ||%s\n", CYAN, WHITE, CYAN, RESET);
            printf("%s||  %s[2] Return to Menu%s                         ||%s\n", CYAN, WHITE, CYAN, RESET);
            printf("%s|||||||||||||||||||||||||||||||||||||||||||||||||%s\n", CYAN, RESET);
            printf("\n%sEnter choice (1 or 2): %s", BOLD, RESET);
            int choice;
            scanf("%d", &choice);
            getchar();
            
            if (choice == 1) {
                playAgain = 'y';
            } else {
                playAgain = 'n';
                clearScreen();
                displayWelcomeBanner();
                
                int menuChoice = 0;
                printf("\n%s||||||||||||||||||||||||||||||||||||||||||||||||%s\n", CYAN, RESET);
                printf("%s||  %sSelect Option:%s                            ||%s\n", CYAN, WHITE, CYAN, RESET);
                printf("%s||  %s[1] Daily Challenge%s                       ||%s\n", CYAN, WHITE, CYAN, RESET);
                printf("%s||  %s[2] Unlimited Practice%s                    ||%s\n", CYAN, WHITE, CYAN, RESET);
                printf("%s||  %s[3] View Leaderboard%s                      ||%s\n", CYAN, WHITE, CYAN, RESET);
                printf("%s||  %s[4] Exit Game%s                             ||%s\n", CYAN, WHITE, CYAN, RESET);
                printf("%s||||||||||||||||||||||||||||||||||||||||||||||||%s\n", CYAN, RESET);
                printf("\n%sEnter choice (1-4): %s", BOLD, RESET);
                scanf("%d", &menuChoice);
                getchar();
                
                while (menuChoice < 1 || menuChoice > 4) {
                    printf("%sInvalid choice! Please enter 1-4: %s", RED, RESET);
                    scanf("%d", &menuChoice);
                    getchar();
                }
                
                if (menuChoice == 4) {
                    break;
                } else if (menuChoice == 3) {
                    clearScreen();
                    displayLeaderboard();
                    printf("\n%sPress Enter to continue...%s", BOLD, RESET);
                    getchar();
                    playAgain = 'n';
                } else {
                    gameMode = menuChoice;
                    playAgain = 'y';
                }
            }
        } else {
            playAgain = 'n';
        }
    } while (playAgain == 'y' || playAgain == 'Y');
    
    printf("\n%s|||||||||||||||||||||||||||||||||||||||||||||||%s\n", MAGENTA, RESET);
    printf("%s||   %sThanks for playing, %-20s%s||%s\n", MAGENTA, WHITE, playerName, MAGENTA, RESET);
    printf("%s|||||||||||||||||||||||||||||||||||||||||||||||%s\n\n", MAGENTA, RESET);
    
    return 0;
}

void clearScreen() {
    system(CLEAR_SCREEN);
}

void displayWelcomeBanner() {
    printf("%s", WHITE);
    printf("\n");
    printf("||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||\n");
    printf("||                                                                ||\n");
    printf("||     |||    ||| ||||||| ||||||  ||||||   |||     |||||||        ||\n");
    printf("||     |||    ||| ||   || ||  ||  ||  |||  |||     ||             ||\n");
    printf("||     ||| || ||| ||   || |||||   ||   ||| |||     |||||||        ||\n");
    printf("||     ||| || ||| ||   || ||||||  |||  ||| |||     ||             ||\n");
    printf("||     ||||  |||| ||||||| |||  || |||||||  ||||||| |||||||        ||\n");
    printf("||                                                                ||\n");
    printf("||                                                                ||\n");
    printf("||              %s~ The Ultimate Word Guessing Game ~%s               ||\n", BLUE, WHITE);
    printf("||                                                                ||\n");
    printf("||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||\n");
    printf("%s", RESET);
}

void displayGameRules() {
    printf("\n%s||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||%s\n", BLUE, RESET);
    printf("%s||                          %sGAME RULES%s                              ||%s\n", BLUE, WHITE, BLUE, RESET);
    printf("%s||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||%s\n", BLUE, RESET);
    printf("%s||  %s* Guess the 5-letter word in 6 attempts%s                         ||%s\n", BLUE, WHITE, BLUE, RESET);
    printf("%s||  %s* After each guess, colors show how close you are:%s              ||%s\n", BLUE, WHITE, BLUE, RESET);
    printf("%s||                                                                  ||%s\n", BLUE, RESET);
    printf("%s||    %s G %s = %sLetter is CORRECT and in RIGHT POSITION %s                %s||%s\n", BLUE, GREEN, BLUE, WHITE, RESET, BLUE, BLUE, RESET);
    printf("%s||    %s Y %s = %sLetter is in word but WRONG POSITION %s                   %s||%s\n", BLUE, YELLOW, BLUE, WHITE, RESET, BLUE, BLUE, RESET);
    printf("%s||    %s G %s = %sLetter is NOT in the word at all %s                       %s||%s\n", BLUE, GRAY, BLUE, WHITE, RESET, BLUE, BLUE, RESET);
    printf("%s||                                                                  ||%s\n", BLUE, RESET);
    printf("%s||  %s* Each guess must be a valid 5-letter word%s                      ||%s\n", BLUE, WHITE, BLUE, RESET);
    printf("%s||  %s* Press Enter after typing your guess%s                           ||%s\n", BLUE, WHITE, BLUE, RESET);
    printf("%s||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||%s\n", BLUE, RESET);
}

void displayKeyboard(LetterStatus keyboard[26]) {
    printf("\n%s|||||||||||||||||||||||||||||||||||||||||||||%s\n", CYAN, RESET);
    printf("%s||           %sKEYBOARD STATUS%s               ||%s\n", CYAN, WHITE, CYAN, RESET);
    printf("%s|||||||||||||||||||||||||||||||||||||||||||||%s\n", CYAN, RESET);
    
    char *rows[] = {"QWERTYUIOP", "ASDFGHJKL", "ZXCVBNM"};
    int i, r;
    for (r = 0; r < 3; r++) {
        printf("  ");
        for (i = 0; i < strlen(rows[r]); i++) {
            int idx = rows[r][i] - 'A';
            char display[4];
            sprintf(display, " %c ", rows[r][i]);
            
            if (keyboard[idx].status == 3) {
                printf("%s%s%s ", GREEN, display, RESET);
            } else if (keyboard[idx].status == 2) {
                printf("%s%s%s ", YELLOW, display, RESET);
            } else if (keyboard[idx].status == 1) {
                printf("%s%s%s ", GRAY, display, RESET);
            } else {
                printf("%s%s%s ", BOLD, display, RESET);
            }
        }
        printf("\n");
    }
    printf("\n");
}

void displayGuessHistory(char guesses[][WORD_LENGTH + 1], int guessFeedback[][WORD_LENGTH], int currentGuess) {
    printf("\n%s|||||||||||||||||||||||||||||||||||||||||||||%s\n", MAGENTA, RESET);
    printf("%s||         %sGUESS HISTORY%s                   ||%s\n", MAGENTA, WHITE, MAGENTA, RESET);
    printf("%s|||||||||||||||||||||||||||||||||||||||||||||%s\n", MAGENTA, RESET);
    int i, j;
    for (i = 0; i < MAX_ATTEMPTS; i++) {
        printf("  %sAttempt %d:%s ", WHITE, i + 1, RESET);
        
        if (i < currentGuess) {
            for (j = 0; j < WORD_LENGTH; j++) {
                char display[4];
                sprintf(display, " %c ", toupper(guesses[i][j]));
                
                if (guessFeedback[i][j] == 3) {
                    printf("%s%s%s", GREEN, display, RESET);
                } else if (guessFeedback[i][j] == 2) {
                    printf("%s%s%s", YELLOW, display, RESET);
                } else {
                    printf("%s%s%s", GRAY, display, RESET);
                }
            }
        } else {
            for (j = 0; j < WORD_LENGTH; j++) {
                printf(" _ ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

void displayVictoryAnimation() {
    clearScreen();
    printf("%s\n", GREEN);
    printf("||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||\n");
    printf("||                                                            ||\n");
    printf("||   |||   ||| ||| |||||| |||||||| |||||||  |||||||  ||   ||  ||\n");
    printf("||   |||   ||| ||| |||       |||   ||   ||  ||   ||  ||   ||  ||\n");
    printf("||   |||   ||| ||| |||       |||   ||   ||  |||||     || ||   ||\n");
    printf("||   |||   ||| ||| |||       |||   ||   ||  ||  |||     ||    ||\n");
    printf("||     |||||   ||| ||||||    |||   |||||||  ||   |||    ||    ||\n");
    printf("||                                                            ||\n");
    printf("||                                                            ||\n");
    printf("||               %s?? CONGRATULATIONS! ??%s                       ||\n", WHITE, GREEN);
    printf("||                                                            ||\n");
    printf("||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||\n");
    printf("%s\n", RESET);
    int i, j;
    for (i = 0; i < 3; i++) {
        printf("        %s? ", WHITE);
        for (j = 0; j < 10; j++) {
            printf("* ");
        }
        printf("?%s\n", RESET);
    }
    printf("\n");
}

void displayDefeatAnimation() {
    clearScreen();
    printf("%s\n", RED);
    printf("||||||||||||||||||||||||||||||||||||||||||||||||\n");
    printf("||                                            ||\n");
    printf("||    |||||||   ||||||| |||    ||| |||||||    ||\n");
    printf("||    |||       ||   || ||||  |||| ||         ||\n");
    printf("||    |||  |||  ||||||| ||| || ||| |||||||    ||\n");
    printf("||    |||   ||  ||   || ||| || ||| ||         ||\n");
    printf("||    ||||||||  ||   || |||     || |||||||    ||\n");
    printf("||                                            ||\n");
    printf("||     ||||||||  ||   || ||||||| ||||||       ||\n");
    printf("||     ||    ||  ||   || ||      ||   ||      ||\n");
    printf("||     ||    ||  ||   || ||||||| |||||||      ||\n");
    printf("||     ||    ||  ||   || ||      ||   ||      ||\n");
    printf("||     ||||||||   |||||  ||||||| ||   ||      ||\n");
    printf("||                                            ||\n");
    printf("||                                            ||\n");
    printf("||||||||||||||||||||||||||||||||||||||||||||||||\n");
    printf("%s\n", RESET);
}

void displayThinkingAnimation() {
    printf("\n%s  Checking your guess", CYAN);
    int i;
	for (i = 0; i < 3; i++) {
        printf(".");
        fflush(stdout);
#ifdef _WIN32
        Sleep(300);
#else
        usleep(300000);
#endif
    }
    printf("%s\n", RESET);
}

int loadWordsFromFile(const char *filename, char words[][WORD_LENGTH + 1]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        return 0;
    }
    
    int count = 0;
    char buffer[100];
    
    while (fgets(buffer, sizeof(buffer), file) && count < MAX_WORDS) {
        buffer[strcspn(buffer, "\n")] = 0;
        
        if (strlen(buffer) == WORD_LENGTH) {
            toLowerCase(buffer);
            strcpy(words[count], buffer);
            count++;
        }
    }
    
    fclose(file);
    return count;
}

void selectRandomWord(char words[][WORD_LENGTH + 1], int wordCount, char *selectedWord) {
    int randomIndex = rand() % wordCount;
    strcpy(selectedWord, words[randomIndex]);
}
void selectDailyWord(char words[][WORD_LENGTH + 1], int wordCount, char *selectedWord) {
    // Number of days since Unix epoch
    int daysSinceEpoch = (int)(time(NULL) / 86400);

    int index = daysSinceEpoch % wordCount;
    strcpy(selectedWord, words[index]);
}
int isValidGuess(char *guess, char allowedWords[][WORD_LENGTH + 1], int wordCount) {
    toLowerCase(guess);
    int i;
    for (i = 0; i < wordCount; i++) {
        if (strcmp(guess, allowedWords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void processGuess(char *guess, char *target, int feedback[WORD_LENGTH]) {
    int targetCount[26] = {0};
    int processed[WORD_LENGTH] = {0};
    int i;
    for (i = 0; i < WORD_LENGTH; i++) {
        targetCount[target[i] - 'a']++;
    }
    
    for (i = 0; i < WORD_LENGTH; i++) {
        if (guess[i] == target[i]) {
            feedback[i] = 3;
            targetCount[guess[i] - 'a']--;
            processed[i] = 1;
        } else {
            feedback[i] = 0;
        }
    }
    
    for (i = 0; i < WORD_LENGTH; i++) {
        if (!processed[i]) {
            if (targetCount[guess[i] - 'a'] > 0) {
                feedback[i] = 2;
                targetCount[guess[i] - 'a']--;
            } else {
                feedback[i] = 1;
            }
        }
    }
}

void updateKeyboard(char *guess, int feedback[WORD_LENGTH], LetterStatus keyboard[26]) {
    int i;
	for (i = 0; i < WORD_LENGTH; i++) {
        int idx = toupper(guess[i]) - 'A';
        
        if (feedback[i] == 3) {
            keyboard[idx].status = 3;
        } else if (feedback[i] == 2 && keyboard[idx].status != 3) {
            keyboard[idx].status = 2;
        } else if (feedback[i] == 1 && keyboard[idx].status == 0) {
            keyboard[idx].status = 1;
        }
    }
}

void loadPlayerStats(const char *playerName, PlayerStats *stats) {
    FILE *file = fopen("leaderboard.txt", "r");
    
    strcpy(stats->name, playerName);
    stats->totalGames = 0;
    stats->totalWins = 0;
    stats->winPercentage = 0.0;
    stats->currentStreak = 0;
    stats->longestStreak = 0;
    
    if (!file) {
        return;
    }
    
    char line[200];
    while (fgets(line, sizeof(line), file)) {
        char name[MAX_NAME_LENGTH];
        int games, wins, currentStreak, longestStreak;
        double winPct;
        
        if (sscanf(line, "%[^,],%d,%d,%lf,%d,%d", name, &games, &wins, &winPct, &currentStreak, &longestStreak) == 6) {
            char normalizedName[MAX_NAME_LENGTH];
            strcpy(normalizedName, name);
            normalizePlayerName(normalizedName);
            
            char normalizedInput[MAX_NAME_LENGTH];
            strcpy(normalizedInput, playerName);
            normalizePlayerName(normalizedInput);
            
            if (strcmp(normalizedName, normalizedInput) == 0) {
                strcpy(stats->name, name);
                stats->totalGames = games;
                stats->totalWins = wins;
                stats->winPercentage = winPct;
                stats->currentStreak = currentStreak;
                stats->longestStreak = longestStreak;
                break;
            }
        }
    }
    
    fclose(file);
}

void savePlayerStats(PlayerStats *stats) {
    FILE *file = fopen("leaderboard.txt", "r");
    FILE *tempFile = fopen("temp_leaderboard.txt", "w");
    
    int found = 0;
    char line[200];
    
    if (file) {
        while (fgets(line, sizeof(line), file)) {
            char name[MAX_NAME_LENGTH];
            sscanf(line, "%[^,]", name);
            
            char normalizedName[MAX_NAME_LENGTH];
            strcpy(normalizedName, name);
            normalizePlayerName(normalizedName);
            
            char normalizedStats[MAX_NAME_LENGTH];
            strcpy(normalizedStats, stats->name);
            normalizePlayerName(normalizedStats);
            
            if (strcmp(normalizedName, normalizedStats) == 0) {
                fprintf(tempFile, "%s,%d,%d,%.2f,%d,%d\n", 
                        stats->name, stats->totalGames, stats->totalWins, 
                        stats->winPercentage, stats->currentStreak, stats->longestStreak);
                found = 1;
            } else {
                fprintf(tempFile, "%s", line);
            }
        }
        fclose(file);
    }
    
    if (!found) {
        fprintf(tempFile, "%s,%d,%d,%.2f,%d,%d\n", 
                stats->name, stats->totalGames, stats->totalWins, 
                stats->winPercentage, stats->currentStreak, stats->longestStreak);
    }
    
    fclose(tempFile);
    remove("leaderboard.txt");
    rename("temp_leaderboard.txt", "leaderboard.txt");
}

void displayStats(PlayerStats *stats) {
    printf("\n%s|||||||||||||||||||||||||||||||||||||||||||||%s\n", CYAN, RESET);
    printf("%s||              %sYOUR STATISTICS%s            ||%s\n", CYAN, WHITE, CYAN, RESET);
    printf("%s|||||||||||||||||||||||||||||||||||||||||||||%s\n", CYAN, RESET);
    printf("%s|| %sPlayer:%s %-32s||%s\n", CYAN, WHITE, CYAN, stats->name, RESET);
    printf("%s|| %sTotal Games:%s %-27d||%s\n", CYAN, WHITE, CYAN, stats->totalGames, RESET);
    printf("%s|| %sTotal Wins:%s %-28d||%s\n", CYAN, WHITE, CYAN, stats->totalWins, RESET);
    printf("%s|| %sWin Percentage:%s %.2f%%                 ||%s\n", CYAN, WHITE, CYAN, stats->winPercentage, RESET);
    printf("%s|| %sCurrent Streak:%s %-24d||%s\n", CYAN, WHITE, CYAN, stats->currentStreak, RESET);
    printf("%s|| %sLongest Streak:%s %-24d||%s\n", CYAN, WHITE, CYAN, stats->longestStreak, RESET);
    printf("%s|||||||||||||||||||||||||||||||||||||||||||||%s\n", CYAN, RESET);
}

void displayLeaderboard() {
    FILE *file = fopen("leaderboard.txt", "r");
    
    printf("\n%s|||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||%s\n", MAGENTA, RESET);
    printf("%s||                          %s?? LEADERBOARD ??%s                            ||%s\n", MAGENTA, WHITE, MAGENTA, RESET);
    printf("%s|||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||%s\n", MAGENTA, RESET);
    
    if (!file) {
        printf("%s||  %sNo records found. Play some games to appear on the leaderboard!%s      ||%s\n", MAGENTA, WHITE, MAGENTA, RESET);
        printf("%s|||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||%s\n", MAGENTA, RESET);
        return;
    }
    
    printf("%s||  %s%-20s Games  Wins  Win%%   Streak  Best%s                ||%s\n", MAGENTA, WHITE, "Player", MAGENTA, RESET);
    printf("%s|||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||%s\n", MAGENTA, RESET);
    
    PlayerStats allPlayers[100];
    int playerCount = 0;
    char line[200];
    
    while (fgets(line, sizeof(line), file) && playerCount < 100) {
        char name[MAX_NAME_LENGTH];
        int games, wins, currentStreak, longestStreak;
        double winPct;
        
        if (sscanf(line, "%[^,],%d,%d,%lf,%d,%d", name, &games, &wins, &winPct, &currentStreak, &longestStreak) == 6) {
            strcpy(allPlayers[playerCount].name, name);
            allPlayers[playerCount].totalGames = games;
            allPlayers[playerCount].totalWins = wins;
            allPlayers[playerCount].winPercentage = winPct;
            allPlayers[playerCount].currentStreak = currentStreak;
            allPlayers[playerCount].longestStreak = longestStreak;
            playerCount++;
        }
    }
    fclose(file);
    
    // Sort by wins (descending)
    int i, j;
	for (i = 0; i < playerCount - 1; i++) {
        for (j = 0; j < playerCount - i - 1; j++) {
            if (allPlayers[j].totalWins < allPlayers[j + 1].totalWins) {
                PlayerStats temp = allPlayers[j];
                allPlayers[j] = allPlayers[j + 1];
                allPlayers[j + 1] = temp;
            }
        }
    }
    
    for (i = 0; i < playerCount && i < 10; i++) {
        printf("%s||  %s%-20s %5d  %4d  %5.1f%%  %5d   %4d%s               ||%s\n", 
               MAGENTA,
               WHITE,
               allPlayers[i].name,
               allPlayers[i].totalGames,
               allPlayers[i].totalWins,
               allPlayers[i].winPercentage,
               allPlayers[i].currentStreak,
               allPlayers[i].longestStreak,
               MAGENTA,
               RESET);
    }
    
    printf("%s|||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||%s\n", MAGENTA, RESET);
}

void displayProgressBar(int current, int total) {
    int barWidth = 30;
    float progress = (float)current / total;
    int pos = barWidth * progress;
    
    printf("\n  [");
    int i;
	for (i = 0; i < barWidth; i++) {
        if (i < pos) printf("%s|%s", GREEN, RESET);
        else printf("¦");
    }
    printf("] %d/%d attempts\n", current, total);
}

void toUpperCase(char *str) {
    int i;
	for (i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

void toLowerCase(char *str) {
    int i;
	for (i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void normalizePlayerName(char *name) {
    // Convert to lowercase for comparison
    int i;
	for (i = 0; name[i]; i++) {
        name[i] = tolower(name[i]);
    }
    
    // Capitalize first letter of each word
    int newWord = 1;
    for (i = 0; name[i]; i++) {
        if (name[i] == ' ' || name[i] == '\t') {
            newWord = 1;
        } else if (newWord) {
            name[i] = toupper(name[i]);
            newWord = 0;
        }
    }
}

void playGame(char *playerName, int gameMode, char solutions[][WORD_LENGTH + 1], int solutionCount,
              char allowed[][WORD_LENGTH + 1], int allowedCount) {
    char targetWord[WORD_LENGTH + 1];
    char guesses[MAX_ATTEMPTS][WORD_LENGTH + 1];
    int guessFeedback[MAX_ATTEMPTS][WORD_LENGTH];
    LetterStatus keyboard[26];
    int currentAttempt = 0;
    int gameWon = 0;
    PlayerStats stats;
    
    if (gameMode == 1) {
    // DAILY MODE
    selectDailyWord(solutions, solutionCount, targetWord);
	} 
	else {
    // UNLIMITED MODE
    selectRandomWord(solutions, solutionCount, targetWord);
	}

    loadPlayerStats(playerName, &stats);
    
    int i;
    for (i = 0; i < 26; i++) {
        keyboard[i].letter = 'A' + i;
        keyboard[i].status = 0;
    }
    
    clearScreen();
    printf("\n%s||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||%s\n", MAGENTA, RESET);
    printf("%s||           %sGAME STARTED - GOOD LUCK!%s                        ||%s\n", MAGENTA, WHITE, MAGENTA, RESET);
    printf("%s||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||%s\n", MAGENTA, RESET);
    
    while (currentAttempt < MAX_ATTEMPTS && !gameWon) {
        displayGuessHistory(guesses, guessFeedback, currentAttempt);
        displayProgressBar(currentAttempt, MAX_ATTEMPTS);
        displayKeyboard(keyboard);
        
        char guess[WORD_LENGTH + 1];
        printf("\n%sAttempt %d/%d - Enter your guess: %s", WHITE, currentAttempt + 1, MAX_ATTEMPTS, RESET);
        scanf("%s", guess);
        getchar();
        
        if (strlen(guess) != WORD_LENGTH) {
            printf("%s? Word must be exactly %d letters! Try again.%s\n", RED, WORD_LENGTH, RESET);
            printf("%sPress Enter to continue...%s", WHITE, RESET);
            getchar();
            clearScreen();
            continue;
        }
        
        if (!isValidGuess(guess, allowed, allowedCount)) {
            printf("%s? Not a valid word! Try another guess.%s\n", RED, RESET);
            printf("%sPress Enter to continue...%s", WHITE, RESET);
            getchar();
            clearScreen();
            continue;
        }
        
        displayThinkingAnimation();
        
        strcpy(guesses[currentAttempt], guess);
        processGuess(guess, targetWord, guessFeedback[currentAttempt]);
        updateKeyboard(guess, guessFeedback[currentAttempt], keyboard);
        
        int correct = 1;
        for (i = 0; i < WORD_LENGTH; i++) {
            if (guessFeedback[currentAttempt][i] != 3) {
                correct = 0;
                break;
            }
        }
        
        if (correct) {
            gameWon = 1;
        } else {
            currentAttempt++;
        }
        
        clearScreen();
    }
    
    if (gameWon) {
        displayVictoryAnimation();
        printf("%s    ?? %sYou guessed the word in %d attempt(s)!%s ??%s\n\n", GREEN, WHITE, currentAttempt + 1, GREEN, RESET);
        stats.totalWins++;
        stats.currentStreak++;
        if (stats.currentStreak > stats.longestStreak) {
            stats.longestStreak = stats.currentStreak;
        }
    } else {
        displayDefeatAnimation();
        toUpperCase(targetWord);
        printf("\n%s    %sThe word was:%s %s%s%s%s\n\n", RED, WHITE, RED, BOLD, targetWord, RESET, RED);
        printf("    %sBetter luck next time!%s%s\n\n", WHITE, RED, RESET);
        stats.currentStreak = 0;
    }
    
    stats.totalGames++;
    stats.winPercentage = (stats.totalWins * 100.0) / stats.totalGames;
    
    savePlayerStats(&stats);
    displayStats(&stats);
    
    printf("\nPress Enter to continue...");
    getchar();
}
