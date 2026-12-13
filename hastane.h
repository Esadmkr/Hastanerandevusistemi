#ifndef HASTANE_H
#define HASTANE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_RECORDS 100
#define MAX_CLINICS 21
#define MAX_DOCTORS 49

typedef struct Patient {
    int id;
    char name[50];
    int age;
    struct Patient *left;
    struct Patient *right;
    int height;
} Patient;

typedef struct Appointment {
    int appId;
    int patientId;
    char clinic[60];
    char doctor[60];
    char date[15];
    int timeSlot;
} Appointment;

typedef struct Doctor {
    int docId;
    int clinicIndex;
    char name[60];
    int seniority;
} Doctor;

typedef struct Action {
    char type[15];
    Appointment app;
} Action;

typedef struct Stack {
    Action items[MAX_RECORDS];
    int top;
} Stack;

extern Appointment appointments[MAX_RECORDS];
extern int appCount;
extern const char *clinics[MAX_CLINICS];
extern Doctor doctors[MAX_DOCTORS];

// AVL Agaci
Patient* insertAVL(Patient *node, int id, const char *name, int age);
Patient* searchAVL(Patient *root, int id);
const char* getPatientName(Patient *root, int patientId);
Patient* deleteAVL(Patient *root, int id);
void collectPatientsInorder(Patient *root, Patient *list[], int *count, int maxCount);

// Stack (Undo)
void initStack(Stack *s);
void push(Stack *s, Action act);
Action pop(Stack *s);

// Siralama, Arama ve Doktorlar
void mergeSortAppointments(Appointment arr[], int l, int r);
void quickSortDoctors(Doctor arr[], int low, int high);
int getDoctorsByClinicSorted(int clinicIdx, Doctor outDocs[], int maxDocs);
int binarySearchAppointment(Appointment arr[], int l, int r, int targetId);
int removeAppointmentById(int targetId, Appointment *removedOut);

// Tarih ve 10 dk Slot Kontrolu
int parseAndValidateDate(const char *dateStr, int *day, int *month, int *year, char *errMsg);
int getDoctorTimeSlots(const char *clinic, const char *doctor, int day, int month, int year, const char *dateStr, int slots[45], int status[45]);

// CSV Kayit / Yukleme
void saveCSV(Patient *root);
void loadCSV(Patient **patientRoot);

#endif
