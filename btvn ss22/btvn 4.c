#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    int ngay;
    int thang;
    int nam;
} NgayDat;

typedef struct {
    char maDH[20];
    char tenKH[50];
    NgayDat ngayDat;
    double tongTien;
    char trangThai[20]; 
} DonHang;

DonHang ds[MAX];
int soLuong = 0;

void nhapDonHang(DonHang *dh) {
    getchar();
    printf("Nh?p m? ðõn hàng: ");
    fgets(dh->maDH, sizeof(dh->maDH), stdin);
    dh->maDH[strcspn(dh->maDH, "\n")] = '\0';

    printf("Nh?p tên khách hàng: ");
    fgets(dh->tenKH, sizeof(dh->tenKH), stdin);
    dh->tenKH[strcspn(dh->tenKH, "\n")] = '\0';

    printf("Nh?p ngày ð?t hàng (ngày tháng nãm): ");
    scanf("%d %d %d", &dh->ngayDat.ngay, &dh->ngayDat.thang, &dh->ngayDat.nam);

    printf("Nh?p t?ng ti?n: ");
    scanf("%lf", &dh->tongTien);
    getchar();

    printf("Nh?p tr?ng thái (Ðang x? l?/Ð? giao/H?y): ");
    fgets(dh->trangThai, sizeof(dh->trangThai), stdin);
    dh->trangThai[strcspn(dh->trangThai, "\n")] = '\0';
}

void hienThiDonHang(DonHang dh) {
    printf("M? ðõn hàng: %s\n", dh.maDH);
    printf("Tên khách hàng: %s\n", dh.tenKH);
    printf("Ngày ð?t: %02d/%02d/%04d\n", dh.ngayDat.ngay, dh.ngayDat.thang, dh.ngayDat.nam);
    printf("T?ng ti?n: %.2lf\n", dh.tongTien);
    printf("Tr?ng thái: %s\n", dh.trangThai);
    printf("-------------------------\n");
}

void hienThiDanhSach() {
    if (soLuong == 0) {
        printf("Danh sách tr?ng.\n");
        return;
    }
    for (int i = 0; i < soLuong; i++) {
        printf("Ðõn hàng %d:\n", i + 1);
        hienThiDonHang(ds[i]);
    }
}

void themDonHang() {
    if (soLuong >= MAX) {
        printf("Danh sách ð? ð?y!\n");
        return;
    }
    DonHang dh;
    nhapDonHang(&dh);
    ds[soLuong++] = dh;
    printf("Ð? thêm ðõn hàng!\n");
}

void capNhatTrangThai() {
    char ma[20];
    getchar();
    printf("Nh?p m? ðõn hàng c?n c?p nh?t: ");
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = '\0';

    int found = -1;
    for (int i = 0; i < soLuong; i++) {
        if (strcmp(ds[i].maDH, ma) == 0) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        printf("Không t?m th?y ðõn hàng có m? %s.\n", ma);
        return;
    }
    printf("Nh?p tr?ng thái m?i (Ðang x? l?/Ð? giao/H?y): ");
    fgets(ds[found].trangThai, sizeof(ds[found].trangThai), stdin);
    ds[found].trangThai[strcspn(ds[found].trangThai, "\n")] = '\0';
    printf("Ð? c?p nh?t tr?ng thái!\n");
}

void xoaDonHang() {
    char ma[20];
    getchar();
    printf("Nh?p m? ðõn hàng c?n xóa: ");
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = '\0';

    int found = -1;
    for (int i = 0; i < soLuong; i++) {
        if (strcmp(ds[i].maDH, ma) == 0) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        printf("Không t?m th?y ðõn hàng có m? %s.\n", ma);
        return;
    }
    for (int i = found; i < soLuong - 1; i++) {
        ds[i] = ds[i + 1];
    }
    soLuong--;
    printf("Ð? xóa ðõn hàng có m? %s.\n", ma);
}

void sapXepTheoTongTien(int tangDan) {
    for (int i = 0; i < soLuong - 1; i++) {
        for (int j = i + 1; j < soLuong; j++) {
            if ((tangDan && ds[i].tongTien > ds[j].tongTien) ||
                (!tangDan && ds[i].tongTien < ds[j].tongTien)) {
                DonHang temp = ds[i];
                ds[i] = ds[j];
                ds[j] = temp;
            }
        }
    }
    printf("Ð? s?p x?p danh sách theo t?ng ti?n %s.\n", tangDan ? "tãng d?n" : "gi?m d?n");
}

void timKiemDonHang() {
    char ma[20];
    getchar();
    printf("Nh?p m? ðõn hàng c?n t?m: ");
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = '\0';

    int found = -1;
    for (int i = 0; i < soLuong; i++) {
        if (strcmp(ds[i].maDH, ma) == 0) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        printf("Không t?m th?y ðõn hàng có m? %s.\n", ma);
    } else {
        printf("Thông tin ðõn hàng:\n");
        hienThiDonHang(ds[found]);
    }
}

int main() {
    int choice;
    do {
        printf("\n===== MENU =====\n");
        printf("1. Nh?p thông tin ðõn hàng\n");
        printf("2. Hi?n th? thông tin ðõn hàng\n");
        printf("3. C?p nh?t tr?ng thái ðõn hàng\n");
        printf("4. Xóa ðõn hàng theo m?\n");
        printf("5. S?p x?p ðõn hàng theo t?ng ti?n\n");
        printf("6. T?m ki?m ðõn hàng theo m?\n");
        printf("0. Thoát\n");
        printf("Ch?n: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: themDonHang(); break;
            case 2: hienThiDanhSach(); break;
            case 3: capNhatTrangThai(); break;
            case 4: xoaDonHang(); break;
            case 5: {
                int tangDan;
                printf("Ch?n 1 ð? s?p x?p tãng d?n, 0 ð? gi?m d?n: ");
                scanf("%d", &tangDan);
                sapXepTheoTongTien(tangDan);
                break;
            }
            case 6: timKiemDonHang(); break;
            case 0: printf("Thoát chýõng tr?nh.\n"); break;
            default: printf("L?a ch?n không h?p l?!\n");
        }
    } while (choice != 0);

    return 0;
}
