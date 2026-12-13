#include "hastane.h"

Appointment appointments[MAX_RECORDS];
int appCount = 0;

const char *clinics[MAX_CLINICS] = {
    "Agiz ve Dis Hastaliklari",
    "Anesteziyoloji ve Reanimasyon",
    "Beslenme ve Diyetetik",
    "Beyin ve Sinir Cerrahisi",
    "Cocuk Cerrahi",
    "Cocuk Sagligi ve Hastaliklari",
    "Dahiliye (Ic Hastaliklari)",
    "Deri ve Zuhrevi Hastaliklari",
    "Enfeksiyon Hastaliklari ve Klinik Mikrobiyoloji",
    "Eriskin Ruh Sagligi ve Hastaliklari",
    "Fizik Tedavi ve Rehabilitasyon",
    "Genel Cerrahi",
    "Gogus Hastaliklari",
    "Goz Hastaliklari",
    "Kadin Hastaliklari ve Dogum",
    "Kardiyoloji",
    "Kulak Burun Bogaz Hastaliklari",
    "Noroloji",
    "Ortopedi ve Travmatoloji",
    "Plastik ve Rekonstruktif Cerrahi",
    "Uroloji"
};

Doctor doctors[MAX_DOCTORS] = {
    {101, 0, "Dt. Selin Aydin", 6},
    {102, 0, "Prof. Dr. Kerem Yildiz", 18},
    {103, 1, "Uzm. Dr. Burak Kaya", 9},
    {104, 1, "Doc. Dr. Deniz Arslan", 15},
    {105, 2, "Dyt. Elif Celik", 4},
    {106, 2, "Uzm. Dyt. Mert Ozturk", 11},
    {107, 3, "Op. Dr. Hakan Demir", 8},
    {108, 3, "Prof. Dr. Ahmet Yilmaz", 24},
    {109, 3, "Doc. Dr. Ece Sahin", 16},
    {110, 4, "Op. Dr. Emre Koc", 10},
    {111, 4, "Prof. Dr. Zeynep Aksoy", 21},
    {112, 5, "Uzm. Dr. Ayse Kurt", 7},
    {113, 5, "Prof. Dr. Mustafa Ozkan", 22},
    {114, 5, "Doc. Dr. Gizem Yilmaz", 13},
    {115, 6, "Uzm. Dr. Ali Vural", 5},
    {116, 6, "Prof. Dr. Fatma Karahan", 20},
    {117, 6, "Doc. Dr. Onur Tas", 14},
    {118, 7, "Uzm. Dr. Ceren Bulut", 6},
    {119, 7, "Doc. Dr. Serkan Dogan", 15},
    {120, 8, "Uzm. Dr. Tuba Erdem", 8},
    {121, 8, "Prof. Dr. Ismail Keskin", 19},
    {122, 9, "Uzm. Dr. Melis Acar", 7},
    {123, 9, "Prof. Dr. Kemal Polat", 23},
    {124, 10, "Uzm. Dr. Sinan Cetin", 9},
    {125, 10, "Doc. Dr. Pinar Yavuz", 14},
    {126, 11, "Op. Dr. Volkan Tekin", 11},
    {127, 11, "Prof. Dr. Hasan Bozkurt", 25},
    {128, 11, "Doc. Dr. Esra Kaplan", 17},
    {129, 12, "Uzm. Dr. Gamze Tuncer", 6},
    {130, 12, "Prof. Dr. Omer Faruk Sen", 18},
    {131, 13, "Op. Dr. Berkay Yalcin", 8},
    {132, 13, "Prof. Dr. Nilufer Uysal", 21},
    {133, 13, "Doc. Dr. Kaan Gunes", 12},
    {134, 14, "Op. Dr. Derya Korkmaz", 10},
    {135, 14, "Prof. Dr. Sibel Ozdemir", 22},
    {136, 15, "Uzm. Dr. Tarik Avci", 7},
    {137, 15, "Prof. Dr. Mehmet Eren", 26},
    {138, 15, "Doc. Dr. Busra Cinar", 15},
    {139, 16, "Op. Dr. Yunus Emre Kilic", 9},
    {140, 16, "Prof. Dr. Levent Sari", 19},
    {141, 17, "Uzm. Dr. Irem Ak", 5},
    {142, 17, "Prof. Dr. Cengizhan Kara", 20},
    {143, 18, "Op. Dr. Gokhan Yuksel", 10},
    {144, 18, "Prof. Dr. Erhan Yildirim", 23},
    {145, 18, "Doc. Dr. Ugur Aslan", 16},
    {146, 19, "Op. Dr. Nazli Soylu", 8},
    {147, 19, "Prof. Dr. Koray Bayrak", 17},
    {148, 20, "Op. Dr. Furkan Duman", 6},
    {149, 20, "Prof. Dr. Orhan Guler", 21}
};

static int maxVal(int a, int b) { return (a > b) ? a : b; }
static int height(Patient *n) { return (n == NULL) ? 0 : n->height; }

static Patient* createPatient(int id, const char *name, int age) {
    Patient* node = (Patient*)malloc(sizeof(Patient));
    node->id = id;
    strcpy(node->name, name);
    node->age = age;
    node->left = NULL;
    node->right = NULL;
    node->height = 1;
    return node;
}

static Patient* rightRotate(Patient *y) {
    Patient *x = y->left;
    Patient *T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = maxVal(height(y->left), height(y->right)) + 1;
    x->height = maxVal(height(x->left), height(x->right)) + 1;
    return x;
}

static Patient* leftRotate(Patient *x) {
    Patient *y = x->right;
    Patient *T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = maxVal(height(x->left), height(x->right)) + 1;
    y->height = maxVal(height(y->left), height(y->right)) + 1;
    return y;
}

static int getBalance(Patient *n) {
    return (n == NULL) ? 0 : height(n->left) - height(n->right);
}

Patient* insertAVL(Patient *node, int id, const char *name, int age) {
    if (node == NULL) return createPatient(id, name, age);
    if (id < node->id) node->left = insertAVL(node->left, id, name, age);
    else if (id > node->id) node->right = insertAVL(node->right, id, name, age);
    else return node;

    node->height = 1 + maxVal(height(node->left), height(node->right));
    int balance = getBalance(node);

    if (balance > 1 && id < node->left->id) return rightRotate(node);
    if (balance < -1 && id > node->right->id) return leftRotate(node);
    if (balance > 1 && id > node->left->id) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    if (balance < -1 && id < node->right->id) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    return node;
}

Patient* searchAVL(Patient *root, int id) {
    if (root == NULL || root->id == id) return root;
    if (id < root->id) return searchAVL(root->left, id);
    return searchAVL(root->right, id);
}

const char* getPatientName(Patient *root, int patientId) {
    Patient *p = searchAVL(root, patientId);
    return (p != NULL) ? p->name : "Bilinmeyen Hasta";
}

static Patient* minValueNode(Patient *node) {
    Patient *current = node;
    while (current->left != NULL) current = current->left;
    return current;
}

Patient* deleteAVL(Patient *root, int id) {
    if (root == NULL) return root;
    if (id < root->id) root->left = deleteAVL(root->left, id);
    else if (id > root->id) root->right = deleteAVL(root->right, id);
    else {
        if ((root->left == NULL) || (root->right == NULL)) {
            Patient *temp = root->left ? root->left : root->right;
            if (temp == NULL) {
                temp = root;
                root = NULL;
            } else *root = *temp;
            free(temp);
        } else {
            Patient *temp = minValueNode(root->right);
            root->id = temp->id;
            strcpy(root->name, temp->name);
            root->age = temp->age;
            root->right = deleteAVL(root->right, temp->id);
        }
    }
    if (root == NULL) return root;
    root->height = 1 + maxVal(height(root->left), height(root->right));
    int balance = getBalance(root);
    if (balance > 1 && getBalance(root->left) >= 0) return rightRotate(root);
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (balance < -1 && getBalance(root->right) <= 0) return leftRotate(root);
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }
    return root;
}

void collectPatientsInorder(Patient *root, Patient *list[], int *count, int maxCount) {
    if (root == NULL || *count >= maxCount) return;
    collectPatientsInorder(root->left, list, count, maxCount);
    if (*count < maxCount) {
        list[(*count)++] = root;
    }
    collectPatientsInorder(root->right, list, count, maxCount);
}

void initStack(Stack *s) { s->top = -1; }

void push(Stack *s, Action act) {
    if (s->top < MAX_RECORDS - 1) s->items[++(s->top)] = act;
}

Action pop(Stack *s) {
    Action empty = {"NONE", {0, 0, "", "", "", 0}};
    if (s->top == -1) return empty;
    return s->items[(s->top)--];
}

static void merge(Appointment arr[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;
    Appointment L[n1], R[n2];
    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i].appId <= R[j].appId) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSortAppointments(Appointment arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSortAppointments(arr, l, m);
        mergeSortAppointments(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

static int partitionDoctors(Doctor arr[], int low, int high) {
    int pivot = arr[high].seniority;
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j].seniority > pivot) {
            i++;
            Doctor t = arr[i];
            arr[i] = arr[j];
            arr[j] = t;
        }
    }
    Doctor t = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = t;
    return i + 1;
}

void quickSortDoctors(Doctor arr[], int low, int high) {
    if (low < high) {
        int pi = partitionDoctors(arr, low, high);
        quickSortDoctors(arr, low, pi - 1);
        quickSortDoctors(arr, pi + 1, high);
    }
}

int getDoctorsByClinicSorted(int clinicIdx, Doctor outDocs[], int maxDocs) {
    int count = 0;
    for (int i = 0; i < MAX_DOCTORS && count < maxDocs; i++) {
        if (doctors[i].clinicIndex == clinicIdx) {
            outDocs[count++] = doctors[i];
        }
    }
    if (count > 1) quickSortDoctors(outDocs, 0, count - 1);
    return count;
}

int binarySearchAppointment(Appointment arr[], int l, int r, int targetId) {
    while (l <= r) {
        int m = l + (r - l) / 2;
        if (arr[m].appId == targetId) return m;
        if (arr[m].appId < targetId) l = m + 1;
        else r = m - 1;
    }
    return -1;
}

int removeAppointmentById(int targetId, Appointment *removedOut) {
    for (int i = 0; i < appCount; i++) {
        if (appointments[i].appId == targetId) {
            if (removedOut != NULL) *removedOut = appointments[i];
            for (int j = i; j < appCount - 1; j++) {
                appointments[j] = appointments[j + 1];
            }
            appCount--;
            return 1;
        }
    }
    return 0;
}

int parseAndValidateDate(const char *dateStr, int *day, int *month, int *year, char *errMsg) {
    char extra;
    if (sscanf(dateStr, "%d/%d/%d%c", day, month, year, &extra) != 3) {
        strcpy(errMsg, "Tarih formati GG/AA/YYYY olmali!");
        return 0;
    }
    if (*month < 1 || *month > 12 || *day < 1 || *day > 31 || *year < 1900) {
        strcpy(errMsg, "Gecersiz tarih!");
        return 0;
    }
    int maxDay = 31;
    if (*month == 4 || *month == 6 || *month == 9 || *month == 11) maxDay = 30;
    else if (*month == 2) maxDay = ((*year % 4 == 0 && *year % 100 != 0) || (*year % 400 == 0)) ? 29 : 28;
    if (*day > maxDay) {
        sprintf(errMsg, "Secilen ay en fazla %d gun ceker!", maxDay);
        return 0;
    }

    time_t now = time(NULL);
    struct tm nowTm = *localtime(&now);
    nowTm.tm_sec = 0;
    time_t cleanNow = mktime(&nowTm);
    time_t minTime = cleanNow + (2 * 3600);
    time_t maxTime = cleanNow + (15 * 24 * 3600);

    struct tm checkStart = {0}, checkEnd = {0};
    checkStart.tm_mday = *day; checkStart.tm_mon = *month - 1; checkStart.tm_year = *year - 1900;
    checkStart.tm_hour = 16;   checkStart.tm_min = 50;         checkStart.tm_isdst = -1;

    checkEnd.tm_mday = *day;   checkEnd.tm_mon = *month - 1;   checkEnd.tm_year = *year - 1900;
    checkEnd.tm_hour = 8;      checkEnd.tm_min = 30;           checkEnd.tm_isdst = -1;

    if (mktime(&checkStart) < minTime) {
        strcpy(errMsg, "Gecmis tarih veya mesai saati kalmadi (en erken 2 saat sonra)!");
        return 0;
    }
    if (mktime(&checkEnd) > maxTime) {
        strcpy(errMsg, "15 gun sinirini astiniz!");
        return 0;
    }
    return 1;
}

int getDoctorTimeSlots(const char *clinic, const char *doctor, int day, int month, int year, const char *dateStr, int slots[45], int status[45]) {
    int totalSlots = 0;
    for (int h = 8; h <= 11; h++) {
        int startM = (h == 8) ? 30 : 0;
        for (int m = startM; m < 60; m += 10) slots[totalSlots++] = h * 100 + m;
    }
    for (int h = 13; h <= 16; h++) {
        for (int m = 0; m < 60; m += 10) slots[totalSlots++] = h * 100 + m;
    }

    time_t now = time(NULL);
    struct tm nowTm = *localtime(&now);
    nowTm.tm_sec = 0;
    time_t cleanNow = mktime(&nowTm);
    time_t minTime = cleanNow + (2 * 3600);
    time_t maxTime = cleanNow + (15 * 24 * 3600);

    for (int i = 0; i < totalSlots; i++) {
        int isBooked = 0;
        for (int j = 0; j < appCount; j++) {
            if (strcmp(appointments[j].clinic, clinic) == 0 &&
                strcmp(appointments[j].doctor, doctor) == 0 &&
                strcmp(appointments[j].date, dateStr) == 0 &&
                appointments[j].timeSlot == slots[i]) {
                isBooked = 1;
                break;
            }
        }
        if (isBooked) {
            status[i] = 2; // DOLU
            continue;
        }
        struct tm apptTm = {0};
        apptTm.tm_mday = day; apptTm.tm_mon = month - 1; apptTm.tm_year = year - 1900;
        apptTm.tm_hour = slots[i] / 100; apptTm.tm_min = slots[i] % 100;
        apptTm.tm_isdst = -1;
        time_t apptTime = mktime(&apptTm);
        if (apptTime < minTime || apptTime > maxTime) status[i] = 1; // KAPALI
        else status[i] = 0; // BOS
    }
    return totalSlots;
}

static void savePatientsHelper(Patient *root, FILE *fp) {
    if (root != NULL) {
        savePatientsHelper(root->left, fp);
        fprintf(fp, "%d,%s,%d\n", root->id, root->name, root->age);
        savePatientsHelper(root->right, fp);
    }
}

void saveCSV(Patient *root) {
    FILE *fp = fopen("randevular.csv", "w");
    if (fp) {
        fprintf(fp, "RandevuID,HastaID,Poliklinik,Doktor,Tarih,Saat\n");
        for (int i = 0; i < appCount; i++) {
            fprintf(fp, "%d,%d,%s,%s,%s,%d\n",
                    appointments[i].appId, appointments[i].patientId,
                    appointments[i].clinic, appointments[i].doctor,
                    appointments[i].date, appointments[i].timeSlot);
        }
        fclose(fp);
    }

    FILE *fpPatients = fopen("hastalar.csv", "w");
    if (fpPatients) {
        fprintf(fpPatients, "HastaID,AdSoyad,Yas\n");
        savePatientsHelper(root, fpPatients);
        fclose(fpPatients);
    }
}

void loadCSV(Patient **patientRoot) {
    FILE *fp = fopen("randevular.csv", "r");
    if (fp) {
        char line[220];
        fgets(line, sizeof(line), fp);
        while (fgets(line, sizeof(line), fp)) {
            Appointment a;
            if (sscanf(line, "%d,%d,%59[^,],%59[^,],%14[^,],%d", &a.appId, &a.patientId, a.clinic, a.doctor, a.date, &a.timeSlot) == 6) {
                appointments[appCount++] = a;
            }
        }
        fclose(fp);
    }

    FILE *fpPatients = fopen("hastalar.csv", "r");
    if (fpPatients) {
        char line[128];
        fgets(line, sizeof(line), fpPatients);
        while (fgets(line, sizeof(line), fpPatients)) {
            int id, age;
            char name[50];
            if (sscanf(line, "%d,%49[^,],%d", &id, name, &age) == 3) {
                *patientRoot = insertAVL(*patientRoot, id, name, age);
            }
        }
        fclose(fpPatients);
    }
}
