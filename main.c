#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DOCTORS 10
#define MAX_SLOTS 6
#define MAX_QUEUE 100

/* Status: 0 = Waiting/Booked, 1 = Served, 2 = Cancelled, 3 = Missed */
struct Doctor {
    int id;
    char name[50];
    char specialization[50];
    int avgConsultTime;       /* Average consultation time in minutes */
    char slots[MAX_SLOTS][15];
    int booked[MAX_SLOTS];    /* 0 = free, >0 = patient ID */
    int totalAppointments;
    int missedAppointments;
};

struct Patient {
    int id;
    char name[50];
    char symptoms[100];
    int doctorId;
    int slotIndex;            /* 0..5 for appointment, -1 for walk-in */
    int isEmergency;          /* 1 = Emergency, 0 = Normal */
    int isWalkIn;             /* 1 = Walk-in, 0 = Appointment */
    int status;
    int waitTime;
};

/* Helper to add a patient into the dynamically allocated patient array */
struct Patient *addPatient(struct Patient **list, int *count, int *capacity, int *nextId,
                           char *name, char *symptoms, int doctorId, int slotIndex,
                           int isEmergency, int isWalkIn, int waitTime) {
    if (*count == *capacity) {
        *capacity = (*capacity) * 2;
        struct Patient *temp = realloc(*list, (*capacity) * sizeof(struct Patient));
        if (temp == NULL) {
            printf("Memory allocation failed!\n");
            return NULL;
        }
        *list = temp;
    }

    struct Patient *p = &((*list)[*count]);
    p->id = (*nextId)++;
    strcpy(p->name, name);
    strcpy(p->symptoms, symptoms);
    p->doctorId = doctorId;
    p->slotIndex = slotIndex;
    p->isEmergency = isEmergency;
    p->isWalkIn = isWalkIn;
    p->status = 0;
    p->waitTime = waitTime;

    (*count)++;
    return p;
}

/* Find doctor index by ID */
int findDoctor(struct Doctor *docs, int docCount, int docId) {
    for (int i = 0; i < docCount; i++) {
        if ((docs + i)->id == docId) {
            return i;
        }
    }
    return -1;
}

/* Find patient index by ID */
int findPatient(struct Patient *list, int count, int patientId) {
    for (int i = 0; i < count; i++) {
        if ((list + i)->id == patientId) {
            return i;
        }
    }
    return -1;
}

/* Initialize 3 doctors with daily time slots */
void initDoctors(struct Doctor *docs, int *docCount) {
    char defaultSlots[MAX_SLOTS][15] = {
        "09:00 AM", "09:30 AM", "10:00 AM",
        "10:30 AM", "11:00 AM", "11:30 AM"
    };
    char names[3][50] = {"Dr. R. Sharma", "Dr. A. Verma", "Dr. N. Gupta"};
    char specs[3][50] = {"General Physician", "Cardiology", "Pediatrics"};
    int durations[3] = {10, 15, 12};

    *docCount = 3;
    for (int i = 0; i < 3; i++) {
        docs[i].id = i + 1;
        strcpy(docs[i].name, names[i]);
        strcpy(docs[i].specialization, specs[i]);
        docs[i].avgConsultTime = durations[i];
        docs[i].totalAppointments = 0;
        docs[i].missedAppointments = 0;
        for (int j = 0; j < MAX_SLOTS; j++) {
            strcpy(docs[i].slots[j], defaultSlots[j]);
            docs[i].booked[j] = 0;
        }
    }
}

/* Display all doctors and their available time slots */
void showDoctors(struct Doctor *docs, int docCount) {
    printf("\n--- Doctors & Available Slots ---\n");
    for (int i = 0; i < docCount; i++) {
        printf("\nID: %d | %s (%s) | Avg Consult: %d mins\n",
               docs[i].id, docs[i].name, docs[i].specialization, docs[i].avgConsultTime);
        printf("Slots: ");
        for (int j = 0; j < MAX_SLOTS; j++) {
            if (docs[i].booked[j] == 0) {
                printf("[%d: %s - Open] ", j + 1, docs[i].slots[j]);
            } else {
                printf("[%d: %s - Booked] ", j + 1, docs[i].slots[j]);
            }
        }
        printf("\n");
    }
}

/* Book a scheduled time-slot appointment */
void bookAppointment(struct Doctor *docs, int docCount, struct Patient **list,
                     int *pCount, int *pCap, int *nextId) {
    int docId, slotChoice, emergency;
    char name[50], symptoms[100];

    showDoctors(docs, docCount);
    printf("\nEnter Doctor ID: ");
    scanf("%d", &docId);

    int dIdx = findDoctor(docs, docCount, docId);
    if (dIdx == -1) {
        printf("Doctor not found.\n");
        return;
    }

    printf("Choose Slot (1 to %d): ", MAX_SLOTS);
    scanf("%d", &slotChoice);
    slotChoice--;

    if (slotChoice < 0 || slotChoice >= MAX_SLOTS || docs[dIdx].booked[slotChoice] != 0) {
        printf("Invalid or already booked slot!\n");
        return;
    }

    printf("Enter Patient Name: ");
    scanf(" %49[^\n]", name);
    printf("Enter Symptoms: ");
    scanf(" %99[^\n]", symptoms);
    printf("Is this an Emergency? (1 = Yes, 0 = No): ");
    scanf("%d", &emergency);

    /* Calculate estimated wait time from earlier booked slots */
    int earlierBooked = 0;
    for (int i = 0; i < slotChoice; i++) {
        if (docs[dIdx].booked[i] != 0) {
            earlierBooked++;
        }
    }
    int wait = (emergency == 1) ? 0 : (earlierBooked * docs[dIdx].avgConsultTime);

    struct Patient *p = addPatient(list, pCount, pCap, nextId, name, symptoms,
                                   docs[dIdx].id, slotChoice, emergency, 0, wait);
    if (p == NULL) return;

    docs[dIdx].booked[slotChoice] = p->id;
    docs[dIdx].totalAppointments++;

    printf("\nAppointment Booked! Patient ID: %d | Slot: %s | Est. Wait: %d mins\n",
           p->id, docs[dIdx].slots[slotChoice], wait);
}

/* Cancel an existing appointment */
void cancelAppointment(struct Doctor *docs, int docCount, struct Patient *list, int pCount) {
    int pid;
    printf("Enter Patient ID to cancel: ");
    scanf("%d", &pid);

    int pIdx = findPatient(list, pCount, pid);
    if (pIdx == -1 || list[pIdx].isWalkIn == 1 || list[pIdx].status != 0) {
        printf("Active scheduled appointment not found for ID %d.\n", pid);
        return;
    }

    int dIdx = findDoctor(docs, docCount, list[pIdx].doctorId);
    if (dIdx != -1) {
        docs[dIdx].booked[list[pIdx].slotIndex] = 0;
        docs[dIdx].totalAppointments--;
    }
    list[pIdx].status = 2;
    printf("Appointment cancelled for %s (ID %d).\n", list[pIdx].name, pid);
}

/* Add a walk-in patient to array-based priority queue using pointers */
void addWalkIn(struct Doctor *docs, int docCount, struct Patient **list,
               int *pCount, int *pCap, int *nextId, int *queue, int *qCount) {
    if (*qCount >= MAX_QUEUE) {
        printf("Walk-in queue is full!\n");
        return;
    }

    int docId, emergency;
    char name[50], symptoms[100];

    showDoctors(docs, docCount);
    printf("\nAssign Doctor ID for walk-in: ");
    scanf("%d", &docId);

    int dIdx = findDoctor(docs, docCount, docId);
    if (dIdx == -1) {
        printf("Doctor not found.\n");
        return;
    }

    printf("Enter Patient Name: ");
    scanf(" %49[^\n]", name);
    printf("Enter Symptoms: ");
    scanf(" %99[^\n]", symptoms);
    printf("Emergency Flag? (1 = Emergency, 0 = Normal): ");
    scanf("%d", &emergency);

    /* Find position in queue: emergency goes before normal patients */
    int pos = *qCount;
    if (emergency == 1) {
        pos = 0;
        while (pos < *qCount) {
            int idx = findPatient(*list, *pCount, *(queue + pos));
            if (idx != -1 && (*list)[idx].isEmergency == 1) {
                pos++;
            } else {
                break;
            }
        }
    }

    int wait = pos * docs[dIdx].avgConsultTime;
    struct Patient *p = addPatient(list, pCount, pCap, nextId, name, symptoms,
                                   docs[dIdx].id, -1, emergency, 1, wait);
    if (p == NULL) return;

    /* Shift queue elements right using pointers */
    for (int i = *qCount; i > pos; i--) {
        *(queue + i) = *(queue + i - 1);
        int shiftedIdx = findPatient(*list, *pCount, *(queue + i));
        if (shiftedIdx != -1) {
            int sd = findDoctor(docs, docCount, (*list)[shiftedIdx].doctorId);
            if (sd != -1) {
                (*list)[shiftedIdx].waitTime += docs[sd].avgConsultTime;
            }
        }
    }
    *(queue + pos) = p->id;
    (*qCount)++;

    printf("\nWalk-in added! Patient ID: %d | Queue Position: %d | Est. Wait: %d mins\n",
           p->id, pos + 1, wait);
}

/* Serve next patient (priority walk-in queue first, then scheduled appointments) */
void serveNextPatient(struct Doctor *docs, int docCount, struct Patient *list,
                      int pCount, int *queue, int *qCount) {
    if (*qCount > 0) {
        int pid = *queue;
        for (int i = 0; i < *qCount - 1; i++) {
            *(queue + i) = *(queue + i + 1);
        }
        (*qCount)--;

        int pIdx = findPatient(list, pCount, pid);
        if (pIdx != -1) {
            list[pIdx].status = 1;
            int dIdx = findDoctor(docs, docCount, list[pIdx].doctorId);
            if (dIdx != -1) {
                docs[dIdx].totalAppointments++;
            }
            printf("\nServing Walk-In Patient: %s (ID %d) [%s] -> %s\n",
                   list[pIdx].name, pid,
                   list[pIdx].isEmergency ? "EMERGENCY" : "Normal",
                   (dIdx != -1) ? docs[dIdx].name : "Doctor");
            return;
        }
    }

    for (int i = 0; i < pCount; i++) {
        if (list[i].isWalkIn == 0 && list[i].status == 0) {
            list[i].status = 1;
            int dIdx = findDoctor(docs, docCount, list[i].doctorId);
            if (dIdx != -1) {
                docs[dIdx].booked[list[i].slotIndex] = 0;
            }
            printf("\nServing Scheduled Patient: %s (ID %d) -> %s\n",
                   list[i].name, list[i].id,
                   (dIdx != -1) ? docs[dIdx].name : "Doctor");
            return;
        }
    }

    printf("\nNo patients waiting right now.\n");
}

/* Mark a scheduled appointment as missed */
void markMissed(struct Doctor *docs, int docCount, struct Patient *list, int pCount) {
    int pid;
    printf("Enter Patient ID who missed appointment: ");
    scanf("%d", &pid);

    int pIdx = findPatient(list, pCount, pid);
    if (pIdx == -1 || list[pIdx].isWalkIn == 1 || list[pIdx].status != 0) {
        printf("Pending scheduled appointment not found for ID %d.\n", pid);
        return;
    }

    int dIdx = findDoctor(docs, docCount, list[pIdx].doctorId);
    if (dIdx != -1) {
        docs[dIdx].booked[list[pIdx].slotIndex] = 0;
        docs[dIdx].missedAppointments++;
    }
    list[pIdx].status = 3;
    printf("Marked %s (ID %d) as MISSED.\n", list[pIdx].name, pid);
}

/* Display walk-in queue */
void showQueue(struct Patient *list, int pCount, int *queue, int qCount) {
    printf("\n--- Current Walk-In Priority Queue ---\n");
    if (qCount == 0) {
        printf("Queue is empty.\n");
        return;
    }
    for (int i = 0; i < qCount; i++) {
        int idx = findPatient(list, pCount, *(queue + i));
        if (idx != -1) {
            printf("%d. ID: %d | %-15s | %-9s | Wait: %d mins | Symptoms: %s\n",
                   i + 1, list[idx].id, list[idx].name,
                   list[idx].isEmergency ? "EMERGENCY" : "Normal",
                   list[idx].waitTime, list[idx].symptoms);
        }
    }
}

/* Generate daily clinic reports */
void showReports(struct Doctor *docs, int docCount, struct Patient *list,
                 int pCount, int qCount) {
    printf("\n================ CLINIC REPORTS ================\n");
    printf("1. Daily Appointments Per Doctor:\n");
    int totalMissed = 0;
    for (int i = 0; i < docCount; i++) {
        printf("   %s (%s) -> Appointments: %d | Missed: %d\n",
               docs[i].name, docs[i].specialization,
               docs[i].totalAppointments, docs[i].missedAppointments);
        totalMissed += docs[i].missedAppointments;
    }

    int waitSum = 0, waitCount = 0;
    for (int i = 0; i < pCount; i++) {
        if (list[i].status == 0 || list[i].status == 1) {
            waitSum += list[i].waitTime;
            waitCount++;
        }
    }
    float avgWait = (waitCount > 0) ? ((float)waitSum / waitCount) : 0.0f;

    printf("\n2. Average Waiting Time: %.2f minutes\n", avgWait);
    printf("   Total Patients Registered: %d | Active Walk-In Queue: %d\n",
           pCount, qCount);

    printf("\n3. Missed Appointments (%d total):\n", totalMissed);
    if (totalMissed == 0) {
        printf("   None.\n");
    } else {
        for (int i = 0; i < pCount; i++) {
            if (list[i].status == 3) {
                printf("   - ID: %d | %s (Symptoms: %s)\n",
                       list[i].id, list[i].name, list[i].symptoms);
            }
        }
    }
    printf("================================================\n");
}

int main(void) {
    struct Doctor doctors[MAX_DOCTORS];
    int docCount = 0;

    int patientCapacity = 5;
    int patientCount = 0;
    int nextPatientId = 101;
    struct Patient *patients = malloc(patientCapacity * sizeof(struct Patient));
    if (patients == NULL) {
        printf("Initial memory allocation failed!\n");
        return 1;
    }

    int walkInQueue[MAX_QUEUE];
    int queueCount = 0;

    initDoctors(doctors, &docCount);

    int choice;
    do {
        printf("\n=== CLINIC APPOINTMENT & QUEUE SYSTEM ===\n");
        printf("1. View Doctors & Time Slots\n");
        printf("2. Book Appointment\n");
        printf("3. Cancel Appointment\n");
        printf("4. Add Walk-In Patient (Normal / Emergency)\n");
        printf("5. View Walk-In Queue\n");
        printf("6. Serve Next Patient\n");
        printf("7. Mark Appointment as Missed\n");
        printf("8. Generate Reports\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                showDoctors(doctors, docCount);
                break;
            case 2:
                bookAppointment(doctors, docCount, &patients, &patientCount,
                                &patientCapacity, &nextPatientId);
                break;
            case 3:
                cancelAppointment(doctors, docCount, patients, patientCount);
                break;
            case 4:
                addWalkIn(doctors, docCount, &patients, &patientCount,
                          &patientCapacity, &nextPatientId, walkInQueue, &queueCount);
                break;
            case 5:
                showQueue(patients, patientCount, walkInQueue, queueCount);
                break;
            case 6:
                serveNextPatient(doctors, docCount, patients, patientCount,
                                 walkInQueue, &queueCount);
                break;
            case 7:
                markMissed(doctors, docCount, patients, patientCount);
                break;
            case 8:
                showReports(doctors, docCount, patients, patientCount, queueCount);
                break;
            case 0:
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 0);

    free(patients);
    return 0;
}
