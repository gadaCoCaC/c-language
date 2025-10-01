#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int td = 0;

struct Header { //struct judul
    char l[300], c[300], p[300], r[300], b[300], cp[300], t[300], f[300];
};

struct alldata { //struct untuk semua data
    char l[300], c[300], t[300], f[300];
    long long p;
    int r, b, cp;
};

void RD(struct alldata *list, struct Header *header) { //untuk membaca isi file
    FILE *file = fopen("file.csv", "r");
    if (file != NULL) {
        int count = 0;
        while (!feof(file)) {
            if (count == 0) {
                fscanf(file, "%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%s\n", 
                       header[count].l, header[count].c, header[count].p, 
                       header[count].r, header[count].b, header[count].cp, 
                       header[count].t, header[count].f);
                strcpy(header[count].l, "Location");
                strcpy(header[count].c, "City");
                count++;
            } else {
                fscanf(file, "%[^,],%[^,],%lld,%d,%d,%d,%[^,],%s\n", 
                       list[count].l, list[count].c, &list[count].p, 
                       &list[count].r, &list[count].b, &list[count].cp, 
                       list[count].t, list[count].f);
                count++;
                td++;
            }
        }
        fclose(file);
    }
}

void datadis(struct alldata *list, struct Header *header) { //untuk menampilkan data
    int numRows;
    printf("Number of rows: ");
    scanf("%d", &numRows);
    getchar();
    int count = 0;
    printf("%-30s %-18s %-13s %-7s %-12s %-12s %-13s %-10s\n",
           header[count].l, header[count].c, header[count].p, 
           header[count].r, header[count].b, header[count].cp, 
           header[count].t, header[count].f);
    count++;

    if (numRows > td) {
        numRows = td;
    }

    for (int i = 1; i <= numRows; i++) {
        printf("%-30s %-18s %-13lld %-7d %-12d %-12d %-13s %-10s\n",
               list[i].l, list[i].c, list[i].p, 
               list[i].r, list[i].b, list[i].cp, 
               list[i].t, list[i].f);
    }
    printf("\n");
}


void caridata(struct alldata *list, struct Header *header) { //untuk mencari data
    printf("Choose column: ");
    char inputkolom[50];
    char inpFind[50];
    int index[5000] = {0};
    int check = 0;
    int count = 0;
    int it_index = 0;
    scanf("%s", inputkolom);
    printf("What data do you want to find? ");
    scanf("%s", inpFind);

    for (int i = 1; i <= td; i++) {
        if (strcmp(inputkolom, "Location") == 0) { //membandingkan jika input kolom = location
            if (strcmp(inpFind, list[i].l) == 0) { // membandingkan jika input yang ingin dicari = data di file
                index[it_index] = i;
                it_index++;
                check = 1; //sbg penanda
            }
        } else if (strcmp(inputkolom, "City") == 0) {
            if (strcmp(inpFind, list[i].c) == 0) {
                index[it_index] = i;
                it_index++;
                check = 1;
            }
        } else if (strcmp(inputkolom, "Price") == 0) {
            if (atoll(inpFind) == list[i].p) {
                index[it_index] = i;
                it_index++;
                check = 1;
            }
        } else if (strcmp(inputkolom, "Rooms") == 0) {
            if (atoi(inpFind) == list[i].r) {
                index[it_index] = i;
                it_index++;
                check = 1;
            }
        } else if (strcmp(inputkolom, "Bathrooms") == 0) {
            if (atoi(inpFind) == list[i].b) {
                index[it_index] = i;
                it_index++;
                check = 1;
            }
        } else if (strcmp(inputkolom, "CarParks") == 0) {
            if (atoi(inpFind) == list[i].cp) {
                index[it_index] = i;
                it_index++;
                check = 1;
            }
        } else if (strcmp(inputkolom, "Type") == 0) {
            if (strcmp(inpFind, list[i].t) == 0) {
                index[it_index] = i;
                it_index++;
                check = 1;
            }
        } else if (strcmp(inputkolom, "Furnish") == 0) {
            if (strcmp(inpFind, list[i].f) == 0) {
                index[it_index] = i;
                it_index++;
                check = 1;
            }
        }
    }

    if (check == 0) {
        printf("Data not found\n");
    } else if (check == 1) {
        printf("Data found. Detail of data:\n");
        printf("%-30s %-18s %-13s %-7s %-12s %-12s %-13s %-10s\n",
               header[count].l, header[count].c, header[count].p, 
               header[count].r, header[count].b, header[count].cp, 
               header[count].t, header[count].f);
        count++;
        for (int j = 0; j < it_index; j++) {
            int lok = index[j];
            printf("%-30s %-18s %-13lld %-7d %-12d %-12d %-13s %-10s\n",
                   list[lok].l, list[lok].c, list[lok].p, 
                   list[lok].r, list[lok].b, list[lok].cp, 
                   list[lok].t, list[lok].f);
        }
    }
}

void swapData(struct alldata *a, struct alldata *b) { //untuk menukar data
    struct alldata temp = *a;
    *a = *b;
    *b = temp;
}

void datasort(struct alldata *list, struct Header *header) { //untuk mengurutkan data
    printf("Choose column: ");
    char inputkolom[50];
    char inputSort[50];
    int count = 0;
    scanf("%s", inputkolom);
    printf("Sort ascending or descending? ");
    scanf("%s", inputSort);

    if (strcmp(inputSort, "asc") == 0) { //membandingkan apakah yg diinput asc
        for (int i = 1; i <= td - 1; i++) {
            for (int j = 1; j <= td - i - 1; j++) {
                if (strcmp(inputkolom, "Location") == 0 && strcmp(list[j].l, list[j + 1].l) > 0) { //membandingkan apakah kolom diinput adalah location & membandingkan jika list [j] lebih besar daripada list[j+1]
				//jika iya maka swap dilakukan
                    swapData(&list[j], &list[j + 1]); 
                } else if (strcmp(inputkolom, "City") == 0 && strcmp(list[j].c, list[j + 1].c) > 0) { //membandingkan apakah kolom diinput adalah city
                    swapData(&list[j], &list[j + 1]);
                } else if (strcmp(inputkolom, "Price") == 0 && list[j].p > list[j + 1].p) { //membandingkan apakah kolom diinput adalah price
                    swapData(&list[j], &list[j + 1]);
                } else if (strcmp(inputkolom, "Rooms") == 0 && list[j].r > list[j + 1].r) { //membandingkan apakah kolom diinput adalah rooms
                    swapData(&list[j], &list[j + 1]);
                } else if (strcmp(inputkolom, "Bathrooms") == 0 && list[j].b > list[j + 1].b) { //membandingkan apakah kolom diinput adalah bathrooms
                    swapData(&list[j], &list[j + 1]);
                } else if (strcmp(inputkolom, "CarParks") == 0 && list[j].cp > list[j + 1].cp) { //membandingkan apakah kolom diinput adalah carparks
                    swapData(&list[j], &list[j + 1]);
                } else if (strcmp(inputkolom, "Type") == 0 && strcmp(list[j].t, list[j + 1].t) > 0) { //membandingkan apakah kolom diinput adalah type
                    swapData(&list[j], &list[j + 1]);
                } else if (strcmp(inputkolom, "Furnish") == 0 && strcmp(list[j].f, list[j + 1].f) > 0) { //membandingkan apakah kolom diinput adalah furnish
                    swapData(&list[j], &list[j + 1]);
                }
            }
        }
    } else if (strcmp(inputSort, "desc") == 0) { //membandingkan apakah yang diinput desc
        for (int i = 1; i <= td - 1; i++) {
            for (int j = 1; j <= td - i - 1; j++) {
                if (strcmp(inputkolom, "Location") == 0 && strcmp(list[j].l, list[j + 1].l) < 0) { //membandingkan apakah kolom diinput adalah location & membandingkan jika list [j] lebih kecil daripada list[j+1]
				//jika iya maka swap dilakukan
                    swapData(&list[j], &list[j + 1]);
                } else if (strcmp(inputkolom, "City") == 0 && strcmp(list[j].c, list[j + 1].c) < 0) {
                    swapData(&list[j], &list[j + 1]);
                } else if (strcmp(inputkolom, "Price") == 0 && list[j].p < list[j + 1].p) {
                    swapData(&list[j], &list[j + 1]);
                } else if (strcmp(inputkolom, "Rooms") == 0 && list[j].r < list[j + 1].r) {
                    swapData(&list[j], &list[j + 1]);
                } else if (strcmp(inputkolom, "Bathrooms") == 0 && list[j].b < list[j + 1].b) {
                    swapData(&list[j], &list[j + 1]);
                } else if (strcmp(inputkolom, "CarParks") == 0 && list[j].cp < list[j + 1].cp) {
                    swapData(&list[j], &list[j + 1]);
                } else if (strcmp(inputkolom, "Type") == 0 && strcmp(list[j].t, list[j + 1].t) < 0) {
                    swapData(&list[j], &list[j + 1]);
                } else if (strcmp(inputkolom, "Furnish") == 0 && strcmp(list[j].f, list[j + 1].f) < 0) {
                    swapData(&list[j], &list[j + 1]);
                }
            }
        }
    }

    printf("Data found. Detail of data:\n");
    printf("%-30s %-18s %-13s %-7s %-12s %-12s %-13s %-10s\n",
           header[count].l, header[count].c, header[count].p, 
           header[count].r, header[count].b, header[count].cp, 
           header[count].t, header[count].f);
    count++;

    for (int i = 1; i <= 10; i++) {
        printf("%-30s %-18s %-13lld %-7d %-12d %-12d %-13s %-10s\n",
               list[i].l, list[i].c, list[i].p, 
               list[i].r, list[i].b, list[i].cp, 
               list[i].t, list[i].f);
    }
}

void dataexp(struct alldata *list, struct Header *header) { //untuk eksport data
    printf("File name: ");
    char fileBaru[50];
    char add[] = ".csv";
    int count = 0;
    scanf("%[^\n]", fileBaru);
    strcat(fileBaru, add); //menggabungkan nama file baru dengan .csv
    FILE *baru = fopen(fileBaru, "w");
    fprintf(baru, "%s,%s,%s,%s,%s,%s,%s,%s\n", 
            header[count].l, header[count].c, header[count].p, 
            header[count].r, header[count].b, header[count].cp, 
            header[count].t, header[count].f); //untuk menulis data kedalam file baru
    count++;

    for (int i = 1; i <= td; i++) {
        fprintf(baru, "%s,%s,%lld,%d,%d,%d,%s,%s\n",
                list[i].l, list[i].c, list[i].p, 
                list[i].r, list[i].b, list[i].cp, 
                list[i].t, list[i].f);
    }

    printf("Data successfully written to file %s!\n", fileBaru);
    fclose(baru);
}



int main() {
    struct alldata *list = (struct alldata *)calloc(5000, sizeof(struct alldata));
    struct Header *header = (struct Header *)calloc(5000, sizeof(struct Header));
    RD(list, header);

    while (1) {
        printf("What do you want to do?\n");
        printf("1. Display data\n");
        printf("2. Search data\n");
        printf("3. Sort data\n");
        printf("4. Export data\n");
        printf("5. Exit\n");

        int choice;
        printf("Your choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                datadis(list, header);
                break;
          case 2:
                caridata(list, header);
                break;
            case 3:
                datasort(list, header);
                break;
            case 4:
                dataexp(list, header);
                break;
            case 5:
            	printf("You exit! \n");
                break;
            default:
                printf("Try another valid input. \n");
        }
        if(choice == 5){
        	break;
		}
    }

    return 0;
}

