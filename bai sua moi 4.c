#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX 100

typedef struct {
    char id[20];
    char name[50];
    char unit[20];
    int qty;
    int status; // 1 = c?n, 0 = khóa
} Product;

Product products[MAX];
int n = 0;

void trim(char *str) {
    char *end;
    while(isspace((unsigned char)*str)) str++;
    if(*str == 0) { str[0] = 0; return; }
    end = str + strlen(str) - 1;
    while(end > str && isspace((unsigned char)*end)) end--;
    *(end+1) = 0;
}

int getNumber(char suggest[], int min, int max) {
    char string[100];
    int value;
    do {
        printf("%s (tu %d den %d): ", suggest, min, max);
        if (!fgets(string, sizeof(string), stdin)) return min;
        string[strcspn(string, "\n")] = 0;
        if (string[0] == '\0') {
            printf("Vui long khong de trong.\n");
            continue;
        }
        value = atoi(string);
        if (value < min || value > max) {
            printf("Gia tri phai nam trong khoang %d - %d.\n", min, max);
            continue;
        }
        return value;
    } while(1);
}

void inputNonEmptyString(char str[], int size, const char *msg) {
    do {
        printf("%s", msg);
        if(fgets(str, size, stdin) != NULL) {
            str[strcspn(str, "\n")] = 0;
            trim(str);
        }
        if(strlen(str) == 0) {
            printf("Khong duoc de trong. Vui long nhap lai!\n");
        }
    } while(strlen(str) == 0);
}

void inputAlpha(char str[], int size, const char *msg) {
    int valid, i;
    do {
        valid = 1;
        inputNonEmptyString(str, size, msg);
        for(i = 0; i < (int)strlen(str); i++) {
            if(!isalpha((unsigned char)str[i]) && !isspace((unsigned char)str[i])) {
                printf("Chi duoc nhap chu va khoang trang. Vui long nhap lai!\n");
                valid = 0;
                break;
            }
        }
    } while(!valid);
}

int inputInt(const char *msg) {
    int value;
    char term;
    while(1) {
        printf("%s", msg);
        if(scanf("%d%c", &value, &term) != 2 || term != '\n') {
            printf("Vui long nhap so hop le!\n");
            while(getchar() != '\n');
        } else {
            return value;
        }
    }
}

int findIndex(char x[]) {
    int i;
    for(i = 0; i < n; i++)
        if(strcmp(products[i].id, x) == 0) return i;
    return -1;
}

void addProduct() {
    if(n >= MAX) { printf("Danh sach day!\n"); return; }

    char x[20];
    inputNonEmptyString(x, 20, "Nhap ID: ");
    if(findIndex(x) != -1) { printf("ID bi trung!\n"); return; }

    strcpy(products[n].id, x);
    inputAlpha(products[n].name, 50, "Nhap ten: ");
    inputNonEmptyString(products[n].unit, 20, "Nhap don vi: ");
    products[n].qty = inputInt("Nhap so luong: ");
    products[n].status = 1;
    n++;

    printf("Them thanh cong!\n");
}

void updateProduct() {
    if(n == 0) { 
        printf("Danh sach rong! Khong co san pham de cap nhat.\n"); 
        return; 
    }

    char x[20];
    inputNonEmptyString(x, 20, "Nhap ID can sua: ");
    int pos = findIndex(x);
    if(pos == -1) { 
        printf("Khong tim thay!\n"); 
        return; 
    }

    inputAlpha(products[pos].name, 50, "Nhap ten moi: ");
    inputNonEmptyString(products[pos].unit, 20, "Nhap don vi moi: ");
    products[pos].qty = inputInt("Nhap so luong moi: ");

    printf("Cap nhat thanh cong!\n");
}

void lockProduct() {
    char x[20];
    inputNonEmptyString(x, 20, "Nhap ID can khoa: ");
    int pos = findIndex(x);
    if(pos == -1) { printf("Khong tim thay!\n"); return; }

    products[pos].status = 0;
    printf("Da khoa thanh cong!\n");
}

void unlockProduct() {
    char x[20];
    inputNonEmptyString(x, 20, "Nhap ID can mo khoa: ");
    int pos = findIndex(x);
    if(pos == -1) { printf("Khong tim thay!\n"); return; }
    if(products[pos].status == 1) { printf("San pham dang o trang thai 'Con'.\n"); return; }

    products[pos].status = 1;
    printf("Da mo khoa thanh cong!\n");
}

void deleteProduct() {
    char x[20];
    inputNonEmptyString(x, 20, "Nhap ID can xoa: ");
    int pos = findIndex(x);
    if(pos == -1) { printf("Khong tim thay!\n"); return; }

    int i;
    for(i = pos; i < n-1; i++) {
        products[i] = products[i+1];
    }
    n--;
    printf("Da xoa thanh cong!\n");
}

void searchProduct() {
    char key[50];
    inputNonEmptyString(key, 50, "Nhap ten hoac ID: ");
    int found = 0, i;

    for(i = 0; i < n; i++) {
        if(strstr(products[i].name, key) != NULL || strcmp(products[i].id, key) == 0) {
            printf("%s - %s - %s - %d - %s\n",
                   products[i].id, products[i].name, products[i].unit, products[i].qty,
                   products[i].status ? "Con" : "Khoa");
            found = 1;
        }
    }
    if(!found) printf("Khong tim thay!\n");
}
void searchByName() {
    char key[50];
    inputNonEmptyString(key, 50, "Nhap ten can tim: ");
    int found = 0, i;

    for(i = 0; i < n; i++) {
        if(strstr(products[i].name, key) != NULL) {
            printf("%s - %s - %s - %d - %s\n",
                   products[i].id, products[i].name, products[i].unit, products[i].qty,
                   products[i].status ? "Con" : "Khoa");
            found = 1;
        }
    }
    if(!found) printf("Khong tim thay san pham co ten phu hop!\n");
}

void printList() {
    int i;
    if(n == 0) { printf("Danh sach rong!\n"); return; }

    printf("\nID       | Ten            | Don vi  | SL  | Trang thai\n");
    for(i = 0; i < n; i++)
        printf("%-8s %-15s %-8s %-4d %s\n",
               products[i].id, products[i].name, products[i].unit, products[i].qty,
               products[i].status ? "Con" : "Khoa");
}

void sortByName() {
    int i, j;
    for(i = 0; i < n-1; i++) {
        for(j = i+1; j < n; j++) {
            if(strcmp(products[i].name, products[j].name) > 0) {
                Product tmp = products[i];
                products[i] = products[j];
                products[j] = tmp;
            }
        }
    }
    printf("Sap xep thanh cong!\n");
}

void tranProduct() {
    char x[20];
    int pos;
    inputNonEmptyString(x, 20, "Nhap ID: ");
    pos = findIndex(x);
    if(pos == -1) { printf("Khong tim thay!\n"); return; }
    if(products[pos].status == 0) { printf("San pham da khoa!\n"); return; }

    int type = inputInt("1. Nhap | 2. Xuat: ");
    int amount = inputInt("Nhap so luong: ");

    if(type == 1) products[pos].qty += amount;
    else if(type == 2) {
        if(amount > products[pos].qty) { printf("Khong du hang!\n"); return; }
        products[pos].qty -= amount;
    } else {
        printf("Loai giao dich khong hop le!\n");
        return;
    }
    printf("Giao dich thanh cong!\n");
}

void valueData() {
    int i, totalQty = 0;
    if(n == 0) { printf("Danh sach rong!\n"); return; }
    for(i = 0; i < n; i++)
        if(products[i].status == 1) totalQty += products[i].qty;
    printf("Tong so luong hang hoa hien co: %d\n", totalQty);
}


int main() {
    int c;
    do {
        printf("||=============== MENU ================||\n");
        printf("||1. Them hang                         ||\n");
        printf("||2. Cap nhat                          ||\n");
        printf("||3. Khoa/mo khoa  hang                ||\n");
        printf("||4. Tim kiem                          ||\n");
        printf("||5. In danh sach                      ||\n");
        printf("||6. Sap xep theo ten                  ||\n");
        printf("||7. Nhap/Xuat hang                    ||\n");
        printf("||8. Tong so luong hang                ||\n");
        printf("||9. Thoat                             ||\n");
        printf("||*************************************||\n");
        c = getNumber("Chon", 1, 9);

        switch(c) {
            case 1: 
				addProduct(); 
				break;
            case 2: 
				updateProduct(); 
				break;
            case 3: {
        		int subChoice;
        		printf("1. Khoa hang\n");
       	 		printf("2. Mo khoa hang\n");
        		subChoice = getNumber("Chon", 1, 2);
        		if(subChoice == 1) lockProduct();
        		else unlockProduct();
        		break;
    		}
            case 4: {
  				int subChoice;
 				printf("1. Tim kiem theo ID hoac ten\n");
   				printf("2. Tim kiem chi theo ten\n");
  				subChoice = getNumber("Chon", 1, 2);

    			if(subChoice == 1) {
   			     searchProduct();
   				 } else {
   			     searchByName();
   			 }
   				 break;
			}

            case 5: {
  			  	if(n == 0) {
      		 	printf("Danh sach rong! Khong co san pham de in.\n");
		  		  } else {
		   	     printList();
		   		 }
		    	break;
			}
			case 6: {
			    if(n == 0) {
			        printf("Danh sach rong! Khong co san pham de sap xep.\n");
			    } else {
			        sortByName();
			    }
			    break;
			}

            case 7: 
				tranProduct(); 
				break;
            case 8: 
				valueData(); 
				break;
            case 9: 
				printf("Thoat!\n"); 
				break;
            default: 
				printf("Lua chon sai!\n");
        }
    } while(c != 9);

    return 0;
}

