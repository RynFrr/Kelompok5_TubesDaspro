#include <stdio.h>
#include <string.h> 

// Warna
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"

struct film {
    int id;
    char judul[50];
    char genre[50];
    int durasi;
    float rating;
    int harga;
};

void cetakFilm(struct film f) {
    printf(CYAN "ID      : %d\n", f.id);
    printf("Judul   : %s\n", f.judul);
    printf("Genre   : %s\n", f.genre);
    printf("Durasi  : %d menit\n", f.durasi);
    printf("Rating  : %.1f\n", f.rating);
    printf("Harga   : %d\n", f.harga);
    printf(RESET YELLOW "--------------------------\n" RESET);
}

void cetakKursi(int kursi[5][5]){

    printf(RESET YELLOW"===================KURSI===================\n" RESET);
    for(int i=0; i<5; i++){
        for(int j=0; j<5; j++){

            if (kursi[i][j] == 0) {
                printf(BLUE" [" RESET RED " 00 " RESET BLUE "]  ");
            }
            else if (kursi[i][j] < 10) {
                printf(" [ 0%d ]  ", kursi[i][j]);
            }
            else {
                printf(" [ %d ]  ", kursi[i][j]);
            }
        }
        printf("\n");
    }
    printf(RESET YELLOW"===========================================\n" RESET BLUE);

    printf("\n\n\n");

    printf("||---------------------------------------||\n");
    printf("||                                       ||\n");
    printf("||                 LAYAR                 ||\n");
    printf("||                                       ||\n");
    printf("||                                       ||\n");
    printf("||---------------------------------------||\n" RESET);
}


int hitungHarga(int tiket, int harga){ 
    return tiket * harga;
}

void struk(struct film f, int jumlah, int total, int kursi[]) {
    printf(YELLOW "\n\n=========== STRUK PEMBELIAN ===========\n" RESET);
    printf(GREEN "Judul Film : %s\n", f.judul);
    printf("Genre      : %s\n", f.genre);
    printf("Durasi     : %d menit\n", f.durasi);
    printf("Rating     : %.1f\n", f.rating);
    printf("Harga/Tkt  : %d\n", f.harga);
    printf("---------------------------------------\n");
    printf("Jumlah Tiket : %d\n", jumlah);

    printf("Kursi        : ");
    for(int i=0; i<jumlah; i++){
        printf("%d ", kursi[i]);
    }
    printf("\n");

    printf("Total Bayar  : %d\n", total);
    printf(RESET YELLOW "=============TERIMA-KASIH=============\n" RESET);
}

void resetKursi() {
    FILE *file = fopen("kursi.txt", "w");
    if (!file) {
        printf("Error!\n");
        return;
    }

    int nomor = 1;
    int kursi[5][5];

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            kursi[i][j] = nomor;
            nomor++;
            fprintf(file, "%d ", kursi[i][j]);
        }
        fprintf(file, "\n");
    }

    fclose(file);
    printf(YELLOW"Kursi telah kembali seperti semula!\n"RESET);
}

int main() {

    int id, jumlah, nomorKursi, total, pilihan;
    int valid;
    int password = 1234;
    int otp;

    int kursiDipilih[25];

    int letakKursi[5][5] = {
        {1, 2, 3, 4, 5},
        {6, 7, 8, 9, 10},
        {11, 12, 13, 14, 15},
        {16, 17, 18, 19, 20},
        {21, 22, 23, 24, 25},
    };

    FILE *read_file = fopen("kursi.txt", "r");

    if (read_file != NULL) {
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                fscanf(read_file, "%d", &letakKursi[i][j]);
        }
    }
    fclose(read_file);
    }

    struct film daftar[3];

    daftar[0].id = 1;
    strcpy(daftar[0].judul, "Avengers");
    strcpy(daftar[0].genre, "Action");
    daftar[0].durasi = 150;
    daftar[0].rating = 8.7;
    daftar[0].harga = 45000;

    daftar[1].id = 2;
    strcpy(daftar[1].judul, "Interstellar");
    strcpy(daftar[1].genre, "Sci-Fi");
    daftar[1].durasi = 169;
    daftar[1].rating = 8.6;
    daftar[1].harga = 50000;
    
    daftar[2].id = 3;
    strcpy(daftar[2].judul, "Frozen");
    strcpy(daftar[2].genre, "Animation");
    daftar[2].durasi = 102;
    daftar[2].rating = 7.4;
    daftar[2].harga = 40000;

    printf(GREEN "1. Pesan Tiket\n");
    printf("2. Reset Semua Kursi\n" RESET);

    valid = 0;

    do{
    printf(GREEN "Pilihan: ");
    scanf("%d", &pilihan);

    if (pilihan != 1 && pilihan != 2) {
        printf(RESET RED "Pilihan tidak tersedia! Silahkan pilih 1 atau 2!\n" RESET);
    }else{
        valid = 1;
    }

    }while (!valid);

    if (pilihan == 2) {
        printf(BLUE "Silahkan masukkan password sebagai admin: ");
        scanf("%d", &otp);
        if(otp != password){
            printf(RESET RED "Password salah, dilarang mereset kursi!\n" RESET);
        }else{
            resetKursi();
        }
    return 0;
    }
    printf(YELLOW "--------DAFTAR-FILM--------\n" RESET);
    for (int i = 0; i < 3; i++) {
        cetakFilm(daftar[i]);
    }

    do{
        printf(BLUE "\nSilahkan pilih film (1-3): ");
        scanf("%d", &id);

        if (id < 1 || id > 3) {
            printf(RESET RED"Film tidak tersedia! Silahkan pilih yang lain!\n"RESET);
            valid = 1;
        } else {
            valid = 0;
        }
    } while(valid);

    do {
        printf(BLUE "Jumlah tiket: ");
        scanf("%d", &jumlah);

        if (jumlah <= 0 || jumlah > 25) {
            printf(RESET RED"Jumlah tidak valid, silahkan pilih ulang!\n"RESET);
        }

    } while (jumlah <= 0 || jumlah >25);

    total = hitungHarga(jumlah, daftar[id-1].harga);

    cetakKursi(letakKursi);

    printf(BLUE "\nSilahkan pilih kursi 1-25 (0 berarti kursi tidak tersedia!):\n" RESET);
    for(int k = 0; k < jumlah; k++) {

        valid = 0;

        do {
            printf(CYAN "Kursi ke-%d (1-25): ", k + 1);
            scanf("%d", &nomorKursi);

            if (nomorKursi < 1 || nomorKursi > 25) {
                printf(RESET RED"Nomor kursi tidak valid! Harus 1-25.\n"RESET);
                continue;
            }

            valid = 0; 
            for (int r = 0; r < 5; r++) {
                for (int c = 0; c < 5; c++) {
                    if (letakKursi[r][c] == nomorKursi) {
                        valid = 1;
                        letakKursi[r][c] = 0;
                    }
                }
            }

            if (!valid) {
                printf(RED"Kursi sudah diambil! Pilih kursi lain.\n"RESET);
            }

        } while (!valid);

        kursiDipilih[k] = nomorKursi;
    }

    FILE *my_file = fopen("kursi.txt", "w");
    if (my_file == NULL) {
        printf("Error: File tidak dapat dibuat!\n");
        return 1;
    }

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
        fprintf(my_file, "%d ", letakKursi[i][j]);
        }
    fprintf(my_file, "\n");
    }

    fclose(my_file);

    struk(daftar[id-1], jumlah, total, kursiDipilih);


    return 0;
}