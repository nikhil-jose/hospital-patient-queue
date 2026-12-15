#include <stdio.h>
#include <string.h>

#define MAX 100

struct Patient {
    int id;
    char name[50];
    int age;
    int urgency;   // 1 = low, 2 = medium, 3 = high
    int arrival;   // arrival order
};

struct Patient patients[MAX];
int count = 0;
int arrivalCounter = 0;

void addPatient() {
    if (count == MAX) {
        printf("Queue is full.\n");
        return;
    }
    struct Patient p;
    printf("Enter patient id: ");
    scanf("%d", &p.id);
    printf("Enter name: ");
    scanf(" %[^\n]", p.name);
    printf("Enter age: ");
    scanf("%d", &p.age);
    printf("Enter urgency (1-low, 2-medium, 3-high): ");
    scanf("%d", &p.urgency);

    arrivalCounter++;
    p.arrival = arrivalCounter;
    patients[count] = p;
    count++;
    printf("Patient added.\n");
}

// finds the patient who should be treated next
int findNext() {
    int best = 0;
    for (int i = 1; i < count; i++) {
        if (patients[i].urgency > patients[best].urgency) {
            best = i;
        } else if (patients[i].urgency == patients[best].urgency &&
                   patients[i].arrival < patients[best].arrival) {
            best = i;
        }
    }
    return best;
}

void treatNext() {
    if (count == 0) {
        printf("No patients waiting.\n");
        return;
    }
    int i = findNext();
    printf("Treating: %s (id %d, urgency %d)\n", patients[i].name, patients[i].id, patients[i].urgency);

    // shift the remaining patients left
    for (int j = i; j < count - 1; j++) {
        patients[j] = patients[j + 1];
    }
    count--;
}

void showPatients() {
    if (count == 0) {
        printf("No patients waiting.\n");
        return;
    }
    printf("\nID\tName\t\tAge\tUrgency\tArrival\n");
    for (int i = 0; i < count; i++) {
        printf("%d\t%-10s\t%d\t%d\t%d\n", patients[i].id, patients[i].name,
               patients[i].age, patients[i].urgency, patients[i].arrival);
    }
}

void saveToFile() {
    FILE *f = fopen("patients.txt", "w");
    if (f == NULL) {
        printf("Could not open file.\n");
        return;
    }
    fprintf(f, "%d %d\n", count, arrivalCounter);
    for (int i = 0; i < count; i++) {
        fprintf(f, "%d|%s|%d|%d|%d\n", patients[i].id, patients[i].name,
                patients[i].age, patients[i].urgency, patients[i].arrival);
    }
    fclose(f);
    printf("Saved to patients.txt\n");
}

void loadFromFile() {
    FILE *f = fopen("patients.txt", "r");
    if (f == NULL) {
        return;   // no file yet, start empty
    }
    fscanf(f, "%d %d\n", &count, &arrivalCounter);
    for (int i = 0; i < count; i++) {
        fscanf(f, "%d|%49[^|]|%d|%d|%d\n", &patients[i].id, patients[i].name,
               &patients[i].age, &patients[i].urgency, &patients[i].arrival);
    }
    fclose(f);
}

int main() {
    int choice;
    loadFromFile();

    do {
        printf("\n--- Hospital Patient Queue ---\n");
        printf("1. Add patient\n");
        printf("2. Treat next patient\n");
        printf("3. Show waiting patients\n");
        printf("4. Save and exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addPatient(); break;
            case 2: treatNext(); break;
            case 3: showPatients(); break;
            case 4: saveToFile(); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 4);

    return 0;
}
