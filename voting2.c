//Digital voting System
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define FILE_NAME "candidates.txt"
#define MAX_VOTERS 20

// Predefined valid voter IDs
int validVoterIDs[MAX_VOTERS] = {
    100, 101, 102, 103, 104,
    105, 106, 107, 108, 109,
    110, 111, 112, 113, 114,
    115, 116, 117, 118, 119
};

// Candidate structure
struct Candidate {

    int id;
    char name[50];
    int votes;
};

// Function declarations
void initialize(struct Candidate c[], int n);
void loadCandidates(struct Candidate c[], int n);
void saveCandidates(struct Candidate c[], int n);
void displayCandidates(struct Candidate c[], int n);
void castVote(struct Candidate c[], int n);
void showResults(struct Candidate c[], int n);
int checkWinner(struct Candidate c[], int n);
int hasVoted(int voterID);
void sortCandidates(struct Candidate c[], int n);
int ValidVoterID(int voterID);

int main() {

    struct Candidate *candidates;

    int n, choice, initChoice;

    time_t start, now;
 
    int duration;

    printf("Enter number of candidates(max 20): ");
    if (scanf("%d", &n) != 1 || n <= 0 || n>20) {
    printf("Invalid input! Please enter a valid number.\n");
    return 0;
}
    
    // Dynamic memory allocation
    candidates = (struct Candidate*) malloc(n * sizeof(struct Candidate));

    printf("\n1. Load Existing Candidates\n");
    printf("2. Create New Candidates\n");
    printf("Enter choice: ");
    scanf("%d", &initChoice);

    switch(initChoice)
	{
     
	 case 1: loadCandidates(candidates, n);
	 break;
	 case 2:initialize(candidates, n);
	        saveCandidates(candidates, n);  
	 break;
	 default:
	 printf("\n Invalid Input");
	 return;
	}
    printf("Enter voting duration (seconds): ");
    scanf("%d", &duration);
    
    if(duration <= 0){
        printf("Invalid duration! Duration must be greater than 0.\n");
        free(candidates);
        return 0;
	}

    time(&start);

    while(1) {

        time(&now);

        // Voting timer check
        if(difftime(now, start) > duration) {

            printf("\nVoting time is over!\n");

            showResults(candidates, n);

            free(candidates);

            exit(0);
        }

        printf("\n===== DIGITAL VOTING SYSTEM =====\n");

        printf("Time Left: %.0f sec\n",
               duration - difftime(now, start));

        printf("1. Show Candidates\n");
        printf("2. Cast Vote\n");
        printf("3. Show Results\n");
        printf("4. Exit\n");

        printf("Enter choice: ");
        if(scanf("%d", &choice) != 1) {
        printf("Invalid input! Please enter a number.\n");
        while(getchar() != '\n');
         continue;
        }

        switch(choice) {

            case 1:

                displayCandidates(candidates, n);

                break;

            case 2:

                castVote(candidates, n);
                break;

            case 3:

                showResults(candidates, n);

                break;

            case 4:

                free(candidates);

                exit(0);

            default:

                printf("Invalid choice!\n");
        }
    }
}

// Initialize candidates
void initialize(struct Candidate c[], int n) {

    int i;

    for(i = 0; i < n; i++) {

        c[i].id = i + 1;

        printf("Enter name of candidate %d: ", i + 1);

        scanf("%s", c[i].name);

        c[i].votes = 0;
    }
}

// Save candidates to file
void saveCandidates
(struct Candidate c[], int n) {

    FILE *fp = fopen(FILE_NAME, "w");

    int i;

    for(i = 0; i < n; i++) {

        fprintf(fp,
                "%d %s %d\n",
                c[i].id,
                c[i].name,
                c[i].votes);
    }

    fclose(fp);
}

// Load candidates from file
void loadCandidates(struct Candidate c[], int n) {

    FILE *fp = fopen(FILE_NAME, "r");

    int i;

    if(fp == NULL) {

        printf("No file found! Creating new candidates.\n");

        initialize(c, n);

        return;
    }

    for(i = 0; i < n; i++) {

        fscanf(fp,
               "%d %s %d",
               &c[i].id,
               c[i].name,
               &c[i].votes);
    }

    fclose(fp);
}

// Display candidates
void displayCandidates(struct Candidate c[], int n) {

    int i;

    printf("\n----- Candidate List -----\n");

    for(i = 0; i < n; i++) {

        printf("%d. %s\n",
               c[i].id,
               c[i].name);
    }
}

// Check valid voter ID
int ValidVoterID(int voterID) {

    int i;

    for(i = 0; i < MAX_VOTERS; i++) {

        if(validVoterIDs[i] == voterID) {

            return 1;
        }
    }

    return 0;
}

// Check duplicate voting
int hasVoted(int voterID) {

    FILE *fp = fopen("votes.txt", "r");

    int id;

    char name[50], vote[50];

    if(fp == NULL) {

        return 0;
    }

    while(fscanf(fp,
                 "%d %s %s",
                 &id,
                 name,
                 vote) != EOF) {

        if(id == voterID) {

            fclose(fp);

            return 1;
        }
    }

    fclose(fp);

    return 0;
}

// Cast vote
void castVote(struct Candidate c[], int n) {

    int voterID, choice;

    char name[50];

    printf("Enter Voter ID: ");
    scanf("%d", &voterID);

    // Check valid voter ID
    if(!ValidVoterID(voterID)) {

        printf("Invalid Voter ID!\n");

        return;
    }

    // Check duplicate voting
    if(hasVoted(voterID)) {

        printf("This Voter ID has already voted!\n");

        return;
    }

    printf("Enter Name: ");
    scanf("%s", name);

    displayCandidates(c, n);

    printf("Enter candidate ID: ");
    scanf("%d", &choice);

    if(choice >= 1 && choice <= n) {

        c[choice - 1].votes++;

        // Save vote record
        FILE *fp = fopen("votes.txt", "a");

        fprintf(fp,
                "%d %s %s\n",
                voterID,
                name,
                c[choice - 1].name);

        fclose(fp);

        printf("Vote cast successfully!\n");

        saveCandidates(c, n);
    }

    else {

        printf("Invalid candidate ID!\n");
    }
}

// Sort candidates by votes
void sortCandidates(struct Candidate c[], int n) {

    int i, j;

    struct Candidate temp;

    for(i = 0; i < n - 1; i++) {

        for(j = 0; j < n - i - 1; j++) {

            if(c[j].votes < c[j + 1].votes) {

                temp = c[j];

                c[j] = c[j + 1];

                c[j + 1] = temp;
            }
        }
    }
}

// Show results
void showResults(struct Candidate c[], int n) {

    int i;

    int totalVotes = 0;

    sortCandidates(c, n);

    for(i = 0; i < n; i++) {

        totalVotes += c[i].votes;
    }

    printf("\n===== VOTING RESULTS =====\n");

    for(i = 0; i < n; i++) {

        float percent;

        if(totalVotes == 0) {

            percent = 0;
        }

        else {

            percent = (c[i].votes * 100.0) / totalVotes;
        }

        printf("%s : %d votes (%.2f%%)\n",
               c[i].name,
               c[i].votes,
               percent);
    }

    i = checkWinner(c, n);

    if(i != -1) {

        printf("\nWinner: %s\n", c[i].name);
    }

    else {

        printf("\nTie detected!\n");
    }
}

// Check winner
int checkWinner(struct Candidate c[], int n) {

    int i;

    int max = c[0].votes;

    int winner = 0;

    int tie = 0;

    for(i = 1; i < n; i++) {

        if(c[i].votes > max) {

            max = c[i].votes;

            winner = i;

            tie = 0;
        }

        else if(c[i].votes == max) {

            tie = 1;
        }
    }

    if(tie) {

        return -1;
    }

    else {

        return winner;
    }
}
