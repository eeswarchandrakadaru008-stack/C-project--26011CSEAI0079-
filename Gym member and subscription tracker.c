#include <stdio.h>

struct Date {
    int day;
    int month;
    int year;
};

struct Member {
    int id;
    char name[50];
    char plan[20];
    struct Date start;
    struct Date expiry;
};

void addMember(struct Member *m, int *count) {
        struct Member *curr = &m[*count];

    printf("\nEnter Member ID: ");
    scanf("%d", &curr->id);

    printf("Enter Name (one word): ");
    scanf("%s", curr->name);

    printf("Enter Plan (Monthly/Yearly): ");
    scanf("%s", curr->plan);

    printf("Enter Start Date (DD MM YYYY): ");
    scanf("%d %d %d", &curr->start.day, &curr->start.month, &curr->start.year);

    printf("Enter Expiry Date (DD MM YYYY): ");
    scanf("%d %d %d", &curr->expiry.day, &curr->expiry.month, &curr->expiry.year);

    (*count)++;
    printf("Member added!\n");
}

void renewSubscription(struct Member *m, int count) {
    int searchId, found = 0;
    printf("\nEnter Member ID to renew: ");
    scanf("%d", &searchId);

    for (int i = 0; i < count; i++) {
        if ((m + i)->id == searchId) {
            printf("Enter New Expiry Date (DD MM YYYY): ");
            scanf("%d %d %d", &(m + i)->expiry.day, &(m + i)->expiry.month, &(m + i)->expiry.year);
            printf("Subscription renewed for %s!\n", (m + i)->name);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Member ID not found.\n");
    }
}

int dateToNumber(struct Date d) {
    return (d.year * 10000) + (d.month * 100) + d.day;
}

void listMembers(struct Member *m, int count, struct Date today) {
    int todayNum = dateToNumber(today);

    printf("\n--- ACTIVE MEMBERS ---\n");
    for (int i = 0; i < count; i++) {
        if (dateToNumber((m + i)->expiry) >= todayNum) {
            printf("ID: %d | Name: %s | Plan: %s | Expires: %02d/%02d/%d\n",
                   (m + i)->id, (m + i)->name, (m + i)->plan,
                   (m + i)->expiry.day, (m + i)->expiry.month, (m + i)->expiry.year);
        }
    }

    printf("\n--- EXPIRED MEMBERS ---\n");
    for (int i = 0; i < count; i++) {
        if (dateToNumber((m + i)->expiry) < todayNum) {
            printf("ID: %d | Name: %s | Plan: %s | Expired on: %02d/%02d/%d\n",
                   (m + i)->id, (m + i)->name, (m + i)->plan,
                   (m + i)->expiry.day, (m + i)->expiry.month, (m + i)->expiry.year);
        }
    }
}

void saveToFile(struct Member *m, int count) {
    FILE *fp = fopen("gym_members.txt", "w");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d %s %s %02d/%02d/%d %02d/%02d/%d\n",
                (m + i)->id, (m + i)->name, (m + i)->plan,
                (m + i)->start.day, (m + i)->start.month, (m + i)->start.year,
                (m + i)->expiry.day, (m + i)->expiry.month, (m + i)->expiry.year);
    }

    fclose(fp);
    printf("All records saved to gym_members.txt!\n");
}

int main() {
    struct Member members[100];
    int count = 0, choice;
    struct Date today;

    printf("Enter Today's Date (DD MM YYYY): ");
    scanf("%d %d %d", &today.day, &today.month, &today.year);

    while (1) {
        printf("\n1. Add Member\n2. Renew Subscription\n3. List Active & Expired\n4. Save to File\n5. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) addMember(members, &count);
        else if (choice == 2) renewSubscription(members, count);
        else if (choice == 3) listMembers(members, count, today);
        else if (choice == 4) saveToFile(members, count);
        else if (choice == 5) break;
        else printf("Invalid choice!\n");
    }

    return 0;
}