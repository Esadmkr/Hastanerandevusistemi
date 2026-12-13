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

#define INPUT_OK 1
#define INPUT_CANCEL 0
#define INPUT_BACK -1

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

// Ortak global degiskenler (main.c icinde tanimli)
extern Appointment appointments[MAX_RECORDS];
extern int appCount;
extern const char *clinics[MAX_CLINICS];
extern Doctor doctors[MAX_DOCTORS];

// Giris ve secim yardimci fonksiyonlari
int readInt(const char *prompt, int *outVal, int allowNav);
int readAlphaString(const char *prompt, char *buffer, int maxLen);
int selectClinicIndex(int *outIndex);
int selectDoctorForClinic(int clinicIdx, char *dest);
int readValidDate(int *outDay, int *outMonth, int *outYear, char *dateDest);
int selectTimeSlotForDoctor(const char *clinic, const char *doctor, int day, int month, int year, const char *dateStr, int *timeSlotDest);

// AVL, Stack, Siralama ve Arama fonksiyonlari
Patient* insertAVL(Patient *node, int id, const char *name, int age);
Patient* searchAVL(Patient *root, int id);
const char* getPatientName(Patient *root, int patientId);
Patient* deleteAVL(Patient *root, int id);
void inorderAVL(Patient *root);

void initStack(Stack *s);
void push(Stack *s, Action act);
Action pop(Stack *s);

void mergeSortAppointments(Appointment arr[], int l, int r);
void listDoctorsByClinic(int clinicIdx);
int binarySearchAppointment(Appointment arr[], int l, int r, int targetId);
int removeAppointmentById(int targetId, Appointment *removedOut);

// Menu islem fonksiyonlari (menu_islemleri.c icinde tanimli)
void menuHastaEkle(Patient **patientRoot);
void menuHastaAraSil(Patient **patientRoot);
void menuHastalariListele(Patient *patientRoot);
void menuRandevuOlustur(Patient *patientRoot, Stack *undoStack);
void menuRandevuIptalGeriAl(Patient *patientRoot, Stack *undoStack);
void menuRandevuSiralaAra(Patient *patientRoot);
void menuDoktorListele(void);

#endif
