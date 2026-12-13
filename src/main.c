#include <stdio.h>
#include <stdlib.h>

// Sayı Okuma Fonksiyonu
int read_double(const char *prompt, double *value)
{
    int read_count;
    int character;

    while(1){
        int invalid_input = 0;  //invalid_input: Sayıdan sonra kalan bölümde uygunsuz karakter var mı?

        printf("%s", prompt);
        read_count = scanf("%lf", value);  // read_count: "scanf" bir sayı okuyabildi mi?

        // Satirin kalaninda uygunsuz karakter var mi?
        while ((character = getchar()) != '\n' && character != EOF) {
            if (character != ' ' && character != '\t') {
                invalid_input = 1;
            }
        }

        // Gecerli sayi alindi: fonksiyondan basariyla cik.
        if (read_count == 1 && invalid_input == 0) {
            return 1;
        }

        // Giris bittiyse yeniden sormayi birak.
        if (character == EOF) {
            return 0;
        }

        printf("Gecersiz giris. Tek bir sayi giriniz.\n");        
    }
}

// Deney Tutanağı Giriş Bilgileri Yazdırma Fonksiyonu
void print_report_header(const char *engineer_name, const char *registration_number, int experiment_no, const char *experiment_name)
{
    printf("\n===== DENEY TUTANAGI =====\n");
    printf("Muhendis: %s", engineer_name);
    printf("Sicil No: %s", registration_number);
    printf("Deney %d: %s\n", experiment_no, experiment_name);
}

//En Yüksek ve En Düşük Sonucu Bulan Fonksiyon
void find_extremes(const double *results, int count, int *max_index, int *min_index)
{
    *max_index = 0;
    *min_index = 0;

    for(int i=1;i<count;i++){
        if (*(results + i) > *(results + *max_index)) {
            *max_index = i;
        }
        if (*(results + i) < *(results + *min_index)) {
            *min_index = i;
        }
    }
}

//"Isı Miktarı Deneyi" Fonksiyonu
void heat_quantity_experiment(const char **materials, const double *specific_heat, const char *engineer_name,const char *registration_number)
{
    double mass;
    double temperature_change;
    int max_index;
    int min_index;

    if(read_double("Kutleyi giriniz (kg): ", &mass) == 0)
        return;
    
    mass = (mass < 0) ? -mass : mass;

    if(read_double("Sicaklik degisimini giriniz (C): ", &temperature_change) == 0)
        return;

    double *results = calloc(8, sizeof(double));

    if(results == NULL){
        printf("Sonuclar icin bellek ayrilamadi.\n");
        return;
    }

    for(int i=0;i<8;i++)
        *(results+i) = (*(specific_heat+i))*mass*temperature_change;

    print_report_header(engineer_name, registration_number, 1, "Isi Miktari");
    printf("Girdiler: m = %.2f kg, Delta T = %.2f C\n", mass, temperature_change);
    printf("----------------------------------------\n");

    for (int i = 0; i < 8; i++) 
        printf("%-12s: Q = %10.2f J\n",*(materials + i), *(results + i));

    find_extremes(results, 8, &max_index, &min_index);
    printf("----------------------------------------\n");
    printf("En yuksek: %s (%.2f J)\n",*(materials + max_index), *(results + max_index));
    printf("En dusuk: %s (%.2f J)\n", *(materials + min_index), *(results + min_index));
    printf("----------------------------------------\n");

    free(results);
}

int main(void) 
{ 
    char engineer_name[100];
    char registration_number[50];
    
    const char *experiment_name = NULL; // Secilen deneyin sabit metin olarak adi.
    int experiments_no = -1; // Ilk okuma basarisiz olsa da secim tanimlidir.
    int read_count;  // scanf'in atama sayisi; okuma baslamadan giris biterse EOF.
    int character;  // getchar sonucunu ve EOF degerini tutar.

    const char *materials[8] = {"Aluminyum", "Bakir", "Demir", "Gumus", "Altin", "Kursun", "Titanyum","Cam"};
    double specific_heat[8] = {900, 385, 450, 235, 129, 128, 523, 840};  // özgül ısı
    double density[8] = {2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500};  // özkütle dizisi
    double expansion_coefficient[8] = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};  // Boyca uzama katsayisi, alfa (1/K)
    double thermal_conductivity[8] = {237, 401, 80, 429, 318, 35, 22, 1.0};  // Isi iletkenligi, k (W/(m.K))
    const double water_specific_heat = 4186;  // Suyun ozgul isisi (J/(kg.K))

    // Muhendis bilgileri oturum basinda bir kez alinir.
    printf("Muhendisin adi ve soyadi: ");
    fgets(engineer_name, sizeof engineer_name, stdin); 
    printf("Muhendisin sicil numarasi: ");
    fgets(registration_number, sizeof registration_number, stdin);

    // Kullanici 0 secene kadar deney menusunu tekrarlar.
    do{
        printf("\n===== Deney Menusu =====\n1. Isi Miktari\n2. Sicaklik Degisimi\n3. Kutle Olcumu\n4. Isi Sigasi\n5. Boyca Uzama\n6. Hacimce Genlesme\n7. Isi Iletimi\n8. Isitici Suresi\n9. Isil Denge\n0. Cikis\n\n");
        printf("Deney seciniz: ");
        read_count = scanf("%d", &experiments_no);

        // Deney secimi tam sayi olarak okunabildiyse devam eder.
        if(read_count == 1){

            int invalid_input = 0;  // Her secimde satirin kalani yeniden kontrol edilir.

            // Sayidan sonra yalnizca bosluk veya tab bulunmasina izin verir.
            while((character = getchar()) != '\n' && character != EOF){
                if (character != ' ' && character != '\t') {
                    invalid_input = 1;  // Sayıdan sonra uygun olmayan bir karakter bulunmuş.
                }    
            }

            // 3abc, 3.5 veya 3 4 gibi girislerde deneyin secilmesini onler.
            if (invalid_input == 1) {
                printf("Gecersiz giris. Yalnizca tek bir tam sayi giriniz.\n");
                experiments_no = -1;  // 0abc gibi hatali girislerin cikis yapmasini onler.
                continue;  // Kalan islemleri atlayip do-while kosuluna gider.
            }

            // Gecerli deney numarasini deney adiyla eslestirir.
            switch (experiments_no)
            {
            case 1:
                experiment_name = "Isi Miktari";
                break;
            case 2:
                experiment_name = "Sicaklik Degisimi";
                break;
            case 3:
                experiment_name = "Kutle Olcumu";
                break;
            case 4:
                experiment_name = "Isi Sigasi";
                break;
            case 5:
                experiment_name = "Boyca Uzama";
                break;
            case 6:
                experiment_name = "Hacimce Genlesme";
                break;
            case 7:
                experiment_name = "Isi Iletimi";
                break;
            case 8:
                experiment_name = "Isitici Suresi";
                break;
            case 9:
                experiment_name = "Isil Denge";
                break;
            default:
                break;
            }

            // Deney verileri yazdırılır.
            if(experiments_no >= 1 && experiments_no <= 9){
                switch (experiments_no)
                {
                case 1:
                    heat_quantity_experiment(materials, specific_heat,engineer_name, registration_number);                    
                    break;
                case 2:
                    break;
                case 3:
                    break;
                case 4:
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
                    break;
                default:
                    break;
                }
            }

            else if(experiments_no == 0)
                printf("Cikis secildi. Program sonlandiriliyor.\n");

            else{
                printf("Gecersiz deney numarasi. Deney secmek icin 1-9 arasinda, cikmak icin 0 giriniz.\n\n");
            }
        }

        // Sayi olarak okunamayan satiri tuketerek yeniden giris alinmasini saglar.
        else{
            while((character = getchar()) != '\n' && character != EOF); 

            // Giris sona erdiyse veya okuma surdurulemiyorsa menu dongusunden cikar.
            if(character == EOF){
                printf("Giris sona erdi veya okunamadi. Program sonlandiriliyor.\n");
                break;
            }

            printf("Giris tam sayi olarak okunamadi. Deney secmek icin 1-9 arasinda, cikmak icin 0 giriniz.\n\n");
            experiments_no = -1;
        }

    } while (experiments_no !=0);

    return 0;
}