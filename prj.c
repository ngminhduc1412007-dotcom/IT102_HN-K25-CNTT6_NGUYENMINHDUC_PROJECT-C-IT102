#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>
#define MAX 1000

struct Patient{
	char cardId[10];
	char name[50];
	char phone[15];
	double debt;
	int visitDays;
	int isDischarged; 
};

struct Record{
	char recId[20];
	char cardId[10];
	char date[20];
	char status[20];
};

struct Patient listPatient[MAX]={
	{"0001", "Nguyen Le Huy", "0987123456", 100, 10, 0},
	{"0002", "Tran Hai Nam Hung", "0912345876", 500, 1, 0},
	{"0003", "Do Duc Kien", "0987654123", 300, 30, 0},
};

struct Record listRecord[MAX]={
	{"rec0001", "0001", "01/11/2025", "Dang dieu tri"},
	{"rec0002", "0002", "05/06/2025", "Theo doi suc khoe"},
	{"rec0003", "0003", "10/12/2025", "Tai kham"},
};

void toLowerString(char str[]){
	for (int i = 0; str[i]; i++){
		str[i]=tolower(str[i]);
	}
}

void clearBuffer(){ 
    int c;
    while ((c = getchar()) != '\n'&&c != EOF);
}

int isLeap(int year){
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

int totalPatient = 3;
int totalRecord = 3;

void createNewPatient(struct Patient patient[]);
void updatePatientInfo(struct Patient patient[], struct Record record[]);
void dischargePatient(struct Patient patient[]);
void showCurrentPatient(struct Patient[]);
void searchPatient(struct Patient patient[]);
void softByDebt(struct Patient patient[]);
void createRecordMedicalCheck(struct Patient patient[], struct Record record[]);
void viewMedicalHistory(struct Patient patient[], struct Record record[]);

int main(){
	struct Patient patient[MAX];
	struct Record record[MAX];
	int choice;
	
	for(int i = 0; i < totalPatient; i++){
        patient[i] = listPatient[i];
    }
	for(int i = 0; i < totalRecord; i++){
        record[i] = listRecord[i];
    }
	while(1){
		printf ("\n");
		printf ("Chao mung ban den voi phan mem quan ly benh nhan!\n");
		printf ("\n");
		printf ("+===============QUAN LY BENH NHAN===============+\n");
		printf ("|1. Tiep nhan thong tin benh nhan               |\n");
		printf ("|2. Cap nhat thong tin benh nhan                |\n");
		printf ("|3. Xuat vien                                   |\n");
		printf ("|4. Hien thi danh sach benh nhan                |\n");
		printf ("|5. Tim kiem benh nhan                          |\n");
		printf ("|6. Sap xep danh sach benh nhan                 |\n");
		printf ("|7. Ghi nhan kham benh                          |\n");
		printf ("|8. Xem lich su kham benh                       |\n");
		printf ("|9. Thoat phan mem                              |\n");
		printf ("+===============================================+\n");
		printf ("\n");
		printf ("Vui long chon chuc nang: ");
		scanf ("%d", &choice);
		getchar();
	
		switch(choice){
			case 1:{
				createNewPatient(patient);
				break;
			}
			case 2:{
				updatePatientInfo(patient, record);
				break;
			}
			case 3:{
				dischargePatient(patient);
				break;
			}
			case 4:{
				showCurrentPatient(patient);
				break;
			}
			case 5:{
				searchPatient(patient);
				break;
			}
			case 6:{
				softByDebt(patient);
				break;
			}
			case 7:{
				createRecordMedicalCheck(patient, record);
				break;
			}
			case 8:{
				viewMedicalHistory(patient, record);
				break;
			}
			case 9:{
				printf ("Thoat phan mem...\n");
				printf ("Cam on ban da su dung phan mem cua chung toi!\n");
				break;
			}
			default:{
				printf ("Lua chon cua ban khong hop le! Vui long chon lai chuc nang\n");
				break;
			}
		}
	}
}

void createNewPatient(struct Patient patient[]){
    if (totalPatient >= MAX){
        printf ("Danh sach benh nhan da day!\n");
        return;
    }
    int validId;
    do {
        validId = 1;
        printf ("Ma ho so/CCCD: ");
        fgets (patient[totalPatient].cardId, sizeof(patient[totalPatient].cardId), stdin);
        patient[totalPatient].cardId[strcspn(patient[totalPatient].cardId, "\n")] = 0;

        if (strlen(patient[totalPatient].cardId) == 0){
            printf ("Ma ho so khong duoc de trong!\n");
            validId = 0;
            continue;
        }

        for (int i = 0; i < totalPatient; i++){
            if (strcmp(patient[i].cardId, patient[totalPatient].cardId) == 0){
                printf("Ma ho so bi trung!\n");
                validId = 0;
                break;
            }
        }
    } while (validId == 0);
    
    do{
        printf ("Ten benh nhan: ");
        fgets (patient[totalPatient].name, sizeof(patient[totalPatient].name), stdin);
        patient[totalPatient].name[strcspn(patient[totalPatient].name, "\n")] = 0;
        if (strlen(patient[totalPatient].name) == 0){
            printf ("Ten benh nhan khong duoc de trong!\n");
        }
    }while (strlen(patient[totalPatient].name) == 0);
    
    do{
        printf ("So dien thoai: ");
        fgets (patient[totalPatient].phone, sizeof(patient[totalPatient].phone), stdin);
        patient[totalPatient].phone[strcspn(patient[totalPatient].phone, "\n")] = 0;
        if (strlen(patient[totalPatient].phone) == 0){
            printf ("So dien thoai khong duoc de trong!\n");
        }
        else if (strlen(patient[totalPatient].phone) < 9){
            printf ("So dien thoai khong hop le!\n");
        }
    }while (strlen(patient[totalPatient].phone) < 9);
    
    do{
        printf ("Cong no ban dau: ");
        if (scanf ("%lf", &patient[totalPatient].debt) != 1 || patient[totalPatient].debt < 0){
            printf ("Cong no khong hop le!\n");
            clearBuffer();
            continue;
        }
        break;
    }while (1);
    
    do{
        printf ("So ngay dieu tri: ");
        if (scanf ("%d", &patient[totalPatient].visitDays) != 1 || patient[totalPatient].visitDays < 0){
            printf ("So ngay dieu tri khong hop le!\n");
            clearBuffer();
            continue;
        }
        break;
    }while (1);

    patient[totalPatient].isDischarged = 0;
    clearBuffer();
    totalPatient++;
    printf ("Tiep nhan benh nhan thanh cong\n");
}

void updatePatientInfo(struct Patient patient[], struct Record record[]){

	if (totalPatient == 0){
		printf ("Khong tim thay benh nhan!\n");
		return;
	}
		
	char searchCardId[10];
	printf ("Nhap ma ho so/CCCD cua benh nhan muon cap nhat thong tin: ");
	fgets (searchCardId, sizeof(searchCardId), stdin);
	searchCardId[strcspn(searchCardId, "\n")] = 0;
	
	int found = -1;
	for (int i = 0; i < totalPatient; i++){
		if (strcmp(patient[i].cardId, searchCardId) == 0){
			found = i;
			break;
		}
	}
	if (found == -1){
		printf ("Khong tim thay benh nhan!\n");
		return; 
	}
	if (patient[found].isDischarged == 1) {
        printf("Khong the cap nhat thong tin vi benh nhan da xuat vien!\n");
        return;
    }
    printf("+===============HIEN THI BENH NHAN===============+\n");
    printf("| Ma ho so/CCCD: %-32s|\n", patient[found].cardId);
    printf("| Ten benh nhan: %-32s|\n", patient[found].name);
    printf("| So dien thoai: %-32s|\n", patient[found].phone);
    printf("| Cong no: %-38lf|\n", patient[found].debt);
    printf("| So ngay dieu tri: %-29d|\n", patient[found].visitDays);
    printf("+================================================+\n");

    printf("Da tim thay benh nhan!\n\n");

    char newPhone[15];
    printf("Cap nhat so dien thoai moi: ");
    fgets(newPhone, sizeof(newPhone), stdin);
    newPhone[strcspn(newPhone, "\n")] = 0;

    if (strlen(newPhone) < 9) {
        printf("So dien thoai khong hop le!\n");
        return;
    }
    strcpy(patient[found].phone, newPhone);
    printf("Cap nhat so dien thoai moi thanh cong!\n");
    printf("+===========THONG TIN SAU KHI CAP NHAT===========+\n");
    printf("| Ma ho so/CCCD: %-32s|\n", patient[found].cardId);
    printf("| Ten benh nhan: %-32s|\n", patient[found].name);
    printf("| So dien thoai: %-32s|\n", newPhone);
    printf("| Cong no: %-38lf|\n", patient[found].debt);
    printf("| So ngay dieu tri: %-29d|\n", patient[found].visitDays);
    printf("+================================================+\n\n");
}

void dischargePatient(struct Patient patient[]){

	if (totalPatient == 0){
		printf ("Khong tim thay benh nhan!\n");
		return;
	}
	
	char searchCardId[10];
	printf ("Ma ho so/CCCD benh nhan can xuat vien: ");
	fgets(searchCardId, sizeof(searchCardId), stdin);
	searchCardId[strcspn(searchCardId, "\n")] = 0;
	
	int found = -1;
	for (int i = 0; i < totalPatient; i++){
		if (strcmp(patient[i].cardId, searchCardId)==0){
			found = i;
			break;
		}
	}
	
	if (found == -1){
		printf ("Khong co tim thay benh nhan trong danh sach!\n");
		return;
	}
	
	if (patient[found].isDischarged==1){
		printf ("Benh nhan da xuat vien!\n");
		return;
	}
	
	if (patient[found].debt > 0){
		printf ("Benh nhan con no cong can thanh toan!\n");
		printf ("+==========TIEN CONG CON NO==========+\n");
		printf ("| So tien con no la: %-16lf|\n", patient[found].debt);
		printf ("| Ban co muon xuat vien khong(Y/N)?  |\n");
		printf ("+====================================+\n");
		char confirm;
		printf ("Xac nhan cua ban: ");
		scanf ("%c", &confirm);
		clearBuffer();
		
		if (confirm == 'N' || confirm == 'n'){
			printf ("+============THONG TIN BENH NHAN XUAT VIEN============+\n");
		    printf ("| Ma ho so/CCCD: %-37s|\n", patient[found].cardId);
		    printf ("| Ten benh nhan: %-37s|\n", patient[found].name);
		    printf ("| So dien thoai: %-37s|\n", patient[found].phone);
		    printf ("| Cong no: %-43lf|\n", patient[found].debt);
		    printf ("| So ngay dieu tri: %-34d|\n", patient[found].visitDays);
		    printf ("| Trang thai: Chua xuat vien                          |\n");
		    printf ("+=====================================================+\n");
		    printf ("Benh nhan khong xuat vien!\n");
			return; 
		}
	}
	patient[found].isDischarged = 1;

    printf ("+============THONG TIN BENH NHAN XUAT VIEN============+\n");
    printf ("| Ma ho so/CCCD: %-37s|\n", patient[found].cardId);
	printf ("| Ten benh nhan: %-37s|\n", patient[found].name);
	printf ("| So dien thoai: %-37s|\n", patient[found].phone);
	printf ("| Cong no: %-43lf|\n", patient[found].debt);
	printf ("| So ngay dieu tri: %-34d|\n", patient[found].visitDays);
    printf ("| Trang thai: Da xuat vien                            |\n");
    printf ("+=====================================================+\n");
    printf ("Benh nhan da xuat vien thanh cong!\n");
}

void showCurrentPatient(struct Patient patient[]){

	if (totalPatient == 0){
		printf ("Khong co benh nhan nao trong danh sach!\n");
		return;
	}
	int pageSize = 2;
	int totalPage = (totalPatient + pageSize - 1) / pageSize;
	int curentPage = 0;

	while(1){
		printf ("+===============HIEN THI BENH NHAN===============+\n");
		int start = curentPage * pageSize;
		int end = start + pageSize;
		if (end > totalPatient){
			end = totalPatient;
		}
		for (int i = start; i < end; i++){
			printf ("|                                                |\n");
			printf ("| Ma ho so/CCCD: %-32s|\n", patient[i].cardId); 
			printf ("| Ten benh nhan: %-32s|\n", patient[i].name);
			printf ("| So dien thoai: %-32s|\n", patient[i].phone);
			
			if (patient[i].isDischarged==1){
				printf ("| Trang thai: Da xuat vien                       |\n");
				printf ("|                                                |\n");
			}else{
				printf ("| Cong no: %-38lf|\n", patient[i].debt);
				printf ("| So ngay dieu tri: %-29d|\n", patient[i].visitDays);
				printf ("| Trang thai: Chua xuat vien                     |\n");
				printf ("|                                                |\n");
			}
		}
		printf ("+===================TRANG %d/%d====================+\n", curentPage + 1, totalPage);
		char choice;
		printf ("P: trang truoc | N: trang sau | Q: thoat\n");
		printf ("Hay nhap lua chon cua ban: ");
		scanf (" %c", &choice);
		getchar();
		if (totalPage > 1){
			if (choice == 'P' || choice == 'p'){
				if (curentPage > 0){
					curentPage--;
				}
			}else if (choice == 'N' || choice == 'n'){
				if (curentPage < totalPage - 1){
					curentPage++;
				}
			}else if (choice == 'Q' || choice == 'q'){
				break;
			}
		}else{
			if (choice == 'Q' || choice == 'q'){
				break;
			}
		}
	}
}

void searchPatient(struct Patient patient[]){
    if (totalPatient == 0){
        printf ("Khong tim thay benh nhan!\n");
        return;
    }
    while(1){
        printf ("+===============TIM KIEM BENH NHAN===============+\n");
        printf ("|1. Tim kiem theo ma ho so/CCCD                  |\n");
        printf ("|2. Tim kiem theo ten benh nhan                  |\n");
        printf ("|3. Tim kiem theo so dien thoai                  |\n");
        printf ("|4. Thoat tim kiem                               |\n");
        printf ("+================================================+\n");
        int choice;
        printf ("Vui long chon chuc nang tim kiem: ");
        scanf ("%d", &choice);
        clearBuffer();
        
        int foundList[100];
        int foundCount = 0;

        if (choice == 1){
            char searchCardId[10];
            printf ("Ma ho so/CCCD benh nhan can tim kiem: ");
            fgets(searchCardId, sizeof(searchCardId), stdin);
            searchCardId[strcspn(searchCardId, "\n")] = 0;
            if (strlen(searchCardId) == 0){
                printf ("Ma ho so khong duoc de trong!\n");
                continue;
            }
            for (int i = 0; i < totalPatient; i++){
                if(strcmp(patient[i].cardId, searchCardId)==0){
                    foundList[foundCount++] = i;
                }
            }
        }
        else if (choice == 2){
            char searchName[50];
            printf ("Ten benh nhan can tim kiem: ");
            fgets(searchName, sizeof(searchName), stdin);
            searchName[strcspn(searchName, "\n")] = 0;
            if (strlen(searchName) == 0){
                printf ("Ten benh nhan khong duoc de trong!\n");
                continue;
            }
            toLowerString(searchName);

            for (int i = 0; i < totalPatient; i++){
                char temp[50];
                strcpy(temp, patient[i].name);
                toLowerString(temp);
                if(strstr(temp, searchName) != NULL){
                    foundList[foundCount++] = i;
                }
            }
        }
        else if (choice == 3){
            char searchPhone[15];
            printf ("Nhap so dien thoai benh nhan can tim kiem: ");
            fgets (searchPhone, sizeof(searchPhone), stdin);
            searchPhone[strcspn(searchPhone, "\n")] = 0;
            if (strlen (searchPhone) == 0){
                printf ("So dien thoai benh nhan khong duoc de trong!\n");
                continue;
            }
            for (int i = 0; i < totalPatient; i++){
                if(strstr(patient[i].phone, searchPhone)!=NULL){
                    foundList[foundCount++] = i;
                }
            }
        }
        else if (choice == 4){
            printf ("Thoat chuc nang tim kiem benh nhan!\n");
            break;
        }
        else{
            printf ("Lua chon cua ban khong hop le! Vui long chon lai chuc nang\n");
            continue;
        }

        if (foundCount == 0){
            printf ("Khong tim thay benh nhan!\n\n");
            continue;
        }
        int pageSize = 2;
        int totalPage = (foundCount + pageSize - 1) / pageSize;
        int currentPage = 0;

		while(1){
		    int start = currentPage * pageSize;
		    int end = start + pageSize;
		    if (end > foundCount) end = foundCount;
		    printf ("+===============HIEN THI BENH NHAN===============+\n");
		
		    for (int j = start; j < end; j++){
		        int i = foundList[j];
		        printf ("| Ma ho so/CCCD: %-32s|\n", patient[i].cardId);
		        printf ("| Ten benh nhan: %-32s|\n", patient[i].name);
		        printf ("| So dien thoai: %-32s|\n", patient[i].phone);
		        if (patient[i].isDischarged == 1){
		            printf ("| Trang thai: Da xuat vien                       |\n");
		        }else{
		            printf ("| Cong no: %-38lf|\n", patient[i].debt);
		            printf ("| So ngay dieu tri: %-29d|\n", patient[i].visitDays);
		        }
		        if (j < end - 1){
		        	printf ("|                                                |\n");           
		        }
		    }
		    printf ("+===================TRANG %d/%d====================+\n", currentPage + 1, totalPage);
		    char choice;
	        printf ("P: trang truoc | N: trang sau | Q: thoat\n");
	        printf ("Hay nhap lua chon cua ban: ");
	        scanf (" %c", &choice);
	        clearBuffer(); 
	        if (totalPage > 1){
	            if (choice == 'P' || choice == 'p'){
	                if (currentPage > 0){
	                    currentPage--;
	                }
	            }else if (choice == 'N' || choice == 'n'){
	                if (currentPage < totalPage - 1){
	                    currentPage++;
	                }
	            }else if (choice == 'Q' || choice == 'q'){
	                break;
	            }
	        }else{
	            if (choice == 'Q' || choice == 'q'){
	                break;
	            }
	        }
    	}
	}
}

void softByDebt(struct Patient patient[]){
	if (totalPatient == 0){
		printf ("Khong co benh nhan nao trong danh sach!\n");
		return;
	}

	while(1){
		printf ("+===============SAP XEP BENH NHAN================+\n");
		printf ("|1. Sap xep theo cong no tang dan                |\n");
		printf ("|2. Sap xep theo cong no giam dan                |\n");
		printf ("|3. Thoat sap xep                                |\n");
		printf ("+================================================+\n");
		int choice;
		printf ("Vui long chon chuc nang sap xep: ");
		scanf ("%d", &choice);
		getchar();

		if (choice == 1){
			for (int i = 0; i < totalPatient - 1; i++){
				if (patient[i].isDischarged == 1){
					continue; 
				}
				for (int j = i + 1; j < totalPatient; j++){
					if (patient[j].isDischarged == 1){
						continue;
					}
					if (patient[i].debt > patient[j].debt){
						struct Patient temp = patient[i];
						patient[i] = patient[j];
						patient[j] = temp;
					}
				}
			}
			printf ("Sap xep benh nhan theo cong no tang dan thanh cong!\n");
		}else if (choice == 2){
			for (int i = 0; i < totalPatient - 1; i++){
				if (patient[i].isDischarged == 1){
					continue;
				}
				for (int j = i + 1; j < totalPatient; j++){
					if (patient[j].isDischarged == 1){
						continue;
					}
					if (patient[i].debt < patient[j].debt){
						struct Patient temp = patient[i];
						patient[i] = patient[j];
						patient[j] = temp;
					}
				}
			}
			printf ("Sap xep benh nhan theo cong no giam dan thanh cong!\n");
		}else if (choice == 3){
			printf ("Thoat chuc nang sap xep benh nhan!\n");
			break;
		}else{
			printf ("Lua chon cua ban khong hop le! Vui long chon lai chuc nang\n");
			continue;
		}
		int pageSize = 2;
		int totalPage = (totalPatient + pageSize - 1) / pageSize;
		int curentPage = 0;
		int activeCount = 0;
        for (int i = 0; i < totalPatient; i++){
            if (patient[i].isDischarged == 0){
            	activeCount++;
			}
		}
		if (activeCount == 0){
			printf ("Khong co benh nhan!\n");
			continue;
		}
	
		while(1){
			printf ("+===============HIEN THI BENH NHAN===============+\n");
			int start = curentPage * pageSize;
			int end = start + pageSize;
			if (end > totalPatient){
				end = totalPatient;
			}
			int printed = 0;
			for (int i = 0; i < totalPatient && printed < pageSize; i++){
				if (patient[i].isDischarged == 1){
					continue;
				}
				if (printed >= start && printed < start + pageSize){
					printf ("| Ma ho so/CCCD: %-32s|\n", patient[i].cardId); 
					printf ("| Ten benh nhan: %-32s|\n", patient[i].name);
					printf ("| So dien thoai: %-32s|\n", patient[i].phone);
					printf ("| Cong no: %-38lf|\n", patient[i].debt);
					printf ("| So ngay dieu tri: %-29d|\n", patient[i].visitDays);
				}
				printed++;
			}
			
			printf ("+===================TRANG %d/%d====================+\n", curentPage + 1, totalPage);
			char choice;
			printf ("P: trang truoc | N: trang sau | Q: thoat\n");
			printf ("Hay nhap lua chon cua ban: ");
			scanf (" %c", &choice);
			getchar();
			if (totalPage > 1){
				if (choice == 'P' || choice == 'p'){
					if (curentPage > 0){
						curentPage--;
					}
				}else if (choice == 'N' || choice == 'n'){
					if (curentPage < totalPage - 1){
						curentPage++;
					}
				}else if (choice == 'Q' || choice == 'q'){
					break;
				}
			}else{
				if (choice == 'Q' || choice == 'q'){
					break;
				}
			}
		}
	}
}

void createRecordMedicalCheck(struct Patient patient[], struct Record record[]){
	if (totalPatient == 0){
		printf ("Khong tim thay benh nhan!\n");
		return;
	}
	char searchCardId[10];
	int found = -1;
	
	do{
        printf("Nhap ma ho so/CCCD benh nhan muon cap nhat ngay kham benh: ");
        fgets(searchCardId, sizeof(searchCardId), stdin);
        searchCardId[strcspn(searchCardId, "\n")] = 0;
        if (strlen(searchCardId) == 0) {
            printf("Ma ho so khong duoc de trong!\n");
            continue;
        }
        found = -1; 
        for (int i = 0; i < totalPatient; i++){
            if (strcmp(patient[i].cardId, searchCardId) == 0) {
                found = i;
                break;
            }
        }
        if (found == -1){
            printf("Khong tim thay benh nhan! Moi nhap lai.\n");
        }
    }while (found == -1);
    
	if (totalRecord >= MAX){
		printf ("Danh sach ho so da day!\n");
		return;
	}
	
	int day, month, year;
	int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}; 
	char newDate[20];
	int dateValid = 0;
    while (!dateValid){

		do{
			printf ("Nhap ngay kham cho benh nhan\n");
			printf ("Nam: ");
		    scanf ("%d", &year);
		    clearBuffer();
		    if (year < 2025 || year > 2050){ 
		        printf ("Nam khong hop le!\n");
		    }
		}while (year < 2025 || year > 2050);

		if (isLeap(year)){
	        daysInMonth[2] = 29;
	    }else{
            daysInMonth[2] = 28;
        }
		do{
			printf ("Thang (1-12): ");
		    scanf ("%d", &month);
		    clearBuffer();
		    if (month < 1 || month > 12){
		        printf ("Thang khong hop le!\n");
		    }
		}while(month < 1 || month > 12);
		do{
			printf ("Ngay (1-%d): ", daysInMonth[month]);
		    scanf ("%d", &day);
		    clearBuffer(); 
		    if (day < 1 || day > daysInMonth[month]){
		        printf ("Ngay khong hop le! Thang %d chi co toi da %d ngay trong nam %d\n", month, daysInMonth[month], year);
		    }
		}while(day < 1 || day > daysInMonth[month]);

		sprintf(newDate, "%02d/%02d/%04d", day, month, year);
	
		int dateExists = 0;
		for (int i = 0; i < totalRecord; i++) {
		    if (strcmp(record[i].date, newDate) == 0) {
		        if (strcmp(record[i].cardId, searchCardId) == 0) {
		            dateExists = 1; 
		        } else {
		            dateExists = 2;
		        }
		        break;
		    }
		}
		if (dateExists == 1){
		    printf("Benh nhan %s da co lich kham vao ngay %s roi! Vui long nhap ngay khac\n", patient[found].cardId, newDate);
		} else if (dateExists == 2) {
		    printf("Ngay %s da co lich kham cua mot benh nhan khac! Vui long nhap ngay khac\n", newDate);
		} else {
		    dateValid = 1; 
		}
	}
    printf("Nhap trang thai kham benh/dieu tri: ");
    fgets (record[totalRecord].status, sizeof(record[totalRecord].status), stdin);
	record[totalRecord].status[strcspn(record[totalRecord].status, "\n")] = 0;
    if (strlen(record[totalRecord].status) == 0) {
        strcpy(record[totalRecord].status, "Chua xac dinh");
    }
    sprintf(record[totalRecord].recId, "rec%04d", totalRecord + 1); 
    strcpy (record[totalRecord].cardId, searchCardId);
    strcpy (record[totalRecord].date, newDate); 
    
	totalRecord++;
	printf ("Ghi nhan lich kham ngay %s cho benh nhan %s voi trang thai \"%s\" thanh cong!\n", newDate, patient[found].cardId, record[totalRecord-1].status);
}

void viewMedicalHistory(struct Patient patient[], struct Record record[]) {
    if (totalRecord == 0) {
        printf("Chua co lich su kham benh nao!\n");
        return;
    }
    char searchCardId[10];
    int foundPatientIndex = -1;

    printf("Nhap ma ho so/CCCD benh nhan muon xem lich su kham benh: ");
    fgets(searchCardId, sizeof(searchCardId), stdin);
    searchCardId[strcspn(searchCardId, "\n")] = 0;
    if (strlen(searchCardId) == 0) {
        printf("Ma ho so khong duoc de trong!\n");
        return;
    }
    for (int i = 0; i < totalPatient; i++){
        if (strcmp(patient[i].cardId, searchCardId) == 0) {
            foundPatientIndex = i;
            break;
        }
    }
    if (foundPatientIndex == -1) {
        printf("Khong ton tai benh nhan voi ma ho so nay!\n");
        return;
    }
    struct Record patientRecords[MAX];
    int patientRecordCount = 0;
    for (int i = 0; i < totalRecord; i++) {
        if (strcmp(record[i].cardId, searchCardId) == 0){
            patientRecords[patientRecordCount++] = record[i];
        }
    }
    if (patientRecordCount == 0) {
        printf("\nBenh nhan %s chua co bat ky lich su kham benh nao.\n", searchCardId);
        return;
    }
	int pageSize = 2;
    int totalPage = (patientRecordCount + pageSize - 1) / pageSize;
    int currentPage = 0;
    
    printf("+===================THONG TIN BENH NHAN===================+\n");
    printf("| Ma ho so/CCCD: %-41s|\n", patient[foundPatientIndex].cardId);
    printf("| Ten benh nhan: %-41s|\n", patient[foundPatientIndex].name);
    printf("+=========================================================+\n");

    while(1){
        printf ("+================LICH SU KHAM BENH (%d HO SO)==============+\n", patientRecordCount);
        
        int start = currentPage * pageSize;
        int end = start + pageSize;
        if (end > patientRecordCount){
            end = patientRecordCount;
        }
        for (int i = start; i < end; i++){
            printf ("| %d. Ma ho so (RecId): %-35s|\n", i + 1, patientRecords[i].recId);
            printf ("| Ngay kham: %-45s|\n", patientRecords[i].date);
            printf ("| Trang thai: %-44s|\n", patientRecords[i].status);
            printf ("|                                                         |\n");
        }
        printf ("+========================TRANG %d/%d========================+\n", currentPage + 1, totalPage);
        
        char choice;
        printf ("P: trang truoc | N: trang sau | Q: thoat\n");
        printf ("Hay nhap lua chon cua ban: ");
        scanf (" %c", &choice);
        clearBuffer(); 
        if (totalPage > 1){
            if (choice == 'P' || choice == 'p'){
                if (currentPage > 0){
                    currentPage--;
                }
            }else if (choice == 'N' || choice == 'n'){
                if (currentPage < totalPage - 1){
                    currentPage++;
                }
            }else if (choice == 'Q' || choice == 'q'){
                break;
            }
        }else{
            if (choice == 'Q' || choice == 'q'){
                break;
            }
        }
    }
}
