// Speed Typing Tester with difficulty levels, accuracy %, feedback, WPM, highscores, and penalty for wrong answers
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

#ifdef _WIN32
  #include <windows.h>
  /* Provide POSIX-like sleep(seconds) on Windows using Sleep(milliseconds) */
  static void sleep(unsigned int seconds) { Sleep(seconds * 1000u); }
#else
  #include <unistd.h> /* sleep() on POSIX */
#endif

#define MAX_WORD_LENGTH 20
#define TOTAL_WORDS 30
#define PENALTY_TIME 5.0 // seconds added for each incorrect word

int main() 
{
    char userChoice;
    double highScores[4][21]; // [difficulty][wordCount] highscores (Easy=1, Medium=2, Hard=3)
    for (int d = 0; d < 4; d++)
        for (int i = 0; i < 21; i++)
            highScores[d][i] = -1;

    // Word lists for different difficulty levels (covering A–Z)
    const char *easyWords[TOTAL_WORDS] = {
        "apple", "banana", "cherry", "dog", "elephant", "frog", "grape", "house", "ice", "juice",
        "kite", "lion", "monkey", "nest", "orange", "piano", "queen", "rose", "snake", "tiger",
        "umbrella", "violin", "whale", "xray", "yacht", "zebra", "book", "pen", "tree", "car"
    };

    const char *mediumWords[TOTAL_WORDS] = {
        "airport", "balance", "capture", "digital", "engine", "fiction", "guitar", "harvest", "internet", "journey",
        "kingdom", "library", "machine", "network", "organic", "picture", "quantum", "rocket", "station", "traffic",
        "umbrella", "village", "whisper", "xylophone", "yellow", "zodiac", "notebook", "programming", "keyboard", "computer"
    };

    const char *hardWords[TOTAL_WORDS] = {
        "abstraction", "bioluminescent", "cryptography", "dichotomy", "ephemeral", "facetious", "gregarious", "hierarchy", "idiosyncrasy", "juxtaposition",
        "kaleidoscope", "lexicography", "metamorphosis", "nebulous", "onomatopoeia", "paradigm", "quintessential", "rendezvous", "superfluous", "transcendence",
        "ubiquitous", "vociferous", "wanderlust", "xenophobia", "yesteryear", "zealous", "anachronistic", "circumlocution", "obfuscation", "pulchritudinous"
    };

    srand((unsigned int)time(NULL));

    printf("Welcome to the Speed Typing Test!\n");

    while (1) 
    {
        printf("\nMenu:\n");
        printf("1. Play\n");
        printf("2. Highscores\n");
        printf("3. Exit\n");
        printf("Enter your choice (1-3): ");
        if (scanf(" %c", &userChoice) != 1) {
            /* consume bad input */
            int c;
            while ((c = getchar()) != '\n' && c != EOF) { }
            printf("Invalid input. Try again.\n");
            continue;
        }

        if (userChoice == '1') 
        {
            int difficulty = 0;
            printf("\nChoose Difficulty Level:\n");
            printf("1. Easy\n2. Medium\n3. Hard\n");
            printf("Enter your choice (1-3): ");
            if (scanf("%d", &difficulty) != 1) {
                int c;
                while ((c = getchar()) != '\n' && c != EOF) { }
                printf("Invalid input. Returning to menu.\n");
                continue;
            }

            if (difficulty < 1 || difficulty > 3) {
                printf("Invalid difficulty level.\n");
                continue;
            }

            int wordCount;
            printf("\nEnter number of words to type (5–20): ");
            if (scanf("%d", &wordCount) != 1) {
                int c;
                while ((c = getchar()) != '\n' && c != EOF) { }
                printf("Invalid input. Returning to menu.\n");
                continue;
            }

            if (wordCount < 5 || wordCount > 20) 
            {
                printf("Invalid number. Please choose between 5 and 20.\n");
                continue;
            }

            /* Select word list based on difficulty */
            const char * const *wordList;
            if (difficulty == 1)
                wordList = easyWords;
            else if (difficulty == 2)
                wordList = mediumWords;
            else
                wordList = hardWords;

            printf("Press Enter to start...");
            getchar(); /* clear leftover newline from scanf */
            getchar(); /* wait for Enter */

            /* Shuffle word list indices (Fisher–Yates) */
            int indices[TOTAL_WORDS];
            for (int i = 0; i < TOTAL_WORDS; i++) indices[i] = i;
            for (int i = TOTAL_WORDS - 1; i > 0; i--) 
            {
                int j = rand() % (i + 1);
                int temp = indices[i];
                indices[i] = indices[j];
                indices[j] = temp;
            }

            double totalTime = 0;
            int correctWords = 0;
            int incorrectWords = 0;

            printf("\nGet Ready...\n");
            for (int i = 3; i > 0; i--) {
                printf("%d...\n", i);
                fflush(stdout);
                sleep(1);
            }
            printf("Go!\n\n");

            for (int i = 0; i < wordCount; i++) 
            {
                char userWord[MAX_WORD_LENGTH];
                time_t startTime, endTime;

                printf("Word %d: %s\n", i + 1, wordList[indices[i]]);
                startTime = time(NULL);

                if (scanf("%19s", userWord) != 1) {
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF) { }
                    printf("Input error, treating as incorrect.\n");
                    strcpy(userWord, ""); /* treat as wrong */
                }
                endTime = time(NULL);

                double elapsed = difftime(endTime, startTime);

                if (strcmp(userWord, wordList[indices[i]]) == 0)
                {
                    printf("✅ Correct!\n");
                    correctWords++;
                }
                else
                {
                    printf("❌ Incorrect! The correct word was '%s'.\n", wordList[indices[i]]);
                    incorrectWords++;
                    printf("Penalty: +%.0f seconds\n", PENALTY_TIME);
                    elapsed += PENALTY_TIME;
                }

                totalTime += elapsed;
                printf("Time for this word (with penalties if any): %.0f sec\n\n", elapsed);
            }

            double minutes = totalTime / 60.0;
            double wpm = (minutes > 0) ? ((double)correctWords / minutes) : 0.0;
            double accuracy = ((double)correctWords / (double)wordCount) * 100.0;

            printf("\nResults:\n");
            printf("-----------------------------------\n");
            printf("Correct Words: %d/%d\n", correctWords, wordCount);
            printf("Incorrect Words: %d\n", incorrectWords);
            printf("Accuracy: %.1f%%\n", accuracy);
            printf("Total Time (including penalties): %.1f seconds\n", totalTime);
            printf("Typing Speed: %.1f WPM\n", wpm);

            /* Feedback based on performance */
            if (accuracy >= 95.0 && wpm >= 60.0)
                printf("🔥 Amazing speed and accuracy!\n");
            else if (accuracy >= 80.0 && wpm >= 40.0)
                printf("👏 Good job, keep improving!\n");
            else
                printf("💪 Keep practicing to improve your typing!\n");

            /* Update high score for this word count and difficulty (lowest time wins) */
            if (highScores[difficulty][wordCount] < 0.0 || totalTime < highScores[difficulty][wordCount]) 
            {
                highScores[difficulty][wordCount] = totalTime;
                printf("🎉 New High Score for %s mode (%d words): %.1f seconds!\n",
                       (difficulty == 1 ? "Easy" : difficulty == 2 ? "Medium" : "Hard"),
                       wordCount, totalTime);
            }
        }
        else if (userChoice == '2') 
        {
            printf("\n--- High Scores by Word Count & Difficulty ---\n");
            const char *diffNames[] = {"", "Easy", "Medium", "Hard"};
            int found = 0;
            for (int d = 1; d <= 3; d++) 
            {
                printf("\n[%s Mode]\n", diffNames[d]);
                for (int i = 5; i <= 20; i++) 
                {
                    if (highScores[d][i] >= 0.0) 
                    {
                        printf("%2d words: %.1f seconds\n", i, highScores[d][i]);
                        found = 1;
                    }
                }
            }
            if (!found)
                printf("No high scores yet. Play at least one round!\n");
        }
        else if (userChoice == '3') 
        {
            printf("Exiting. Thank you for playing!\n");
            break;
        }
        else 
        {
            printf("Invalid choice. Please enter 1, 2, or 3.\n");
        }
    }

    return 0;
}