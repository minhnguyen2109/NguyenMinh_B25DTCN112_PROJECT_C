#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<time.h>
#define MAX_ACCOUNTS 1000
#define MAX_TRANSACTIONS 5000
#define PAGE_SIZE 10

typedef struct{
	char accountId[20];
	char fullName[50];
	char phone[15];
	double balance;
	int status;
}Account;

typedef struct{
	char transId[20];
	char senderId[20];
	char receiverId[20];
	double amount;
	char type[10];
	char date[20];
}Transaction;

Account accounts[MAX_ACCOUNTS];
Transaction transactions[MAX_TRANSACTIONS];
int accountCount = 0;
int transactionCount = 0;

				//Ham tien ich va validation
//Kiem tra accountId co ton tai ko
int isAccountIdExist(char accountId[]){
	for(int i = 0; i < accountCount; i++){
		if(strcmp(accounts[i].accountId, accountId) == 0){
			return 1;
		}
	}
	return 0;
}

//Kiem tra sdt hop le
int isValidPhone(char phone[]){
	if(strlen(phone) < 10 || strlen(phone) > 11) return 0;
	for(int i = 0; i < strlen(phone); i++){
		if(!isdigit(phone[i])) return 0;
	}
	return 1;
}

//Kiem tra so tien hop le
int isValidAmount(double amount){
	return amount > 0;
}

//Kiem tra tk active
int isAccountActive(char accountId[]){
	for(int i = 0; i < accountCount; i++){
		if(strcmp(accounts[i].accountId, accountId) == 0){
			return accounts[i].status == 1;
		}
	}
	return 0;
}

//Lay so du tk
double getAccountBalance(char accountId[]){
	for(int i = 0; i < accountCount; i++){
		if(strcmp(accounts[i].accountId, accountId) == 0){
			return accounts[i].balance;
		}
	}
	return -1;
}

//Tao ma gd auto
void generateTransactionId(char transId[]){
	sprintf(transId, "T%1d", time(NULL) + rand() % 1000);
}

//Lay thoi gian thuc
void getCurrentTime(char date[]){
	time_t t = time(NULL);
	struct tm tm = *localtime(&t);
	sprintf(date, "%02d/%02d/%04d %02d:%02d:%02d",
			tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900,
			tm.tm_hour, tm.tm_min, tm.tm_sec);
}

int isValidAccountId(char accountId[]){
    if(strlen(accountId) == 0){
        printf("ID khong duoc de trong!\n");
        return 0;
    }
    
    if(accountId[0] == '-' && isdigit(accountId[1])){
        printf("ID khong duoc bat dau bang so am!\n");
        return 0;
    }
    
    for(int i = 0; i < strlen(accountId); i++){
        if(accountId[i] == ' '){
            printf("ID khong duoc chua khoang trang!\n");
            return 0;
        }
    }
    
    if(strlen(accountId) >= 20){
        printf("ID vuot qua do dai cho phep (toi da 19 ky tu)!\n");
        return 0;
    }
    
    return 1;
}

int isAlphanumericId(char accountId[]){
    for(int i = 0; i < strlen(accountId); i++){
        if(!isalnum(accountId[i]) && accountId[i] != '_' && accountId[i] != '-'){
            printf("ID chi duoc chua chu cai, so, gach duoi (_) va gach noi (-)!\n");
            return 0;
        }
    }
    return 1;
}

int isPhoneDuplicate(char phone[], char currentAccountId[]){
    for(int i = 0; i < accountCount; i++){
        if(strcmp(accounts[i].phone, phone) == 0 && 
           strcmp(accounts[i].accountId, currentAccountId) != 0){
            return 1; 
        }
    }
    return 0;
}

					//Cac chuc nang chinh
//1.Them tk moi
void addAccount(){
    if(accountCount >= MAX_ACCOUNTS){
        printf("That bai: Da dat so luong tai khoan toi da!\n");
        return;
    }
    
    Account newAccount;
    
    int validAccountId = 0;
    while(!validAccountId){
        printf("Nhap ma tai khoan: ");
        
        char inputId[30];
        fgets(inputId, 30, stdin);
        inputId[strcspn(inputId, "\n")] = 0;
        
        int hasSpaceInMiddle = 0;
        int firstNonSpace = -1;
        int lastNonSpace = -1;
        
        for(int i = 0; i < strlen(inputId); i++){
            if(inputId[i] != ' '){
                if(firstNonSpace == -1){
                    firstNonSpace = i;
                }
                lastNonSpace = i;
            }
        }
        
        if(firstNonSpace != -1 && lastNonSpace != -1){
            for(int i = firstNonSpace + 1; i < lastNonSpace; i++){
                if(inputId[i] == ' '){
                    hasSpaceInMiddle = 1;
                    break;
                }
            }
        }
        
        if(hasSpaceInMiddle){
            printf("That bai: Khong duoc phep co khoang trang o giua ma tai khoan!\n");
            continue;
        }
        
        char cleanedId[20];
        int start = 0;
        int end = strlen(inputId) - 1;
        
        while(start <= end && inputId[start] == ' '){
            start++;
        }
        
        while(end >= start && inputId[end] == ' '){
            end--;
        }
        
        int cleanLength = end - start + 1;
        if(cleanLength > 0){
            strncpy(cleanedId, inputId + start, cleanLength);
            cleanedId[cleanLength] = '\0';
        } else {
            strcpy(cleanedId, "");
        }
        
//        printf("Ma tai khoan sau khi xoa khoang trang dau/cuoi: '%s'\n", cleanedId);
        
        if(strlen(cleanedId) == 0){
            printf("That bai: Ma tai khoan khong duoc de trong!\n");
            continue;
        }
        
        strcpy(newAccount.accountId, inputId);
        
        if(strlen(cleanedId) == 0){
            printf("That bai: Ma tai khoan khong duoc de trong!\n");
            continue;
        }
        
        if(!isValidAccountId(cleanedId)){
            continue;
        }
        
        if(!isAlphanumericId(cleanedId)){
            continue; 
        }
        
        if(isAccountIdExist(cleanedId)){
            printf("That bai: Ma tai khoan da ton tai!\n");
            continue;
        }
        
        validAccountId = 1;
    }
    
    int validName = 0;
    while(!validName){
        printf("Nhap ho va ten: ");
        char inputName[60];
        fgets(inputName, 60, stdin);
        inputName[strcspn(inputName, "\n")] = 0;
        
        char cleanedName[50];
        int start = 0;
        int end = strlen(inputName) - 1;
        
        while(start <= end && inputName[start] == ' '){
            start++;
        }
        
        while(end >= start && inputName[end] == ' '){
            end--;
        }
        
        int cleanLength = end - start + 1;
        if(cleanLength > 0){
            strncpy(cleanedName, inputName + start, cleanLength);
            cleanedName[cleanLength] = '\0';
        } else {
            strcpy(cleanedName, "");
        }
        
//        printf("Ho ten sau khi chuan hoa: '%s'\n", cleanedName);
        
        if(strlen(cleanedName) == 0){
            printf("That bai: Ho ten khong duoc de trong!\n");
            continue;
        }
        
        strcpy(newAccount.fullName, cleanedName);
        validName = 1;
    }
    
    int validPhone = 0;
    while(!validPhone){
        printf("Nhap so dien thoai: ");
        char inputPhone[20];
        fgets(inputPhone, 20, stdin);
        inputPhone[strcspn(inputPhone, "\n")] = 0;
        
        char cleanedPhone[15];
        int j = 0;
        for(int i = 0; i < strlen(inputPhone); i++){
            if(inputPhone[i] != ' '){
                cleanedPhone[j++] = inputPhone[i];
            }
        }
        cleanedPhone[j] = '\0';
        
        printf("So dien thoai hop le: '%s'\n", cleanedPhone);
        
        if(strlen(cleanedPhone) == 0){
            printf("That bai: So dien thoai khong duoc de trong!\n");
            continue;
        }
        
        strcpy(newAccount.phone, cleanedPhone);
        
        if(!isValidPhone(newAccount.phone)){
            printf("That bai: So dien thoai khong hop le!\n");
            continue;
        }
        
        if(isPhoneDuplicate(newAccount.phone, "")){
            printf("That bai: So dien thoai da duoc su dung boi tai khoan khac!\n");
            continue; 
        }
        
        validPhone = 1; 
    }
    
    newAccount.balance = 0;
    newAccount.status = 1;
    
    accounts[accountCount++] = newAccount;
}

//2.Cap nhat thong tin
void updateAccount(){
    if(accountCount == 0){
        printf("Danh sach tai khoan trong!\n");
        return;
    }
    
    char accountId[20];
    
    int foundIndex = -1;
    while(foundIndex == -1){
        printf("Nhap ma tai khoan can cap nhat: ");
        
        char inputId[30];
        fgets(inputId, 30, stdin);
        inputId[strcspn(inputId, "\n")] = 0;
        
        char cleanedId[20];
        int start = 0;
        int end = strlen(inputId) - 1;
        
        while(start <= end && inputId[start] == ' '){
            start++;
        }
        while(end >= start && inputId[end] == ' '){
            end--;
        }
        
        int cleanLength = end - start + 1;
        if(cleanLength > 0){
            strncpy(cleanedId, inputId + start, cleanLength);
            cleanedId[cleanLength] = '\0';
        } else {
            strcpy(cleanedId, "");
        }
        
        if(strlen(cleanedId) == 0){
            printf("Ma tai khoan khong duoc de trong! Vui long nhap lai.\n");
            continue;
        }
        
        int hasSpaceInMiddle = 0;
        int firstNonSpace = -1;
        int lastNonSpace = -1;
        
        for(int i = 0; i < strlen(inputId); i++){
            if(inputId[i] != ' '){
                if(firstNonSpace == -1){
                    firstNonSpace = i;
                }
                lastNonSpace = i;
            }
        }
        
        if(firstNonSpace != -1 && lastNonSpace != -1){
            for(int i = firstNonSpace + 1; i < lastNonSpace; i++){
                if(inputId[i] == ' '){
                    hasSpaceInMiddle = 1;
                    break;
                }
            }
        }
        
        if(hasSpaceInMiddle){
            printf("Khong duoc phep co khoang trang o giua ma tai khoan!\n");
            continue;
        }
        
        if(!isValidAccountId(cleanedId)){
            continue;
        }
        
        if(!isAlphanumericId(cleanedId)){
            continue;
        }
        
        for(int i = 0; i < accountCount; i++){
            char dbIdClean[20];
            int dbStart = 0;
            int dbEnd = strlen(accounts[i].accountId) - 1;
            
            while(dbStart <= dbEnd && accounts[i].accountId[dbStart] == ' '){
                dbStart++;
            }
            while(dbEnd >= dbStart && accounts[i].accountId[dbEnd] == ' '){
                dbEnd--;
            }
            
            int dbCleanLength = dbEnd - dbStart + 1;
            if(dbCleanLength > 0){
                strncpy(dbIdClean, accounts[i].accountId + dbStart, dbCleanLength);
                dbIdClean[dbCleanLength] = '\0';
            } else {
                strcpy(dbIdClean, "");
            }
            
            if(strcmp(dbIdClean, cleanedId) == 0){
                foundIndex = i;
                strcpy(accountId, inputId);
                break;
            }
        }
        
        if(foundIndex == -1){
            printf("Tai khoan khong ton tai! Vui long nhap lai.\n", cleanedId);
        }
    }
    
    printf("Tim thay tai khoan: %s - %s\n", 
           accounts[foundIndex].accountId, accounts[foundIndex].fullName);
    
    printf("Nhap ho ten moi (hien tai: %s): ", accounts[foundIndex].fullName);
    char newFullName[50];
    fgets(newFullName, 50, stdin);
    newFullName[strcspn(newFullName, "\n")] = 0;
    
    char cleanedName[50];
    int start = 0;
    int end = strlen(newFullName) - 1;
    
    while(start <= end && newFullName[start] == ' '){
        start++;
    }
    while(end >= start && newFullName[end] == ' '){
        end--;
    }
    
    int cleanLength = end - start + 1;
    if(cleanLength > 0){
        strncpy(cleanedName, newFullName + start, cleanLength);
        cleanedName[cleanLength] = '\0';
        
        strcpy(accounts[foundIndex].fullName, cleanedName);
        printf("Da cap nhat ho ten moi: %s\n", accounts[foundIndex].fullName);
    } else {
        printf("Giu nguyen ho ten cu: %s\n", accounts[foundIndex].fullName);
    }
    
    printf("Nhap so dien thoai moi (hien tai: %s): ", accounts[foundIndex].phone);
    char newPhone[20];
    fgets(newPhone, 20, stdin);
    newPhone[strcspn(newPhone, "\n")] = 0;
    
    char cleanedPhone[15];
    int j = 0;
    for(int i = 0; i < strlen(newPhone); i++){
        if(newPhone[i] != ' '){
            cleanedPhone[j++] = newPhone[i];
        }
    }
    cleanedPhone[j] = '\0';
    
    if(strlen(cleanedPhone) > 0){
        if(!isValidPhone(cleanedPhone)){
            printf("So dien thoai khong hop le! Giu nguyen so cu: %s\n", accounts[foundIndex].phone);
        } else {
            if(strcmp(cleanedPhone, accounts[foundIndex].phone) != 0){
                if(isPhoneDuplicate(cleanedPhone, accounts[foundIndex].accountId)){
                    printf("So dien thoai da duoc su dung! Giu nguyen so cu: %s\n", accounts[foundIndex].phone);
                } else {
                    strcpy(accounts[foundIndex].phone, cleanedPhone);
                    printf("Da cap nhat so dien thoai moi: %s\n", accounts[foundIndex].phone);
                }
            } else {
                printf("Giu nguyen so dien thoai cu: %s\n", accounts[foundIndex].phone);
            }
        }
    } else {
        printf("Giu nguyen so dien thoai cu: %s\n", accounts[foundIndex].phone);
    }
}

//3.Khoa tai khoan
void lockAccount(){
    if(accountCount == 0){
        printf("Danh sach tai khoan trong!\n");
        return;
    }
    
    char accountId[20];
    
    int foundIndex = -1;
    while(foundIndex == -1){
        printf("Nhap ma tai khoan can khoa: ");
        scanf("%s", accountId);
        getchar(); 
        
        if(!isValidAccountId(accountId)){
            continue;
        }
        
        for(int i = 0; i < accountCount; i++){
            if(strcmp(accounts[i].accountId, accountId) == 0){
                foundIndex = i;
                break;
            }
        }
        
        if(foundIndex == -1){
            printf("That bai: Tai khoan khong ton tai! Vui long nhap lai.\n");
            continue;
        }
        
        if(accounts[foundIndex].status == 0){
            printf("That bai: Tai khoan da bi khoa truoc do!\n");
            foundIndex = -1;
            continue;
        }
    }
    
    printf("\n=== THONG TIN TAI KHOAN CAN KHOA ===\n");
    printf("Ma tai khoan: %s\n", accounts[foundIndex].accountId);
    printf("Ho ten: %s\n", accounts[foundIndex].fullName);
    printf("So dien thoai: %s\n", accounts[foundIndex].phone);
    printf("So du: %.2f\n", accounts[foundIndex].balance);
    printf("Trang thai: %s\n", accounts[foundIndex].status == 1 ? "Active" : "Locked");
    printf("=====================================\n");
    
    int confirmLock = 0;
    while(!confirmLock){
        printf("\nBan co CHAC CHAN muon KHOA tai khoan nay? \n");
        printf("1. CO, khoa tai khoan\n");
        printf("2. KHONG, huy thao tac\n");
        printf("Lua chon cua ban (1 hoac 2): ");
        
        char choice;
        scanf(" %c", &choice);
        getchar(); 
        
        switch(choice){
            case '1':
                accounts[foundIndex].status = 0;
                printf("\n THANH CONG: Da khoa tai khoan %s!\n", accountId);
                printf("Tai khoan se khong the thuc hien giao dich cho den khi duoc mo khoa.\n");
                confirmLock = 1;
                break;
                
            case '2':
                printf("\n Da huy thao tac khoa tai khoan.\n");
                printf("Tai khoan %s van dang hoat dong binh thuong.\n", accountId);
                confirmLock = 1;
                return; 
                
            default:
                printf("Lua chon khong hop le!\n");
        }
    }
}

//4.Tim kiem tai khoan
void searchAccounts(){
    if(accountCount == 0){
        printf("Danh sach tai khoan trong!\n");
        return;
    }
    
    int choice;
    char keyword[50];
    
    int validChoice = 0;
    while(!validChoice){
        printf("Tim kiem theo:\n");
        printf("1. Ma tai khoan (tim kiem gan dung)\n");
        printf("2. Ten tai khoan (tim kiem gan dung)\n");
        printf("3. Tim kiem tat ca (theo ma hoac ten)\n");
        printf("Chon: ");
        
        char input[10];
        fgets(input, 10, stdin);
        input[strcspn(input, "\n")] = 0;
        
        char cleanedInput[10];
        int start = 0;
        int end = strlen(input) - 1;
        
        while(start <= end && input[start] == ' '){
            start++;
        }
        while(end >= start && input[end] == ' '){
            end--;
        }
        
        int cleanLength = end - start + 1;
        if(cleanLength > 0){
            strncpy(cleanedInput, input + start, cleanLength);
            cleanedInput[cleanLength] = '\0';
        } else {
            strcpy(cleanedInput, "");
        }
        
        printf("Lua chon sau khi xoa khoang trang: '%s'\n", cleanedInput);
        
        if(strlen(cleanedInput) == 0){
            printf("Lua chon khong duoc de trong! Vui long chon 1, 2.\n");
            continue;
        }
        
        if(strlen(cleanedInput) != 1){
            printf("Loi: Chi duoc nhap 1 ky tu! Vui long chon 1, 2.\n");
            continue;
        }
        
        if(!isdigit(cleanedInput[0])){
            printf("? Loi: Du lieu nhap khong hop le! Vui long nhap so 1, 2.\n");
            continue;
        }
        
        choice = cleanedInput[0] - '0'; 
        
        if(choice != 1 && choice != 2){
            printf("Loi: Lua chon khong hop le! Vui long chon 1, 2.\n");
            continue;
        }
        
        validChoice = 1;
    }
    
    int validKeyword = 0;
    while(!validKeyword){
        printf("Nhap tu khoa tim kiem: ");
        fgets(keyword, 50, stdin);
        keyword[strcspn(keyword, "\n")] = 0;
        
        char cleanedKeyword[50];
        int start = 0;
        int end = strlen(keyword) - 1;
        
        while(start <= end && keyword[start] == ' '){
            start++;
        }
        while(end >= start && keyword[end] == ' '){
            end--;
        }
        
        int cleanLength = end - start + 1;
        if(cleanLength > 0){
            strncpy(cleanedKeyword, keyword + start, cleanLength);
            cleanedKeyword[cleanLength] = '\0';
        } else {
            strcpy(cleanedKeyword, "");
        }
        
        printf("Tu khoa sau khi xoa khoang trang: '%s'\n", cleanedKeyword);
        
        if(strlen(cleanedKeyword) == 0){
            printf("Tu khoa khong duoc de trong!\n");
            continue;
        }
        
        strcpy(keyword, cleanedKeyword);
        validKeyword = 1;
    }
    
    printf("\n=== KET QUA TIM KIEM: '%s' ===\n", keyword);
    printf("%-15s %-20s %-15s %-12s %s\n", 
           "Ma TK", "Ho Ten", "SDT", "So Du", "Trang Thai");
    printf("----------------------------------------------------------------\n");
    
    int found = 0;
    for(int i = 0; i < accountCount; i++){
        int match = 0;
        
        if(choice == 1){
            if(strstr(accounts[i].accountId, keyword) != NULL){
                match = 1;
            }
        } else if(choice == 2){
            if(strstr(accounts[i].fullName, keyword) != NULL){
                match = 1;
            }
        }
        
        if(match){
            printf("%-15s %-20s %-15s %-12.2f %s\n", 
                   accounts[i].accountId,
                   accounts[i].fullName,
                   accounts[i].phone,
                   accounts[i].balance,
                   accounts[i].status == 1 ? "Active" : "Locked");
            found = 1;
        }
    }
    
    if(!found){
        printf("Khong tim thay tai khoan nao phu hop voi tu khoa '%s'!\n", keyword);
    } else {
        printf("\nTim thay %d tai khoan phu hop.\n", found);
    }
}

//5.Hien thi danh sach (phan trang)
void displayAccounts(){
    if(accountCount == 0){
        printf("Danh sach tai khoan trong!\n");
        return;
    }
    
    int totalPages = (accountCount + PAGE_SIZE - 1) / PAGE_SIZE;
    int currentPage = 1;
    
    printf("Tong so trang: %d\n", totalPages);
    
    while(1){
        printf("\n=== DANH SACH TAI KHOAN (Trang %d/%d) ===\n", currentPage, totalPages);
        printf("%-15s %-20s %-15s %-12s %s\n", 
               "Ma TK", "Ho Ten", "SDT", "So Du", "Trang Thai");
        printf("----------------------------------------------------------------\n");
        
        int start = (currentPage - 1) * PAGE_SIZE;
        int end = (currentPage * PAGE_SIZE < accountCount) ? 
                  currentPage * PAGE_SIZE : accountCount;
        
        for(int i = start; i < end; i++){
            printf("%-15s %-20s %-15s %-12.2f %s\n", 
                   accounts[i].accountId,
                   accounts[i].fullName,
                   accounts[i].phone,
                   accounts[i].balance,
                   accounts[i].status == 1 ? "Active" : "Locked");
        }
        
        printf("\nLua chon:\n");
        printf("[N] Trang sau\n");
        printf("[P] Trang truoc\n");
        printf("[G] Chuyen den trang cu the\n");
        printf("[Q] Thoat\n");
        printf("Chon: ");
        
        char choice;
        char input[10];
        fgets(input, 10, stdin);
        input[strcspn(input, "\n")] = 0;
        
        if(strlen(input) == 0){
            printf("Lua chon khong hop le!\n");
            continue;
        }
        
        choice = input[0];
        
        if(choice == 'Q' || choice == 'q'){
            break;
        }
        else if(choice == 'N' || choice == 'n'){
            if(currentPage < totalPages){
                currentPage++;
            } else {
                printf("Da o trang cuoi!\n");
            }
        }
        else if(choice == 'P' || choice == 'p'){
            if(currentPage > 1){
                currentPage--;
            } else {
                printf("Da o trang dau!\n");
            }
        }
        else if(choice == 'G' || choice == 'g'){
            int validPageInput = 0;
            while(!validPageInput){
                printf("Nhap so trang muon den (1/%d): ", totalPages);
                
                char pageInput[10];
                fgets(pageInput, 10, stdin);
                pageInput[strcspn(pageInput, "\n")] = 0;
                
                char cleanedPageInput[10];
                int start = 0;
                int end = strlen(pageInput) - 1;
                
                while(start <= end && pageInput[start] == ' '){
                    start++;
                }
                
                while(end >= start && pageInput[end] == ' '){
                    end--;
                }
                
                int cleanLength = end - start + 1;
                if(cleanLength > 0){
                    strncpy(cleanedPageInput, pageInput + start, cleanLength);
                    cleanedPageInput[cleanLength] = '\0';
                } else {
                    strcpy(cleanedPageInput, "");
                }
                
//                printf("So trang sau khi xoa khoang trang: '%s'\n", cleanedPageInput);
                
                if(strlen(cleanedPageInput) == 0){
                    printf("Da huy chuyen trang.\n");
                    validPageInput = 1;
                    break;
                }
                
                int isNumber = 1;
                for(int i = 0; i < strlen(cleanedPageInput); i++){
                    if(!isdigit(cleanedPageInput[i])){
                        isNumber = 0;
                        break;
                    }
                }
                
                if(!isNumber){
                    printf("Loi: Du lieu nhap khong hop le! Vui long nhap so.\n");
                    continue;
                }
                
                int targetPage = atoi(cleanedPageInput);
                
                if(targetPage >= 1 && targetPage <= totalPages){
                    currentPage = targetPage;
                    printf("Da chuyen den trang %d\n", currentPage);
                    validPageInput = 1;
                } else {
                    printf("Loi: Trang %d khong ton tai!\n", targetPage, totalPages);
                }
            }
        }
        else{
            printf("Lua chon khong hop le! Vui long chon N, P, G hoac Q.\n");
        }
    }
}

//6.Sap xep tai khoan
void sortAccounts(){
    if(accountCount == 0){
        printf("Khong co du lieu tai khoan de sap xep!\n");
        return;
    }
    
    if(accountCount == 1){
        printf("Chi co 1 tai khoan, khong can sap xep.\n");
        return;
    }
    
    int choice;
    
    int validChoice = 0;
    while(!validChoice){
        printf("\n=== SAP XEP TAI KHOAN ===\n");
        printf("1. Theo ten (A-Z)\n");
        printf("2. Theo so du (Giam dan)\n");
        printf("3. Huy thao tac\n");
        printf("Chon: ");
        
        char input[10];
        fgets(input, 10, stdin);
        input[strcspn(input, "\n")] = 0;
        
        char cleanedInput[10];
        int start = 0;
        int end = strlen(input) - 1;
        
        while(start <= end && input[start] == ' '){
            start++;
        }
        
        while(end >= start && input[end] == ' '){
            end--;
        }
        
        int cleanLength = end - start + 1;
        if(cleanLength > 0){
            strncpy(cleanedInput, input + start, cleanLength);
            cleanedInput[cleanLength] = '\0';
        } else {
            strcpy(cleanedInput, "");
        }
        
//        printf("Lua chon sau khi xoa khoang trang: '%s'\n", cleanedInput);
        
        if(strlen(cleanedInput) == 0){
            printf("Da huy thao tac sap xep.\n");
            return;
        }
        
        if(strlen(cleanedInput) != 1){
            printf("Loi: Chi duoc nhap 1 ky tu! Vui long chon 1, 2 hoac 3.\n");
            continue;
        }
        

        if(!isdigit(cleanedInput[0])){
            printf("Loi: Du lieu nhap khong hop le! Vui long nhap so 1, 2 hoac 3.\n");
            continue;
        }
        
        choice = cleanedInput[0] - '0'; 
        
        if(choice == 3){
            printf("Da huy thao tac sap xep.\n");
            return;
        }
        
        if(choice != 1 && choice != 2){
            printf("Loi: Lua chon khong hop le! Vui long chon 1, 2 hoac 3.\n");
            continue;
        }
        
        validChoice = 1;
    }
    
    int confirmSort = 0;
    while(!confirmSort){
        printf("\nBan co CHAC CHAN muon sap xep %d tai khoan? \n", accountCount);
        printf("1. CO, sap xep ngay\n");
        printf("2. KHONG, huy thao tac\n");
        printf("Chon: ");
        
        char confirmInput[10];
        fgets(confirmInput, 10, stdin);
        confirmInput[strcspn(confirmInput, "\n")] = 0;
        
        char cleanedConfirmInput[10];
        int start = 0;
        int end = strlen(confirmInput) - 1;
        
        while(start <= end && confirmInput[start] == ' '){
            start++;
        }
        while(end >= start && confirmInput[end] == ' '){
            end--;
        }
        
        int cleanLength = end - start + 1;
        if(cleanLength > 0){
            strncpy(cleanedConfirmInput, confirmInput + start, cleanLength);
            cleanedConfirmInput[cleanLength] = '\0';
        } else {
            strcpy(cleanedConfirmInput, "");
        }
        
//        printf("Xac nhan sau khi xoa khoang trang: '%s'\n", cleanedConfirmInput);
        
        if(strlen(cleanedConfirmInput) == 0){
            printf("Da huy thao tac sap xep.\n");
            return;
        }
        
        if(strlen(cleanedConfirmInput) != 1){
            printf("Loi: Chi duoc nhap 1 ky tu! Vui long chon 1 hoac 2.\n");
            continue;
        }
        
        char confirmChoice = cleanedConfirmInput[0];
        
        if(confirmChoice == '1'){
            confirmSort = 1;
        }
        else if(confirmChoice == '2'){
            printf("Da huy thao tac sap xep.\n");
            return;
        }
        else{
            printf("Loi: Lua chon khong hop le! Vui long chon 1 hoac 2.\n");
        }
    }
    
    int swapCount = 0; 
    
    if(choice == 1){
        for(int i = 0; i < accountCount - 1; i++){
            for(int j = i + 1; j < accountCount; j++){
                if(strcmp(accounts[i].fullName, accounts[j].fullName) > 0){
                    Account temp = accounts[i];
                    accounts[i] = accounts[j];
                    accounts[j] = temp;
                    swapCount++;
                }
            }
        }
        printf("\nTHANH CONG: Da sap xep %d tai khoan theo ten A-Z!\n", accountCount);
        printf("So lan hoan doi: %d\n", swapCount);
    } 
    else if(choice == 2){
        for(int i = 0; i < accountCount - 1; i++){
            for(int j = i + 1; j < accountCount; j++){
                if(accounts[i].balance < accounts[j].balance){
                    Account temp = accounts[i];
                    accounts[i] = accounts[j];
                    accounts[j] = temp;
                    swapCount++;
                }
            }
        }
        printf("\nTHANH CONG: Da sap xep %d tai khoan theo so du giam dan!\n", accountCount);
        printf("So lan hoan doi: %d\n", swapCount);
    }
    
    if(swapCount == 0){
        printf("Cac tai khoan da duoc sap xep theo thu tu nay truoc do.\n");
    }
    
    printf("\nThong tin sau khi sap xep:\n");
    printf("- Tong so tai khoan: %d\n", accountCount);
    printf("- So lan hoan doi: %d\n", swapCount);
    printf("- Su dung chuc nang 5 (Danh sach tai khoan) de xem ket qua.\n");
}

//7.Chuyen khoan
void transferMoney(){
    if(accountCount < 2){
        printf("Can it nhat 2 tai khoan de thuc hien chuyen khoan!\n");
        return;
    }
    
    char senderId[20], receiverId[20];
    double amount;
    
    int validSender = 0;
    while(!validSender){
        printf("Nhap ma tai khoan nguoi gui: ");
        
        char inputSender[30];
        fgets(inputSender, 30, stdin);
        inputSender[strcspn(inputSender, "\n")] = 0;
        
        char cleanedSender[20];
        int start = 0;
        int end = strlen(inputSender) - 1;
        
        while(start <= end && inputSender[start] == ' '){
            start++;
        }
        while(end >= start && inputSender[end] == ' '){
            end--;
        }
        
        int cleanLength = end - start + 1;
        if(cleanLength > 0){
            strncpy(cleanedSender, inputSender + start, cleanLength);
            cleanedSender[cleanLength] = '\0';
        } else {
            strcpy(cleanedSender, "");
        }
        
//        printf("Ma TK nguoi gui sau khi xoa khoang trang: '%s'\n", cleanedSender);
        
        if(strlen(cleanedSender) == 0){
            printf("Ma tai khoan nguoi gui khong duoc de trong!\n");
            continue;
        }

        int hasSpaceInMiddle = 0;
        int firstNonSpace = -1;
        int lastNonSpace = -1;
        
        for(int i = 0; i < strlen(inputSender); i++){
            if(inputSender[i] != ' '){
                if(firstNonSpace == -1){
                    firstNonSpace = i;
                }
                lastNonSpace = i;
            }
        }
        
        if(firstNonSpace != -1 && lastNonSpace != -1){
            for(int i = firstNonSpace + 1; i < lastNonSpace; i++){
                if(inputSender[i] == ' '){
                    hasSpaceInMiddle = 1;
                    break;
                }
            }
        }
        
        if(hasSpaceInMiddle){
            printf("Khong duoc phep co khoang trang o giua ma tai khoan!\n");
            continue;
        }
        
        if(!isValidAccountId(cleanedSender)){
            continue;
        }
        
        if(!isAlphanumericId(cleanedSender)){
            continue;
        }
        
        if(!isAccountActive(cleanedSender)){
            printf("Tai khoan nguoi gui khong ton tai hoac da bi khoa!\n");
            continue;
        }
        
        strcpy(senderId, inputSender);
        validSender = 1;
    }
    
    int validReceiver = 0;
    while(!validReceiver){
        printf("Nhap ma tai khoan nguoi nhan: ");
        
        char inputReceiver[30];
        fgets(inputReceiver, 30, stdin);
        inputReceiver[strcspn(inputReceiver, "\n")] = 0;
        
        char cleanedReceiver[20];
        int start = 0;
        int end = strlen(inputReceiver) - 1;
        
        while(start <= end && inputReceiver[start] == ' '){
            start++;
        }
        while(end >= start && inputReceiver[end] == ' '){
            end--;
        }
        
        int cleanLength = end - start + 1;
        if(cleanLength > 0){
            strncpy(cleanedReceiver, inputReceiver + start, cleanLength);
            cleanedReceiver[cleanLength] = '\0';
        } else {
            strcpy(cleanedReceiver, "");
        }
        
//        printf("Ma TK nguoi nhan sau khi xoa khoang trang: '%s'\n", cleanedReceiver);
        
        if(strlen(cleanedReceiver) == 0){
            printf("Ma tai khoan nguoi nhan khong duoc de trong!\n");
            continue;
        }
        
        int hasSpaceInMiddle = 0;
        int firstNonSpace = -1;
        int lastNonSpace = -1;
        
        for(int i = 0; i < strlen(inputReceiver); i++){
            if(inputReceiver[i] != ' '){
                if(firstNonSpace == -1){
                    firstNonSpace = i;
                }
                lastNonSpace = i;
            }
        }
        
        if(firstNonSpace != -1 && lastNonSpace != -1){
            for(int i = firstNonSpace + 1; i < lastNonSpace; i++){
                if(inputReceiver[i] == ' '){
                    hasSpaceInMiddle = 1;
                    break;
                }
            }
        }
        
        if(hasSpaceInMiddle){
            printf("Khong duoc phep co khoang trang o giua ma tai khoan!\n");
            continue;
        }
        
        if(!isValidAccountId(cleanedReceiver)){
            continue;
        }
        
        if(!isAlphanumericId(cleanedReceiver)){
            continue;
        }
        
        if(!isAccountActive(cleanedReceiver)){
            printf("Tai khoan nguoi nhan khong ton tai hoac da bi khoa!\n");
            continue;
        }
        
        char cleanedSenderCompare[20];
        int startS = 0;
        int endS = strlen(senderId) - 1;
        while(startS <= endS && senderId[startS] == ' '){
            startS++;
        }
        while(endS >= startS && senderId[endS] == ' '){
            endS--;
        }
        int cleanLengthS = endS - startS + 1;
        if(cleanLengthS > 0){
            strncpy(cleanedSenderCompare, senderId + startS, cleanLengthS);
            cleanedSenderCompare[cleanLengthS] = '\0';
        }
        
        if(strcmp(cleanedSenderCompare, cleanedReceiver) == 0){
            printf("Khong the chuyen tien cho chinh minh!\n");
            continue;
        }
        
        strcpy(receiverId, inputReceiver);
        validReceiver = 1;
    }
    
    int validAmount = 0;
    while(!validAmount){
        printf("Nhap so tien chuyen: ");
        
        char amountInput[20];
        fgets(amountInput, 20, stdin);
        amountInput[strcspn(amountInput, "\n")] = 0;
        
        char cleanedAmount[20];
        int start = 0;
        int end = strlen(amountInput) - 1;
        
        while(start <= end && amountInput[start] == ' '){
            start++;
        }
        while(end >= start && amountInput[end] == ' '){
            end--;
        }
        
        int cleanLength = end - start + 1;
        if(cleanLength > 0){
            strncpy(cleanedAmount, amountInput + start, cleanLength);
            cleanedAmount[cleanLength] = '\0';
        } else {
            strcpy(cleanedAmount, "");
        }
        
//        printf("So tien sau khi xoa khoang trang: '%s'\n", cleanedAmount);
        
        if(strlen(cleanedAmount) == 0){
            printf("So tien khong duoc de trong!\n");
            continue;
        }
        
        int isNumber = 1;
        int dotCount = 0;
        for(int i = 0; i < strlen(cleanedAmount); i++){
            if(cleanedAmount[i] == '.'){
                dotCount++;
                if(dotCount > 1){
                    isNumber = 0;
                    break;
                }
            }
            else if(!isdigit(cleanedAmount[i])){
                isNumber = 0;
                break;
            }
        }
        
        if(!isNumber){
            printf("So tien phai la mot so hop le!\n");
            continue;
        }
        
        amount = atof(cleanedAmount);
        
        if(!isValidAmount(amount)){
            printf("So tien phai lon hon 0!\n");
            continue;
        }
        
        double senderBalance = getAccountBalance(senderId);
        if(senderBalance < amount){
            printf("So du khong du! So du hien tai: %.2f\n", senderBalance);
            continue;
        }
        
        if(amount > 1000000000){
            printf("So tien qua lon! Toi da 1,000,000,000 VND\n");
            continue;
        }
        
        if(amount < 1000){ // Toi thieu 1,000 VND
            printf("So tien qua nho! Toi thieu 1,000 VND\n");
            continue;
        }
        
        validAmount = 1;
    }
    
    int confirmTransfer = 0;
    while(!confirmTransfer){
        printf("\nXAC NHAN CHUYEN KHOAN\n");
        printf("Nguoi gui: %s\n", senderId);
        printf("Nguoi nhan: %s\n", receiverId);
        printf("So tien: %.2f VND\n", amount);
        printf("\nBan co CHAC CHAN muon thuc hien chuyen khoan nay?\n");
        printf("1. CO, chuyen khoan ngay\n");
        printf("2. KHONG, huy thao tac\n");
        printf("Chon: ");
        
        char confirmInput[10];
        fgets(confirmInput, 10, stdin);
        confirmInput[strcspn(confirmInput, "\n")] = 0;
        
        char cleanedConfirm[10];
        int start = 0;
        int end = strlen(confirmInput) - 1;
        
        while(start <= end && confirmInput[start] == ' '){
            start++;
        }
        while(end >= start && confirmInput[end] == ' '){
            end--;
        }
        
        int cleanLength = end - start + 1;
        if(cleanLength > 0){
            strncpy(cleanedConfirm, confirmInput + start, cleanLength);
            cleanedConfirm[cleanLength] = '\0';
        } else {
            strcpy(cleanedConfirm, "");
        }
        
//        printf("Xac nhan sau khi xoa khoang trang: '%s'\n", cleanedConfirm);
        
        if(strlen(cleanedConfirm) == 0){
            printf("Da huy thao tac chuyen khoan.\n");
            return;
        }
        
        if(strlen(cleanedConfirm) != 1){
            printf("Chi duoc nhap 1 ky tu! Vui long chon 1 hoac 2.\n");
            continue;
        }
        
        char confirmChoice = cleanedConfirm[0];
        
        if(confirmChoice == '1'){
            confirmTransfer = 1;
        }
        else if(confirmChoice == '2'){
            printf("Da huy thao tac chuyen khoan.\n");
            return;
        }
        else{
            printf("Lua chon khong hop le! Vui long chon 1 hoac 2.\n");
        }
    }
    
    int senderFound = -1, receiverFound = -1;
    
    for(int i = 0; i < accountCount; i++){
        char cleanedDbId[20];
        int start = 0;
        int end = strlen(accounts[i].accountId) - 1;
        
        while(start <= end && accounts[i].accountId[start] == ' '){
            start++;
        }
        while(end >= start && accounts[i].accountId[end] == ' '){
            end--;
        }
        
        int cleanLength = end - start + 1;
        if(cleanLength > 0){
            strncpy(cleanedDbId, accounts[i].accountId + start, cleanLength);
            cleanedDbId[cleanLength] = '\0';
        }
        
        char cleanedSender[20];
        start = 0;
        end = strlen(senderId) - 1;
        while(start <= end && senderId[start] == ' '){
            start++;
        }
        while(end >= start && senderId[end] == ' '){
            end--;
        }
        cleanLength = end - start + 1;
        if(cleanLength > 0){
            strncpy(cleanedSender, senderId + start, cleanLength);
            cleanedSender[cleanLength] = '\0';
        }
        
        char cleanedReceiver[20];
        start = 0;
        end = strlen(receiverId) - 1;
        while(start <= end && receiverId[start] == ' '){
            start++;
        }
        while(end >= start && receiverId[end] == ' '){
            end--;
        }
        cleanLength = end - start + 1;
        if(cleanLength > 0){
            strncpy(cleanedReceiver, receiverId + start, cleanLength);
            cleanedReceiver[cleanLength] = '\0';
        }
        
        if(strcmp(cleanedDbId, cleanedSender) == 0){
            accounts[i].balance -= amount;
            senderFound = i;
        }
        if(strcmp(cleanedDbId, cleanedReceiver) == 0){
            accounts[i].balance += amount;
            receiverFound = i;
        }
    }
    
    Transaction newTrans;
    generateTransactionId(newTrans.transId);
    strcpy(newTrans.senderId, senderId);
    strcpy(newTrans.receiverId, receiverId);
    newTrans.amount = amount;
    strcpy(newTrans.type, "Transfer");
    getCurrentTime(newTrans.date);
    
    transactions[transactionCount++] = newTrans;
    
    printf("\nCHUYEN KHOAN THANH CONG!\n");
    printf("Thong tin giao dich:\n");
    printf("- Ma giao dich: %s\n", newTrans.transId);
    printf("- Tu tai khoan: %s\n", senderId);
    printf("- Den tai khoan: %s\n", receiverId);
    printf("- So tien: %.2f VND\n", amount);
    printf("- Thoi gian: %s\n", newTrans.date);
    printf("- So du moi cua nguoi gui: %.2f VND\n", accounts[senderFound].balance);
    printf("- So du moi cua nguoi nhan: %.2f VND\n", accounts[receiverFound].balance);
}

//8.Lich su giao dich
void transactionHistory(){
    if(accountCount == 0){
        printf("Danh sach tai khoan trong! Can co tai khoan de xem lich su giao dich.\n");
        return;
    }
    
    char accountId[20];
    
    int validAccount = 0;
    while(!validAccount){
        printf("Nhap ma tai khoan: ");
        
        char inputId[30];
        fgets(inputId, 30, stdin);
        inputId[strcspn(inputId, "\n")] = 0;
        
        char cleanedId[20];
        int start = 0;
        int end = strlen(inputId) - 1;
        
        while(start <= end && inputId[start] == ' '){
            start++;
        }
        while(end >= start && inputId[end] == ' '){
            end--;
        }
        
        int cleanLength = end - start + 1;
        if(cleanLength > 0){
            strncpy(cleanedId, inputId + start, cleanLength);
            cleanedId[cleanLength] = '\0';
        } else {
            strcpy(cleanedId, "");
        }
        
//        printf("Ma TK sau khi xoa khoang trang: '%s'\n", cleanedId);
        
        // KIEM TRA CAC LOI CO THE XAY RA
        if(strlen(cleanedId) == 0){
            printf("Ma tai khoan khong duoc de trong!\n");
            continue;
        }
        
        int hasSpaceInMiddle = 0;
        int firstNonSpace = -1;
        int lastNonSpace = -1;
        
        for(int i = 0; i < strlen(inputId); i++){
            if(inputId[i] != ' '){
                if(firstNonSpace == -1){
                    firstNonSpace = i;
                }
                lastNonSpace = i;
            }
        }
        
        if(firstNonSpace != -1 && lastNonSpace != -1){
            for(int i = firstNonSpace + 1; i < lastNonSpace; i++){
                if(inputId[i] == ' '){
                    hasSpaceInMiddle = 1;
                    break;
                }
            }
        }
        
        if(hasSpaceInMiddle){
            printf("Khong duoc phep co khoang trang o giua ma tai khoan!\n");
            continue;
        }
        
        if(!isValidAccountId(cleanedId)){
            continue;
        }
        
        if(!isAlphanumericId(cleanedId)){
            continue;
        }
        
        if(!isAccountIdExist(cleanedId)){
            printf("Tai khoan '%s' khong ton tai!\n", cleanedId);
            continue;
        }
        
        strcpy(accountId, inputId);
        validAccount = 1;
    }
    
    if(transactionCount == 0){
        printf("\nTai khoan '%s' chua co giao dich nao.\n", accountId);
        return;
    }
    
    printf("\n=== LICH SU GIAO DICH - Tai khoan: %s ===\n", accountId);
    printf("%-15s %-12s %-10s %-20s %s\n", 
           "Ma GD", "So Tien", "Loai", "Thoi Gian", "Tai khoan nhan");
    printf("------------------------------------------------------------------------\n");
    
    int found = 0;
    for(int i = 0; i < transactionCount; i++){
        char cleanedTransSender[20], cleanedTransReceiver[20];
        char cleanedInputId[20];
        
        int start = 0;
        int end = strlen(transactions[i].senderId) - 1;
        while(start <= end && transactions[i].senderId[start] == ' '){
            start++;
        }
        while(end >= start && transactions[i].senderId[end] == ' '){
            end--;
        }
        int cleanLength = end - start + 1;
        if(cleanLength > 0){
            strncpy(cleanedTransSender, transactions[i].senderId + start, cleanLength);
            cleanedTransSender[cleanLength] = '\0';
        }
        
        start = 0;
        end = strlen(transactions[i].receiverId) - 1;
        while(start <= end && transactions[i].receiverId[start] == ' '){
            start++;
        }
        while(end >= start && transactions[i].receiverId[end] == ' '){
            end--;
        }
        cleanLength = end - start + 1;
        if(cleanLength > 0){
            strncpy(cleanedTransReceiver, transactions[i].receiverId + start, cleanLength);
            cleanedTransReceiver[cleanLength] = '\0';
        }
        
        start = 0;
        end = strlen(accountId) - 1;
        while(start <= end && accountId[start] == ' '){
            start++;
        }
        while(end >= start && accountId[end] == ' '){
            end--;
        }
        cleanLength = end - start + 1;
        if(cleanLength > 0){
            strncpy(cleanedInputId, accountId + start, cleanLength);
            cleanedInputId[cleanLength] = '\0';
        }
        
        if(strcmp(cleanedTransSender, cleanedInputId) == 0 || 
           strcmp(cleanedTransReceiver, cleanedInputId) == 0){
            
            char type[10];
            char partnerAccount[20];
            
            if(strcmp(cleanedTransSender, cleanedInputId) == 0){
                strcpy(type, "OUT");
                strcpy(partnerAccount, transactions[i].receiverId);
            } else {
                strcpy(type, "IN");
                strcpy(partnerAccount, transactions[i].senderId);
            }
            
            printf("%-15s %-12.2f %-10s %-20s %s\n", 
                   transactions[i].transId,
                   transactions[i].amount,
                   type,
                   transactions[i].date,
                   partnerAccount);
            found = 1;
        }
    }
    
    if(!found){
        printf("\nTai khoan '%s' chua co giao dich nao.\n", accountId);
    } else {
        printf("\nTong so giao dich: %d\n", found);
    }
}

void displayMenu() {
    printf("\n=== HE THONG QUAN LY TAI KHOAN NGAN HANG ===\n");
    printf("1. Them tai khoan moi\n");
    printf("2. Cap nhat thong tin tai khoan\n");
    printf("3. Khoa tai khoan\n");
    printf("4. Tim kiem tai khoan\n");
    printf("5. Danh sach tai khoan (phan trang)\n");
    printf("6. Sap xep tai khoan\n");
    printf("7. Chuyen khoan\n");
    printf("8. Lich su giao dich\n");
    printf("9. Thoat\n");
    printf("Chon chuc nang: ");
}

int main() {
    int choice;
    
    srand(time(NULL));
    
    strcpy(accounts[0].accountId, "ACC001");
    strcpy(accounts[0].fullName, "Nguyen Van A");
    strcpy(accounts[0].phone, "0912345678");
    accounts[0].balance = 1000000;
    accounts[0].status = 1;
    accountCount++;
    
    strcpy(accounts[1].accountId, "ACC002");
    strcpy(accounts[1].fullName, "Tran Thi B");
    strcpy(accounts[1].phone, "0987654321");
    accounts[1].balance = 500000;
    accounts[1].status = 1;
    accountCount++;
    
   while(1){
        displayMenu();
        if(scanf("%d", &choice) != 1){
            printf("Lua chon khong hop le! Vui long nhap so.\n");
            while(getchar() != '\n'); 
            continue;
        }
        getchar(); 
        
        switch(choice){
            case 1: addAccount(); break;
            case 2: updateAccount(); break;
            case 3: lockAccount(); break;
            case 4: searchAccounts(); break;
            case 5: displayAccounts(); break;
            case 6: sortAccounts(); break;
            case 7: transferMoney(); break;
            case 8: transactionHistory(); break;
            case 9: 
                printf("Cam on da su dung he thong!\n");
                exit(0);
            default:
                printf("Lua chon khong hop le! Vui long chon tu 1 den 9.\n");
        }
    }
    
    return 0;
}			

















