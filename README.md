# Isıl Deney Laboratuvarı Simülatörü

Bursa Teknik Üniversitesi — Bilgisayar Mühendisliği  
Algoritmalar ve Programlama — 2026–2027 Güz Dönemi

- Ad Soyad: Damla BOZKURT
- Öğrenci Numarası: 25360859043

## Projenin Amacı

Bu proje, sekiz farklı malzeme üzerinde dokuz ısıl deneyin hesaplamalarını gerçekleştiren, C diliyle geliştirilmiş konsol tabanlı bir laboratuvar simülasyonudur.

Program, mühendis bilgilerini ve seçilen deneyin girdilerini kullanıcıdan alır. Sonuçları birimleri, en yüksek/en düşük değerleri ve fiziksel yorumlarıyla birlikte deney tutanağı biçiminde gösterir.

## Malzemeler ve Veriler

Malzemeler bütün özellik dizilerinde aynı sırayla tutulur:

1. Alüminyum
2. Bakır
3. Demir
4. Gümüş
5. Altın
6. Kurşun
7. Titanyum
8. Cam

Özgül ısı, özkütle, boyca uzama katsayısı ve ısı iletkenliği değerleri proje ödevi dokümanındaki tablodan alınmıştır. Suyun özgül ısısı 4186 J/(kg·K) olarak tanımlanmıştır.

## Deneyler

| No | Deney | Hesaplama | Çıktı birimi |
|---|---|---|---|
| 1 | Isı miktarı | Q = m · c · ΔT | J |
| 2 | Sıcaklık değişimi | ΔT = Q / (m · c) | °C |
| 3 | Kütle ölçümü | m = ρ · V | kg |
| 4 | Isı sığası | C = ρ · V · c | J/K |
| 5 | Boyca uzama | ΔL = L₀ · α · ΔT; L = L₀ + ΔL | ΔL: mm, L: m |
| 6 | Hacimce genleşme | ΔV = V₀ · 3α · ΔT | cm³ |
| 7 | Isı iletimi | P = k · A · (T₁ − T₂) / d | W |
| 8 | Isıtıcı süresi | t = m · c · ΔT / P | s ve dakika:saniye |
| 9 | Isıl denge | Tson = (m₁·c·T₁ + m₂·csu·T₂) / (m₁·c + m₂·csu) | °C |

Girişlerde uzunluk metre, alan metrekare ve hacim metreküp olarak kullanılır. Sıcaklıklar °C cinsinden girilir. Sıcaklık farkı için 1 °C = 1 K kabul edilir.

## Gereksinimler

- C11 destekleyen bir C derleyicisi
- Standart C başlıkları: `stdio.h`, `stdlib.h`, `math.h`

Program Ubuntu/WSL üzerinde GCC ile test edilmiştir. Ubuntu kullanılması zorunlu değildir; C11 destekleyen uygun bir derleyiciyle de derlenebilir.

Kullanılan başlıca işlevler:

| Başlık | Kullanım |
|---|---|
| `stdio.h` | Konsoldan veri okuma ve konsola yazdırma |
| `stdlib.h` | `calloc` ile bellek ayırma ve `free` ile serbest bırakma |
| `math.h` | `isfinite` ile sonlu sayı kontrolü; `round`, `floor` ve `fmod` ile süre gösterimi |

## Derleme ve Çalıştırma

Aşağıdaki komutlar Ubuntu/WSL terminali içindir. Komutlar `src/` klasöründe değil, projenin ana klasöründe çalıştırılmalıdır:

```bash
mkdir -p build
gcc -std=c11 -Wall -Wextra -pedantic src/main.c -o build/avp -lm
./build/avp
```

`-lm`, matematik kütüphanesini bağlar. Oluşturulan çalıştırılabilir dosya `build/` klasöründe tutulur.

Farklı bir geliştirme ortamında çalıştırmak için `src/main.c` dosyasını C11 destekleyen bir C derleyicisiyle derleyin. Matematik kütüphanesinin ayrıca bağlanması gerekip gerekmediği kullanılan derleyiciye ve işletim sistemine bağlıdır.

## Kullanım

1. Mühendisin adını, soyadını ve laboratuvar sicil numarasını girin.
2. Menüden 1–9 arasında bir deney seçin.
3. Deneyin istediği değerleri belirtilen birimlerde girin.
4. Oluşturulan deney tutanağını inceleyin.
5. Başka bir deney yapmak için menüden yeni seçim yapın.
6. Programı kapatmak ve tamamlanan deney sayısını görmek için `0` girin.

Ondalık sayı girişlerinde nokta kullanılır: `0.5` gibi.

Mühendis bilgileri oturum başlangıcında bir kez alınır. Her deneyden sonra menü yeniden gösterilir.

## Örnek Kullanım ve Çıktılar

### Mühendis Bilgileri ve Menü

```text
========================================
           MUHENDIS BILGILERI
----------------------------------------
Muhendisin adi ve soyadi: Damla Bozkurt
Muhendisin sicil numarasi: 00123
========================================

========================================
              DENEY MENUSU
----------------------------------------
1. Isi Miktari
2. Sicaklik Degisimi
3. Kutle Olcumu
4. Isi Sigasi
5. Boyca Uzama
6. Hacimce Genlesme
7. Isi Iletimi
8. Isitici Suresi
9. Isil Denge
0. Cikis

Deney seciniz: 1
```

### Deney Tutanağı

Isı miktarı deneyinde kütle `1 kg`, sıcaklık değişimi `10 °C` girildiğinde:

```text
Kutleyi giriniz (kg): 1
Sicaklik degisimini giriniz (C): 10

----------------------------------------
             DENEY TUTANAGI
----------------------------------------
Muhendis: Damla Bozkurt
Sicil No: 00123
Deney 1: Isi Miktari
Girdiler: m = 1.00 kg, Delta T = 10.00 C
----------------------------------------
Aluminyum   : Q =    9000.00 J
Bakir       : Q =    3850.00 J
Demir       : Q =    4500.00 J
Gumus       : Q =    2350.00 J
Altin       : Q =    1290.00 J
Kursun      : Q =    1280.00 J
Titanyum    : Q =    5230.00 J
Cam         : Q =    8400.00 J
----------------------------------------
En yuksek: Aluminyum (9000.00 J)
En dusuk: Kursun (1280.00 J)
Cisim isi aldi.
----------------------------------------
```

Bu örnekte kütle ve sıcaklık değişimi bütün malzemeler için aynıdır. Bu nedenle özgül ısısı en büyük olan alüminyumun aldığı ısı en yüksek, özgül ısısı en küçük olan kurşunun aldığı ısı en düşüktür.

### Oturum Özeti

Menüde `0` seçildiğinde:

```text
Deney seciniz: 0
Cikis secildi. Program sonlandiriliyor.

========================================
              OTURUM OZETI
----------------------------------------
Muhendis: Damla Bozkurt
Sicil No: 00123
----------------------------------------
Tamamlanan deney sayisi: 1
========================================
```

Sayaç, başarıyla tamamlanan deneyleri sayar. Aynı deneyin tekrar tamamlanması da sayacı artırır.

## Girdi Kontrolleri

- Ad-soyad ve sicil numarası boş veya yalnızca boşluklardan oluşamaz.
- Ad-soyad rakam içeremez; sicil numarası yalnızca rakamlardan oluşur.
- Sicil numarası metin olarak tutulduğu için başındaki sıfırlar korunur.
- Metin alanlarının kapasitesini aşan girişler yeniden istenir.
- Sayısal alanlarda sayı olarak okunamayan veya yanında uygunsuz karakter bulunan girişler reddedilir.
- `nan` ve `inf` gibi sonlu olmayan sayısal girişler kabul edilmez.
- Menü dışındaki seçimlerde uyarı verilerek yeniden seçim istenir.
- Negatif kütle, uzunluk, alan, hacim, kalınlık ve güç değerleri ternary operatörüyle mutlak değere dönüştürülür.
- Sıcaklık değişimi deneyinde sıfır kütle yeniden istenir.
- Isı iletimi deneyinde sıfır kalınlık yeniden istenir.
- Isıtıcı süresi deneyinde sıfır güç ve negatif sıcaklık artışı yeniden istenir.
- Isıl denge deneyinde iki kütlenin birlikte sıfır olması durumunda her iki kütle yeniden istenir.
- Giriş sona erdiğinde veri okuma işlemlerinden çıkılır; tamamlanamayan deney sayaca eklenmez.

## Programın Yapısı

Kaynak kod `src/main.c` dosyasında bulunur.

- Dokuz deneyin her biri ayrı bir fonksiyonda gerçekleştirilir.
- Malzeme özellikleri aynı indisleri kullanan paralel dizilerde tutulur; `struct` kullanılmaz.
- Malzeme dizileri ve kullanıcıdan alınan sayısal değerler deney fonksiyonlarına pointer olarak aktarılır.
- Dizi elemanlarına pointer aritmetiğiyle erişilir.
- Her deneyde sekiz sonuç için `calloc` ile bellek ayrılır.
- Bellek ayırma işlemi başarısız olursa uyarı verilir.
- Hesaplanan sonuçlar önce sonuç dizisinde saklanır, ardından yazdırılır.
- Sonuçlar yazdırıldıktan sonra bellek `free` ile serbest bırakılır.
- En yüksek ve en düşük sonuçlar ortak `find_extremes` fonksiyonuyla bulunur.
- Karşılaştırmalar işaretli değerlerle yapılır. Eşitlik durumunda dizide önce gelen malzeme seçilir.
- Veri okuma, tutanak başlığı ve sonuç tabloları için ortak yardımcı fonksiyonlar kullanılır.

Sonuçlar birimleriyle ve iki ondalık basamakla yazdırılır. Boyca uzama deneyinde son uzunluk altı ondalık basamakla gösterilir. Isıtıcı süresinin dakika:saniye gösteriminde süre en yakın tam saniyeye yuvarlanır.

## Dosya Yapısı

```text
AvP_IsilDeneySimulasyonu/
├── src/
│   └── main.c
├── .gitignore
└── README.md
```

`build/` klasörü derleme sırasında oluşturulur. Derlenmiş dosyalar `.gitignore` aracılığıyla Git takibinin dışında tutulur.

## Bilinen Sınırlamalar

Program, proje dokümanındaki fiziksel modelleri ve sabit malzeme değerlerini kullanır. Sıcaklığa bağlı malzeme özelliği değişimleri modellenmez.

Sonlu sayı girişleri kontrol edilse de çok büyük değerlerle yapılan hesaplamalarda sonuç taşması oluşabilir.

## Kaynaklar ve Kullanılan Yardım

- Algoritmalar ve Programlama dersi proje ödevi dokümanı: deney tanımları, malzeme değerleri ve uygulama gereksinimleri.
- Ders slaytları ve derste yazılan örnek kodlar.
- AI: C konularının ve koddaki bazı kısımların nasıl yapılacağının açıklanması, hata giderme, test etme ve dokümantasyon süreçlerinde destek alınmıştır.
