#include "raylib.h"
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#include "hastane.h"

int main(void) {
    Patient *patientRoot = NULL;
    Stack undoStack;
    initStack(&undoStack);
    loadCSV(&patientRoot);

    const int screenW = 1050;
    const int screenH = 680;
    InitWindow(screenW, screenH, "Hastane Randevu Sistemi (Raylib + Raygui)");
    SetTargetFPS(60);

    int activeTab = 0; // 0: Hasta, 1: Randevu Olustur, 2: Randevular, 3: Doktorlar
    char statusMsg[180] = "Sistem hazir. Veriler CSV dosyalarindan yuklendi.";
    Color statusColor = DARKGREEN;

    // Sekme 0: Hasta Yonetimi
    char pIdText[16] = "", pNameText[50] = "", pAgeText[8] = "";
    char pSearchIdText[16] = "";
    bool editPId = false, editPName = false, editPAge = false, editPSearch = false;
    int patientPage = 0;

    // Sekme 1: Randevu Olustur
    char rAppIdText[16] = "", rPatIdText[16] = "", rDateText[16] = "";
    bool editRAppId = false, editRPatId = false, editRDate = false;
    int selClinic = 0, selDoctor = 0;
    int selectedSlot = -1;

    // Varsayilan tarih olarak yarin doldur
    time_t tomorrow = time(NULL) + 24 * 3600;
    struct tm *tTm = localtime(&tomorrow);
    sprintf(rDateText, "%02d/%02d/%04d", tTm->tm_mday, tTm->tm_mon + 1, tTm->tm_year + 1900);

    // Sekme 2: Randevular & Iptal
    char appActionIdText[16] = "";
    bool editAppActionId = false;
    int appPage = 0;

    // Sekme 3: Doktorlar
    int docClinicIdx = 0;

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground((Color){ 244, 246, 249, 255 });

        // Ust Baslik ve Sekmeler
        DrawRectangle(0, 0, screenW, 60, (Color){ 25, 55, 109, 255 });
        DrawText("HASTANE RANDEVU SISTEMI", 20, 18, 24, WHITE);

        if (GuiButton((Rectangle){ screenW - 140, 15, 120, 30 }, "CSV Kaydet")) {
            saveCSV(patientRoot);
            strcpy(statusMsg, "Tum veriler hastalar.csv ve randevular.csv dosyalarina kaydedildi.");
            statusColor = DARKGREEN;
        }

        const char *tabNames[4] = { "1. Hasta Yonetimi", "2. Randevu Olustur", "3. Randevular & Iptal", "4. Doktor Kidem" };
        for (int i = 0; i < 4; i++) {
            Rectangle tabRect = { 20 + i * 255, 72, 245, 36 };
            if (activeTab == i) DrawRectangleRec((Rectangle){ tabRect.x - 2, tabRect.y - 2, tabRect.width + 4, tabRect.height + 4 }, (Color){ 25, 55, 109, 255 });
            if (GuiButton(tabRect, tabNames[i])) {
                activeTab = i;
            }
        }

        // ==================== SEKME 0: HASTA YONETIMI ====================
        if (activeTab == 0) {
            DrawRectangleRounded((Rectangle){ 20, 125, 360, 480 }, 0.03f, 6, WHITE);
            DrawText("Yeni Hasta Ekle (AVL)", 40, 145, 18, DARKBLUE);

            DrawText("Hasta ID:", 40, 185, 15, DARKGRAY);
            if (GuiTextBox((Rectangle){ 130, 180, 220, 30 }, pIdText, 16, editPId)) editPId = !editPId;

            DrawText("Ad Soyad:", 40, 230, 15, DARKGRAY);
            if (GuiTextBox((Rectangle){ 130, 225, 220, 30 }, pNameText, 50, editPName)) editPName = !editPName;

            DrawText("Yas:", 40, 275, 15, DARKGRAY);
            if (GuiTextBox((Rectangle){ 130, 270, 220, 30 }, pAgeText, 8, editPAge)) editPAge = !editPAge;

            if (GuiButton((Rectangle){ 40, 320, 310, 35 }, "Hasta Ekle")) {
                int id = atoi(pIdText);
                int age = atoi(pAgeText);
                if (id <= 0 || strlen(pNameText) == 0 || age < 0 || age > 150) {
                    strcpy(statusMsg, "Hata: Gecerli ID, Ad Soyad ve Yas (0-150) giriniz!");
                    statusColor = RED;
                } else {
                    patientRoot = insertAVL(patientRoot, id, pNameText, age);
                    sprintf(statusMsg, "Hasta eklendi: %s (ID: %d)", pNameText, id);
                    statusColor = DARKGREEN;
                    pIdText[0] = pNameText[0] = pAgeText[0] = '\0';
                }
            }

            DrawLine(40, 380, 350, 380, LIGHTGRAY);
            DrawText("Hasta Ara / Sil (ID ile)", 40, 400, 18, DARKBLUE);
            DrawText("Hasta ID:", 40, 440, 15, DARKGRAY);
            if (GuiTextBox((Rectangle){ 130, 435, 220, 30 }, pSearchIdText, 16, editPSearch)) editPSearch = !editPSearch;

            if (GuiButton((Rectangle){ 40, 485, 145, 35 }, "AVL Ara")) {
                Patient *p = searchAVL(patientRoot, atoi(pSearchIdText));
                if (p) {
                    sprintf(statusMsg, "Bulundu -> ID: %d | Ad: %s | Yas: %d", p->id, p->name, p->age);
                    statusColor = DARKGREEN;
                } else {
                    strcpy(statusMsg, "Hasta bulunamadi.");
                    statusColor = RED;
                }
            }
            if (GuiButton((Rectangle){ 205, 485, 145, 35 }, "AVL Sil")) {
                int id = atoi(pSearchIdText);
                if (searchAVL(patientRoot, id)) {
                    patientRoot = deleteAVL(patientRoot, id);
                    sprintf(statusMsg, "Hasta silindi (ID: %d).", id);
                    statusColor = ORANGE;
                } else {
                    strcpy(statusMsg, "Silinecek hasta bulunamadi.");
                    statusColor = RED;
                }
            }

            // Sag Panel: Kayitli Hastalar
            DrawRectangleRounded((Rectangle){ 400, 125, 630, 480 }, 0.03f, 6, WHITE);
            DrawText("Kayitli Hastalar (AVL Inorder)", 420, 145, 18, DARKBLUE);

            Patient *pList[MAX_RECORDS];
            int pCount = 0;
            collectPatientsInorder(patientRoot, pList, &pCount, MAX_RECORDS);

            int perPage = 12;
            int maxPage = (pCount > 0) ? (pCount - 1) / perPage : 0;
            if (patientPage > maxPage) patientPage = maxPage;

            int start = patientPage * perPage;
            for (int i = start; i < start + perPage && i < pCount; i++) {
                int y = 185 + (i - start) * 30;
                DrawRectangle(420, y, 590, 25, (i % 2 == 0) ? (Color){ 245, 247, 250, 255 } : WHITE);
                DrawText(TextFormat("ID: %-6d | Ad: %-28s | Yas: %d", pList[i]->id, pList[i]->name, pList[i]->age), 430, y + 5, 15, BLACK);
            }
            if (pCount == 0) DrawText("Kayitli hasta bulunmuyor.", 420, 200, 16, GRAY);

            if (GuiButton((Rectangle){ 420, 560, 100, 30 }, "< Onceki") && patientPage > 0) patientPage--;
            DrawText(TextFormat("Sayfa %d / %d (Toplam: %d)", patientPage + 1, maxPage + 1, pCount), 535, 567, 15, DARKGRAY);
            if (GuiButton((Rectangle){ 760, 560, 100, 30 }, "Sonraki >") && patientPage < maxPage) patientPage++;
        }

        // ==================== SEKME 1: RANDEVU OLUSTUR ====================
        else if (activeTab == 1) {
            DrawRectangleRounded((Rectangle){ 20, 125, 360, 480 }, 0.03f, 6, WHITE);
            DrawText("Randevu Bilgileri", 40, 142, 18, DARKBLUE);

            DrawText("Randevu ID:", 40, 178, 15, DARKGRAY);
            if (GuiTextBox((Rectangle){ 140, 173, 210, 28 }, rAppIdText, 16, editRAppId)) editRAppId = !editRAppId;

            DrawText("Hasta ID:", 40, 215, 15, DARKGRAY);
            if (GuiTextBox((Rectangle){ 140, 210, 210, 28 }, rPatIdText, 16, editRPatId)) editRPatId = !editRPatId;

            // Poliklinik Secici
            DrawText("Poliklinik:", 40, 255, 15, DARKGRAY);
            if (GuiButton((Rectangle){ 40, 278, 35, 28 }, "<")) {
                selClinic = (selClinic - 1 + MAX_CLINICS) % MAX_CLINICS;
                selDoctor = 0; selectedSlot = -1;
            }
            DrawText(TextFormat("%d. %.26s", selClinic + 1, clinics[selClinic]), 82, 284, 14, BLACK);
            if (GuiButton((Rectangle){ 315, 278, 35, 28 }, ">")) {
                selClinic = (selClinic + 1) % MAX_CLINICS;
                selDoctor = 0; selectedSlot = -1;
            }

            // Doktor Secici (Kideme Gore Sirali)
            Doctor deptDocs[10];
            int docCount = getDoctorsByClinicSorted(selClinic, deptDocs, 10);
            if (selDoctor >= docCount) selDoctor = 0;

            DrawText("Doktor (Kidem Sirali):", 40, 320, 15, DARKGRAY);
            if (GuiButton((Rectangle){ 40, 343, 35, 28 }, "<")) {
                selDoctor = (selDoctor - 1 + docCount) % docCount;
                selectedSlot = -1;
            }
            DrawText(TextFormat("%.24s (%dy)", deptDocs[selDoctor].name, deptDocs[selDoctor].seniority), 82, 349, 14, BLACK);
            if (GuiButton((Rectangle){ 315, 343, 35, 28 }, ">")) {
                selDoctor = (selDoctor + 1) % docCount;
                selectedSlot = -1;
            }

            DrawText("Tarih (GG/AA/YYYY):", 40, 390, 15, DARKGRAY);
            if (GuiTextBox((Rectangle){ 40, 412, 310, 28 }, rDateText, 16, editRDate)) editRDate = !editRDate;

            if (selectedSlot != -1) {
                DrawText(TextFormat("Secilen Saat: %02d:%02d", selectedSlot / 100, selectedSlot % 100), 40, 455, 16, DARKGREEN);
            } else {
                DrawText("Sagdan yesil (BOS) bir saat secin.", 40, 455, 15, GRAY);
            }

            if (GuiButton((Rectangle){ 40, 495, 310, 40 }, "Randevuyu Onayla ve Ekle")) {
                int aid = atoi(rAppIdText);
                int pid = atoi(rPatIdText);
                int d, m, y;
                char err[120];
                Patient *p = searchAVL(patientRoot, pid);

                if (appCount >= MAX_RECORDS) {
                    strcpy(statusMsg, "Maksimum randevu kapasitesine ulasildi!");
                    statusColor = RED;
                } else if (aid <= 0) {
                    strcpy(statusMsg, "Gecerli bir Randevu ID giriniz!");
                    statusColor = RED;
                } else if (p == NULL) {
                    strcpy(statusMsg, "Bu Hasta ID kayitli degil! Once hasta ekleyin.");
                    statusColor = RED;
                } else if (!parseAndValidateDate(rDateText, &d, &m, &y, err)) {
                    strcpy(statusMsg, err);
                    statusColor = RED;
                } else if (selectedSlot == -1) {
                    strcpy(statusMsg, "Lutfen sagdaki tablodan BOS bir saat secin!");
                    statusColor = RED;
                } else {
                    Appointment a = {0};
                    a.appId = aid;
                    a.patientId = pid;
                    strcpy(a.clinic, clinics[selClinic]);
                    strcpy(a.doctor, deptDocs[selDoctor].name);
                    sprintf(a.date, "%02d/%02d/%04d", d, m, y);
                    a.timeSlot = selectedSlot;

                    appointments[appCount++] = a;
                    Action act = {"ADD", a};
                    push(&undoStack, act);
                    sprintf(statusMsg, "Randevu olusturuldu: %s | %s | %02d:%02d", p->name, a.doctor, a.timeSlot / 100, a.timeSlot % 100);
                    statusColor = DARKGREEN;
                    selectedSlot = -1;
                    rAppIdText[0] = '\0';
                }
            }

            // Sag Panel: 10 Dakikalik Tiklanabilir Saat Izgarasi
            DrawRectangleRounded((Rectangle){ 400, 125, 630, 480 }, 0.03f, 6, WHITE);
            DrawText("10 Dk Randevu Saatleri (Yesil: BOS | Kirmizi: DOLU | Gri: KAPALI)", 420, 142, 16, DARKBLUE);

            int d, m, y;
            char err[120];
            if (parseAndValidateDate(rDateText, &d, &m, &y, err)) {
                char formattedDate[15];
                sprintf(formattedDate, "%02d/%02d/%04d", d, m, y);
                int slots[45], st[45];
                int total = getDoctorTimeSlots(clinics[selClinic], deptDocs[selDoctor].name, d, m, y, formattedDate, slots, st);

                for (int i = 0; i < total; i++) {
                    int col = i % 5;
                    int row = i / 5;
                    Rectangle box = { 420 + col * 120, 178 + row * 45, 110, 36 };

                    Color bg = (st[i] == 0) ? (Color){ 46, 160, 67, 255 } :
                               (st[i] == 2) ? (Color){ 210, 50, 50, 255 } :
                                              (Color){ 170, 175, 185, 255 };
                    if (selectedSlot == slots[i]) bg = (Color){ 25, 55, 109, 255 };

                    DrawRectangleRounded(box, 0.2f, 4, bg);
                    DrawText(TextFormat("%02d:%02d", slots[i] / 100, slots[i] % 100), box.x + 32, box.y + 10, 16, WHITE);

                    if (st[i] == 0 && CheckCollisionPointRec(GetMousePosition(), box) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                        selectedSlot = slots[i];
                    }
                }
            } else {
                DrawText(err, 420, 200, 16, RED);
            }
        }

        // ==================== SEKME 2: RANDEVULAR & IPTAL ====================
        else if (activeTab == 2) {
            DrawRectangleRounded((Rectangle){ 20, 125, 1010, 480 }, 0.03f, 6, WHITE);
            DrawText("Randevu ID:", 40, 150, 15, DARKGRAY);
            if (GuiTextBox((Rectangle){ 135, 145, 140, 30 }, appActionIdText, 16, editAppActionId)) editAppActionId = !editAppActionId;

            if (GuiButton((Rectangle){ 290, 145, 150, 30 }, "Binary Search Ara")) {
                if (appCount > 0) {
                    mergeSortAppointments(appointments, 0, appCount - 1);
                    int idx = binarySearchAppointment(appointments, 0, appCount - 1, atoi(appActionIdText));
                    if (idx != -1) {
                        sprintf(statusMsg, "Bulundu -> %s | %s | %s | %02d:%02d",
                                getPatientName(patientRoot, appointments[idx].patientId),
                                appointments[idx].doctor, appointments[idx].date,
                                appointments[idx].timeSlot / 100, appointments[idx].timeSlot % 100);
                        statusColor = DARKGREEN;
                    } else {
                        strcpy(statusMsg, "Randevu bulunamadi.");
                        statusColor = RED;
                    }
                }
            }

            if (GuiButton((Rectangle){ 455, 145, 140, 30 }, "Randevu Iptal")) {
                Appointment removed;
                if (removeAppointmentById(atoi(appActionIdText), &removed)) {
                    Action act = {"DELETE", removed};
                    push(&undoStack, act);
                    sprintf(statusMsg, "Randevu iptal edildi (ID: %d).", removed.appId);
                    statusColor = ORANGE;
                } else {
                    strcpy(statusMsg, "Iptal edilecek randevu bulunamadi.");
                    statusColor = RED;
                }
            }

            if (GuiButton((Rectangle){ 610, 145, 170, 30 }, "Geri Al (Stack Undo)")) {
                Action last = pop(&undoStack);
                if (strcmp(last.type, "ADD") == 0) {
                    removeAppointmentById(last.app.appId, NULL);
                    sprintf(statusMsg, "Son eklenen randevu (ID: %d) geri alindi.", last.app.appId);
                    statusColor = DARKBLUE;
                } else if (strcmp(last.type, "DELETE") == 0 && appCount < MAX_RECORDS) {
                    appointments[appCount++] = last.app;
                    sprintf(statusMsg, "Son iptal edilen randevu (ID: %d) geri yuklendi.", last.app.appId);
                    statusColor = DARKGREEN;
                } else {
                    strcpy(statusMsg, "Geri alinacak islem yok.");
                    statusColor = GRAY;
                }
            }

            if (GuiButton((Rectangle){ 795, 145, 210, 30 }, "ID Sirala (Merge Sort)")) {
                if (appCount > 1) mergeSortAppointments(appointments, 0, appCount - 1);
                strcpy(statusMsg, "Randevular Merge Sort ile ID'ye gore siralandi.");
                statusColor = DARKBLUE;
            }

            int perPage = 11;
            int maxPage = (appCount > 0) ? (appCount - 1) / perPage : 0;
            if (appPage > maxPage) appPage = maxPage;
            int start = appPage * perPage;

            for (int i = start; i < start + perPage && i < appCount; i++) {
                int y = 195 + (i - start) * 32;
                DrawRectangle(40, y, 970, 27, (i % 2 == 0) ? (Color){ 245, 247, 250, 255 } : WHITE);
                DrawText(TextFormat("ID:%-4d | %-16s | %-22.22s | %-22.22s | %s %02d:%02d",
                         appointments[i].appId, getPatientName(patientRoot, appointments[i].patientId),
                         appointments[i].clinic, appointments[i].doctor, appointments[i].date,
                         appointments[i].timeSlot / 100, appointments[i].timeSlot % 100),
                         50, y + 6, 14, BLACK);
            }
            if (appCount == 0) DrawText("Kayitli randevu bulunmuyor.", 45, 210, 16, GRAY);

            if (GuiButton((Rectangle){ 40, 560, 100, 30 }, "< Onceki") && appPage > 0) appPage--;
            DrawText(TextFormat("Sayfa %d / %d (Toplam: %d)", appPage + 1, maxPage + 1, appCount), 155, 567, 15, DARKGRAY);
            if (GuiButton((Rectangle){ 380, 560, 100, 30 }, "Sonraki >") && appPage < maxPage) appPage++;
        }

        // ==================== SEKME 3: DOKTOR KIDEM LISTESI ====================
        else if (activeTab == 3) {
            DrawRectangleRounded((Rectangle){ 20, 125, 1010, 480 }, 0.03f, 6, WHITE);
            DrawText("Bolum Secin (Quick Sort ile Kidem Sirali):", 40, 150, 18, DARKBLUE);

            if (GuiButton((Rectangle){ 40, 190, 40, 35 }, "<")) docClinicIdx = (docClinicIdx - 1 + MAX_CLINICS) % MAX_CLINICS;
            DrawText(TextFormat("%2d / %d : %s", docClinicIdx + 1, MAX_CLINICS, clinics[docClinicIdx]), 95, 198, 18, BLACK);
            if (GuiButton((Rectangle){ 650, 190, 40, 35 }, ">")) docClinicIdx = (docClinicIdx + 1) % MAX_CLINICS;

            Doctor deptDocs[10];
            int count = getDoctorsByClinicSorted(docClinicIdx, deptDocs, 10);
            for (int i = 0; i < count; i++) {
                int y = 250 + i * 55;
                DrawRectangleRounded((Rectangle){ 40, y, 650, 45 }, 0.15f, 4, (Color){ 240, 244, 250, 255 });
                DrawText(TextFormat("%d. %s   (ID: %d)   -   Kidem: %d Yil",
                         i + 1, deptDocs[i].name, deptDocs[i].docId, deptDocs[i].seniority),
                         60, y + 14, 17, DARKBLUE);
            }
        }

        // Alt Durum Cubugu
        DrawRectangle(0, screenH - 45, screenW, 45, (Color){ 230, 234, 240, 255 });
        DrawText(statusMsg, 20, screenH - 30, 16, statusColor);

        EndDrawing();
    }

    saveCSV(patientRoot);
    CloseWindow();
    return 0;
}
