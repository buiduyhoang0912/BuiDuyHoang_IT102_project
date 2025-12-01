#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

struct Patient {
    char patientId[10];
    char name[50];
    char phone[15];
    double debt;
    int visitDays;
};

struct Record {
    char recordId[10];   
    char patientId[10];   
    char visitDate[20];   
    char status[20];     
};


struct Record dsRecord[100];
int soRecord = 0;

struct Patient patientList[100];
int patientCount = 0;

struct Patient dischargedList[100];
int dischargedCount = 0;

int isNumber(const char s[]) {
    size_t len = strlen(s);
    if (len == 0) return 0;
    for (size_t i = 0; i < len; i++) {
        if (s[i] < '0' || s[i] > '9') return 0;
    }
    return 1;
}

int isValidNumberString(const char s[]) {
    int len = strlen(s);
    if (len == 0) return 0;
    int dotCount = 0;
    for (int i = 0; i < len; i++) {
        if (s[i] == '.') {
            dotCount++;
            if (dotCount > 1) return 0;
            if (i == 0 || i == len - 1) return 0;
        } else if (s[i] < '0' || s[i] > '9') {
            return 0;
        }
    }
    return 1;
}

int patientIdExists(const char id[]) {
    for (int i = 0; i < patientCount; i++) {
        if (strcmp(patientList[i].patientId, id) == 0) return 1;
    }
    return 0;
}

int phoneExists(const char phone[]) {
    for (int i = 0; i < patientCount; i++) {
        if (strcmp(patientList[i].phone, phone) == 0) return 1;
    }
    return 0;
}

int dischargedExists(const char id[]) {
    for (int i = 0; i < dischargedCount; i++) {
        if (strcmp(dischargedList[i].patientId, id) == 0) return 1;
    }
    return 0;
}

void trimSpaces(char *str) {
    int i = 0, j = 0;
    int len = strlen(str);
    int spaceFlag = 0;

    while (str[i] == ' ') i++;

    for (; i < len; i++) {
        if (str[i] != ' ') {
            str[j++] = str[i];
            spaceFlag = 0;
        } else {
            if (spaceFlag == 0) {
                str[j++] = ' ';
                spaceFlag = 1;
            }
        }
    }

    if (j > 0 && str[j-1] == ' ') j--;
    str[j] = '\0';
}

void inputString(char *str, char message[], int size) {
    do {
        printf("%s: ", message);
        if (fgets(str, size, stdin) == NULL) {
            str[0] = '\0';
        } else {
            str[strcspn(str, "\n")] = '\0';
        }
        trimSpaces(str);
        if (strlen(str) == 0) {
            printf("Khong duoc de trong! Nhap lai.\n");
        }
    } while (strlen(str) == 0);
}

void toLowerCase(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

void addPatient() {
    if (patientCount >= 100) {
        printf("Danh sach da day!\n");
        return;
    }

    struct Patient p;

    do {
        inputString(p.patientId, "Nhap ma benh nhan", sizeof(p.patientId));
        if (!isNumber(p.patientId)) {
            printf("Ma benh nhan khong hop le! Chi duoc nhap so.\n");
            continue;
        }
        if (patientIdExists(p.patientId)) {
            printf("Ma benh nhan da ton tai! Nhap lai.\n");
            continue;
        }
        break;
    } while (1);

    do {
        inputString(p.name, "Nhap ten benh nhan", sizeof(p.name));
        int valid = 1;
        for (int i = 0; p.name[i] != '\0'; i++) {
            if (!isalpha(p.name[i]) && p.name[i] != ' ') {
                valid = 0;
                printf("Ten chi duoc chua chu cai va khoang trang!\n");
                break;
            }
        }
        if (valid) break;
    } while (1);

    toLowerCase(p.name);

    do {
        inputString(p.phone, "Nhap so dien thoai (10 chu so)", sizeof(p.phone));
        if (strlen(p.phone) != 10 || !isNumber(p.phone)) {
            printf("So dien thoai khong hop le! Nhap lai.\n");
            continue;
        }
        if (phoneExists(p.phone)) {
            printf("So dien thoai da ton tai! Nhap lai.\n");
            continue;
        }
        break;
    } while (1);

    do {
        char buffer[50];
        inputString(buffer, "Nhap cong no ban dau", sizeof(buffer));
        if (!isValidNumberString(buffer)) {
            printf("Gia tri khong hop le! Chi nhap so hoac so thuc (1 dau cham). Nhap lai.\n");
            continue;
        }
        p.debt = atof(buffer);
        if (p.debt < 0) {
            printf("Cong no khong duoc am! Nhap lai.\n");
            continue;
        }
        break;
    } while (1);

    p.visitDays = 0;
    patientList[patientCount++] = p;

    printf("Them benh nhan thanh cong!\n");
}

void updatePatient() {
    char id[10];
    int index;

    do {
        inputString(id, "Nhap ma benh nhan can xuat vien (0 de huy)", sizeof(id));
        if (scanf("%9s", id) != 1) {
            id[0] = '\0';
        }
        getchar();
        
        if (strcmp(id, "0") == 0) {
            printf("Huy thao tac cap nhat.\n");
            return;
        }
        if (dischargedExists(id)) {
            printf("Khong the cap nhat! Benh nhan da xuat vien.\n");
            continue;
        }

        index = -1;
        for (int i = 0; i < patientCount; i++) {
            if (strcmp(patientList[i].patientId, id) == 0) {
                index = i;
                break;
            }
        }

        if (index == -1) {
            printf("Khong tim thay benh nhan! Nhap lai.\n");
        }
    } while (index == -1);

    int choice;
    do {
        printf("\n*** Thong tin hien tai cua benh nhan %s (ID: %s) ***\n",
               patientList[index].name, patientList[index].patientId);
        printf("1. Ten: %s\n", patientList[index].name);
        printf("2. SDT: %s\n", patientList[index].phone);
        printf("3. Cong no: %.2f\n", patientList[index].debt);
        printf("0. Quay lai menu\n");
        printf("Chon thong tin muon cap nhat: ");

        if (scanf("%d", &choice) != 1 || choice < 0 || choice > 3) {
            printf("Lua chon khong hop le! Nhap lai.\n");
            while(getchar() != '\n');
            continue;
        }
        getchar();

        switch(choice) {
           case 1: {
               char newName[50];
               do {
                   printf("Nhap ten moi: ");
                   if (fgets(newName, sizeof(newName), stdin) == NULL) newName[0] = '\0';
                   newName[strcspn(newName, "\n")] = '\0';
                   trimSpaces(newName);

                   if (strlen(newName) == 0) {
                       printf("Ten khong duoc de trong! Nhap lai.\n");
                       continue;
                   }

                   int valid = 1;
                   for (int i = 0; newName[i] != '\0'; i++) {
                       if (!isalpha(newName[i]) && newName[i] != ' ') {
                           valid = 0;
                           printf("Ten chi duoc chua chu cai va khoang trang!\n");
                           break;
                       }
                   }
                   if (valid) break;
               } while (1);

               toLowerCase(newName);
               strcpy(patientList[index].name, newName);
               printf("Cap nhat ten thanh cong!\n");
               break;
           }

           case 2: {
               char newPhone[15];
               do {
                   printf("Nhap SDT moi: ");
                   if (fgets(newPhone, sizeof(newPhone), stdin) == NULL) newPhone[0] = '\0';
                   newPhone[strcspn(newPhone, "\n")] = '\0';
                   if (strlen(newPhone) != 10 || !isNumber(newPhone)) {
                       printf("SDT khong hop le! Phai la 10 chu so. Nhap lai.\n");
                       continue;
                   }
                   int exists = 0;
                   for (int i = 0; i < patientCount; i++) {
                       if (strcmp(patientList[i].phone, newPhone) == 0 && i != index) {
                           exists = 1;
                           break;
                       }
                   }
                   if (exists) {
                       printf("SDT da ton tai cho benh nhan khac! Nhap lai.\n");
                   } else break;
               } while(1);
               strcpy(patientList[index].phone, newPhone);
               printf("Cap nhat SDT thanh cong!\n");
               break;
           }

           case 3: {
               double newDebt;
               do {
                   printf("Nhap cong no moi: ");
                   if (scanf("%lf", &newDebt) != 1 || newDebt < 0) {
                       printf("Gia tri khong hop le! Nhap lai.\n");
                       while(getchar() != '\n');
                   } else break;
               } while(1);
               getchar();
               patientList[index].debt = newDebt;
               printf("Cap nhat cong no thanh cong!\n");
               break;
           }

           case 0:
               printf("Ket thuc cap nhat.\n");
               break;
        }
    } while(choice != 0);
}


void dischargePatient() {
    char id[10];
    int index;
    do {
        inputString(id, "Nhap ma benh nhan can xuat vien (0 de huy)", sizeof(id));
        if (strcmp(id, "0") == 0) return;
        if (dischargedExists(id)) {
            printf("Benh nhan da xuat vien!\n");
            continue;
        }
        index = -1;
        for (int i = 0; i < patientCount; i++) {
            if (strcmp(patientList[i].patientId, id) == 0) {
                index = i;
                break;
            }
        }
        if (index == -1) {
            printf("Khong tim thay benh nhan! Nhap lai.\n");
        } else break;
    } while(1);

    if (patientList[index].debt > 0) {
        printf("Benh nhan con %.2f cong no! Khong the xuat vien.\n", patientList[index].debt);
        return;
    }

    dischargedList[dischargedCount++] = patientList[index];
    for (int i = index; i < patientCount - 1; i++) {
        patientList[i] = patientList[i+1];
    }
    patientCount--;
    printf("Benh nhan da xuat vien thanh cong!\n");
}


void displayList() {
    if (patientCount == 0) {
        printf("Danh sach hien tai trong!\n");
        return;
    }

    int perPage = 2;
    int totalPage = (patientCount + perPage - 1) / perPage;
    int page = 1;
    char input[10];

    while(1) {

        int start = (page - 1) * perPage;
        int end = start + perPage;
        if (end > patientCount) end = patientCount;

        printf("\n===== TRANG %d / %d =====\n", page, totalPage);
        printf("%-10s %-25s %-15s %-10s %-10s\n",
               "MaBN", "Ten", "SDT", "CongNo", "SoKham");
        printf("----------------------------------------------------------------------------\n");

        for (int i = start; i < end; i++) {
            printf("%-10s %-25s %-15s %-10.2lf %-10d\n",
                   patientList[i].patientId,
                   patientList[i].name,
                   patientList[i].phone,
                   patientList[i].debt,
                   patientList[i].visitDays);
        }
        printf("----------------------------------------------------------------------------\n");

        printf("N = Trang sau | P = Trang truoc | E = Thoat | So bat ky = Nhay den trang\n");
        printf("Lua chon: ");

        if (fgets(input, sizeof(input), stdin) == NULL) input[0] = '\0';

        if (strlen(input) == 2) {
            char c = toupper((unsigned char)input[0]);

            if (c == 'N') {
                if (page < totalPage) page++;
                else printf("Ban dang o trang cuoi!\n");
                continue;
            }
            else if (c == 'P') {
                if (page > 1) page--;
                else printf("Ban dang o trang dau!\n");
                continue;
            }
            else if (c == 'E') {
                printf("Thoat hien thi danh sach!\n");
                break;
            }
        }

        int jump = atoi(input);
        if (jump >= 1 && jump <= totalPage) {
            page = jump;
        } else {
            printf("Trang khong hop le! (1 - %d)\n", totalPage);
        }
    }
}


void PatientSearch() {
    char key[50];
    char number[10];
    int found;

    do {
        found = 0;
        printf("Nhap ten benh nhan (co the bo trong): ");
        if (fgets(key, sizeof(key), stdin) == NULL) key[0] = '\0';
        key[strcspn(key, "\n")] = '\0';
        trimSpaces(key);

        printf("Nhap ID benh nhan (co the bo trong): ");
        if (fgets(number, sizeof(number), stdin) == NULL) number[0] = '\0';
        number[strcspn(number, "\n")] = '\0';
        trimSpaces(number);

        if (strlen(key) == 0 && strlen(number) == 0) {
            printf("Phai nhap ten hoac ID! Nhap lai.\n");
            continue;
        }

        int hasDigit = 0;
        for (int i = 0; key[i] != '\0'; i++) {
            if (isdigit(key[i])) {
                hasDigit = 1;
                break;
            }
        }
        if (hasDigit) {
            printf("Ten khong duoc chua so! Nhap lai.\n");
            continue;
        }

        toLowerCase(key);

        printf("\n%-10s %-25s %-15s %-10s %-10s\n",
               "MaBN", "Ten", "SDT", "CongNo", "SoKham");

        for (int i = 0; i < patientCount; i++) {
            char temp[50];
            strcpy(temp, patientList[i].name);
            toLowerCase(temp);

            if ((strlen(key) > 0 && strstr(temp, key) != NULL) ||
                (strlen(number) > 0 && strstr(patientList[i].patientId, number) != NULL)) {
                printf("%-10s %-25s %-15s %-10.2lf %-10d\n",
                       patientList[i].patientId,
                       patientList[i].name,
                       patientList[i].phone,
                       patientList[i].debt,
                       patientList[i].visitDays);
                found = 1;
            }
        }

        if (!found) {
            printf("Khong tim thay ket qua! Moi ban nhap lai.\n");
        }

    } while (!found);
}


void sort() {
    if (patientCount == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    int choice;
    char buffer[100];

    while (1) {
        printf("Chon kieu sap xep (1 - Tang, 2 - Giam): ");

        if (!fgets(buffer, sizeof(buffer), stdin)) {
            printf("Nhap loi!\n");
            continue;
        }

        buffer[strcspn(buffer, "\n")] = 0;

        int empty = 1;
        for (int i = 0; buffer[i]; i++) {
            if (!isspace(buffer[i])) {
                empty = 0;
                break;
            }
        }
        if (empty) {
            printf("Khong duoc de trong hay chi nhap khoang trang!\n");
            continue;
        }

        int valid = 1;
        for (int i = 0; buffer[i]; i++) {
            if (!isdigit(buffer[i])) {
                valid = 0;
                break;
            }
        }
        if (!valid) {
            printf("Nhap sai! Chi duoc nhap 1 hoac 2.\n");
            continue;
        }

        choice = atoi(buffer);
        if (choice != 1 && choice != 2) {
            printf("Chi duoc nhap 1 hoac 2.\n");
            continue;
        }

        break; 
    }

    for (int i = 0; i < patientCount - 1; i++) {
        for (int j = 0; j < patientCount - i - 1; j++) {
            if ((choice == 1 && patientList[j].debt > patientList[j + 1].debt) ||
                (choice == 2 && patientList[j].debt < patientList[j + 1].debt)) {
                struct Patient temp = patientList[j];
                patientList[j] = patientList[j + 1];
                patientList[j + 1] = temp;
            }
        }
    }

    printf("Da sap xep thanh cong!\n");
    displayList();
}

int isLeapYear(int year) {
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

int validDate(int d, int m, int y) {
    if (y < 1 || m < 1 || m > 12 || d < 1) return 0;

    int daysInMonth;

    switch (m) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            daysInMonth = 31;
            break;
        case 4: case 6: case 9: case 11:
            daysInMonth = 30;
            break;
        case 2:
            daysInMonth = isLeapYear(y) ? 29 : 28;
            break;
    }

    return d <= daysInMonth;
}


int hasRecordOnDate(const char* patientId, const char* date) {
    for (int i = 0; i < soRecord; i++) {
        if (strcmp(dsRecord[i].patientId, patientId) == 0 &&
            strcmp(dsRecord[i].visitDate, date) == 0) {
            return 1; 
        }
    }
    return 0; 
}

void RecordExamination() {
    if (patientCount == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    char ma[10];
    int index = -1;

    do {
        printf("Nhap ma benh nhan: ");
        fgets(ma, sizeof(ma), stdin);
        ma[strcspn(ma, "\n")] = '\0';
        trimSpaces(ma);

        if (strlen(ma) == 0) {
            printf("Khong duoc de trong! Nhap lai.\n");
            continue;
        }

        index = -1;
        for (int i = 0; i < patientCount; i++) {
            if (strcmp(patientList[i].patientId, ma) == 0) {
                index = i;
                break;
            }
        }

        if (index == -1) {
            printf("Khong tim thay benh nhan! Nhap lai.\n");
        }
    } while (index == -1);

    char date[20];
    int d, m, y;
    while (1) {
        printf("Nhap ngay kham (dd/mm/yyyy): ");
        fgets(date, sizeof(date), stdin);
        date[strcspn(date, "\n")] = '\0';
        trimSpaces(date);

        if (strlen(date) == 0) {
            printf("Khong duoc de trong! Nhap lai.\n");
            continue;
        }

        if (sscanf(date, "%d/%d/%d", &d, &m, &y) != 3) {
            printf("Dinh dang khong hop le! Nhap lai (dd/mm/yyyy).\n");
            continue;
        }

        if (!validDate(d, m, y)) {
            printf("Ngay thang nam khong hop le! Nhap lai.\n");
            continue;
        }

        if (hasRecordOnDate(ma, date)) {
            printf("Benh nhan da co lich kham vao ngay %s! Nhap ngay khac.\n", date);
            continue;
        }

        break;
    }


    char status[50];
    do {
        printf("Nhap trang thai kham: ");
        fgets(status, sizeof(status), stdin);
        status[strcspn(status, "\n")] = '\0';
        trimSpaces(status);

        if (strlen(status) == 0 ) {
            printf("Trang thai khong duoc de trong! Nhap lai.\n");
        } else break;
    } while (1);

    struct Record r;
    sprintf(r.recordId, "REC%03d", soRecord + 1);
    strcpy(r.patientId, ma);
    strcpy(r.visitDate, date);
    strcpy(r.status, status);

    dsRecord[soRecord++] = r;
    patientList[index].visitDays++;

    printf("Da ghi nhan thanh cong!\n");
    printf("Benh nhan %s da duoc ghi nhan vao ngay %s voi trang thai: %s.\n",
           patientList[index].name, date, status);
}



void SeeHistory() { 
    char ma[10];
    int exist;

    if (patientCount == 0) {
        printf("Danh sach rong!\n");
        return;
    }

   
    do {
        printf("Nhap ma benh nhan: ");
        fgets(ma, sizeof(ma), stdin);
        ma[strcspn(ma, "\n")] = '\0'; 

        if (strlen(ma) == 0) {
            printf("Khong duoc de trong! Nhap lai.\n");
            exist = 0;
            continue;
        }

        exist = 0;
        for (int i = 0; i < patientCount; i++) {
            if (strcmp(patientList[i].patientId, ma) == 0) {
                exist = 1;
                break;
            }
        }

        if (!exist) {
            printf("Ma benh nhan khong ton tai! Nhap lai.\n");
        }

    } while (!exist);

    printf("\n===== LICH SU KHAM BENH CUA %s =====\n", ma);

    int found = 0;

    for (int i = 0; i < soRecord; i++) {
        if (strcmp(dsRecord[i].patientId, ma) == 0) { 
            printf("%s - %s - %s\n",
                   dsRecord[i].recordId,
                   dsRecord[i].visitDate,
                   dsRecord[i].status);
            found = 1;
        }
    }

    if (!found) {
        printf("Khong co lich su kham nao.\n");
    }

    printf("====================================\n");
}

int main() {
    int mainChoice;
    char input[20];

    do {
        printf("\n========== CHUONG TRINH QUAN LY BENH NHAN ==========\n");
        printf("1. Quan ly ho so benh nhan\n");
        printf("2. Quan ly kham benh\n");
        printf("0. Thoat\n");
        printf("====================================================\n");

        while (1) {
            printf("Chon chuc nang: ");
            if (fgets(input, sizeof(input), stdin) == NULL) continue;

            int allSpace = 1;
            for (int i = 0; input[i] != '\0'; i++) {
                if (input[i] != ' ' && input[i] != '\n' && input[i] != '\t') {
                    allSpace = 0;
                    break;
                }
            }
            if (allSpace) {
                printf("Khong duoc de trong hoac chi nhap khoang trang!\n");
                continue;
            }

            int isNum = 1;
            for (int i = 0; input[i] != '\0'; i++) {
                if (input[i] == '\n') break;
                if (input[i] < '0' || input[i] > '9') {
                    isNum = 0;
                    break;
                }
            }
            if (!isNum) {
                printf("Nhap sai! Chi duoc nhap so.\n");
                continue;
            }

            mainChoice = atoi(input);
            if (mainChoice < 0 || mainChoice > 2) {
                printf("Chi duoc nhap so tu 0 - 2!\n");
                continue;
            }
            break;
        }

        switch(mainChoice) {
            case 1: {
                int choice;
                char buf[20];
                do {
                    printf("\n===== QUAN LY HO SO BENH NHAN =====\n");
                    printf("1. Them benh nhan\n");
                    printf("2. Cap nhat benh nhan\n");
                    printf("3. Xuat vien benh nhan\n");
                    printf("4. Hien thi danh sach hien tai\n");
                    printf("5. Tim kiem benh nhan\n");
                    printf("6. Sap xep (Cong no)\n");
                    printf("0. Quay lai menu chinh\n");
                    printf("===================================\n");

                    while (1) {
                        printf("Chon: ");
                        if (!fgets(buf, sizeof(buf), stdin)) continue;
                        if (strlen(buf) <= 1) continue;
                        choice = atoi(buf);
                        if (choice < 0 || choice > 6) {
                            printf("Chi duoc nhap so tu 0 - 6!\n");
                            continue;
                        }
                        break;
                    }

                    switch(choice) {
                        case 1: addPatient(); break;
                        case 2: updatePatient(); break;
                        case 3: dischargePatient(); break;
                        case 4: displayList(); break;
                        case 5: PatientSearch(); break;
                        case 6: sort(); break;
                        case 0: printf("Quay lai menu chinh.\n"); break;
                    }
                } while(choice != 0);
                break;
            }

            case 2: {
                int choice;
                char buf[20];
                do {
                    printf("\n===== QUAN LY KHAM BENH =====\n");
                    printf("7. Ghi nhan kham benh\n");
                    printf("8. Xem lich su kham\n");
                    printf("0. Quay lai menu chinh\n");
                    printf("===================================\n");

                    while (1) {
                        printf("Chon: ");
                        if (!fgets(buf, sizeof(buf), stdin)) continue;
                        if (strlen(buf) <= 1) continue;
                        choice = atoi(buf);
                        if (choice != 7 && choice != 8 && choice != 0) {
                            printf("Chi duoc nhap 7, 8 hoac 0!\n");
                            continue;
                        }
                        break;
                    }

                    switch(choice) {
                        case 7: RecordExamination(); break;
                        case 8: SeeHistory(); break;
                        case 0: printf("Quay lai menu chinh.\n"); break;
                    }
                } while(choice != 0);
                break;
            }

            case 0:
                printf("Thoat chuong trinh.\n");
                break;
        }

    } while(mainChoice != 0);

    return 0;
}


