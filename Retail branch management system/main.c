#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MaxBranches 20
#define months 12
/*
=========================================
ahmed khaled mohie
241010293
=========================================
*/


void Options() { //avaliable options he can do
    printf("\nRetail branch Analysis Application!\n");
    printf("1. Enter/Update sales data\n");
    printf("2. Calculate total sales\n");
    printf("3. Calculate branch share percentages\n");
    printf("4. Determine month of peak sales\n");
    printf("5. Sort branches by sales for a specific month\n");
    printf("6. Sort months by sales for a specific branch\n");
    printf("7. Exit\n");
}

void inputStuff(float DATA[][months], int *branchesnumber) {//input data for each branch (start of program)
    while (1) {
        printf("How many branches do you operate? \n");
        if (scanf("%d", branchesnumber) == 1 && *branchesnumber > 0 && *branchesnumber <= MaxBranches) {
            break;
        }
        printf("Invalid input. Try again.\n");
        while (getchar() != '\n');
    }

    printf("Please enter the monthly data for each branch (12 months per branch): \n");
    for (int i = 0; i < *branchesnumber; i++) {
        printf("Branch %d:\n", i + 1);
        for (int j = 0; j < months; j++) {
            while (1) {
                printf("  Month %d: ", j + 1);
                if (scanf("%f", &DATA[i][j]) == 1) break;
                printf("    Input Invalid. Please re-enter the number.\n");
                while (getchar() != '\n');
            }
        }
    }
}

void alterstuff(float DATA[][months], int *branchesnumber) {//alter data for specific OR all branches OR add new branches
    printf("\nIf you want to re-adjust all data enter 1.\n");
    printf("If you want to adjust a specific branch, enter 2.\n");
    printf("If you want to add more branches, enter 3.\n");

    int hmm;
    scanf("%d", &hmm);

    if (hmm == 1) {
        for (int i = 0; i < *branchesnumber; i++) {
            printf("Re-adjusting Branch %d:\n", i + 1);
            for (int j = 0; j < months; j++) {
                while (1) {
                    printf("  Month %d: ", j + 1);
                    if (scanf("%f", &DATA[i][j]) == 1) break;
                    printf("    Input Invalid. Please re-enter the number.\n");
                    while (getchar() != '\n');
                }
            }
        }
    } else if (hmm == 2) {
        int branchIndex;
        while (1) {
            printf("Enter the branch number you want to adjust (1 to %d): ", *branchesnumber);
            if (scanf("%d", &branchIndex) == 1 && branchIndex >= 1 && branchIndex <= *branchesnumber) break;
            printf("Invalid branch number.\n");
            while (getchar() != '\n');
        }
        branchIndex--;
        printf("altering Branch %d", branchIndex+1);
        for (int j = 0; j < months; j++) {
            while (1) {
                printf("  Month %d: ", j + 1);
                if (scanf("%f", &DATA[branchIndex][j]) == 1) break;
                printf("    Input Invalid. Please re-enter the number.\n");
                while (getchar() != '\n');
            }
        }
    } else if (hmm == 3) {
        int newBranches;
        while (1) {
            printf("How many more branches do you want to add? ");
            if (scanf("%d", &newBranches) == 1 && newBranches > 0 && *branchesnumber + newBranches <= MaxBranches) break;
            printf("Invalid number. You can add up to %d more.\n", MaxBranches - *branchesnumber);
            while (getchar() != '\n');
        }

        for (int i = *branchesnumber; i < *branchesnumber + newBranches; i++) { 
            printf("New Branch %d:\n", i + 1);
            for (int j = 0; j < months; j++) {
                while (1) {
                    printf("  Month %d: ", j + 1);
                    if (scanf("%f", &DATA[i][j]) == 1) break;
                    printf("    Input Invalid. Please re-enter the number.\n");
                    while (getchar() != '\n');
                }
            }
        }
        *branchesnumber += newBranches;
    }
}

float calculatestuff(float sales[][months], int branches) {//calculate the total amount of money made
    float total = 0;
    for (int i = 0; i < branches; i++) {
        for (int j = 0; j < months; j++) {
            total += sales[i][j];
        }
    }
    return total;
}

void calculatepercentages(float sales[][months], int branches, float total, float percentages[]) {//calculate the % that each branch made
    if (total == 0) {
        for (int i = 0; i < branches; i++) {
            percentages[i] = 0;
        }
        return;
    }
    for (int i = 0; i < branches; i++) {
        float branch = 0;
        for (int j = 0; j < months; j++) {
            branch += sales[i][j];
        }
        percentages[i] = (branch / total) * 100;
    }
}

void Bestmonth(float sales[][months], int branches, int *pmonth, float *psales) {//see which month made the most profit
    float mtotal[months] = {0};
    for (int i = 0; i < months; i++) {
        for (int j = 0; j < branches; j++) {
            mtotal[i] += sales[j][i];
        }
    }
    *pmonth = 0;
    *psales = mtotal[0];
    for (int i = 1; i < months; i++) {
        if (mtotal[i] > *psales) {
            *pmonth = i;
            *psales = mtotal[i];
        }
    }
}

void SortbranchesBMS(float sales[][months], int branches, int month, int sortedB[]) {//we will sort the branches by monthly sales (in a single branch)
    float Smonth[MaxBranches];
    for (int i = 0; i < branches; i++) {
        sortedB[i] = i;
        Smonth[i] = sales[i][month];
    }
    bubbley(Smonth, sortedB, branches);
}

void sortbranchesBBS(float sales[][months], int branch, int sortedm[]) {//we will sort the branches by branch sales (in a single month)
    float Smonth[months];
    for (int i = 0; i < months; i++) {
        sortedm[i] = i;
        Smonth[i] = sales[branch][i];
    }
    bubbley(Smonth, sortedm, months);
}

void bubbley(float Money[], int Number[], int size) {//normal bubble sort
    for (int i = 0; i < size-1; i++) {
        for (int j = 0; j < size-i-1; j++) {
            if(Money[Number[j]] < Money[Number[j+1]]) {
                Number[j]; =Number[j]^Number[j+1];
                Number[j+1]=Number[j]^Number[j+1];
                Number[j] = Number[j]^Number[j+1];
            }
        }
    }
}

int main() {
    float Sales[MaxBranches][months] = {0};
    int Branches = 0;
    int choice;
    bool Continue = 1;

    inputStuff(Sales, &Branches);

    while (Continue) {
        Options();
        printf("Enter a number from 1-7: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: {
                printf("Altering data: \n");
                alterstuff(Sales, &Branches);
                break;
            }
            case 2: {
                printf("total sales is : %.2f", calculatestuff(Sales, Branches));
                break;
            }
            case 3: {
                float total = calculatestuff(Sales, Branches);
                float percentages[MaxBranches];
                calculatepercentages(Sales, Branches, total, percentages);
                printf("Branch percentages are: \n");
                for (int i = 0; i < Branches; i++) {
                    printf("branch %d: %.2f%%\n", i+1, percentages[i]);
                }
                break;
            }
            case 4: {
                int pmonth;
                float psales;
                Bestmonth(Sales, Branches, &pmonth, &psales);
                const char *monthsa[] = {"January", "February", "March", "April", "May", "June",
                                        "July", "August", "September", "October", "November", "December"};
                printf("with peak sales happening in %s having a total amount of %.2f\n", monthsa[pmonth], psales);
                break;
            }
            case 5: {
                int month;
                printf("please enter a month (1-12): ");
                scanf("%d", &month);
                if (month < 1 || month > 12) {
                    printf("Invalid Month input! Please try again");
                    break;
                }
                int Sbranches[MaxBranches];
                SortbranchesBMS(Sales, Branches, month-1, Sbranches);
                printf("branches sorted by sales for month %d: \n", month);
                for (int i = 0; i < Branches; i++) {
                    printf("%d.branch %d - %.2f\n", i+1, Sbranches[i]+1, Sales[Sbranches[i]][month-1]);
                }
                break;
            }
            case 6: {
                int branch;
                printf("enter branch number from 1 to %d: ", Branches);
                scanf("%d", &branch);
                if (branch < 1 || branch > Branches) {
                    printf("invalid branch number! please try again\n");
                    break;
                }
                int smonth[months];
                sortbranchesBBS(Sales, branch-1, smonth);
                printf("Sorted sales By months for branch %d: \n", branch);
                const char *monthnames[] = {"January", "February", "March", "April", "May", "June",
                                          "July", "August", "September", "October", "November", "December"};
                for (int i = 0; i < months; i++) {
                    printf("%d. %s - %.2f\n", i+1, monthnames[smonth[i]], Sales[branch-1][smonth[i]]);
                }
                break;
            }
            case 7: {
                Continue = 0;
                printf("Exiting program Thank you for using!");
                break;
            }
            default: {
                printf("Invalid choice! Try again.\n");
                break;
            }
        }

        if (Continue) {
            char imlosingmymind;
            printf("\nDo you want to continue? (y/n): ");
            scanf(" %c", &imlosingmymind);
            Continue = (imlosingmymind == 'y' || imlosingmymind == 'Y');
        }
    }

    return 0;
}
