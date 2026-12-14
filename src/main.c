#include <stdio.h>
#include <stdlib.h>
#include <math.h>

////////////////////////////// PROGRAMA YARDIMCI FONKSIYONLAR //////////////////////////////

// Sayi Okuma Fonksiyonu
int read_double(const char *prompt, double *value)
{
    int read_count;
    int character;

    while(1){
        int invalid_input = 0;  //invalid_input: Sayidan sonra kalan bolumde uygunsuz karakter var mi?

        printf("%s", prompt);
        read_count = scanf("%lf", value);  // read_count: "scanf" bir sayi okuyabildi mi?

        // Satirin kalaninda uygunsuz karakter var mi?
        while ((character = getchar()) != '\n' && character != EOF) {
            if (character != ' ' && character != '\t') 
                invalid_input = 1;
        }

        // Gecerli sayi alindi: fonksiyondan basariyla cik.
        if (read_count == 1 && invalid_input == 0 && isfinite(*value)) 
            return 1;      

        // Giris bittiyse yeniden sormayi birak.
        if (character == EOF) 
            return 0;
        
        printf("Gecersiz giris. Tek bir sayi giriniz.\n");        
    }
}

// Deney Tutanagi Giris Bilgileri Yazdirma Fonksiyonu
void print_report_header(const char *engineer_name, const char *registration_number, int experiment_no, const char *experiment_name)
{
    printf("\n----------------------------------------\n");
    printf("             DENEY TUTANAGI\n");
    printf("----------------------------------------\n");
    printf("Muhendis: %s\n", engineer_name);
    printf("Sicil No: %s\n", registration_number);
    printf("Deney %d: %s\n", experiment_no, experiment_name);
}

// Bos, fazla uzun veya uygun olmayan metin girislerini yeniden ister.
int read_text(const char *prompt, char *text, int capacity, int digits_only)
{
    while (1) {
        char *position = text;
        int character;
        int has_text = 0;
        int too_long = 0;
        int invalid_character = 0;

        printf("%s", prompt);

        while ((character = getchar()) != '\n' && character != EOF) {
            if (position < text + capacity - 1){
                *position = (char)character;
                position++;
            }
            else 
                too_long = 1;

            if (!digits_only && character >= '0' && character <= '9')
                invalid_character = 1;
            
            if (character != ' ' && character != '\t')
                has_text = 1;

            if (digits_only && (character < '0' || character > '9'))
                invalid_character = 1;
        }

        *position = '\0';  // "%s", bellekteki metnin nerede bittigini bilir. 

        if (character == EOF && position == text)
            return 0;

        if (too_long) 
            printf("Giris fazla uzun. Daha kisa bir deger giriniz.\n");
        
        else if (!has_text) 
            printf("Bu alan bos birakilamaz.\n");
        
        else if (invalid_character) {
            if (digits_only)
                printf("Sicil numarasi yalnizca rakamlardan olusmalidir.\n");
            else
                printf("Ad ve soyad rakam iceremez.\n");
        }
        
        else 
            return 1;

        if (character == EOF)
            return 0;
    }
}

// En Yuksek ve En Dusuk Sonucu Bulan Fonksiyon
void find_extremes(const double *results, int count, int *max_index, int *min_index)
{
    *max_index = 0;
    *min_index = 0;

    for(int i=1;i<count;i++){
        if (*(results + i) > *(results + *max_index)) 
            *max_index = i;
        
        if (*(results + i) < *(results + *min_index)) 
            *min_index = i;
    }
}

// Negatif degeri ternary ile pozitife cevirir; sifirsa yeniden ister.
int read_positive_double(const char *prompt, double *value)
{
    while (1) {
        if (read_double(prompt, value) == 0) 
            return 0;

        *value = (*value < 0) ? -*value : *value;

        if (*value != 0) 
            return 1;
        
        printf("Bu deger sifir olamaz. Yeniden giriniz.\n");
    }
}

// Butun deneylerde ayni karsilastirma ve ozet duzenini kullanir.
void print_extreme_results(const char **materials, const double *results, const char *unit)
{
    int max_index;
    int min_index;

    find_extremes(results, 8, &max_index, &min_index);

    printf("----------------------------------------\n");
    printf("En yuksek: %s (%.2f %s)\n", *(materials + max_index), *(results + max_index), unit);
    printf("En dusuk: %s (%.2f %s)\n", *(materials + min_index), *(results + min_index), unit);
}

// Tek sonuc degeri bulunan deneylerin sonuc tablosunu yazdirir.
void print_experiment_results(const char **materials, const double *results, const char *symbol, const char *unit)
{
    printf("----------------------------------------\n");

    for (int i = 0; i < 8; i++)
        printf("%-12s: %s = %10.2f %s\n", *(materials + i), symbol, *(results + i), unit);

    print_extreme_results(materials, results, unit);
}


////////////////////////////// DENEY FONKSIYONLARI //////////////////////////////

//Deney 1: Isi Miktari Deneyi Fonksiyonu
int heat_quantity_experiment(const char **materials, const double *specific_heat, const char *engineer_name,const char *registration_number, double *mass, double *temperature_change)
{
    int max_index;
    int min_index;

    if(read_double("Kutleyi giriniz (kg): ", mass) == 0)
        return 0;
    
     *mass = (*mass < 0) ? -*mass : *mass;

    if(read_double("Sicaklik degisimini giriniz (C): ", temperature_change) == 0)
        return 0;

    double *results = calloc(8, sizeof(double));

    if(results == NULL){
        printf("Sonuclar icin bellek ayrilamadi.\n");
        return 0;
    }

    for(int i=0;i<8;i++)
        *(results + i) =*(specific_heat + i) * (*mass) * (*temperature_change);

    print_report_header(engineer_name, registration_number, 1, "Isi Miktari");
    printf("Girdiler: m = %.2f kg, Delta T = %.2f C\n", *mass, *temperature_change);
    printf("----------------------------------------\n");

    for (int i = 0; i < 8; i++) 
        printf("%-12s: Q = %10.2f J\n",*(materials + i), *(results + i));

    find_extremes(results, 8, &max_index, &min_index);
    printf("----------------------------------------\n");
    printf("En yuksek: %s (%.2f J)\n",*(materials + max_index), *(results + max_index));
    printf("En dusuk: %s (%.2f J)\n", *(materials + min_index), *(results + min_index));

    if (*mass == 0 || *temperature_change == 0) 
        printf("Isi alisverisi yoktur.\n");
    
    else if (*temperature_change < 0) 
        printf("Cisim isi verdi.\n");
    
    else 
        printf("Cisim isi aldi.\n");

    printf("----------------------------------------\n");
    free(results);
    return 1;
}

// Deney 2: Sicaklik Degisimi Deneyi Fonksiyonu
int temperature_change_experiment(const char **materials, const double *specific_heat, const char *engineer_name, const char *registration_number, double *heat, double *mass)
{
    if (read_double("Verilen isiyi giriniz (J): ", heat) == 0)
        return 0;

    if (read_positive_double("Kutleyi giriniz (kg): ", mass) == 0)
        return 0;

    double *results = calloc(8, sizeof(double));

    if (results == NULL) {
        printf("Sonuclar icin bellek ayrilamadi.\n");
        return 0;
    }

    for (int i = 0; i < 8; i++) 
        *(results + i) = (*heat) / ((*mass) * *(specific_heat + i));
    
    print_report_header(engineer_name, registration_number, 2, "Sicaklik Degisimi");
    printf("Girdiler: Q = %.2f J, m = %.2f kg\n", *heat, *mass);
    print_experiment_results(materials, results, "Delta T", "C");

    if (*heat > 0)
        printf("Cisimlarin sicakligi artti.\n");

    else if (*heat < 0) 
        printf("Cisimlarin sicakligi azaldi.\n");
    
    else 
        printf("Sicaklik degisimi olmadi.\n");

    printf("----------------------------------------\n");
    free(results);
    return 1;
}

// Deney 3: Kutle Olcumu Deneyi Fonksiyonu
int mass_measurement_experiment(const char **materials, const double *density, const char *engineer_name, const char *registration_number, double *volume)
{
    if (read_double("Hacmi giriniz (m^3): ", volume) == 0)
        return 0;

    *volume = (*volume < 0) ? -*volume : *volume;

    double *results = calloc(8, sizeof(double));

    if (results == NULL) {
        printf("Sonuclar icin bellek ayrilamadi.\n");
        return 0;
    }

    for (int i = 0; i < 8; i++) 
        *(results + i) = *(density + i) * (*volume);
    
    print_report_header(engineer_name, registration_number, 3, "Kutle Olcumu");
    printf("Girdiler: V = %.6g m^3\n", *volume);
    print_experiment_results(materials, results, "m", "kg");
    printf("Ayni hacimde ozkutlesi buyuk olan malzemenin kutlesi daha buyuktur.\n");

    printf("----------------------------------------\n");
    free(results);
    return 1;
}

// Deney 4: Isi Sigasi Deneyi Fonksiyonu
int heat_capacity_experiment(const char **materials, const double *density, const double *specific_heat, const char *engineer_name, const char *registration_number, double *volume)
{
    if (read_double("Hacmi giriniz (m^3): ", volume) == 0)
        return 0;

    *volume = (*volume < 0) ? -*volume : *volume;

    double *results = calloc(8, sizeof(double));

    if (results == NULL) {
        printf("Sonuclar icin bellek ayrilamadi.\n");
        return 0;
    }

    for (int i = 0; i < 8; i++) {
        double mass = *(density + i) * (*volume);
        *(results + i) = mass * *(specific_heat + i);
    }

    print_report_header(engineer_name, registration_number, 4, "Isi Sigasi");
    printf("Girdiler: V = %.6g m^3\n", *volume);
    print_experiment_results(materials, results, "C", "J/K");
    printf("Isi sigasi, cismin sicakligini 1 K artirmak icin gereken isidir.\n");

    printf("----------------------------------------\n");
    free(results);
    return 1;
}

// Deney 5: Boyca Uzama Deneyi Fonksiyonu
int linear_expansion_experiment(const char **materials, const double *expansion_coefficient, const char *engineer_name, const char *registration_number, double *initial_length, double *temperature_change)
{
    if (read_double("Ilk boyu giriniz (m): ", initial_length) == 0)
        return 0;

    *initial_length = (*initial_length < 0) ? -*initial_length : *initial_length;
    if (read_double("Sicaklik degisimini giriniz (C): ", temperature_change) == 0) 
        return 0;

    double *results = calloc(8, sizeof(double));

    if (results == NULL) {
        printf("Sonuclar icin bellek ayrilamadi.\n");
        return 0;
    }

    for (int i = 0; i < 8; i++) {
        double length_change = (*initial_length) * *(expansion_coefficient + i) * (*temperature_change);
        *(results + i) = length_change * 1000.0;
    }

    print_report_header(engineer_name, registration_number, 5, "Boyca Uzama");
    printf("Girdiler: L0 = %.2f m, Delta T = %.2f C\n", *initial_length, *temperature_change);
    printf("----------------------------------------\n");

    for (int i = 0; i < 8; i++) {
        double final_length = (*initial_length) + *(results + i) / 1000.0;

        printf("%-12s: Delta L = %10.2f mm, L = %.6f m\n", *(materials + i), *(results + i), final_length);
    }

    print_extreme_results(materials, results, "mm");

    if (*initial_length == 0 || *temperature_change == 0) 
        printf("Boy degisimi olmadi.\n");
    
    else if (*temperature_change < 0) 
        printf("Cubuklar kisaldi.\n");
    
    else 
        printf("Cubuklar uzadi.\n");

    printf("----------------------------------------\n");
    free(results);
    return 1;
}

// Deney 6: Hacimce Genlesme Deneyi Fonksiyonu
int volume_expansion_experiment(const char **materials, const double *expansion_coefficient, const char *engineer_name, const char *registration_number, double *initial_volume, double *temperature_change)
{
    if (read_double("Ilk hacmi giriniz (m^3): ", initial_volume) == 0)
        return 0;
    
    *initial_volume = (*initial_volume < 0) ? -*initial_volume : *initial_volume;
    if (read_double("Sicaklik degisimini giriniz (C): ", temperature_change) == 0) 
        return 0;

    double *results = calloc(8, sizeof(double));

    if (results == NULL) {
        printf("Sonuclar icin bellek ayrilamadi.\n");
        return 0;
    }

    for (int i = 0; i < 8; i++) {
        double volume_change = (*initial_volume) * (3.0 * *(expansion_coefficient + i)) * (*temperature_change);
        *(results + i) = volume_change * 1000000.0;
    }

    print_report_header(engineer_name, registration_number, 6, "Hacimce Genlesme");
    printf("Girdiler: V0 = %.6g m^3, Delta T = %.2f C\n", *initial_volume, *temperature_change);
    print_experiment_results(materials, results, "Delta V", "cm^3");

    if (*initial_volume == 0 || *temperature_change == 0) 
        printf("Hacim degisimi olmadi.\n");
    
    else if (*temperature_change < 0) 
        printf("Malzemelerin hacmi azaldi.\n");
    
    else 
        printf("Malzemelerin hacmi artti.\n");

    printf("----------------------------------------\n");
    free(results);
    return 1;
}

// Deney 7: Isi Iletimi Deneyi Fonksiyonu
int heat_conduction_experiment(const char **materials, const double *thermal_conductivity, const char *engineer_name, const char *registration_number, double *area, double *thickness, double *temperature_1, double *temperature_2)
{
    if (read_double("Levhanin alanini giriniz (m^2): ", area) == 0) 
        return 0;
    
    *area = (*area < 0) ? -*area : *area;

    if (read_positive_double("Levhanin kalinligini giriniz (m): ", thickness) == 0) 
        return 0;

    if (read_double("T1 sicakligini giriniz (C): ", temperature_1) == 0) 
        return 0;

    if (read_double("T2 sicakligini giriniz (C): ", temperature_2) == 0) 
        return 0;
    
    double *results = calloc(8, sizeof(double));

    if (results == NULL) {
        printf("Sonuclar icin bellek ayrilamadi.\n");
        return 0;
    }

    for (int i = 0; i < 8; i++) 
        *(results + i) = *(thermal_conductivity + i) * (*area) * ((*temperature_1) - (*temperature_2)) / (*thickness);
    
    print_report_header(engineer_name, registration_number, 7, "Isi Iletimi");
    printf("Girdiler: A = %.2f m^2, d = %.2f m\n", *area, *thickness);
    printf("T1 = %.2f C, T2 = %.2f C\n", *temperature_1, *temperature_2);
    print_experiment_results(materials, results, "P", "W");

    if (*area == 0 || *temperature_1 == *temperature_2) 
        printf("Isi iletimi yoktur.\n");
    
    else if (*temperature_1 > *temperature_2) 
        printf("Isi T1 tarafindan T2 tarafina akar.\n");
    
    else 
        printf("Isi T2 tarafindan T1 tarafina akar; P negatiftir.\n");
    
    printf("----------------------------------------\n");
    free(results);
    return 1;
}

// Deney 8: Isitici Suresi Deneyi Fonksiyonu
int heating_time_experiment(const char **materials, const double *specific_heat, const char *engineer_name, const char *registration_number, double *mass, double *temperature_change, double *power)
{

    if (read_double("Kutleyi giriniz (kg): ", mass) == 0) 
        return 0;
    
    *mass = (*mass < 0) ? - *mass : *mass;

    do {
        if (read_double("Istenen sicaklik artisini giriniz (C): ", temperature_change) == 0) 
            return 0;
        
        if (*temperature_change < 0) 
            printf("Isitici sogutma yapamaz. Sicaklik artisi negatif olamaz.\n");
        
    } while (*temperature_change < 0);

    if (read_positive_double("Isiticinin gucunu giriniz (W): ", power) == 0) 
        return 0;
    
    double *results = calloc(8, sizeof(double));

    if (results == NULL) {
        printf("Sonuclar icin bellek ayrilamadi.\n");
        return 0;
    }

    for (int i = 0; i < 8; i++) 
        *(results + i) = (*mass) * *(specific_heat + i)* (*temperature_change) / (*power);
    print_report_header(engineer_name, registration_number, 8, "Isitici Suresi");
    printf("Girdiler: m = %.2f kg, Delta T = %.2f C, P = %.2f W\n", *mass, *temperature_change, *power);
    printf("----------------------------------------\n");

    for (int i = 0; i < 8; i++) {
        double rounded_seconds = round(*(results + i));
        double minutes = floor(rounded_seconds / 60.0);
        double seconds = fmod(rounded_seconds, 60.0);

        printf("%-12s: t = %10.2f s (%.0f:%02.0f dk:sn)\n", *(materials + i), *(results + i), minutes, seconds);
    }

    print_extreme_results(materials, results, "s");
    printf("Kayipsiz isitma varsayimiyla gereken sureler hesaplandi.\n");

    printf("----------------------------------------\n");
    free(results);
    return 1;
}

// Deney 9: Isil Denge Deneyi Fonksiyonu
int thermal_equilibrium_experiment(const char **materials, const double *specific_heat, double water_specific_heat, const char *engineer_name, const char *registration_number, double *material_mass, double *water_mass, double *material_temperature, double *water_temperature)
{

    do {
        if (read_double("Malzemenin kutlesini giriniz (kg): ",material_mass) == 0) 
            return 0;

        *material_mass = (*material_mass < 0) ? - *material_mass : *material_mass;

        if (read_double("Suyun kutlesini giriniz (kg): ", water_mass) == 0)
            return 0;

        *water_mass = (*water_mass < 0) ? - *water_mass : *water_mass;

        if (*material_mass == 0 && *water_mass == 0) 
            printf("Iki kutle birlikte sifir olamaz. Kutleleri yeniden giriniz.\n");
        
    } while (*material_mass == 0 && *water_mass == 0);

    if (read_double("Malzemenin sicakligini giriniz (C): ", material_temperature) == 0)
        return 0;

    if (read_double("Suyun sicakligini giriniz (C): ", water_temperature) == 0) 
        return 0;

    double *results = calloc(8, sizeof(double));

    if (results == NULL) {
        printf("Sonuclar icin bellek ayrilamadi.\n");
        return 0;
    }

    for (int i = 0; i < 8; i++) {
        double material_capacity = *material_mass * *(specific_heat + i);
        double water_capacity = (*water_mass) * water_specific_heat;
        *(results + i) = (material_capacity * (*material_temperature) + water_capacity * (*water_temperature)) / (material_capacity + water_capacity);
    }

    print_report_header(engineer_name, registration_number, 9, "Isil Denge");
    printf("Girdiler: m1 = %.2f kg, T1 = %.2f C\n", *material_mass, *material_temperature);
    printf("m2 = %.2f kg, T2 = %.2f C\n", *water_mass, *water_temperature);
    print_experiment_results(materials, results, "T_son", "C");

    if (*material_mass == 0 || *water_mass == 0 || *material_temperature == *water_temperature) 
        printf("Isi alisverisi olmadi.\n");
    
    else if (*material_temperature > *water_temperature) 
        printf("Malzeme isi verdi, su isi aldi.\n");
    
    else 
        printf("Su isi verdi, malzeme isi aldi.\n");

    printf("----------------------------------------\n");
    free(results);
    return 1;
}

////////////////////////////// "main()" FONKSIYONU //////////////////////////////

int main(void) 
{ 
    char engineer_name[100];
    char registration_number[50];
    
    int experiments_no = -1; // Ilk okuma basarisiz olsa da secim tanimlidir.
    int read_count;  // scanf'in atama sayisi; okuma baslamadan giris biterse EOF.
    int character;  // getchar sonucunu ve EOF degerini tutar.
    int completed_experiments = 0;
    int experiment_completed = 0;

    // Kullanici girdilerinin saklandigi degiskenler
    double mass = 0.0;
    double temperature_change = 0.0;
    double heat = 0.0;
    double volume = 0.0;
    double initial_length = 0.0;
    double initial_volume = 0.0;
    double area = 0.0;
    double thickness = 0.0;
    double temperature_1 = 0.0;
    double temperature_2 = 0.0;
    double power = 0.0;
    double material_mass = 0.0;
    double water_mass = 0.0;
    double material_temperature = 0.0;
    double water_temperature = 0.0;

    const char *materials[8] = {"Aluminyum", "Bakir", "Demir", "Gumus", "Altin", "Kursun", "Titanyum","Cam"};
    double specific_heat[8] = {900, 385, 450, 235, 129, 128, 523, 840};  // ozgul isi
    double density[8] = {2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500};  // ozkutle dizisi
    double expansion_coefficient[8] = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};  // Boyca uzama katsayisi, alfa (1/K)
    double thermal_conductivity[8] = {237, 401, 80, 429, 318, 35, 22, 1.0};  // Isi iletkenligi, k (W/(m.K))
    const double water_specific_heat = 4186;  // Suyun ozgul isisi (J/(kg.K))

    printf("========================================\n           MUHENDIS BILGILERI\n----------------------------------------\n");

    // Muhendis bilgileri oturum basinda bir kez alinir.
    if (read_text("Muhendisin adi ve soyadi: ", engineer_name, sizeof engineer_name, 0) == 0) {
        printf("Giris sona erdi.\n");
        return 0;
    }

    if (read_text("Muhendisin sicil numarasi: ", registration_number, sizeof registration_number, 1) == 0) {
        printf("Giris sona erdi.\n");
        return 0;
    }
    printf("========================================\n");

    // Kullanici 0 secene kadar deney menusunu tekrarlar.
    do{
        printf("\n========================================\n              DENEY MENUSU\n----------------------------------------\n");
        printf("1. Isi Miktari\n2. Sicaklik Degisimi\n3. Kutle Olcumu\n4. Isi Sigasi\n5. Boyca Uzama\n6. Hacimce Genlesme\n7. Isi Iletimi\n8. Isitici Suresi\n9. Isil Denge\n0. Cikis\n\n");
        printf("Deney seciniz: ");
        read_count = scanf("%2d", &experiments_no);

        // Deney secimi tam sayi olarak okunabildiyse devam eder.
        if(read_count == 1){

            int invalid_input = 0;  // Her secimde satirin kalani yeniden kontrol edilir.

            // Sayidan sonra yalnizca bosluk veya tab bulunmasina izin verir.
            while((character = getchar()) != '\n' && character != EOF){
                if (character != ' ' && character != '\t') {
                    invalid_input = 1;  // Sayidan sonra uygun olmayan bir karakter bulunmus.
                }    
            }

            // 3abc, 3.5 veya 3 4 gibi girislerde deneyin secilmesini onler.
            if (invalid_input == 1) {
                printf("Gecersiz giris. Yalnizca tek bir tam sayi giriniz.\n");
                experiments_no = -1;  // 0abc gibi hatali girislerin cikis yapmasini onler.
                continue;  // Kalan islemleri atlayip do-while kosuluna gider.
            }

            // Deney verileri yazdirilir.
            if(experiments_no >= 1 && experiments_no <= 9){
                switch (experiments_no) {
                    case 1:
                        experiment_completed = heat_quantity_experiment(materials, specific_heat, engineer_name, registration_number, &mass, &temperature_change);
                        break;
                    case 2:
                        experiment_completed = temperature_change_experiment(materials, specific_heat, engineer_name, registration_number, &heat, &mass);
                        break;
                    case 3:
                        experiment_completed = mass_measurement_experiment(materials, density, engineer_name, registration_number, &volume);
                        break;
                    case 4:
                        experiment_completed = heat_capacity_experiment(materials, density, specific_heat, engineer_name, registration_number, &volume);
                        break;
                    case 5:
                        experiment_completed = linear_expansion_experiment(materials, expansion_coefficient, engineer_name, registration_number, &initial_length, &temperature_change);
                        break;
                    case 6:
                        experiment_completed = volume_expansion_experiment(materials, expansion_coefficient, engineer_name, registration_number, &initial_volume, &temperature_change);
                        break;
                    case 7:
                        experiment_completed = heat_conduction_experiment(materials, thermal_conductivity, engineer_name, registration_number, &area, &thickness, &temperature_1, &temperature_2);
                        break;
                    case 8:
                        experiment_completed = heating_time_experiment(materials, specific_heat, engineer_name, registration_number, &mass, &temperature_change, &power);
                        break;
                    case 9:
                        experiment_completed = thermal_equilibrium_experiment(materials, specific_heat, water_specific_heat, engineer_name, registration_number, &material_mass, &water_mass, &material_temperature, &water_temperature);
                        break;
                }
                if (experiment_completed == 1) 
                    completed_experiments++;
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

    printf("\n========================================\n              OTURUM OZETI\n----------------------------------------\n");
    printf("Muhendis: %s\nSicil No: %s\n", engineer_name, registration_number);
    printf("----------------------------------------\nTamamlanan deney sayisi: %d\n========================================\n", completed_experiments);

    return 0;
}