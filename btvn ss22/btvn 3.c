#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    int ngay;
    int thang;
    int nam;
} NgaySinh;

typedef struct {
    char maSV[20];
    char hoTen[50];
    NgaySinh ngaySinh;
    char diaChi[100];
    char dienThoai[15];
} SinhVien;

SinhVien ds[MAX];
int soLuong = 0;

void nhapSinhVien(SinhVien *sv) {
    getchar(); 
    printf("Nh?p m? SV: ");
    fgets(sv->maSV, sizeof(sv->maSV), stdin);
    sv->maSV[strcspn(sv->maSV, "\n")] = '\0';

    printf("Nh?p h? tên: ");
    fgets(sv->hoTen, sizeof(sv->hoTen), stdin);
    sv->hoTen[strcspn(sv->hoTen, "\n")] = '\0';

    printf("Nh?p ngày sinh (ngày tháng nãm): ");
    scanf("%d %d %d", &sv->ngaySinh.ngay, &sv->ngaySinh.thang, &sv->ngaySinh.nam);
    getchar();

    printf("Nh?p ð?a ch?: ");
    fgets(sv->diaChi, sizeof(sv->diaChi), stdin);
    sv->diaChi[strcspn(sv->diaChi, "\n")] = '\0';

    printf("Nh?p ði?n tho?i: ");
    fgets(sv->dienThoai, sizeof(sv->dienThoai), stdin);
    sv->dienThoai[strcspn(sv->dienThoai, "\n")] = '\0';
}

void hienThiSinhVien(SinhVien sv) {
    printf("M? SV: %s\n", sv.maSV);
    printf("H? tên: %s\n", sv.hoTen);
    printf("Ngày sinh: %02d/%02d/%04d\n", sv.ngaySinh.ngay, sv.ngaySinh.thang, sv.ngaySinh.nam);
    printf("Ð?a ch?: %s\n", sv.diaChi);
    printf("Ði?n tho?i: %s\n", sv.dienThoai);
    printf("-------------------------\n");
}

void hienThiDanhSach() {
    if (soLuong == 0) {
        printf("Danh sách tr?ng.\n");
        return;
    }
    for (int i = 0; i < soLuong; i++) {
        printf("Sinh viên %d:\n", i + 1);
        hienThiSinhVien(ds[i]);
    }
}

void themSinhVien() {
    if (soLuong >= MAX) {
        printf("Danh sách ð? ð?y!\n");
        return;
    }
    SinhVien sv;
    nhapSinhVien(&sv);
    ds[soLuong++] = sv;
    printf("Ð? thêm sinh viên!\n");
}

void xoaSinhVien() {
    char ma[20];
    getchar();
    printf("Nh?p m? SV c?n xóa: ");
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = '\0';

    int found = -1;
    for (int i = 0; i < soLuong; i++) {
        if (strcmp(ds[i].maSV, ma) == 0) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        printf("Không t?m th?y sinh viên có m? %s.\n", ma);
        return;
    }
    for (int i = found; i < soLuong - 1; i++) {
        ds[i] = ds[i + 1];
    }
    soLuong--;
    printf("Ð? xóa sinh viên có m? %s.\n", ma);
}

void capNhatSinhVien() {
    char ma[20];
    getchar();
    printf("Nh?p m? SV c?n c?p nh?t: ");
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = '\0';

    int found = -1;
    for (int i = 0; i < soLuong; i++) {
        if (strcmp(ds[i].maSV, ma) == 0) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        printf("Không t?m th?y sinh viên có m? %s.\n", ma);
        return;
    }
    printf("Nh?p thông tin m?i cho sinh viên:\n");
    nhapSinhVien(&ds[found]);
    printf("Ð? c?p nh?t!\n");
}

void sapXepTheoTen() {
    for (int i = 0; i < soLuong - 1; i++) {
        for (int j = i + 1; j < soLuong; j++) {
            if (strcmp(ds[i].hoTen, ds[j].hoTen) > 0) {
                SinhVien temp = ds[i];
                ds[i] = ds[j];
                ds[j] = temp;
            }
        }
    }
    printf("Ð? s?p x?p danh sách theo h? tên.\n");
}

void timKiemSinhVien() {
    char ma[20];
    getchar();
    printf("Nh?p m? SV c?n t?m: ");
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = '\0';

    int found = -1;
    for (int i = 0; i < soLuong; i++) {
        if (strcmp(ds[i].maSV, ma) == 0) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        printf("Không t?m th?y sinh viên có m? %s.\n", ma);
    } else {
        printf("Thông tin sinh viên:\n");
        hienThiSinhVien(ds[found]);
    }
}

int main() {
    int choice;
    do {
        printf("\n===== MENU =====\n");
        printf("1. Nh?p thông tin sinh viên\n");
        printf("2. Hi?n th? thông tin sinh viên\n");
        printf("3. Thêm sinh viên vào cu?i danh sách\n");
        printf("4. Xóa sinh viên theo m? sinh viên\n");
        printf("5. C?p nh?t thông tin sinh viên theo m? sinh viên\n");
        printf("6. S?p x?p sinh viên theo h? tên (A-Z)\n");
        printf("7. T?m ki?m sinh viên theo m? sinh viên\n");
        printf("0. Thoát\n");
        printf("Ch?n: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                if (soLuong < MAX) {
                    nhapSinhVien(&ds[soLuong++]);
                } else {
                    printf("Danh sách ð? ð?y!\n");
                }
                break;
            }
            case 2: hienThiDanhSach(); break;
            case 3: themSinhVien(); break;
            case 4: xoaSinhVien(); break;
            case 5: capNhatSinhVien(); break;
            case 6: sapXepTheoTen(); break;
            case 7: timKiemSinhVien(); break;
            case 0: printf("Thoát chýõng tr?nh.\n"); break;
            default: printf("L?a ch?n không h?p l?!\n");
        }
    } while (choice != 0);

    return 0;
}v 
