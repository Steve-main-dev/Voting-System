
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

#define clrscr() system("cls") 

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100     
#define ADMIN_PASSWORD "admin123"

// Global variable for main menu choice (University/College/Department)
int choice;

int numRegisteredVoters = 0;


struct Position {
    char name[50];
    char platform[100];
    int votes;
};


struct Voter {
    char name[50];
    char studID[10];
    int yrLevel;
};


struct Candidate {
    struct {
        struct Position chairperson[MAX_CANDIDATES];
        struct Position viceChairperson[MAX_CANDIDATES];
        struct Position secretary[MAX_CANDIDATES];
        struct Position treasurer[MAX_CANDIDATES];
        struct Position auditor[MAX_CANDIDATES];
        struct Position publicInfoOfficer[MAX_CANDIDATES];
        int chairpersonCount;
        int viceChairpersonCount;
        int secretaryCount;
        int treasurerCount;
        int auditorCount;
        int publicInfoOfficerCount;
    } university;

    struct {
        struct Position governor[MAX_CANDIDATES];
        struct Position viceGovernor[MAX_CANDIDATES];
        struct Position secretary[MAX_CANDIDATES];
        struct Position treasurer[MAX_CANDIDATES];
        struct Position auditor[MAX_CANDIDATES];
        struct Position publicInfoOfficer[MAX_CANDIDATES];
        struct Position businessman[MAX_CANDIDATES];
        int governorCount;
        int viceGovernorCount;
        int secretaryCount;
        int treasurerCount;
        int auditorCount;
        int publicInfoOfficerCount;
        int businessmanCount;
    } college;

    struct {
        struct Position chairperson[MAX_CANDIDATES];
        struct Position viceChairperson[MAX_CANDIDATES];
        struct Position secretary[MAX_CANDIDATES];
        struct Position treasurer[MAX_CANDIDATES];
        struct Position publicInfoOfficer[MAX_CANDIDATES];
        struct Position fourthYrRep[MAX_CANDIDATES];
        struct Position thirdYrRep[MAX_CANDIDATES];
        struct Position secondYrRep[MAX_CANDIDATES];
        struct Position firstYrRep[MAX_CANDIDATES];
        int chairpersonCount;
        int viceChairpersonCount;
        int secretaryCount;
        int treasurerCount;
        int publicInfoOfficerCount;
        int fourthYrRepCount;
        int thirdYrRepCount;
        int secondYrRepCount;
        int firstYrRepCount;
    } department;
};

// Global candidate data
struct Candidate candidates;
struct Voter voters[MAX_VOTERS]; 

// --- Forward Declarations ---
void populateCandidates();
void addCandidate(struct Position list[], int *count);
void addCandidates();
void printCandidates();
void editCandidate(struct Position list[], int *count);
void editCandidatesMenu();
void populateVoters();
void votingSystem(int voterIdx); 
void voterMenu();
void adminMenu();
void adminLogin();
void role();
void closeVoting();
void announceWinnerForPosition(struct Position list[], int count, const char* positionName, const char* levelName, FILE *fp);
// --- End Forward Declarations ---

void populateCandidates() {
    int k; 
    // Initialize all counts to 0 first
    candidates.university.chairpersonCount = 0;
    candidates.university.viceChairpersonCount = 0;
    candidates.university.secretaryCount = 0;
    candidates.university.treasurerCount = 0;
    candidates.university.auditorCount = 0;
    candidates.university.publicInfoOfficerCount = 0;

    candidates.college.governorCount = 0;
    candidates.college.viceGovernorCount = 0;
    candidates.college.secretaryCount = 0;
    candidates.college.treasurerCount = 0;
    candidates.college.auditorCount = 0;
    candidates.college.publicInfoOfficerCount = 0;
    candidates.college.businessmanCount = 0;

    candidates.department.chairpersonCount = 0;
    candidates.department.viceChairpersonCount = 0;
    candidates.department.secretaryCount = 0;
    candidates.department.treasurerCount = 0;
    candidates.department.publicInfoOfficerCount = 0;
    candidates.department.fourthYrRepCount = 0;
    candidates.department.thirdYrRepCount = 0;
    candidates.department.secondYrRepCount = 0;
    candidates.department.firstYrRepCount = 0;

    // Initialize all candidate votes to 0
    for(k=0; k<MAX_CANDIDATES; ++k) {
        candidates.university.chairperson[k].votes = 0;
        candidates.university.viceChairperson[k].votes = 0;
        candidates.university.secretary[k].votes = 0;
        candidates.university.treasurer[k].votes = 0;
        candidates.university.auditor[k].votes = 0;
        candidates.university.publicInfoOfficer[k].votes = 0;

        candidates.college.governor[k].votes = 0;
        candidates.college.viceGovernor[k].votes = 0;
        candidates.college.secretary[k].votes = 0;
        candidates.college.treasurer[k].votes = 0;
        candidates.college.auditor[k].votes = 0;
        candidates.college.publicInfoOfficer[k].votes = 0;
        candidates.college.businessman[k].votes = 0;

        candidates.department.chairperson[k].votes = 0;
        candidates.department.viceChairperson[k].votes = 0;
        candidates.department.secretary[k].votes = 0;
        candidates.department.treasurer[k].votes = 0;
        candidates.department.publicInfoOfficer[k].votes = 0;
        candidates.department.fourthYrRep[k].votes = 0;
        candidates.department.thirdYrRep[k].votes = 0;
        candidates.department.secondYrRep[k].votes = 0;
        candidates.department.firstYrRep[k].votes = 0;
    }

    // University Level (Example Data)
    if (candidates.university.chairpersonCount < MAX_CANDIDATES) {
        strcpy(candidates.university.chairperson[candidates.university.chairpersonCount].name, "Alex Reyes");
        strcpy(candidates.university.chairperson[candidates.university.chairpersonCount].platform, "Transparency and Unity");
        candidates.university.chairpersonCount++;
    }
    if (candidates.university.viceChairpersonCount < MAX_CANDIDATES) {
        strcpy(candidates.university.viceChairperson[candidates.university.viceChairpersonCount].name, "Mika Santos");
        strcpy(candidates.university.viceChairperson[candidates.university.viceChairpersonCount].platform, "Student Engagement Programs");
        candidates.university.viceChairpersonCount++;
    }
    if (candidates.university.secretaryCount < MAX_CANDIDATES) {
        strcpy(candidates.university.secretary[candidates.university.secretaryCount].name, "John Lim");
        strcpy(candidates.university.secretary[candidates.university.secretaryCount].platform, "Digital Record Management");
        candidates.university.secretaryCount++;
    }
     if (candidates.university.treasurerCount < MAX_CANDIDATES) {
        strcpy(candidates.university.treasurer[candidates.university.treasurerCount].name, "Rachel Cruz");
        strcpy(candidates.university.treasurer[candidates.university.treasurerCount].platform, "Transparent Fund Usage");
        candidates.university.treasurerCount++;
    }
    if (candidates.university.auditorCount < MAX_CANDIDATES) {
        strcpy(candidates.university.auditor[candidates.university.auditorCount].name, "Leo Dela Paz");
        strcpy(candidates.university.auditor[candidates.university.auditorCount].platform, "Efficient Audit Process");
        candidates.university.auditorCount++;
    }
    if (candidates.university.publicInfoOfficerCount < MAX_CANDIDATES) {
        strcpy(candidates.university.publicInfoOfficer[candidates.university.publicInfoOfficerCount].name, "Jamie Bautista");
        strcpy(candidates.university.publicInfoOfficer[candidates.university.publicInfoOfficerCount].platform, "Active Social Media Updates");
        candidates.university.publicInfoOfficerCount++;
    }

    // College Level (Example Data)
    if (candidates.college.governorCount < MAX_CANDIDATES) {
        strcpy(candidates.college.governor[candidates.college.governorCount].name, "Ella Jimenez");
        strcpy(candidates.college.governor[candidates.college.governorCount].platform, "College Development Plan");
        candidates.college.governorCount++;
    }
    if (candidates.college.viceGovernorCount < MAX_CANDIDATES) {
        strcpy(candidates.college.viceGovernor[candidates.college.viceGovernorCount].name, "Marco Tan");
        strcpy(candidates.college.viceGovernor[candidates.college.viceGovernorCount].platform, "Support for Clubs");
        candidates.college.viceGovernorCount++;
    }
    if (candidates.college.secretaryCount < MAX_CANDIDATES) {
        strcpy(candidates.college.secretary[candidates.college.secretaryCount].name, "Trina Gomez");
        strcpy(candidates.college.secretary[candidates.college.secretaryCount].platform, "Timely Notices & Memos");
        candidates.college.secretaryCount++;
    }
    if (candidates.college.treasurerCount < MAX_CANDIDATES) {
        strcpy(candidates.college.treasurer[candidates.college.treasurerCount].name, "Ivan Hernandez");
        strcpy(candidates.college.treasurer[candidates.college.treasurerCount].platform, "Fair Budget Allocation");
        candidates.college.treasurerCount++;
    }
    if (candidates.college.auditorCount < MAX_CANDIDATES) {
        strcpy(candidates.college.auditor[candidates.college.auditorCount].name, "Nina Ramos");
        strcpy(candidates.college.auditor[candidates.college.auditorCount].platform, "Monthly Financial Reports");
        candidates.college.auditorCount++;
    }
    if (candidates.college.publicInfoOfficerCount < MAX_CANDIDATES) {
        strcpy(candidates.college.publicInfoOfficer[candidates.college.publicInfoOfficerCount].name, "Carlos Ong");
        strcpy(candidates.college.publicInfoOfficer[candidates.college.publicInfoOfficerCount].platform, "Bulletin and Events Page");
        candidates.college.publicInfoOfficerCount++;
    }
    if (candidates.college.businessmanCount < MAX_CANDIDATES) {
        strcpy(candidates.college.businessman[candidates.college.businessmanCount].name, "Liza Tan");
        strcpy(candidates.college.businessman[candidates.college.businessmanCount].platform, "Entrepreneurship Support");
        candidates.college.businessmanCount++;
    }

    // Department Level (Example Data)
    if (candidates.department.chairpersonCount < MAX_CANDIDATES) {
        strcpy(candidates.department.chairperson[candidates.department.chairpersonCount].name, "Rico Garcia");
        strcpy(candidates.department.chairperson[candidates.department.chairpersonCount].platform, "Department Excellence");
        candidates.department.chairpersonCount++;
    }
    if (candidates.department.viceChairpersonCount < MAX_CANDIDATES) {
        strcpy(candidates.department.viceChairperson[candidates.department.viceChairpersonCount].name, "Bea De Leon");
        strcpy(candidates.department.viceChairperson[candidates.department.viceChairpersonCount].platform, "Internal Collaboration");
        candidates.department.viceChairpersonCount++;
    }
     if (candidates.department.secretaryCount < MAX_CANDIDATES) {
        strcpy(candidates.department.secretary[candidates.department.secretaryCount].name, "Samantha Uy");
        strcpy(candidates.department.secretary[candidates.department.secretaryCount].platform, "Efficient Communication");
        candidates.department.secretaryCount++;
    }
    if (candidates.department.treasurerCount < MAX_CANDIDATES) {
        strcpy(candidates.department.treasurer[candidates.department.treasurerCount].name, "Kenneth Cruz");
        strcpy(candidates.department.treasurer[candidates.department.treasurerCount].platform, "Balanced Spending");
        candidates.department.treasurerCount++;
    }
    if (candidates.department.publicInfoOfficerCount < MAX_CANDIDATES) {
        strcpy(candidates.department.publicInfoOfficer[candidates.department.publicInfoOfficerCount].name, "Patricia Chan");
        strcpy(candidates.department.publicInfoOfficer[candidates.department.publicInfoOfficerCount].platform, "Post All Department News");
        candidates.department.publicInfoOfficerCount++;
    }
    if (candidates.department.fourthYrRepCount < MAX_CANDIDATES) {
        strcpy(candidates.department.fourthYrRep[candidates.department.fourthYrRepCount].name, "Alvin Sy");
        strcpy(candidates.department.fourthYrRep[candidates.department.fourthYrRepCount].platform, "Job Fair for Seniors");
        candidates.department.fourthYrRepCount++;
    }
    if (candidates.department.thirdYrRepCount < MAX_CANDIDATES) {
        strcpy(candidates.department.thirdYrRep[candidates.department.thirdYrRepCount].name, "Cheska Yulo");
        strcpy(candidates.department.thirdYrRep[candidates.department.thirdYrRepCount].platform, "Research Symposium");
        candidates.department.thirdYrRepCount++;
    }
    if (candidates.department.secondYrRepCount < MAX_CANDIDATES) {
        strcpy(candidates.department.secondYrRep[candidates.department.secondYrRepCount].name, "Luis Mendoza");
        strcpy(candidates.department.secondYrRep[candidates.department.secondYrRepCount].platform, "Second Year Wellness Week");
        candidates.department.secondYrRepCount++;
    }
    if (candidates.department.firstYrRepCount < MAX_CANDIDATES) {
        strcpy(candidates.department.firstYrRep[candidates.department.firstYrRepCount].name, "Angela Villanueva");
        strcpy(candidates.department.firstYrRep[candidates.department.firstYrRepCount].platform, "Freshmen Onboarding Program");
        candidates.department.firstYrRepCount++;
    }
}

void addCandidate(struct Position list[], int *count) {
    if (*count >= MAX_CANDIDATES) {
        printf("Max candidates reached for this position.\n");
        printf("Press ENTER to return.\n");
        getchar();
        return;
    }
    printf("\nEnter Name: ");
    fgets(list[*count].name, 50, stdin);
    list[*count].name[strcspn(list[*count].name, "\n")] = 0;

    printf("Enter Platform: ");
    fgets(list[*count].platform, 100, stdin);
    list[*count].platform[strcspn(list[*count].platform, "\n")] = 0;

    list[*count].votes = 0;
    (*count)++;
    printf("Candidate added successfully.\n");
    printf("Press ENTER to return to Admin Menu.\n");
    getchar();
    clrscr();
}

void addCandidates() {
    int levelChoice, positionChoice;
    printf("Choose level to add candidates:\n");
    printf("1. University\n2. College\n3. Department\nEnter choice: ");
    if (scanf("%d", &levelChoice) != 1) {
        printf("Invalid input. Please enter a number.\n");
        while (getchar() != '\n' && getchar() != EOF); // Clear buffer
        return;
    }
    getchar(); 

    
    switch (levelChoice) {
        case 1:
            printf("\nChoose university position to add:\n");
            printf("1. Chairperson\n2. Vice Chairperson\n3. Secretary\n4. Treasurer\n5. Auditor\n6. Public Info Officer\n");
            printf("Enter choice: ");
            if (scanf("%d", &positionChoice) != 1) { printf("Invalid input.\n"); while(getchar()!='\n' && getchar()!=EOF); return; } getchar();
            switch (positionChoice) {
                case 1: addCandidate(candidates.university.chairperson, &candidates.university.chairpersonCount); break;
                case 2: addCandidate(candidates.university.viceChairperson, &candidates.university.viceChairpersonCount); break;
                case 3: addCandidate(candidates.university.secretary, &candidates.university.secretaryCount); break;
                case 4: addCandidate(candidates.university.treasurer, &candidates.university.treasurerCount); break;
                case 5: addCandidate(candidates.university.auditor, &candidates.university.auditorCount); break;
                case 6: addCandidate(candidates.university.publicInfoOfficer, &candidates.university.publicInfoOfficerCount); break;
                default: printf("Invalid position.\nPress ENTER to return to Admin Menu.");
			 getchar();
		break;
            }
            break;
        case 2:
            printf("\nChoose college position to add:\n");
            printf("1. Governor\n2. Vice Governor\n3. Secretary\n4. Treasurer\n5. Auditor\n6. Public Info Officer\n7. Businessman\n");
            printf("Enter choice: ");
            if (scanf("%d", &positionChoice) != 1) { printf("Invalid input.\n"); while(getchar()!='\n' && getchar()!=EOF); return; } getchar();
            switch (positionChoice) {
                case 1: addCandidate(candidates.college.governor, &candidates.college.governorCount); break;
                case 2: addCandidate(candidates.college.viceGovernor, &candidates.college.viceGovernorCount); break;
                case 3: addCandidate(candidates.college.secretary, &candidates.college.secretaryCount); break;
                case 4: addCandidate(candidates.college.treasurer, &candidates.college.treasurerCount); break;
                case 5: addCandidate(candidates.college.auditor, &candidates.college.auditorCount); break;
                case 6: addCandidate(candidates.college.publicInfoOfficer, &candidates.college.publicInfoOfficerCount); break;
                case 7: addCandidate(candidates.college.businessman, &candidates.college.businessmanCount); break;
                default: printf("Invalid position.\nPress ENTER to return to Admin Menu.");
			 getchar();
 		break;
            }
            break;
        case 3:
            printf("\nChoose department position to add:\n");
            printf("1. Chairperson\n2. Vice Chairperson\n3. Secretary\n4. Treasurer\n5. Public Info Officer\n6. 4th Yr Rep\n7. 3rd Yr Rep\n8. 2nd Yr Rep\n9. 1st Yr Rep\n");
            printf("Enter choice: ");
            if (scanf("%d", &positionChoice) != 1) { printf("Invalid input.\n"); while(getchar()!='\n' && getchar()!=EOF); return; } getchar();
            switch (positionChoice) {
                case 1: addCandidate(candidates.department.chairperson, &candidates.department.chairpersonCount); break;
                case 2: addCandidate(candidates.department.viceChairperson, &candidates.department.viceChairpersonCount); break;
                case 3: addCandidate(candidates.department.secretary, &candidates.department.secretaryCount); break;
                case 4: addCandidate(candidates.department.treasurer, &candidates.department.treasurerCount); break;
                case 5: addCandidate(candidates.department.publicInfoOfficer, &candidates.department.publicInfoOfficerCount); break;
                case 6: addCandidate(candidates.department.fourthYrRep, &candidates.department.fourthYrRepCount); break;
                case 7: addCandidate(candidates.department.thirdYrRep, &candidates.department.thirdYrRepCount); break;
                case 8: addCandidate(candidates.department.secondYrRep, &candidates.department.secondYrRepCount); break;
                case 9: addCandidate(candidates.department.firstYrRep, &candidates.department.firstYrRepCount); break;
                default: printf("Invalid position.\nPress ENTER to return to Admin Menu.");
			 getchar();
		break;
            }
            break;
        default:
            printf("\nInvalid level selected.\nPress ENTER to return to Admin Menu.\n");
	    getchar();
    }
}

void printCandidates() {
    int k; 
    
	switch(choice){
        case 1:
            printf("\n===== UNIVERSITY LEVEL CANDIDATES & TALLY =====\n");
            if (candidates.university.chairpersonCount == 0) { printf("Chairperson: No candidates.\n"); }
            else { printf("Chairperson:\n"); for (k = 0; k < candidates.university.chairpersonCount; k++) { printf("  %d. %s - %s (Votes: %d)\n", k + 1, candidates.university.chairperson[k].name, candidates.university.chairperson[k].platform, candidates.university.chairperson[k].votes); } }
            if (candidates.university.viceChairpersonCount == 0) { printf("Vice Chairperson: No candidates.\n"); }
            else { printf("Vice Chairperson:\n"); for (k = 0; k < candidates.university.viceChairpersonCount; k++) { printf("  %d. %s - %s (Votes: %d)\n", k + 1, candidates.university.viceChairperson[k].name, candidates.university.viceChairperson[k].platform, candidates.university.viceChairperson[k].votes); } }
            if (candidates.university.secretaryCount == 0) { printf("Secretary: No candidates.\n"); }
            else { printf("Secretary:\n"); for (k = 0; k < candidates.university.secretaryCount; k++) { printf("  %d. %s - %s (Votes: %d)\n", k + 1, candidates.university.secretary[k].name, candidates.university.secretary[k].platform, candidates.university.secretary[k].votes); } }
            if (candidates.university.treasurerCount == 0) { printf("Treasurer: No candidates.\n"); }
            else { printf("Treasurer:\n"); for (k = 0; k < candidates.university.treasurerCount; k++) { printf("  %d. %s - %s (Votes: %d)\n", k + 1, candidates.university.treasurer[k].name, candidates.university.treasurer[k].platform, candidates.university.treasurer[k].votes); } }
            if (candidates.university.auditorCount == 0) { printf("Auditor: No candidates.\n"); }
            else { printf("Auditor:\n"); for (k = 0; k < candidates.university.auditorCount; k++) { printf("  %d. %s - %s (Votes: %d)\n", k + 1, candidates.university.auditor[k].name, candidates.university.auditor[k].platform, candidates.university.auditor[k].votes); } }
            if (candidates.university.publicInfoOfficerCount == 0) { printf("Public Info Officer: No candidates.\n"); }
            else { printf("Public Info Officer:\n"); for (k = 0; k < candidates.university.publicInfoOfficerCount; k++) { printf("  %d. %s - %s (Votes: %d)\n", k + 1, candidates.university.publicInfoOfficer[k].name, candidates.university.publicInfoOfficer[k].platform, candidates.university.publicInfoOfficer[k].votes); } }
        break;
        case 2:
            printf("\n===== COLLEGE LEVEL CANDIDATES & TALLY =====\n");
            if (candidates.college.governorCount == 0) { printf("Governor: No candidates.\n"); }
            else { printf("Governor:\n"); for (k = 0; k < candidates.college.governorCount; k++) { printf("  %d. %s - %s (Votes: %d)\n", k + 1, candidates.college.governor[k].name, candidates.college.governor[k].platform, candidates.college.governor[k].votes); } }
            if (candidates.college.viceGovernorCount == 0) { printf("Vice Governor: No candidates.\n"); }
            else { printf("Vice Governor:\n"); for (k = 0; k < candidates.college.viceGovernorCount; k++) { printf("  %d. %s - %s (Votes: %d)\n", k + 1, candidates.college.viceGovernor[k].name, candidates.college.viceGovernor[k].platform, candidates.college.viceGovernor[k].votes); } }
            if (candidates.college.secretaryCount == 0) { printf("Secretary: No candidates.\n"); }
            else { printf("Secretary:\n"); for (k = 0; k < candidates.college.secretaryCount; k++) { printf("  %d. %s - %s (Votes: %d)\n", k + 1, candidates.college.secretary[k].name, candidates.college.secretary[k].platform, candidates.college.secretary[k].votes); } }
            if (candidates.college.treasurerCount == 0) { printf("Treasurer: No candidates.\n"); }
            else { printf("Treasurer:\n"); for (k = 0; k < candidates.college.treasurerCount; k++) { printf("  %d. %s - %s (Votes: %d)\n", k + 1, candidates.college.treasurer[k].name, candidates.college.treasurer[k].platform, candidates.college.treasurer[k].votes); } }
            if (candidates.college.auditorCount == 0) { printf("Auditor: No candidates.\n"); }
            else { printf("Auditor:\n"); for (k = 0; k < candidates.college.auditorCount; k++) { printf("  %d. %s - %s (Votes: %d)\n", k + 1, candidates.college.auditor[k].name, candidates.college.auditor[k].platform, candidates.college.auditor[k].votes); } }
            if (candidates.college.publicInfoOfficerCount == 0) { printf("Public Info Officer: No candidates.\n"); }
            else { printf("Public Info Officer:\n"); for (k = 0; k < candidates.college.publicInfoOfficerCount; k++) { printf("  %d. %s - %s (Votes: %d)\n", k + 1, candidates.college.publicInfoOfficer[k].name, candidates.college.publicInfoOfficer[k].platform, candidates.college.publicInfoOfficer[k].votes); } }
            if (candidates.college.businessmanCount == 0) { printf("Businessman: No candidates.\n"); }
            else { printf("Businessman:\n"); for (k = 0; k < candidates.college.businessmanCount; k++) { printf("  %d. %s - %s (Votes: %d)\n", k + 1, candidates.college.businessman[k].name, candidates.college.businessman[k].platform, candidates.college.businessman[k].votes); } }
        break;
        case 3:
            printf("\n===== DEPARTMENT LEVEL CANDIDATES & TALLY =====\n");
            if (candidates.department.chairpersonCount == 0) { printf("Chairperson: No candidates.\n"); }
            else { printf("Chairperson:\n"); for (k = 0; k < candidates.department.chairpersonCount; k++) { printf("  %d. %s - %s (Votes: %d)\n", k + 1, candidates.department.chairperson[k].name, candidates.department.chairperson[k].platform, candidates.department.chairperson[k].votes); } }
            if (candidates.department.viceChairpersonCount == 0) { printf("Vice Chairperson: No candidates.\n"); }
            else { printf("Vice Chairperson:\n"); for (k = 0; k < candidates.department.viceChairpersonCount; k++) { printf("  %d. %s - %s (Votes: %d)\n", k + 1, candidates.department.viceChairperson[k].name, candidates.department.viceChairperson[k].platform, candidates.department.viceChairperson[k].votes); } }
            if (candidates.department.secretaryCount == 0) { printf("Secretary: No candidates.\n"); }
            else { printf("Secretary:\n"); for (k = 0; k < candidates.department.secretaryCount; k++) { printf("  %d. %s - %s (Votes: %d)\n", k + 1, candidates.department.secretary[k].name, candidates.department.secretary[k].platform, candidates.department.secretary[k].votes); } }
            if (candidates.department.treasurerCount == 0) { printf("Treasurer: No candidates.\n"); }
            else { printf("Treasurer:\n"); for (k = 0; k < candidates.department.treasurerCount; k++) { printf("  %d. %s - %s (Votes: %d)\n", k + 1, candidates.department.treasurer[k].name, candidates.department.treasurer[k].platform, candidates.department.treasurer[k].votes); } }
            if (candidates.department.publicInfoOfficerCount == 0) { printf("Public Info Officer: No candidates.\n"); }
            else { printf("Public Info Officer:\n"); for (k = 0; k < candidates.department.publicInfoOfficerCount; k++) { printf("  %d. %s - %s (Votes: %d)\n", k + 1, candidates.department.publicInfoOfficer[k].name, candidates.department.publicInfoOfficer[k].platform, candidates.department.publicInfoOfficer[k].votes); } }
            if (candidates.department.fourthYrRepCount == 0) { printf("4th Year Representative: No candidates.\n"); }
            else { printf("4th Year Representative:\n"); for (k = 0; k < candidates.department.fourthYrRepCount; k++) { printf("  %d. %s - %s (Votes: %d)\n", k + 1, candidates.department.fourthYrRep[k].name, candidates.department.fourthYrRep[k].platform, candidates.department.fourthYrRep[k].votes); } }
            if (candidates.department.thirdYrRepCount == 0) { printf("3rd Year Representative: No candidates.\n"); }
            else { printf("3rd Year Representative:\n"); for (k = 0; k < candidates.department.thirdYrRepCount; k++) { printf("  %d. %s - %s (Votes: %d)\n", k + 1, candidates.department.thirdYrRep[k].name, candidates.department.thirdYrRep[k].platform, candidates.department.thirdYrRep[k].votes); } }
            if (candidates.department.secondYrRepCount == 0) { printf("2nd Year Representative: No candidates.\n"); }
            else { printf("2nd Year Representative:\n"); for (k = 0; k < candidates.department.secondYrRepCount; k++) { printf("  %d. %s - %s (Votes: %d)\n", k + 1, candidates.department.secondYrRep[k].name, candidates.department.secondYrRep[k].platform, candidates.department.secondYrRep[k].votes); } }
            if (candidates.department.firstYrRepCount == 0) { printf("1st Year Representative: No candidates.\n"); }
            else { printf("1st Year Representative:\n"); for (k = 0; k < candidates.department.firstYrRepCount; k++) { printf("  %d. %s - %s (Votes: %d)\n", k + 1, candidates.department.firstYrRep[k].name, candidates.department.firstYrRep[k].platform, candidates.department.firstYrRep[k].votes); } }
        break;
        default:
            printf("No election level selected to view candidates.\n");
            break;
        }
    printf("\nEnd of candidate list and tally.\n");
    printf("Press ENTER to return to the menu...");
    getchar();
    clrscr();
}

void editCandidate(struct Position list[], int *count) {
    int k; 
    if (*count == 0) {
        printf("No candidates to edit for this position.\nPress ENTER to return.\n");
        getchar();
        return;
    }

    printf("\nCurrent candidates for this position:\n");
    for (k = 0; k < *count; k++) { 
        printf("%d. %s - %s\n", k + 1, list[k].name, list[k].platform);
    }

    int index;
    printf("\nSelect candidate to edit (enter number, or 0 to cancel): ");
    if (scanf("%d", &index) != 1) {
        printf("Invalid input.\n");
        while(getchar()!='\n' && getchar()!=EOF); 
	printf("Press ENTER to return to Admin Menu.");
	getchar();

	return;
    }
    getchar();

    if (index == 0) return;
    if (index < 1 || index > *count) {
        printf("Invalid selection.\n"); return;
    }

    printf("Selected: %s\n", list[index - 1].name);
    printf("1. Remove Candidate\n2. Change Platform\nEnter choice (or 0 to cancel): ");
    int action;
    if (scanf("%d", &action) != 1) {
        printf("Invalid input.\n");
        while(getchar()!='\n' && getchar()!=EOF); 
	printf("Press ENTER to return to Admin Menu.");
	getchar();
	return;
    }
    getchar(); 

    if (action == 0) return;

    if (action == 1) { 
        int j; // Local loop variable for shifting
        for (j = index - 1; j < *count - 1; j++) {
            list[j] = list[j + 1]; 
        }
        (*count)--;
        printf("Candidate removed. Press ENTER to return to Admin Menu\n");
	getchar();
	clrscr();
    } else if (action == 2) { 
        printf("Enter new platform for %s: ", list[index - 1].name);
        fgets(list[index - 1].platform, 100, stdin);
        list[index - 1].platform[strcspn(list[index - 1].platform, "\n")] = 0; // Remove newline
        printf("Platform updated. Press ENTER to return to Admin Menu\n");
	getchar();
	clrscr();
    } else {
        printf("Invalid action. Press ENTER to return to Admin Menu\n");
	getchar();
	clrscr();
    }
}

void editCandidatesMenu() {
    int levelChoice, positionChoice;

    printf("Choose level to edit candidates:\n");
    printf("1. University\n2. College\n3. Department\nEnter choice: ");
     if (scanf("%d", &levelChoice) != 1) {
        printf("Invalid input.\n");
        while(getchar()!='\n' && getchar()!=EOF); 
	printf("Press ENTER to return to Admin Menu.");
	getchar();
	return;
    }
    getchar(); // consume newline
    clrscr();

    switch(levelChoice) {
        case 1:
            printf("Choose university position to edit:\n");
            printf("1. Chairperson\n2. Vice Chairperson\n3. Secretary\n4. Treasurer\n5. Auditor\n6. Public Info Officer\nEnter choice: ");
            if (scanf("%d", &positionChoice) != 1) {
                printf("Invalid input.\n");
                while(getchar()!='\n' && getchar()!=EOF); 
		printf("Press ENTER to return to Admin Menu.");
		getchar();
		break;
            }
            getchar(); // consume newline
            switch (positionChoice) {
                case 1: editCandidate(candidates.university.chairperson, &candidates.university.chairpersonCount); break;
                case 2: editCandidate(candidates.university.viceChairperson, &candidates.university.viceChairpersonCount); break;
                case 3: editCandidate(candidates.university.secretary, &candidates.university.secretaryCount); break;
                case 4: editCandidate(candidates.university.treasurer, &candidates.university.treasurerCount); break;
                case 5: editCandidate(candidates.university.auditor, &candidates.university.auditorCount); break;
                case 6: editCandidate(candidates.university.publicInfoOfficer, &candidates.university.publicInfoOfficerCount); break;
                default: printf("Invalid position.\n"); 
		printf("Press ENTER to return to Admin Menu.");
	getchar();
		break;
            }
            break;
        case 2: // College edit
            printf("Choose college position to edit:\n");
            printf("1. Governor\n2. Vice Governor\n3. Secretary\n4. Treasurer\n5. Auditor\n6. Public Info Officer\n7. Businessman\nEnter choice: ");
            if (scanf("%d", &positionChoice) != 1) {
                 printf("Invalid input.\n");
                 while(getchar()!='\n' && getchar()!=EOF); 
		printf("Press ENTER to return to Admin Menu.");
		getchar();
		break;
            }
            getchar();
            switch (positionChoice) {
                case 1: editCandidate(candidates.college.governor, &candidates.college.governorCount); break;
                case 2: editCandidate(candidates.college.viceGovernor, &candidates.college.viceGovernorCount); break;
                case 3: editCandidate(candidates.college.secretary, &candidates.college.secretaryCount); break;
                case 4: editCandidate(candidates.college.treasurer, &candidates.college.treasurerCount); break;
                case 5: editCandidate(candidates.college.auditor, &candidates.college.auditorCount); break;
                case 6: editCandidate(candidates.college.publicInfoOfficer, &candidates.college.publicInfoOfficerCount); break;
                case 7: editCandidate(candidates.college.businessman, &candidates.college.businessmanCount); break;
                default: printf("Invalid position.\n"); 
		printf("Press ENTER to return to Admin Menu.");
	getchar();
		break;
            }
            break;
        case 3: // Department edit
             printf("Choose department position to edit:\n");
            printf("1. Chairperson\n2. Vice Chairperson\n3. Secretary\n4. Treasurer\n5. Public Info Officer\n6. 4th Yr Rep\n7. 3rd Yr Rep\n8. 2nd Yr Rep\n9. 1st Yr Rep\nEnter choice: ");
            if (scanf("%d", &positionChoice) != 1) {
                printf("Invalid input.\n");
                while(getchar()!='\n' && getchar()!=EOF); 
		printf("Press ENTER to return to Admin Menu.");
		getchar();
		break;
            }
            getchar();
            switch (positionChoice) {
                case 1: editCandidate(candidates.department.chairperson, &candidates.department.chairpersonCount); break;
                case 2: editCandidate(candidates.department.viceChairperson, &candidates.department.viceChairpersonCount); break;
                case 3: editCandidate(candidates.department.secretary, &candidates.department.secretaryCount); break;
                case 4: editCandidate(candidates.department.treasurer, &candidates.department.treasurerCount); break;
                case 5: editCandidate(candidates.department.publicInfoOfficer, &candidates.department.publicInfoOfficerCount); break;
                case 6: editCandidate(candidates.department.fourthYrRep, &candidates.department.fourthYrRepCount); break;
                case 7: editCandidate(candidates.department.thirdYrRep, &candidates.department.thirdYrRepCount); break;
                case 8: editCandidate(candidates.department.secondYrRep, &candidates.department.secondYrRepCount); break;
                case 9: editCandidate(candidates.department.firstYrRep, &candidates.department.firstYrRepCount); break;
                default: printf("Invalid position.\n"); 
		printf("Press ENTER to return to Admin Menu.");
	getchar();
		break;
            }
            break;
        default:
            printf("Invalid level selected.\n");
	    printf("Press ENTER to return to Admin Menu.");
	getchar();
    }
}

void populateVoters() {
    int k; 


    if (numRegisteredVoters < MAX_VOTERS) {
        strcpy(voters[numRegisteredVoters].name, "Lenard Rubang");
        strcpy(voters[numRegisteredVoters].studID, "24-0632");
        voters[numRegisteredVoters].yrLevel = 1;
        if(candidates.university.chairpersonCount > 0) candidates.university.chairperson[0].votes++;
        if(candidates.university.viceChairpersonCount > 0) candidates.university.viceChairperson[0].votes++;
        if(candidates.university.secretaryCount > 0) candidates.university.secretary[0].votes+=2;
        if(candidates.university.treasurerCount > 0) candidates.university.treasurer[0].votes++;
        if(candidates.university.auditorCount > 0) candidates.university.auditor[0].votes++;
        if(candidates.university.publicInfoOfficerCount > 0) candidates.university.publicInfoOfficer[0].votes+=2;
        numRegisteredVoters++;
    }

    if (numRegisteredVoters < MAX_VOTERS) {
        strcpy(voters[numRegisteredVoters].name, "Steve Uy");
        strcpy(voters[numRegisteredVoters].studID, "24-0682");
        voters[numRegisteredVoters].yrLevel = 1;
        if(candidates.college.governorCount > 0) candidates.college.governor[0].votes+=2;
        if(candidates.college.viceGovernorCount > 0) candidates.college.viceGovernor[0].votes++;
        if(candidates.college.secretaryCount > 0) candidates.college.secretary[0].votes++;
        if(candidates.college.treasurerCount > 0) candidates.college.treasurer[0].votes++;
        if(candidates.college.auditorCount > 0) candidates.college.auditor[0].votes++;
        if(candidates.college.publicInfoOfficerCount > 0) candidates.college.publicInfoOfficer[0].votes+=2;
        if(candidates.college.businessmanCount > 0) candidates.college.businessman[0].votes++;
        numRegisteredVoters++;
    }

    if (numRegisteredVoters < MAX_VOTERS) {
        strcpy(voters[numRegisteredVoters].name, "Kyx Hubilla");
        strcpy(voters[numRegisteredVoters].studID, "24-0735");
        voters[numRegisteredVoters].yrLevel = 1;
        if(candidates.department.chairpersonCount > 0) candidates.department.chairperson[0].votes++;
        if(candidates.department.viceChairpersonCount > 0) candidates.department.viceChairperson[0].votes+=2;
        if(candidates.department.secretaryCount > 0) candidates.department.secretary[0].votes++;
        if(candidates.department.treasurerCount > 0) candidates.department.treasurer[0].votes++;
        if(candidates.department.publicInfoOfficerCount > 0) candidates.department.publicInfoOfficer[0].votes+=2;
        
        
        if(candidates.department.firstYrRepCount > 0) candidates.department.firstYrRep[0].votes+=2;
        if(candidates.department.secondYrRepCount > 0) candidates.department.secondYrRep[0].votes++;
        if(candidates.department.thirdYrRepCount > 0) candidates.department.thirdYrRep[0].votes+=2;
        if(candidates.department.fourthYrRepCount > 0) candidates.department.fourthYrRep[0].votes++;
        numRegisteredVoters++;
    }

    // Initialize the rest of the voter array to be "empty"
    for (k = numRegisteredVoters; k < MAX_VOTERS; k++) {
        strcpy(voters[k].name, "");
        strcpy(voters[k].studID, "");
        voters[k].yrLevel = 0;
    }
}


void votingSystem(int voterIdx) { 
    clrscr();
    int candidateChoice;
    int k; 

    printf("\n===== VOTING SYSTEM FOR %s =====\n", voters[voterIdx].name);
    int currentVoterYearLevel = voters[voterIdx].yrLevel;

    
    switch (choice) {
        case 1: // University Level Voting
            printf("University Positions - Voting for %s (Year %d):\n", voters[voterIdx].name, currentVoterYearLevel);
            if (candidates.university.chairpersonCount > 0) {
                printf("\nChairpersons:\n");
                for (k = 0; k < candidates.university.chairpersonCount; k++) {
                    printf("%d. %s (%s)\n", k + 1, candidates.university.chairperson[k].name, candidates.university.chairperson[k].platform);
                }
                printf("Vote for Chairperson (enter number, 0 to abstain): ");
                if(scanf("%d", &candidateChoice)!=1) {while(getchar()!='\n' && getchar()!=EOF); candidateChoice = -1;} getchar();
                if (candidateChoice >= 1 && candidateChoice <= candidates.university.chairpersonCount) {
                    candidates.university.chairperson[candidateChoice - 1].votes++;
                } else if (candidateChoice == 0) { printf("Abstained for Chairperson.\n"); }
                else { printf("Invalid choice. Vote abstained for Chairperson.\n"); }
            } else { printf("\nNo candidates for Chairperson.\n");}

            if (candidates.university.viceChairpersonCount > 0) {
                printf("\nVice Chairpersons:\n");
                for (k = 0; k < candidates.university.viceChairpersonCount; k++) {
                    printf("%d. %s (%s)\n", k + 1, candidates.university.viceChairperson[k].name, candidates.university.viceChairperson[k].platform);
                }
                printf("Vote for Vice Chairperson (enter number, 0 to abstain): ");
                if(scanf("%d", &candidateChoice)!=1) {while(getchar()!='\n' && getchar()!=EOF); candidateChoice = -1;} getchar();
                if (candidateChoice >= 1 && candidateChoice <= candidates.university.viceChairpersonCount) {
                    candidates.university.viceChairperson[candidateChoice - 1].votes++;
                } else if (candidateChoice == 0) { printf("Abstained for Vice Chairperson.\n"); }
                else { printf("Invalid choice. Vote abstained for Vice Chairperson.\n");}
            } else { printf("\nNo candidates for Vice Chairperson.\n");}

            if (candidates.university.secretaryCount > 0) {
                printf("\nSecretaries:\n");
                for (k = 0; k < candidates.university.secretaryCount; k++) {
                    printf("%d. %s (%s)\n", k + 1, candidates.university.secretary[k].name, candidates.university.secretary[k].platform);
                }
                printf("Vote for Secretary (enter number, 0 to abstain): ");
                if(scanf("%d", &candidateChoice)!=1) {while(getchar()!='\n' && getchar()!=EOF); candidateChoice = -1;} getchar();
                if (candidateChoice >= 1 && candidateChoice <= candidates.university.secretaryCount) {
                    candidates.university.secretary[candidateChoice - 1].votes++;
                } else if (candidateChoice == 0) { printf("Abstained for Secretary.\n"); }
                else { printf("Invalid choice. Vote abstained for Secretary.\n");}
            } else { printf("\nNo candidates for Secretary.\n");}

            if (candidates.university.treasurerCount > 0) {
                printf("\nTreasurers:\n");
                for (k = 0; k < candidates.university.treasurerCount; k++) {
                    printf("%d. %s (%s)\n", k + 1, candidates.university.treasurer[k].name, candidates.university.treasurer[k].platform);
                }
                printf("Vote for Treasurer (enter number, 0 to abstain): ");
                if(scanf("%d", &candidateChoice)!=1) {while(getchar()!='\n' && getchar()!=EOF); candidateChoice = -1;} getchar();
                if (candidateChoice >= 1 && candidateChoice <= candidates.university.treasurerCount) {
                    candidates.university.treasurer[candidateChoice - 1].votes++;
                } else if (candidateChoice == 0) { printf("Abstained for Treasurer.\n"); }
                else { printf("Invalid choice. Vote abstained for Treasurer.\n");}
            } else { printf("\nNo candidates for Treasurer.\n");}

            if (candidates.university.auditorCount > 0) {
                printf("\nAuditors:\n");
                for (k = 0; k < candidates.university.auditorCount; k++) {
                    printf("%d. %s (%s)\n", k + 1, candidates.university.auditor[k].name, candidates.university.auditor[k].platform);
                }
                printf("Vote for Auditor (enter number, 0 to abstain): ");
                if(scanf("%d", &candidateChoice)!=1) {while(getchar()!='\n' && getchar()!=EOF); candidateChoice = -1;} getchar();
                if (candidateChoice >= 1 && candidateChoice <= candidates.university.auditorCount) {
                    candidates.university.auditor[candidateChoice - 1].votes++;
                } else if (candidateChoice == 0) { printf("Abstained for Auditor.\n"); }
                else { printf("Invalid choice. Vote abstained for Auditor.\n");}
            } else { printf("\nNo candidates for Auditor.\n");}

            if (candidates.university.publicInfoOfficerCount > 0) {
                printf("\nPublic Information Officers:\n");
                for (k = 0; k < candidates.university.publicInfoOfficerCount; k++) {
                    printf("%d. %s (%s)\n", k + 1, candidates.university.publicInfoOfficer[k].name, candidates.university.publicInfoOfficer[k].platform);
                }
                printf("Vote for Public Information Officer (enter number, 0 to abstain): ");
                if(scanf("%d", &candidateChoice)!=1) {while(getchar()!='\n' && getchar()!=EOF); candidateChoice = -1;} getchar();
                if (candidateChoice >= 1 && candidateChoice <= candidates.university.publicInfoOfficerCount) {
                    candidates.university.publicInfoOfficer[candidateChoice - 1].votes++;
                } else if (candidateChoice == 0) { printf("Abstained for PIO.\n"); }
                else { printf("Invalid choice. Vote abstained for PIO.\n");}
            } else { printf("\nNo candidates for Public Information Officer.\n");}
            break;

        case 2: // College Level Voting
            printf("College Positions - Voting for %s (Year %d):\n", voters[voterIdx].name, currentVoterYearLevel);
            if (candidates.college.governorCount > 0) {
                printf("\nGovernors:\n");
                for (k = 0; k < candidates.college.governorCount; k++)
                    printf("%d. %s (%s)\n", k+1, candidates.college.governor[k].name, candidates.college.governor[k].platform);
                printf("Vote for Governor (enter number, 0 to abstain): ");
                if(scanf("%d", &candidateChoice)!=1) {while(getchar()!='\n' && getchar()!=EOF); candidateChoice = -1;} getchar();
                if (candidateChoice >= 1 && candidateChoice <= candidates.college.governorCount)
                    candidates.college.governor[candidateChoice-1].votes++;
                else if (candidateChoice == 0) { printf("Abstained for Governor.\n"); }
                else { printf("Invalid candidate. Vote abstained.\n");}
            } else { printf("\nNo candidates for Governor.\n"); }

            if (candidates.college.viceGovernorCount > 0) {
                printf("\nVice Governors:\n");
                for (k = 0; k < candidates.college.viceGovernorCount; k++)
                    printf("%d. %s (%s)\n", k+1, candidates.college.viceGovernor[k].name, candidates.college.viceGovernor[k].platform);
                printf("Vote for Vice Governor (enter number, 0 to abstain): ");
                if(scanf("%d", &candidateChoice)!=1) {while(getchar()!='\n' && getchar()!=EOF); candidateChoice = -1;} getchar();
                if (candidateChoice >= 1 && candidateChoice <= candidates.college.viceGovernorCount)
                    candidates.college.viceGovernor[candidateChoice-1].votes++;
                else if (candidateChoice == 0) { printf("Abstained for Vice Governor.\n"); }
                else { printf("Invalid candidate. Vote abstained.\n");}
            } else { printf("\nNo candidates for Vice Governor.\n"); }

            if (candidates.college.secretaryCount > 0) {
                printf("\nSecretaries:\n");
                for (k = 0; k < candidates.college.secretaryCount; k++)
                    printf("%d. %s (%s)\n", k+1, candidates.college.secretary[k].name, candidates.college.secretary[k].platform);
                printf("Vote for Secretary (enter number, 0 to abstain): ");
                if(scanf("%d", &candidateChoice)!=1) {while(getchar()!='\n' && getchar()!=EOF); candidateChoice = -1;} getchar();
                if (candidateChoice >= 1 && candidateChoice <= candidates.college.secretaryCount)
                    candidates.college.secretary[candidateChoice-1].votes++;
                else if (candidateChoice == 0) { printf("Abstained for Secretary.\n"); }
                else { printf("Invalid candidate. Vote abstained.\n");}
            } else { printf("\nNo candidates for Secretary.\n"); }

            if (candidates.college.treasurerCount > 0) {
                printf("\nTreasurers:\n");
                for (k = 0; k < candidates.college.treasurerCount; k++)
                    printf("%d. %s (%s)\n", k+1, candidates.college.treasurer[k].name, candidates.college.treasurer[k].platform);
                printf("Vote for Treasurer (enter number, 0 to abstain): ");
                if(scanf("%d", &candidateChoice)!=1) {while(getchar()!='\n' && getchar()!=EOF); candidateChoice = -1;} getchar();
                if (candidateChoice >= 1 && candidateChoice <= candidates.college.treasurerCount)
                    candidates.college.treasurer[candidateChoice-1].votes++;
                else if (candidateChoice == 0) { printf("Abstained for Treasurer.\n"); }
                else { printf("Invalid candidate. Vote abstained.\n");}
            } else { printf("\nNo candidates for Treasurer.\n"); }

            if (candidates.college.auditorCount > 0) {
                printf("\nAuditors:\n");
                for (k = 0; k < candidates.college.auditorCount; k++)
                    printf("%d. %s (%s)\n", k+1, candidates.college.auditor[k].name, candidates.college.auditor[k].platform);
                printf("Vote for Auditor (enter number, 0 to abstain): ");
                if(scanf("%d", &candidateChoice)!=1) {while(getchar()!='\n' && getchar()!=EOF); candidateChoice = -1;} getchar();
                if (candidateChoice >= 1 && candidateChoice <= candidates.college.auditorCount)
                    candidates.college.auditor[candidateChoice-1].votes++;
                else if (candidateChoice == 0) { printf("Abstained for Auditor.\n"); }
                else { printf("Invalid candidate. Vote abstained.\n");}
            } else { printf("\nNo candidates for Auditor.\n"); }

            if (candidates.college.publicInfoOfficerCount > 0) {
                printf("\nPublic Information Officers:\n");
                for (k = 0; k < candidates.college.publicInfoOfficerCount; k++)
                    printf("%d. %s (%s)\n", k+1, candidates.college.publicInfoOfficer[k].name, candidates.college.publicInfoOfficer[k].platform);
                printf("Vote for Public Information Officer (enter number, 0 to abstain): ");
                if(scanf("%d", &candidateChoice)!=1) {while(getchar()!='\n' && getchar()!=EOF); candidateChoice = -1;} getchar();
                if (candidateChoice >= 1 && candidateChoice <= candidates.college.publicInfoOfficerCount)
                    candidates.college.publicInfoOfficer[candidateChoice-1].votes++;
                else if (candidateChoice == 0) { printf("Abstained for PIO.\n"); }
                else { printf("Invalid candidate. Vote abstained.\n");}
            } else { printf("\nNo candidates for Public Information Officer.\n"); }

            if (candidates.college.businessmanCount > 0) {
                printf("\nBusiness Managers (Businessman):\n");
                for (k = 0; k < candidates.college.businessmanCount; k++)
                    printf("%d. %s (%s)\n", k+1, candidates.college.businessman[k].name, candidates.college.businessman[k].platform);
                printf("Vote for Business Manager (enter number, 0 to abstain): ");
                if(scanf("%d", &candidateChoice)!=1) {while(getchar()!='\n' && getchar()!=EOF); candidateChoice = -1;} getchar();
                if (candidateChoice >= 1 && candidateChoice <= candidates.college.businessmanCount)
                    candidates.college.businessman[candidateChoice-1].votes++;
                else if (candidateChoice == 0) { printf("Abstained for Business Manager.\n"); }
                else { printf("Invalid candidate. Vote abstained.\n");}
            } else { printf("\nNo candidates for Business Manager.\n"); }
            break;

        case 3: // Department Level Voting
            printf("Department Positions - Voting for %s (Year %d):\n", voters[voterIdx].name, currentVoterYearLevel);
             if (candidates.department.chairpersonCount > 0) {
                printf("\nChairpersons:\n");
                for (k = 0; k < candidates.department.chairpersonCount; k++)
                    printf("%d. %s (%s)\n", k+1, candidates.department.chairperson[k].name, candidates.department.chairperson[k].platform);
                printf("Vote for Chairperson (enter number, 0 to abstain): ");
                if(scanf("%d", &candidateChoice)!=1) {while(getchar()!='\n' && getchar()!=EOF); candidateChoice = -1;} getchar();
                if (candidateChoice >= 1 && candidateChoice <= candidates.department.chairpersonCount)
                    candidates.department.chairperson[candidateChoice-1].votes++;
                else if (candidateChoice == 0) { printf("Abstained for Chairperson.\n"); }
                else { printf("Invalid candidate. Vote abstained.\n");}
            } else { printf("\nNo candidates for Chairperson.\n"); }

            if (candidates.department.viceChairpersonCount > 0) {
                printf("\nVice Chairpersons:\n");
                for (k = 0; k < candidates.department.viceChairpersonCount; k++)
                    printf("%d. %s (%s)\n", k+1, candidates.department.viceChairperson[k].name, candidates.department.viceChairperson[k].platform);
                printf("Vote for Vice Chairperson (enter number, 0 to abstain): ");
                if(scanf("%d", &candidateChoice)!=1) {while(getchar()!='\n' && getchar()!=EOF); candidateChoice = -1;} getchar();
                if (candidateChoice >= 1 && candidateChoice <= candidates.department.viceChairpersonCount)
                    candidates.department.viceChairperson[candidateChoice-1].votes++;
                else if (candidateChoice == 0) { printf("Abstained for Vice Chairperson.\n"); }
                else { printf("Invalid candidate. Vote abstained.\n");}
            } else { printf("\nNo candidates for Vice Chairperson.\n"); }

            if (candidates.department.secretaryCount > 0) {
                printf("\nSecretaries:\n");
                for (k = 0; k < candidates.department.secretaryCount; k++)
                    printf("%d. %s (%s)\n", k+1, candidates.department.secretary[k].name, candidates.department.secretary[k].platform);
                printf("Vote for Secretary (enter number, 0 to abstain): ");
                if(scanf("%d", &candidateChoice)!=1) {while(getchar()!='\n' && getchar()!=EOF); candidateChoice = -1;} getchar();
                if (candidateChoice >= 1 && candidateChoice <= candidates.department.secretaryCount)
                    candidates.department.secretary[candidateChoice-1].votes++;
                else if (candidateChoice == 0) { printf("Abstained for Secretary.\n"); }
                else { printf("Invalid candidate. Vote abstained.\n");}
            } else { printf("\nNo candidates for Secretary.\n"); }

            if (candidates.department.treasurerCount > 0) {
                printf("\nTreasurers:\n");
                for (k = 0; k < candidates.department.treasurerCount; k++)
                    printf("%d. %s (%s)\n", k+1, candidates.department.treasurer[k].name, candidates.department.treasurer[k].platform);
                printf("Vote for Treasurer (enter number, 0 to abstain): ");
                if(scanf("%d", &candidateChoice)!=1) {while(getchar()!='\n' && getchar()!=EOF); candidateChoice = -1;} getchar();
                if (candidateChoice >= 1 && candidateChoice <= candidates.department.treasurerCount)
                    candidates.department.treasurer[candidateChoice-1].votes++;
                else if (candidateChoice == 0) { printf("Abstained for Treasurer.\n"); }
                else { printf("Invalid candidate. Vote abstained.\n");}
            } else { printf("\nNo candidates for Treasurer.\n"); }

            if (candidates.department.publicInfoOfficerCount > 0) {
                printf("\nPublic Information Officers:\n");
                for (k = 0; k < candidates.department.publicInfoOfficerCount; k++)
                    printf("%d. %s (%s)\n", k+1, candidates.department.publicInfoOfficer[k].name, candidates.department.publicInfoOfficer[k].platform);
                printf("Vote for Public Information Officer (enter number, 0 to abstain): ");
                if(scanf("%d", &candidateChoice)!=1) {while(getchar()!='\n' && getchar()!=EOF); candidateChoice = -1;} getchar();
                if (candidateChoice >= 1 && candidateChoice <= candidates.department.publicInfoOfficerCount)
                    candidates.department.publicInfoOfficer[candidateChoice-1].votes++;
                else if (candidateChoice == 0) { printf("Abstained for PIO.\n"); }
                else { printf("Invalid candidate. Vote abstained.\n");}
            } else { printf("\nNo candidates for Public Information Officer.\n"); }

            // Year Level Representatives - Only show if voter's year level matches
            if (currentVoterYearLevel == 1 && candidates.department.firstYrRepCount > 0) {
                printf("\n1st Year Representatives:\n");
                for (k = 0; k < candidates.department.firstYrRepCount; k++)
                    printf("%d. %s (%s)\n", k+1, candidates.department.firstYrRep[k].name, candidates.department.firstYrRep[k].platform);
                printf("Vote for 1st Year Representative (enter number, 0 to abstain): ");
                if(scanf("%d", &candidateChoice)!=1) {while(getchar()!='\n' && getchar()!=EOF); candidateChoice = -1;} getchar();
                if (candidateChoice >= 1 && candidateChoice <= candidates.department.firstYrRepCount)
                    candidates.department.firstYrRep[candidateChoice-1].votes++;
                else if (candidateChoice == 0) { printf("Abstained for 1st Year Rep.\n"); }
                else { printf("Invalid candidate. Vote abstained.\n");}
            } else if (currentVoterYearLevel == 1) { printf("\nNo candidates for 1st Year Representative or you are not eligible.\n");}

            if (currentVoterYearLevel == 2 && candidates.department.secondYrRepCount > 0) {
                printf("\n2nd Year Representatives:\n");
                for (k = 0; k < candidates.department.secondYrRepCount; k++)
                    printf("%d. %s (%s)\n", k+1, candidates.department.secondYrRep[k].name, candidates.department.secondYrRep[k].platform);
                printf("Vote for 2nd Year Representative (enter number, 0 to abstain): ");
                if(scanf("%d", &candidateChoice)!=1) {while(getchar()!='\n' && getchar()!=EOF); candidateChoice = -1;} getchar();
                if (candidateChoice >= 1 && candidateChoice <= candidates.department.secondYrRepCount)
                    candidates.department.secondYrRep[candidateChoice-1].votes++;
                else if (candidateChoice == 0) { printf("Abstained for 2nd Year Rep.\n"); }
                else { printf("Invalid candidate. Vote abstained.\n");}
            } else if (currentVoterYearLevel == 2) { printf("\nNo candidates for 2nd Year Representative or you are not eligible.\n");}

            if (currentVoterYearLevel == 3 && candidates.department.thirdYrRepCount > 0) {
                printf("\n3rd Year Representatives:\n");
                for (k = 0; k < candidates.department.thirdYrRepCount; k++)
                    printf("%d. %s (%s)\n", k+1, candidates.department.thirdYrRep[k].name, candidates.department.thirdYrRep[k].platform);
                printf("Vote for 3rd Year Representative (enter number, 0 to abstain): ");
                if(scanf("%d", &candidateChoice)!=1) {while(getchar()!='\n' && getchar()!=EOF); candidateChoice = -1;} getchar();
                if (candidateChoice >= 1 && candidateChoice <= candidates.department.thirdYrRepCount)
                    candidates.department.thirdYrRep[candidateChoice-1].votes++;
                else if (candidateChoice == 0) { printf("Abstained for 3rd Year Rep.\n"); }
                else { printf("Invalid candidate. Vote abstained.\n");}
            } else if (currentVoterYearLevel == 3) { printf("\nNo candidates for 3rd Year Representative or you are not eligible.\n");}

            if (currentVoterYearLevel == 4 && candidates.department.fourthYrRepCount > 0) {
                printf("\n4th Year Representatives:\n");
                for (k = 0; k < candidates.department.fourthYrRepCount; k++)
                    printf("%d. %s (%s)\n", k+1, candidates.department.fourthYrRep[k].name, candidates.department.fourthYrRep[k].platform);
                printf("Vote for 4th Year Representative (enter number, 0 to abstain): ");
                if(scanf("%d", &candidateChoice)!=1) {while(getchar()!='\n' && getchar()!=EOF); candidateChoice = -1;} getchar();
                if (candidateChoice >= 1 && candidateChoice <= candidates.department.fourthYrRepCount)
                    candidates.department.fourthYrRep[candidateChoice-1].votes++;
                else if (candidateChoice == 0) { printf("Abstained for 4th Year Rep.\n"); }
                else { printf("Invalid candidate. Vote abstained.\n");}
            } else if (currentVoterYearLevel == 4) { printf("\nNo candidates for 4th Year Representative or you are not eligible.\n");}
            break;
        default:
            printf("Invalid voting level selected internally. This should not happen.\n");
	    printf("Press ENTER to return to Admin Menu.");
	getchar();
    }
    printf("\nThank you for voting in this level!\n");
}

void voterMenu() {
    int currentVoterSlot; // This will be the slot for the new voter we are registering
    char tempStudID[10];   // Temporary buffer for student ID input
    int j;                 // LOCAL loop variable for checking duplicates
    char retryChoice;      // To ask user if they want to retry on duplicate ID

    currentVoterSlot = numRegisteredVoters; 

    if (currentVoterSlot >= MAX_VOTERS) {
        printf("Maximum number of voters (%d) reached. Cannot register new voter.\n", MAX_VOTERS);
        printf("Press ENTER to return to main menu.\n");
        getchar(); 
        return;
    }

    clrscr(); 
    printf("\n===== VOTER REGISTRATION (Voter #%d) =====\n", currentVoterSlot + 1);

    // Get Name
    printf("Enter your Name: ");
    fgets(voters[currentVoterSlot].name, sizeof(voters[currentVoterSlot].name), stdin);
    voters[currentVoterSlot].name[strcspn(voters[currentVoterSlot].name, "\n")] = 0;

    // Get Student ID and check for duplicates
    int idIsUnique = 0;
    while (!idIsUnique) {
        printf("Enter your Student ID: ");
        fgets(tempStudID, sizeof(tempStudID), stdin);
        tempStudID[strcspn(tempStudID, "\n")] = 0;

        if (strlen(tempStudID) == 0) {
            printf("Student ID cannot be empty. Please try again.\n");
            continue; 
        }

        int foundDuplicate = 0;
        // Check against all previously registered voters (from 0 to numRegisteredVoters-1)
        for (j = 0; j < numRegisteredVoters; j++) { 
            if (strcmp(voters[j].studID, tempStudID) == 0) {
                foundDuplicate = 1;
                printf("\nStudent ID %s has already voted!\n", tempStudID);
                printf("Do you want to try entering a different Student ID? (y/n): ");
                scanf(" %c", &retryChoice); 
                getchar(); 

                if (retryChoice != 'y' && retryChoice != 'Y') {
                    printf("Registration cancelled. Returning to main menu.\n");
                    // Clear any partially entered data for this slot
                    strcpy(voters[currentVoterSlot].name, "");
                    // voters[currentVoterSlot].studID is not yet set
                    voters[currentVoterSlot].yrLevel = 0;
                    return; 
                }
                break; 
            }
        }

        if (!foundDuplicate) {
            idIsUnique = 1; // ID is unique, exit the while loop
            strcpy(voters[currentVoterSlot].studID, tempStudID); 
        }
        // If foundDuplicate was true and user chose to retry, the while loop continues
    }

   
    printf("Enter your Year Level (1-4): ");
    if (scanf("%d", &voters[currentVoterSlot].yrLevel) != 1) {
        printf("Invalid year level input. Registration failed.\n");
        voters[currentVoterSlot].yrLevel = 0; // Mark as invalid or default
        while (getchar() != '\n' && getchar() != EOF); // Clear buffer
        // Clean up partially registered voter
        strcpy(voters[currentVoterSlot].name, "");
        strcpy(voters[currentVoterSlot].studID, "");
        return;
    }
    getchar(); 

    if (voters[currentVoterSlot].yrLevel < 1 || voters[currentVoterSlot].yrLevel > 4) {
        printf("Invalid year level (must be 1-4). Registration failed.\n");
        // Clean up partially registered voter
        strcpy(voters[currentVoterSlot].name, "");
        strcpy(voters[currentVoterSlot].studID, "");
        voters[currentVoterSlot].yrLevel = 0;
        return;
    }

    
    printf("\nWelcome, %s (Student ID: %s, Year: %d)!\n",
           voters[currentVoterSlot].name,
           voters[currentVoterSlot].studID,
           voters[currentVoterSlot].yrLevel);
    printf("You will be voting for the selected level now.\n");
    printf("Press ENTER to continue to voting...\n");
    getchar();


    votingSystem(currentVoterSlot); 

    
    numRegisteredVoters++;

    printf("\nVote recorded for %s!\n", voters[currentVoterSlot].name);
    
}

void announceWinnerForPosition(struct Position list[], int count, const char* positionName, const char* levelName, FILE *fp) {
    int k; // Local loop variable
    if (count == 0) {
        printf("%s %s: No candidates.\n", levelName, positionName);
        fprintf(fp, "%s %s: No candidates.\n\n", levelName, positionName);
        return;
    }

    int maxVotes = -1;
    for (k = 0; k < count; k++) { 
        if (list[k].votes > maxVotes) {
            maxVotes = list[k].votes;
        }
    }
     if (maxVotes == -1 && count > 0) maxVotes = 0;

    int totalVotesForPosition = 0;
    for(k=0; k<count; k++) totalVotesForPosition += list[k].votes;

    if (totalVotesForPosition == 0 && count > 0) {
         printf("%s %s: No votes cast. No winner.\n", levelName, positionName);
         fprintf(fp, "%s %s: No votes cast. No winner.\n\n", levelName, positionName);
         return;
    }

    printf("Winner(s) for %s %s (with %d votes):\n", levelName, positionName, maxVotes);
    fprintf(fp, "\nWinner(s) for %s %s (with %d votes):\n", levelName, positionName, maxVotes);

    int winnersFound = 0;
    for (k = 0; k < count; k++) { 
        if (list[k].votes == maxVotes && maxVotes > 0) {
            printf("- %s (%s)\n", list[k].name, list[k].platform);
            fprintf(fp, "- %s (%s)\n", list[k].name, list[k].platform);
            winnersFound++;
        }
    }

    if (winnersFound == 0 && maxVotes > 0) {
        printf("%s %s: Error in determining winner, or all top candidates had 0 votes.\n", levelName, positionName);
        fprintf(fp, "%s %s: Error in determining winner, or all top candidates had 0 votes.\n", levelName, positionName);
    } else if (winnersFound > 1) {
        printf("Result: Tie between %d candidates.\n", winnersFound);
        fprintf(fp, "Result: Tie between %d candidates.\n", winnersFound);
    } else if (winnersFound == 1) {
         printf("Result: Clear Winner.\n");
         fprintf(fp, "Result: Clear Winner.\n");
    } else if (winnersFound == 0 && maxVotes == 0) {
        printf("%s %s: All candidates have 0 votes. No winner.\n", levelName, positionName);
        fprintf(fp, "%s %s: All candidates have 0 votes. No winner.\n", levelName, positionName);
    }
    fprintf(fp, "\n");
}


void closeVoting() {
    FILE *resultsFile = fopen("C:FILES/elec.txt", "a"); 
    if (resultsFile == NULL) {
        printf("Error: Could not open/create elec.txt for writing.\n");
        perror("Reason"); 
        return;
    }
    int k; // Local loop variable

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    char timeBuffer[100];
    strftime(timeBuffer, sizeof(timeBuffer) - 1, "%Y-%m-%d %H:%M:%S", t);

    printf("\n===== CLOSING VOTING & ANNOUNCING RESULTS (%s) =====\n", timeBuffer);
    fprintf(resultsFile, "\n\n===== ELECTION RESULTS (%s) =====\n", timeBuffer);

    // 'choice' is the global main menu choice
    switch(choice){
    case 1:
        printf("\n--- UNIVERSITY LEVEL RESULTS ---\n");
        fprintf(resultsFile, "\n--- UNIVERSITY LEVEL RESULTS ---\n");
        fprintf(resultsFile, "\nUniversity Chairperson Candidates:\n");
        for (k = 0; k < candidates.university.chairpersonCount; k++) { fprintf(resultsFile, "  %s - \"%s\" (Votes: %d)\n", candidates.university.chairperson[k].name, candidates.university.chairperson[k].platform, candidates.university.chairperson[k].votes); }
        announceWinnerForPosition(candidates.university.chairperson, candidates.university.chairpersonCount, "Chairperson", "University", resultsFile);
        fprintf(resultsFile, "\nUniversity Vice Chairperson Candidates:\n");
        for (k = 0; k < candidates.university.viceChairpersonCount; k++) { fprintf(resultsFile, "  %s - \"%s\" (Votes: %d)\n", candidates.university.viceChairperson[k].name, candidates.university.viceChairperson[k].platform, candidates.university.viceChairperson[k].votes); }
        announceWinnerForPosition(candidates.university.viceChairperson, candidates.university.viceChairpersonCount, "Vice Chairperson", "University", resultsFile);
        fprintf(resultsFile, "\nUniversity Secretary Candidates:\n");
        for (k = 0; k < candidates.university.secretaryCount; k++) { fprintf(resultsFile, "  %s - \"%s\" (Votes: %d)\n", candidates.university.secretary[k].name, candidates.university.secretary[k].platform, candidates.university.secretary[k].votes); }
        announceWinnerForPosition(candidates.university.secretary, candidates.university.secretaryCount, "Secretary", "University", resultsFile);
        fprintf(resultsFile, "\nUniversity Treasurer Candidates:\n");
        for (k = 0; k < candidates.university.treasurerCount; k++) { fprintf(resultsFile, "  %s - \"%s\" (Votes: %d)\n", candidates.university.treasurer[k].name, candidates.university.treasurer[k].platform, candidates.university.treasurer[k].votes); }
        announceWinnerForPosition(candidates.university.treasurer, candidates.university.treasurerCount, "Treasurer", "University", resultsFile);
        fprintf(resultsFile, "\nUniversity Auditor Candidates:\n");
        for (k = 0; k < candidates.university.auditorCount; k++) { fprintf(resultsFile, "  %s - \"%s\" (Votes: %d)\n", candidates.university.auditor[k].name, candidates.university.auditor[k].platform, candidates.university.auditor[k].votes); }
        announceWinnerForPosition(candidates.university.auditor, candidates.university.auditorCount, "Auditor", "University", resultsFile);
        fprintf(resultsFile, "\nUniversity Public Info Officer Candidates:\n");
        for (k = 0; k < candidates.university.publicInfoOfficerCount; k++) { fprintf(resultsFile, "  %s - \"%s\" (Votes: %d)\n", candidates.university.publicInfoOfficer[k].name, candidates.university.publicInfoOfficer[k].platform, candidates.university.publicInfoOfficer[k].votes); }
        announceWinnerForPosition(candidates.university.publicInfoOfficer, candidates.university.publicInfoOfficerCount, "Public Info Officer", "University", resultsFile);
    break;
    case 2:
        printf("\n--- COLLEGE LEVEL RESULTS ---\n");
        fprintf(resultsFile, "\n--- COLLEGE LEVEL RESULTS ---\n");
        fprintf(resultsFile, "\nCollege Governor Candidates:\n");
        for (k = 0; k < candidates.college.governorCount; k++) { fprintf(resultsFile, "  %s - \"%s\" (Votes: %d)\n", candidates.college.governor[k].name, candidates.college.governor[k].platform, candidates.college.governor[k].votes); }
        announceWinnerForPosition(candidates.college.governor, candidates.college.governorCount, "Governor", "College", resultsFile);
        fprintf(resultsFile, "\nCollege Vice Governor Candidates:\n");
        for (k = 0; k < candidates.college.viceGovernorCount; k++) { fprintf(resultsFile, "  %s - \"%s\" (Votes: %d)\n", candidates.college.viceGovernor[k].name, candidates.college.viceGovernor[k].platform, candidates.college.viceGovernor[k].votes); }
        announceWinnerForPosition(candidates.college.viceGovernor, candidates.college.viceGovernorCount, "Vice Governor", "College", resultsFile);
        fprintf(resultsFile, "\nCollege Secretary Candidates:\n");
        for (k = 0; k < candidates.college.secretaryCount; k++) { fprintf(resultsFile, "  %s - \"%s\" (Votes: %d)\n", candidates.college.secretary[k].name, candidates.college.secretary[k].platform, candidates.college.secretary[k].votes); }
        announceWinnerForPosition(candidates.college.secretary, candidates.college.secretaryCount, "Secretary", "College", resultsFile);
        fprintf(resultsFile, "\nCollege Treasurer Candidates:\n");
        for (k = 0; k < candidates.college.treasurerCount; k++) { fprintf(resultsFile, "  %s - \"%s\" (Votes: %d)\n", candidates.college.treasurer[k].name, candidates.college.treasurer[k].platform, candidates.college.treasurer[k].votes); }
        announceWinnerForPosition(candidates.college.treasurer, candidates.college.treasurerCount, "Treasurer", "College", resultsFile);
        fprintf(resultsFile, "\nCollege Auditor Candidates:\n");
        for (k = 0; k < candidates.college.auditorCount; k++) { fprintf(resultsFile, "  %s - \"%s\" (Votes: %d)\n", candidates.college.auditor[k].name, candidates.college.auditor[k].platform, candidates.college.auditor[k].votes); }
        announceWinnerForPosition(candidates.college.auditor, candidates.college.auditorCount, "Auditor", "College", resultsFile);
        fprintf(resultsFile, "\nCollege Public Info Officer Candidates:\n");
        for (k = 0; k < candidates.college.publicInfoOfficerCount; k++) { fprintf(resultsFile, "  %s - \"%s\" (Votes: %d)\n", candidates.college.publicInfoOfficer[k].name, candidates.college.publicInfoOfficer[k].platform, candidates.college.publicInfoOfficer[k].votes); }
        announceWinnerForPosition(candidates.college.publicInfoOfficer, candidates.college.publicInfoOfficerCount, "Public Info Officer", "College", resultsFile);
        fprintf(resultsFile, "\nCollege Businessman Candidates:\n");
        for (k = 0; k < candidates.college.businessmanCount; k++) { fprintf(resultsFile, "  %s - \"%s\" (Votes: %d)\n", candidates.college.businessman[k].name, candidates.college.businessman[k].platform, candidates.college.businessman[k].votes); }
        announceWinnerForPosition(candidates.college.businessman, candidates.college.businessmanCount, "Businessman", "College", resultsFile);
    break;
    case 3:
        printf("\n--- DEPARTMENT LEVEL RESULTS ---\n");
        fprintf(resultsFile, "\n--- DEPARTMENT LEVEL RESULTS ---\n");
        fprintf(resultsFile, "\nDepartment Chairperson Candidates:\n");
        for (k = 0; k < candidates.department.chairpersonCount; k++) { fprintf(resultsFile, "  %s - \"%s\" (Votes: %d)\n", candidates.department.chairperson[k].name, candidates.department.chairperson[k].platform, candidates.department.chairperson[k].votes); }
        announceWinnerForPosition(candidates.department.chairperson, candidates.department.chairpersonCount, "Chairperson", "Department", resultsFile);
        fprintf(resultsFile, "\nDepartment Vice Chairperson Candidates:\n");
        for (k = 0; k < candidates.department.viceChairpersonCount; k++) { fprintf(resultsFile, "  %s - \"%s\" (Votes: %d)\n", candidates.department.viceChairperson[k].name, candidates.department.viceChairperson[k].platform, candidates.department.viceChairperson[k].votes); }
        announceWinnerForPosition(candidates.department.viceChairperson, candidates.department.viceChairpersonCount, "Vice Chairperson", "Department", resultsFile);
        fprintf(resultsFile, "\nDepartment Secretary Candidates:\n");
        for (k = 0; k < candidates.department.secretaryCount; k++) { fprintf(resultsFile, "  %s - \"%s\" (Votes: %d)\n", candidates.department.secretary[k].name, candidates.department.secretary[k].platform, candidates.department.secretary[k].votes); }
        announceWinnerForPosition(candidates.department.secretary, candidates.department.secretaryCount, "Secretary", "Department", resultsFile);
        fprintf(resultsFile, "\nDepartment Treasurer Candidates:\n");
        for (k = 0; k < candidates.department.treasurerCount; k++) { fprintf(resultsFile, "  %s - \"%s\" (Votes: %d)\n", candidates.department.treasurer[k].name, candidates.department.treasurer[k].platform, candidates.department.treasurer[k].votes); }
        announceWinnerForPosition(candidates.department.treasurer, candidates.department.treasurerCount, "Treasurer", "Department", resultsFile);
        fprintf(resultsFile, "\nDepartment Public Info Officer Candidates:\n");
        for (k = 0; k < candidates.department.publicInfoOfficerCount; k++) { fprintf(resultsFile, "  %s - \"%s\" (Votes: %d)\n", candidates.department.publicInfoOfficer[k].name, candidates.department.publicInfoOfficer[k].platform, candidates.department.publicInfoOfficer[k].votes); }
        announceWinnerForPosition(candidates.department.publicInfoOfficer, candidates.department.publicInfoOfficerCount, "Public Info Officer", "Department", resultsFile);
        fprintf(resultsFile, "\nDepartment 4th Year Rep Candidates:\n");
        for (k = 0; k < candidates.department.fourthYrRepCount; k++) { fprintf(resultsFile, "  %s - \"%s\" (Votes: %d)\n", candidates.department.fourthYrRep[k].name, candidates.department.fourthYrRep[k].platform, candidates.department.fourthYrRep[k].votes); }
        announceWinnerForPosition(candidates.department.fourthYrRep, candidates.department.fourthYrRepCount, "4th Year Representative", "Department", resultsFile);
        fprintf(resultsFile, "\nDepartment 3rd Year Rep Candidates:\n");
        for (k = 0; k < candidates.department.thirdYrRepCount; k++) { fprintf(resultsFile, "  %s - \"%s\" (Votes: %d)\n", candidates.department.thirdYrRep[k].name, candidates.department.thirdYrRep[k].platform, candidates.department.thirdYrRep[k].votes); }
        announceWinnerForPosition(candidates.department.thirdYrRep, candidates.department.thirdYrRepCount, "3rd Year Representative", "Department", resultsFile);
        fprintf(resultsFile, "\nDepartment 2nd Year Rep Candidates:\n");
        for (k = 0; k < candidates.department.secondYrRepCount; k++) { fprintf(resultsFile, "  %s - \"%s\" (Votes: %d)\n", candidates.department.secondYrRep[k].name, candidates.department.secondYrRep[k].platform, candidates.department.secondYrRep[k].votes); }
        announceWinnerForPosition(candidates.department.secondYrRep, candidates.department.secondYrRepCount, "2nd Year Representative", "Department", resultsFile);
        fprintf(resultsFile, "\nDepartment 1st Year Rep Candidates:\n");
        for (k = 0; k < candidates.department.firstYrRepCount; k++) { fprintf(resultsFile, "  %s - \"%s\" (Votes: %d)\n", candidates.department.firstYrRep[k].name, candidates.department.firstYrRep[k].platform, candidates.department.firstYrRep[k].votes); }
        announceWinnerForPosition(candidates.department.firstYrRep, candidates.department.firstYrRepCount, "1st Year Representative", "Department", resultsFile);
    break;
    default:
        printf("No election level selected to close voting.\n");
        fprintf(resultsFile, "No election level was selected when trying to close voting.\n");
        break;
    }

    fprintf(resultsFile, "\n===== END OF ELECTION RESULTS (%s) =====\n", timeBuffer);
    fclose(resultsFile);

    printf("\nElection results announced and saved to elec.txt.\n");
    printf("Press ENTER to return to the Admin Menu...");
    getchar();
    clrscr();
}


void adminMenu() {
    int opt;
    do {
        clrscr();
        printf("\n==== ADMIN MENU ====\n");
        printf("Selected Election Level: ");
        if (choice == 1) printf("University\n");
        else if (choice == 2) printf("College\n");
        else if (choice == 3) printf("Department\n");
        else printf("None Selected (Return to Main Menu to select)\n");

        printf("1. Add Candidates (for selected level)\n");
        printf("2. View Candidates & Tally (for selected level)\n");
        printf("3. Edit/Remove Candidates (for selected level)\n");
        printf("4. Close Voting & Announce Winners (for selected level)\n");
        printf("5. Exit Admin Menu (Return to Main Menu)\n");
        printf("Choice: ");
        if (scanf("%d", &opt) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while(getchar()!='\n' && getchar()!=EOF);
            opt = 0;
            printf("Press ENTER to try again..."); getchar();
            continue;
        }
        getchar(); 

        if (choice < 1 || choice > 3) { 
            if (opt >= 1 && opt <= 4) {
                printf("No election level selected. Please return to the main menu to select a level first.\n");
                printf("Press ENTER to continue..."); getchar();
                continue; 
            }
        }


        switch (opt) {
            case 1: clrscr(); addCandidates(); break;
            case 2: clrscr(); printCandidates(); break;
            case 3: clrscr(); editCandidatesMenu(); break;
            case 4: clrscr(); closeVoting(); break;
            case 5:
                clrscr();
                printf("Returning to Main Menu...\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
                printf("Press ENTER to continue..."); getchar();
                break;
        }
    } while (opt != 5);
}

void adminLogin() {
    int adminpw;
    int scanf_result;
    char pass[50];

    adminlog:
    printf("Enter admin password: ");
    fgets(pass, sizeof(pass), stdin);
    pass[strcspn(pass, "\n")] = 0;

    if (strcmp(pass, ADMIN_PASSWORD) == 0) {
        printf("Admin login successful.\n");
        printf("Press ENTER to continue to Admin Menu...");
        getchar();
        adminMenu();
    } else {
	
        printf("Incorrect password. Access denied.\n");
        printf("\nInput 1 to retry.\nInput Any Number to return to Main Menu.\n\nEnter Choice: ");
	scanf_result = scanf("%d", &adminpw);
	getchar();
	if(scanf_result == 0){
	    int c;
            while ((c = getchar()) != '\n' && c != EOF) {
                 }
		 printf("\nInvalid input. Please enter a whole number.\n");
		 printf("Press ENTER to retry.");
		 getchar();
            
	    clrscr();
	    goto adminlog;
	    
	}
	if(adminpw == 1){
		clrscr();
		goto adminlog;
	}
			
    }
}

void role() {
    int subChoice;
    clrscr();
    printf("\n--- Choose Your Role for ");
    if (choice == 1) printf("University Level ---");
    else if (choice == 2) printf("College Level ---");
    else if (choice == 3) printf("Department Level ---");
    else { printf("UNKNOWN Level ---\nSomething went wrong.\n"); return;}
    printf("\n1. Admin\n");
    printf("2. Voter\n");
    printf("Choose role: ");
    if (scanf("%d", &subChoice) != 1) {
        printf("Invalid input. Please enter a number.\n");
        while(getchar()!='\n' && getchar()!=EOF);
        return;
    }
    getchar(); 

    if (subChoice == 1) {
        clrscr();
	    adminLogin();
    } else if (subChoice == 2) {
        clrscr();
	    voterMenu();
    } else {
        printf("Invalid role selected.\n");
    }
}

int main() {
    clrscr();
    populateCandidates(); // Populates candidate structures and counts
    populateVoters();     // Populates initial voter data AND sets numRegisteredVoters

    while (1) {
        clrscr();
        printf("\n===== MAIN ELECTION MENU =====\n");
        printf("Choose the election level to participate in or manage:\n");
        printf("1. University Level\n");
        printf("2. College Level\n");
        printf("3. Department Level\n");
        printf("4. Exit Program\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
             printf("Invalid input. Please enter a number (1-4).\n");
             while(getchar()!='\n' && getchar()!=EOF); // Clear buffer
             choice = 0; 
             printf("Press ENTER to try again...");
             getchar(); 
             continue;
        }
        getchar(); 

        if (choice == 4) {
            printf("Exiting Voting System. Goodbye!\n");
            break;
        }

        if (choice >= 1 && choice <= 3) {
            role(); 
        } else {
            printf("Invalid choice. Please select a number between 1 and 4.\n");
        }

        
        printf("\nPress ENTER to return to Main Menu...\n");
	    getchar();
    }
    
    // getch();
    return 0;
}

