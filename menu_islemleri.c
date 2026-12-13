#include "hastane.h"

void menuHastaEkle(Patient **patientRoot){
    int id = 0, age = 0, step = 0, cancelled = 0;
    char name[50] = "";

    while(step < 3){
        if(step == 0){
            int res = readInt("Hasta ID", &id, 1);
            if(res != INPUT_OK){ cancelled = 1; break; }
            step = 1;
        } else if(step == 1){
            int res = readAlphaString("Ad Soyad", name, sizeof(name));
            if(res == INPUT_CANCEL){ cancelled = 1; break; }
            if(res == INPUT_BACK){ step = 0; continue; }
            step = 2;
        } else if(step == 2){
            int res = readInt("Yas", &age, 1);
            if(res == INPUT_CANCEL){ cancelled = 1; break; }
            if(res == INPUT_BACK){ step = 1; continue; }
            if(age < 0 || age > 150){
                printf("Yanlis tuslama yaptiniz! Gecerli bir yas giriniz (0-150).\n");
                continue;
            }
            step = 3;
        }
    }
    if(!cancelled){
        *patientRoot = insertAVL(*patientRoot, id, name, age);
        printf("Hasta basariyla eklendi.\n");
    }
}

void menuHastaAraSil(Patient **patientRoot){
    int sub = 0, id = 0, step = 0, cancelled = 0;
    while(step < 2){
        if(step == 0){
            int res = readInt("1-Ara, 2-Sil", &sub, 1);
            if(res != INPUT_OK){ cancelled = 1; break; }
            if(sub != 1 && sub != 2){
                printf("Yanlis tuslama yaptiniz! Sadece 1 veya 2 girebilirsiniz.\n");
                continue;
            }
            step = 1;
        } else if(step == 1){
            int res = readInt("Hasta ID", &id, 1);
            if(res == INPUT_CANCEL){ cancelled = 1; break; }
            if(res == INPUT_BACK){ step = 0; continue; }
            step = 2;
        }
    }
    if(!cancelled){
        if(sub == 1){
            Patient *p = searchAVL(*patientRoot, id);
            if(p) printf("Bulundu: %s (Yas: %d)\n", p->name, p->age);
            else printf("Hasta bulunamadi.\n");
        } else {
            *patientRoot = deleteAVL(*patientRoot, id);
            printf("Silme islemi tamamlandi.\n");
        }
    }
}

void menuHastalariListele(Patient *patientRoot){
    if(patientRoot == NULL){
        printf("Sistemde kayitli hasta bulunmuyor.\n");
    } else {
        printf("\n--- KAYITLI HASTALAR ---\n");
        inorderAVL(patientRoot);
    }
}

void menuRandevuOlustur(Patient *patientRoot, Stack *undoStack){
    if(appCount >= MAX_RECORDS){
        printf("Maksimum randevu kapasitesine ulasildi.\n");
        return;
    }
    Appointment a = {0};
    Patient *p = NULL;
    int day = 0, month = 0, year = 0, clinicIdx = 0;
    int step = 0, cancelled = 0;

    while(step < 6){
        if(step == 0){
            int res = readInt("Randevu ID", &a.appId, 1);
            if(res != INPUT_OK){ cancelled = 1; break; }
            step = 1;
        } else if(step == 1){
            int res = readInt("Hasta ID", &a.patientId, 1);
            if(res == INPUT_CANCEL){ cancelled = 1; break; }
            if(res == INPUT_BACK){ step = 0; continue; }

            p = searchAVL(patientRoot, a.patientId);
            if(p == NULL){
                printf("Hata: %d ID'li kayitli bir hasta bulunamadi! Tekrar deneyin, 'b' ile geri donun veya 'q' ile cikin.\n", a.patientId);
                continue;
            }
            printf("Secilen Hasta: %s\n", p->name);
            step = 2;
        } else if(step == 2){
            int res = selectClinicIndex(&clinicIdx);
            if(res == INPUT_CANCEL){ cancelled = 1; break; }
            if(res == INPUT_BACK){ step = 1; continue; }
            strcpy(a.clinic, clinics[clinicIdx]);
            step = 3;
        } else if(step == 3){
            int res = selectDoctorForClinic(clinicIdx, a.doctor);
            if(res == INPUT_CANCEL){ cancelled = 1; break; }
            if(res == INPUT_BACK){ step = 2; continue; }
            step = 4;
        } else if(step == 4){
            int res = readValidDate(&day, &month, &year, a.date);
            if(res == INPUT_CANCEL){ cancelled = 1; break; }
            if(res == INPUT_BACK){ step = 3; continue; }
            step = 5;
        } else if(step == 5){
            int res = selectTimeSlotForDoctor(a.clinic, a.doctor, day, month, year, a.date, &a.timeSlot);
            if(res == INPUT_CANCEL){ cancelled = 1; break; }
            if(res == INPUT_BACK){ step = 4; continue; }
            step = 6;
        }
    }

    if(!cancelled){
        appointments[appCount++] = a;
        Action act = {"ADD", a};
        push(undoStack, act);
        printf("Randevu eklendi (%s | %s | %s | %s | %02d:%02d).\n",
               p->name, a.clinic, a.doctor, a.date, a.timeSlot / 100, a.timeSlot % 100);
    }
}

void menuRandevuIptalGeriAl(Patient *patientRoot, Stack *undoStack){
    int sub = 0, step = 0;
    while(step < 2){
        if(step == 0){
            int res = readInt("1-Randevu ID ile Secip Iptal Et, 2-Son Islemi Geri Al (Stack Undo)", &sub, 1);
            if(res != INPUT_OK) break;
            if(sub != 1 && sub != 2){
                printf("Yanlis tuslama yaptiniz! Sadece 1 veya 2 girebilirsiniz.\n");
                continue;
            }
            if(sub == 2){
                Action last = pop(undoStack);
                if(strcmp(last.type, "ADD") == 0){
                    if(removeAppointmentById(last.app.appId, NULL)){
                        printf("Son eklenen randevu (ID: %d) geri alindi.\n", last.app.appId);
                    } else {
                        printf("Geri alinacak randevu zaten silinmis.\n");
                    }
                } else if(strcmp(last.type, "DELETE") == 0){
                    if(appCount < MAX_RECORDS){
                        appointments[appCount++] = last.app;
                        printf("Son iptal edilen randevu (ID: %d) tekrar geri yuklendi.\n", last.app.appId);
                    }
                } else {
                    printf("Geri alinacak islem yok.\n");
                }
                break;
            }
            step = 1;
        } else if(step == 1){
            if(appCount == 0){
                printf("Iptal edilecek kayitli randevu bulunmuyor.\n");
                break;
            }
            printf("\n--- MEVCUT RANDEVULAR ---\n");
            for(int i = 0; i < appCount; i++){
                printf("Randevu ID: %d | Hasta: %s (ID: %d) | %s | %s | Tarih: %s | Saat: %02d:%02d\n",
                       appointments[i].appId, getPatientName(patientRoot, appointments[i].patientId),
                       appointments[i].patientId, appointments[i].clinic, appointments[i].doctor,
                       appointments[i].date, appointments[i].timeSlot / 100, appointments[i].timeSlot % 100);
            }
            int delId;
            int res = readInt("Iptal edilecek Randevu ID", &delId, 1);
            if(res == INPUT_CANCEL) break;
            if(res == INPUT_BACK){ step = 0; continue; }

            Appointment removed;
            if(removeAppointmentById(delId, &removed)){
                Action act = {"DELETE", removed};
                push(undoStack, act);
                printf("Randevu (ID: %d) basariyla iptal edildi.\n", delId);
                step = 2;
            } else {
                printf("Belirtilen ID ile randevu bulunamadi.\n");
            }
        }
    }
}

void menuRandevuSiralaAra(Patient *patientRoot){
    if(appCount == 0){
        printf("Kayitli randevu yok.\n");
        return;
    }
    mergeSortAppointments(appointments, 0, appCount - 1);
    printf("Randevular Merge Sort ile siralandi:\n");
    for(int i = 0; i < appCount; i++){
        printf("Randevu ID: %d | Hasta: %s (ID: %d) | %s | %s | Tarih: %s | Saat: %02d:%02d\n",
               appointments[i].appId, getPatientName(patientRoot, appointments[i].patientId),
               appointments[i].patientId, appointments[i].clinic, appointments[i].doctor,
               appointments[i].date, appointments[i].timeSlot / 100, appointments[i].timeSlot % 100);
    }
    int searchId;
    if(readInt("Binary Search ile aranacak Randevu ID", &searchId, 1) != INPUT_OK) return;
    int idx = binarySearchAppointment(appointments, 0, appCount - 1, searchId);
    if(idx != -1){
        printf("Bulundu -> Hasta: %s (ID: %d), Poliklinik: %s, Doktor: %s, Tarih: %s, Saat: %02d:%02d\n",
               getPatientName(patientRoot, appointments[idx].patientId), appointments[idx].patientId,
               appointments[idx].clinic, appointments[idx].doctor, appointments[idx].date,
               appointments[idx].timeSlot / 100, appointments[idx].timeSlot % 100);
    } else {
        printf("Randevu bulunamadi.\n");
    }
}

void menuDoktorListele(void){
    int dChoice = 0, step = 0;
    while(step < 2){
        if(step == 0){
            int res = readInt("1-Tum Bolumleri Kideme Gore Listele, 2-Bolum Secip Listele", &dChoice, 1);
            if(res != INPUT_OK) break;
            if(dChoice == 1){
                printf("\n--- BOLUMLERE GORE KIDEM SIRALI DOKTOR LISTESI ---\n");
                for(int c = 0; c < MAX_CLINICS; c++){
                    listDoctorsByClinic(c);
                }
                break;
            } else if(dChoice == 2){
                step = 1;
            } else {
                printf("Yanlis tuslama yaptiniz! Sadece 1 veya 2 girebilirsiniz.\n");
            }
        } else if(step == 1){
            int cIdx;
            int res = selectClinicIndex(&cIdx);
            if(res == INPUT_CANCEL) break;
            if(res == INPUT_BACK){ step = 0; continue; }
            listDoctorsByClinic(cIdx);
            step = 2;
        }
    }
}

