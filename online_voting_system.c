#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VOTER_FILE "voters.dat"
#define CANDIDATE_FILE "candidates.dat"

// Structure to hold voter information
typedef struct {
    char voterID[20];
    char name[50];
    char password[20];
    int hasVoted; // 0 for not voted, 1 for voted
} Voter;

// Structure to hold candidate information
typedef struct {
    int id;
    char name[50];
    int votes;
} Candidate;

// Global constant for admin access
#define ADMIN_PASSWORD "admin123"

// Function Prototypes - Modular programming concept
void initializeCandidates();
void displayMenu();
void registerVoter();
int loginVoter(char *loggedInID);
void castVote(char *voterID);
void adminPanel();
void showWinner();

int main() {
    int choice;
    char loggedInID[20]; // Array to hold the successfully logged-in voter ID

    // Initialize candidate data file if it does not exist
    initializeCandidates();

    // Main system loop
    while(1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        // Clear the input buffer to handle newline characters gracefully
        while(getchar() != '\n'); 

        switch(choice) {
            case 1:
                registerVoter();
                break;
            case 2:
                // Login, and if successful (returns 1), proceed to cast vote
                if (loginVoter(loggedInID)) {
                    castVote(loggedInID);
                }
                break;
            case 3:
                adminPanel();
                break;
            case 0:
                printf("\nExiting the Online Voting System. Goodbye!\n");
                exit(0);
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    }
    return 0;
}

// Function to print the main menu
void displayMenu() {
    printf("\n=================================\n");
    printf("      ONLINE VOTING SYSTEM       \n");
    printf("=================================\n");
    printf(" 1. Register as a Voter\n");
    printf(" 2. Login and Vote\n");
    printf(" 3. Admin Panel\n");
    printf(" 0. Exit\n");
    printf("=================================\n");
}

// Function to populate initial candidates
void initializeCandidates() {
    FILE *file = fopen(CANDIDATE_FILE, "rb");
    if (file != NULL) {
        // File already exists; candidates are set
        fclose(file);
        return;
    }
    
    // File doesn't exist, create and populate it
    file = fopen(CANDIDATE_FILE, "wb");
    if (file == NULL) {
        printf("Error: Could not create candidates file.\n");
        return;
    }
    
    // Array of structures initializing candidates
    Candidate candidates[4] = {
        {1, "Alice Smith", 0},
        {2, "Bob Johnson", 0},
        {3, "Charlie Brown", 0},
        {4, "NOTA (None of the Above)", 0}
    };
    
    // Writing array data to the binary file
    fwrite(candidates, sizeof(Candidate), 4, file);
    fclose(file);
}

// Function to handle new voter registration (File handling - append mode)
void registerVoter() {
    Voter newVoter, tempVoter;
    FILE *file;
    int isDuplicate = 0;

    printf("\n--- Voter Registration ---\n");
    printf("Enter Voter ID: ");
    scanf("%19s", newVoter.voterID);
    while(getchar() != '\n'); // Clear buffer

    // File handling - read mode to check duplicates
    file = fopen(VOTER_FILE, "rb");
    if (file != NULL) {
        while (fread(&tempVoter, sizeof(Voter), 1, file)) {
            if (strcmp(tempVoter.voterID, newVoter.voterID) == 0) {
                isDuplicate = 1;
                break;
            }
        }
        fclose(file);
    }

    if (isDuplicate) {
        printf("\nError: Voter ID already exists! Please try a different ID.\n");
        return;
    }

    printf("Enter Full Name: ");
    fgets(newVoter.name, 50, stdin);
    newVoter.name[strcspn(newVoter.name, "\n")] = 0; // Remove newline character

    printf("Enter Password: ");
    scanf("%19s", newVoter.password);
    newVoter.hasVoted = 0; // Set default status as not voted

    // File handling - append mode to add data without overwriting
    file = fopen(VOTER_FILE, "ab");
    if (file == NULL) {
        printf("\nError: Could not open voter database.\n");
        return;
    }
    fwrite(&newVoter, sizeof(Voter), 1, file); // Write structure to file
    fclose(file);

    printf("\nRegistration Successful! You can now log in to vote.\n");
}

// Function to authenticate voter
int loginVoter(char *loggedInID) {
    char id[20], pass[20];
    Voter v;
    FILE *file;
    int found = 0, passwordMatched = 0;

    printf("\n--- Voter Login ---\n");
    printf("Enter Voter ID: ");
    scanf("%19s", id);
    printf("Enter Password: ");
    scanf("%19s", pass);

    file = fopen(VOTER_FILE, "rb");
    if (file == NULL) {
        printf("\nError: No voters registered yet.\n");
        return 0; // 0 indicates failure
    }

    // Iterate through binary file
    while (fread(&v, sizeof(Voter), 1, file)) {
        if (strcmp(v.voterID, id) == 0) {
            found = 1;
            if (strcmp(v.password, pass) == 0) {
                passwordMatched = 1;
                strcpy(loggedInID, id); // Pass ID back to main
                break;
            }
        }
    }
    fclose(file);

    if (!found) {
        printf("\nError: Voter ID not found!\n");
        return 0;
    } else if (!passwordMatched) {
        printf("\nError: Incorrect Password!\n");
        return 0;
    }

    printf("\nLogin Successful! Welcome, %s.\n", v.name);
    
    // Enforcing One Voter, One Vote rule
    if (v.hasVoted == 1) {
        printf("\nNotice: You have already cast your vote. Multiple voting is restricted.\n");
        return 0; // Stop further execution
    }

    return 1; // 1 indicates success
}

// Function to display candidates and add vote count (File handling - update mode)
void castVote(char *voterID) {
    Candidate c;
    FILE *cFile;
    int choice, found = 0;

    printf("\n--- Cast Your Vote ---\n");
    cFile = fopen(CANDIDATE_FILE, "rb+"); // Read and write mode
    if (cFile == NULL) {
        printf("Error: Candidate database is missing!\n");
        return;
    }

    // Display list of candidates available in the dataset
    printf("List of Candidates:\n");
    while (fread(&c, sizeof(Candidate), 1, cFile)) {
        printf(" %d. %s\n", c.id, c.name);
    }

    printf("\nEnter Candidate ID to vote for: ");
    scanf("%d", &choice);

    // Reposition cursor to beginning to update choice
    rewind(cFile);
    while (fread(&c, sizeof(Candidate), 1, cFile)) {
        if (c.id == choice) {
            c.votes++; // Increment count
            fseek(cFile, -sizeof(Candidate), SEEK_CUR); // Move back struct distance
            fwrite(&c, sizeof(Candidate), 1, cFile); // Overwrite updated score
            found = 1;
            break;
        }
    }
    fclose(cFile);

    if (!found) {
        printf("Invalid Candidate ID! Voting failed.\n");
        return;
    }

    // Now update voter flag to true
    FILE *vFile = fopen(VOTER_FILE, "rb+");
    Voter v;
    while (fread(&v, sizeof(Voter), 1, vFile)) {
        if (strcmp(v.voterID, voterID) == 0) {
            v.hasVoted = 1; 
            fseek(vFile, -sizeof(Voter), SEEK_CUR);
            fwrite(&v, sizeof(Voter), 1, vFile);
            break;
        }
    }
    fclose(vFile);

    printf("\nThank you! Your vote has been recorded successfully against ID #%d.\n", choice);
}

// Admin menu restricted by hardcoded password
void adminPanel() {
    char password[20];
    printf("\n--- Admin Panel ---\n");
    printf("Enter Admin Password: ");
    scanf("%19s", password);

    if (strcmp(password, ADMIN_PASSWORD) != 0) {
        printf("\nUnauthorised access! Incorrect admin password.\n");
        return;
    }

    int choice;
    while(1) {
        printf("\n== Admin Menu ==\n");
        printf("1. View Current Results\n");
        printf("2. Declare Winner\n");
        printf("0. Return to Main Menu\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            Candidate c;
            FILE *file = fopen(CANDIDATE_FILE, "rb");
            if (file == NULL) {
                printf("\nNo candidate data available.\n");
                continue;
            }
            printf("\n--- Live Voting Results ---\n");
            printf("%-10s | %-25s | %s\n", "Can ID", "Candidate Name", "Total Votes");
            printf("----------------------------------------------------\n");
            while (fread(&c, sizeof(Candidate), 1, file)) {
                printf("%-10d | %-25s | %d\n", c.id, c.name, c.votes);
            }
            fclose(file);
        } else if (choice == 2) {
            showWinner();
        } else if (choice == 0) {
            break;
        } else {
            printf("Invalid choice!\n");
        }
    }
}

// Compares variables sequentially to find candidate having max votes
void showWinner() {
    Candidate c;
    FILE *file = fopen(CANDIDATE_FILE, "rb");
    if (file == NULL) {
        printf("\nNo candidate data available.\n");
        return;
    }

    int maxVotes = -1;
    char winnerName[50];
    int tie = 0;

    // Iterate to find maximum votes count
    while (fread(&c, sizeof(Candidate), 1, file)) {
        if (c.votes > maxVotes) {
            maxVotes = c.votes;
            strcpy(winnerName, c.name);
            tie = 0;
        } else if (c.votes == maxVotes && maxVotes > 0) {
            // Track if it's a tie
            tie = 1;
        }
    }
    fclose(file);

    if (maxVotes == 0) {
        printf("\nNo votes have been cast yet. Cannot declare a winner.\n");
    } else if (tie) {
        printf("\nThe election resulted in a TIE with %d votes for multiple candidates!\n", maxVotes);
    } else {
        printf("\n*** ELECTION WINNER ***\n");
        printf("The winner is: %s \nTotal Votes Acquired: %d\n", winnerName, maxVotes);
    }
}
