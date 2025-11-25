#include <stdio.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_BOOKINGS 100
#define PAGE_SIZE 10

struct Room{
	char roomId[5];
	int type;
	double price;
	int status;
};
struct Booking{
	char bookId[20];
	char room[5];
	char customerName[50];
	int days;
	double totalCost;
};
struct Room list[MAX_ROOMS] ={
	{"101",1,150000,0},
	{"201",2,250000,0},
	{"301",1,150000,0},
	{"301",1,150000,0},
	{"301",1,150000,0},
	{"301",1,150000,0},
	{"301",1,150000,0},
	{"301",1,150000,0},
	{"301",1,150000,0},
	{"301",1,150000,0},
	{"301",1,150000,0},
	{"301",1,150000,0},
};
int roomCount = 12;

struct Booking bookings[MAX_BOOKINGS];
int bookingCount = 0;

int findRoom(char roomId[]) {
    for (int i = 0; i < roomCount; i++) {
        if (strcmp(list[i].roomId, roomId) == 0) return i;
    }
    return -1;
}

void strip_newline(char s[]) {
    int n = strlen(s);
    if(n > 0 && s[n-1] == '\n') s[n-1] = '\0';
}

void printMenu();
void addRoom();
void updateRoom();
void lockRoom();
void showRooms();

// hàm main menu==================================================
void printMenu(){
		printf("\n+-------------------MENU--------------------+\n");
		printf("|1. Them phong moi                          |\n");
		printf("|2. Cap nhat phong                          |\n");
		printf("|3. Bao tri phong (khoa)                    |\n");
		printf("|4. Hien thi danh sach                      |\n");
		printf("|5. Tim kiem                                |\n");
		printf("|6. Sap xep danh sach phong (theo gia phong)|\n");
		printf("|7. Check-in (giao dich)                    |\n");
		printf("|8. Lich su thue                            |\n");
		printf("|9. Thoat MENU                              |\n");
		printf("+-------------------------------------------+\n");
	}
//f01 case 1 == thêm phòng ======================================
void addRoom(){
    printf("\n=== Them phong moi ===\n");
    while(1){
        char roomId[10];
        printf("Nhap so phong: ");
        if(fgets(roomId,sizeof(roomId),stdin)==NULL) continue;
        strip_newline(roomId);

        if(strlen(roomId)==0){
            printf("Phong khong duoc de trong! Nhap lai.\n");
            continue;
        }
        if(findRoom(roomId)!=-1){
            printf("Phong da ton tai! Nhap lai.\n");
            continue;
        }

        // Nhap loai phong
        while(1){
            int type;
            printf("Nhap loai phong (1-Don, 2-Doi): ");
            if(scanf("%d",&type)!=1){ while(getchar()!='\n'); type=0; }
            while(getchar()!='\n');
            if(type!=1 && type!=2){
                printf("Loai phong khong hop le! Nhap lai.\n");
            } else {
                // Nhap gia phong
                while(1){
                    double price;
                    printf("Nhap gia phong: ");
                    if(scanf("%lf",&price)!=1){ while(getchar()!='\n'); price=-1; }
                    while(getchar()!='\n');
                    if(price<=0) printf("Gia phong phai > 0! Nhap lai.\n");
                    else {
                        // Luu vao danh sach
                        strcpy(list[roomCount].roomId, roomId);
                        list[roomCount].type = type;
                        list[roomCount].price = price;
                        list[roomCount].status = 0;
                        roomCount++;
                        printf("Them phong thanh cong!\n");
                        return;
                    }
                }
            }
        }
    }
}

//f02 case2== câp nhat phong======================
void updateRoom(){
    printf("\n=== Cap nhat phong ===\n");
    while(1){
        char roomId[10];
        printf("Nhap so phong can cap nhat: ");
        if(fgets(roomId,sizeof(roomId),stdin)==NULL) continue;
        strip_newline(roomId);

        int idx = findRoom(roomId);
        if(idx==-1) {
            printf("Phong khong ton tai! Nhap lai.\n");
            continue;
        }

        // Loai phong moi
        while(1){
            int type;
            printf("Loai hien tai %d, nhap loai moi (1-Don,2-Doi): ",list[idx].type);
            if(scanf("%d",&type)!=1){ while(getchar()!='\n'); type=0; }
            while(getchar()!='\n');
            if(type!=1 && type!=2) printf("Loai phong khong hop le! Nhap lai.\n");
            else {
                // Gia moi
                while(1){
                    double price;
                    printf("Gia hien tai %.2f, nhap gia moi: ",list[idx].price);
                    if(scanf("%lf",&price)!=1){ while(getchar()!='\n'); price=-1; }
                    while(getchar()!='\n');
                    if(price<=0) printf("Gia phong phai > 0! Nhap lai.\n");
                    else {
                        list[idx].type = type;
                        list[idx].price = price;
                        printf("Cap nhat thanh cong!\n");
                        return;
                    }
                }
            }
        }
    }
}
//f03 case3== bao tri phong======================
void lockRoom(){
    printf("\n=== Bao tri phong ===\n");
    while(1){
        char roomId[10];
        printf("Nhap so phong: ");
        if(fgets(roomId,sizeof(roomId),stdin)==NULL) continue;
        strip_newline(roomId);

        int idx = findRoom(roomId);
        if(idx==-1) printf("Phong khong ton tai! Nhap lai.\n");
        else if(list[idx].status==1) printf("Phong dang co khach, khong the bao tri! Nhap lai.\n");
        else {
            list[idx].status=2;
            printf("Phong %s da bao tri!\n",roomId);
            return;
        }
    }
}
//f04 case4==hien thi danh sach======================
void showRooms(){
    if(roomCount==0){
        printf("Khong co phong nao!\n");
        return;
    }

    int page=0;
    char cmd;

    while(1){
        int start=page*PAGE_SIZE;
        int end=start+PAGE_SIZE;
        if(end>roomCount) end=roomCount;

        printf("\n=== Danh sach phong (Trang %d) ===\n",page+1);
        printf("STT | So Phong | Loai | Gia | Trang Thai\n");

        for(int i=start;i<end;i++){
            char *statusStr;
            if(list[i].status==0) statusStr="Trong";
            else if(list[i].status==1) statusStr="Dang o";
            else statusStr="Bao tri";

            printf("%3d | %8s | %4d | %.2f | %s\n",
                i+1, list[i].roomId, list[i].type, list[i].price, statusStr);
        }

        if(end==roomCount) break;

        printf("Nhap n de xem tiep!!! ");

        char buffer[10];
        if(fgets(buffer, sizeof(buffer), stdin) == NULL) continue;

        cmd = buffer[0];

        if(cmd=='n' || cmd=='N') {
            page++;
        } else {
            break;
        }
    }
}

//hàm main=================================
int main(){
	int choice;
	do{
		printMenu();
		printf("Moi ban nhap lua chon :");
		scanf("%d",&choice);
		switch(choice){
			case 1:
				addRoom();
				break;
			case 2:
				updateRoom();
				break;
			case 3:
				lockRoom();
				break;
			case 4:
				showRooms();
				break;
			case 5:
				break;
			case 6:
				break;
			case 7:
				break;
			case 8:
				break;
			case 9:
				printf("Thoat chuong trinh. ");
				break;
		}
	}while(choice!=9);
}

