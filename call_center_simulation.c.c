#include <stdio.h>
#include <stdlib.h>

/*
@brief Musterileri bagli liste uzerinde tutmak icin kullanilan dugum yapisi.
*/
typedef struct Node {
    int musteriId;
    struct Node* next;
} Node;

/*
@brief Normal bekleme sirasini (FIFO) yonetmek icin kullanilan Kuyruk yapisi.
*/
typedef struct {
    Node* bas;
    Node* son;
} Queue;

/*
@brief Aktarma bekleyenleri (LIFO) yonetmek icin kullanilan Yigin yapisi.
*/
typedef struct {
    Node* tepe;
} Stack;

/*
@brief Dinamik bellek kullanarak bos bir bekleme kuyrugu (Queue) olusturur.
@param Yok.
@return Basari durumunda olusturulan kuyrugun bellek adresini, basarisizlikta NULL dondurur.
*/
Queue* kuyrukOlustur(){
    Queue* yeniKuyruk = (Queue*)malloc(sizeof(Queue));
    if(yeniKuyruk != NULL){ // Bellek basariyla ayrildiysa (true)
        yeniKuyruk->bas = NULL;
        yeniKuyruk->son = NULL;
        return yeniKuyruk;
    }
    else{ // Bellek ayrilamadiysa (false)
        return NULL;
    }
}

/*
@brief Dinamik bellek kullanarak bos bir aktarma yigini (Stack) olusturur.
@param Yok.
@return Basari durumunda olusturulan yiginin bellek adresini, basarisizlikta NULL dondurur.
*/
Stack* yiginOlustur(){
    Stack* yeniYigin = (Stack*)malloc(sizeof(Stack));
    if(yeniYigin != NULL){ // Bellek basariyla ayrildiysa (true)
        yeniYigin->tepe = NULL;
        return yeniYigin;
    }
    else{ // Bellek ayrilamadiysa (false)
        return NULL;
    }
}

/*
@brief Temsilci dizisindeki tum elemanlari baslangic durumu olan -1 (bos) degerine esitler.
@param temsilciler Temsilcilerin durumunu tutan integer dizisi.
@param boyut Temsilci dizisinin eleman sayisi.
@return Yok (void).
*/
void temsilcileriSifirla(int* temsilciler, int boyut){
    int i;
    for(i = 0; i < boyut; i++){ // Dizinin tum indekslerini gezmek icin boyut kadar doner
        temsilciler[i] = -1; // -1 degeri temsilcinin bosta oldugunu ifade eder
    }
}

/*
@brief Bosta temsilci bulamayan musteriyi normal bekleme kuyrugunun sonuna ekler.
@param kuyruk Musterinin eklenecegi bekleme kuyrugu.
@param musteriId Siraya eklenecek musterinin kimlik numarasi.
@return Yok (void).
*/
void normalSirayaEkle(Queue* kuyruk, int musteriId){
    Node* yeniArayan = (Node*)malloc(sizeof(Node));
    if(yeniArayan != NULL){
        yeniArayan->musteriId = musteriId;
        yeniArayan->next = NULL;
        if(kuyruk->bas == NULL){ // Eger kuyruk bossa (true), yeni eleman hem bas hem son olur
            kuyruk->bas = yeniArayan;
            kuyruk->son = yeniArayan;
        }
        else{ // Kuyruk doluysa (false), mevcut son elemanin arkasina eklenir
            kuyruk->son->next = yeniArayan;
            kuyruk->son = yeniArayan;
        }
    }
}

/*
@brief Kuyrukta bekleyen ilk musteriyi (FIFO) siradan cikarir ve kimlik numarasini dondurur.
@param kuyruk Musterinin cikarilacagi bekleme kuyrugu.
@return Kuyruktan cikarilan musterinin kimlik numarasi. Kuyruk bossa -1 dondurur.
*/
int normalSiradanCikar(Queue* kuyruk){
    Node* temp;
    int tempId;
    
    if(kuyruk->bas == NULL){ // Kuyruk bossa cikarilacak eleman yoktur
        return -1;
    }
    
    temp = kuyruk->bas;
    tempId = kuyruk->bas->musteriId;
    kuyruk->bas = kuyruk->bas->next; // Kuyrugun basini bir sonraki elemana kaydir
    
    if(kuyruk->bas == NULL){ // Eger cikan eleman kuyruktaki son elemansa (true), son pointerini da sifirla
        kuyruk->son = NULL;
    }
    free(temp); // Cikarilan dugumun isgal ettigi bellegi sisteme iade et
    return tempId;
}

/*
@brief Kuyrugun bos olup olmadigini kontrol eder.
@param kuyruk Kontrol edilecek bekleme kuyrugu.
@return Kuyruk bossa 1 (true), doluysa 0 (false) dondurur.
*/
int kuyrukBosMu(Queue* kuyruk){
    if(kuyruk->bas == NULL){
        return 1;
    }
    else{
        return 0;
    }
}

/*
@brief Aktarma talebinde bulunan musteriyi yiginin en tepesine (LIFO) ekler.
@param yigin Musterinin eklenecegi aktarma yigini.
@param musteriId Yigina eklenecek musterinin kimlik numarasi.
@return Yok (void).
*/
void aktarmaYigininaEkle(Stack* yigin, int musteriId){
    Node* yeniAktarma = (Node*)malloc(sizeof(Node));
    if(yeniAktarma != NULL){
        yeniAktarma->musteriId = musteriId;
        yeniAktarma->next = yigin->tepe; // Yeni elemanin sonrakisi eski tepeyi gosterir
        yigin->tepe = yeniAktarma; // Yeni tepe artik bu elemandir
    }
}

/*
@brief Aktarma alaninda bekleyen en son musteriyi yigindan cikarir ve kimlik numarasini dondurur.
@param yigin Musterinin cikarilacagi aktarma yigini.
@return Yigindan cikarilan musterinin kimlik numarasi. Yigin bossa -1 dondurur.
*/
int aktarmaYigindanCikar(Stack* yigin){
    int tempId;
    Node* temp;
    
    if(yigin->tepe == NULL){ // Yigin bossa cikarilacak eleman yoktur
        return -1;
    }
    else{
        temp = yigin->tepe;
        tempId = yigin->tepe->musteriId;
        yigin->tepe = yigin->tepe->next; // Tepeyi bir alttaki elemana kaydir
        free(temp); // Cikarilan dugumun bellegini temizle
        return tempId;
    }
}

/*
@brief Yiginin bos olup olmadigini kontrol eder.
@param yigin Kontrol edilecek aktarma yigini.
@return Yigin bossa 1 (true), doluysa 0 (false) dondurur.
*/
int yiginBosMu(Stack* yigin){
    if(yigin->tepe == NULL){
        return 1;
    }
    else{
        return 0;
    }
}

/*
@brief Sicil numarasi en kucuk olan (indeksi en kucuk) musait temsilciyi bulur.
@param temsilciler Temsilcilerin durumunu tutan dizi.
@param boyut Temsilci sayisi.
@return Bulunan bos temsilcinin indeksi. Eger tum temsilciler doluysa -1 dondurur.
*/
int enKucukBosTemsilciyiBul(int* temsilciler, int boyut){
    int i;
    for(i = 0; i < boyut; i++){ // 0'dan baslayarak tum temsilcileri kontrol et
        if(temsilciler[i] == -1){ // Eger deger -1 ise temsilci bostur (true)
            return i; // En kucuk indeksi aradigimiz icin ilk buldugumuzu dondururuz
        }
    }
    return -1; // Dongu bittiginde bos temsilci bulunamadiysa
}

/*
@brief Aktarma talebinde bulunan bir musterinin o an hangi temsilciyle gorustugunu bulur.
@param temsilciler Temsilcilerin durumunu tutan dizi.
@param boyut Temsilci sayisi.
@param musteriId Aranan musterinin kimlik numarasi.
@return Musterinin konustugu temsilcinin indeksi. Bulunamazsa -1 dondurur.
*/
int musterininTemsilcisiniBul(int* temsilciler, int boyut, int musteriId){
    int i;
    for(i = 0; i < boyut; i++){
        if(temsilciler[i] == musteriId){ // Temsilcinin ilgilendigi musteri aranan musteri ise (true)
            return i;
        }
    }
    return -1;
}

/*
@brief Musteri ile temsilciyi eslestirir, diziyi gunceller ve sonucu ekrana yazdirir.
@param zaman Olayin gerceklestigi simulasyon zamani.
@param musteriId Baglanan musterinin kimlik numarasi.
@param temsilciId Musterinin baglandigi temsilcinin sicil numarasi.
@param temsilciler Temsilcilerin durumunu tutan dizi.
@return Yok (void).
*/
void musteriTemsilciEslestir(int zaman, int musteriId, int temsilciId, int* temsilciler){
    temsilciler[temsilciId] = musteriId; // Temsilci artik bu musteri ile dolu
    printf("%d\t%d\t%d\n", zaman, musteriId, temsilciId); // Istenen formatta ekrana bas
}

/*
@brief Bir temsilci bosa ciktiginda, oncelik kurallarina gore bekleyen musterileri bu temsilciye atar.
@param zaman Olayin gerceklestigi zaman.
@param temsilciId Bosa cikan temsilcinin sicil numarasi.
@param temsilciler Temsilcilerin durumunu tutan dizi.
@param yigin Oncelikli olan aktarma bekleyenler yigini.
@param kuyruk Normal bekleme sirasi.
@return Yok (void).
*/
void bosTemsilciyeBekleyenleriAta(int zaman, int temsilciId, int* temsilciler, Stack* yigin, Queue* kuyruk){
    int mevcutId;
    if(yiginBosMu(yigin) == 0){ // Eger yigin bos degilse (true), oncelik aktarma alanindadir
        mevcutId = aktarmaYigindanCikar(yigin); // Yigindan musteriyi al
        musteriTemsilciEslestir(zaman, mevcutId, temsilciId, temsilciler); // Temsilciye bagla
        return;
    }
    else if(kuyrukBosMu(kuyruk) == 0){ // Yigin bossa ve kuyruk bos degilse (true), normal siraya bak
        mevcutId = normalSiradanCikar(kuyruk); // Kuyruktan musteriyi al
        musteriTemsilciEslestir(zaman, mevcutId, temsilciId, temsilciler); // Temsilciye bagla
        return;
    }
}

int main() {
    FILE *dosya;
    int temsilciSayisi, olaySayisi; 
    int i, tip, zaman, parametre, musteriId, bosTemsilci, sicilNo, mevcutTemsilci;
    int* temsilciDurumlari;
    Queue* normalSira;
    Stack* aktarmaAlani;
    
    dosya = fopen("input05.txt", "r");
    if(dosya == NULL) { 
        printf("HATA: input03.txt dosyasi bulunamadi!\n");
        return 1; 
    }

    
    fscanf(dosya, "%d", &temsilciSayisi);
    fscanf(dosya, "%d", &olaySayisi);
    
    temsilciDurumlari = (int*)malloc(temsilciSayisi * sizeof(int));
    temsilcileriSifirla(temsilciDurumlari, temsilciSayisi);
    
    normalSira = kuyrukOlustur();
    aktarmaAlani = yiginOlustur();

    for (i = 0; i < olaySayisi; i++) { // Dosyadaki olaylari sirasiyla islemek icin dongu
        fscanf(dosya, "%d %d %d", &zaman, &tip, &parametre);
        
        if (tip == 1) { // TIP 1: Yeni musteri aramasi
            musteriId = parametre;
            bosTemsilci = enKucukBosTemsilciyiBul(temsilciDurumlari, temsilciSayisi);
            
            if (bosTemsilci != -1) { // Eger bos temsilci bulunduysa (true) hemen bagla
                musteriTemsilciEslestir(zaman, musteriId, bosTemsilci, temsilciDurumlari);
            } else { // Tum temsilciler doluysa (false) normal siraya ekle
                normalSirayaEkle(normalSira, musteriId);
            }
            
        } else if (tip == 2) { // TIP 2: Temsilcinin gorusmeyi bitirmesi
            sicilNo = parametre;
            temsilciDurumlari[sicilNo] = -1; // Temsilciyi bosa cikar
            
            // Temsilci bosa ciktigi icin bekleyen (yigin veya kuyruk) var mi diye kontrol et
            bosTemsilciyeBekleyenleriAta(zaman, sicilNo, temsilciDurumlari, aktarmaAlani, normalSira);
            
        } else if (tip == 3) { // TIP 3: Musterinin aktarma talebinde bulunmasi
            musteriId = parametre;
            
            // Musterinin o an hangi temsilciyi mesgul ettigini bul
            mevcutTemsilci = musterininTemsilcisiniBul(temsilciDurumlari, temsilciSayisi, musteriId);
            
            aktarmaYigininaEkle(aktarmaAlani, musteriId); // Musteriyi oncelikli yigina al
            temsilciDurumlari[mevcutTemsilci] = -1; // Musteri yigina gectigi icin temsilci bosa cikar
            
            // Temsilci bosa ciktigi icin hemen bekleyenleri kontrol et
            bosTemsilciyeBekleyenleriAta(zaman, mevcutTemsilci, temsilciDurumlari, aktarmaAlani, normalSira);
        }
    }
    
    free(temsilciDurumlari);
    free(normalSira);
    free(aktarmaAlani);
    fclose(dosya);
    
    return 0;
}