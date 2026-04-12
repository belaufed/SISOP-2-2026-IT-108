# SISOP-1-2026-IT-108

## Laporan Resmi Modul 2 by Nadia Iqlima Al-Fairuz | 108

Pada praktikum modul 2 ini, saya mempelajari konsep dasar `process dan daemon` dalam sistem operasi Linux.
Praktikum ini terdiri dari tiga soal utama yang masing-masing berfokus pada penggunaan:

- `fork()` untuk membuat child process
- `exec()` untuk menjalankan command Linux
- `wait()` untuk sinkronisasi proses
- serta implementasi daemon yang berjalan di background secara terus menerus

Melalui praktikum ini, saya jadi faham bagaimana proses sebuah program dapat menjalankan beberapa tugas secara berurutan menggunakan proses yang berbeda, serta bagaimana daemon bekerja tanpa interaksi langsung dari user.

### Soal 1 [Kasbon Warga Kmpung Durian Runtuh]
**Penjelasan** 

Pada soal pertama, diberikan sebuah file bernama `buku_hutang.csv` yang berisi data hutang pelanggan. Tugas utama adalah membuat program yang dapat **mengamankan data tersebut** dengan beberapa tahapan, yaitu:
1. Membuat folder penyimpanan
2. Menyalin file ke dalam folder
3. Mengambil data pelanggan yang belum lunas
4. Mengompres hasilnya menjadi file zip

Permasalahan utama dari soal ini adalah bagaimana menjalankan beberapa perintah Linux secara berurutan menggunakan konsep **process**, tanpa mengeksekusi semuanya dalam satu proses saja.

#### 1). Membuat brankas_kedai 
Pada tahap pertama, program membuat folder `brankas_kedai` menggunakan child process dibuat dengan pendekatan sequential process menggunakan `fork()` dan `exec()`. 
```bash 
int main() {
    pid_t child;
    int status;

    child = fork();
    if (child < 0) gagal();
    if (child == 0) {
        execlp("mkdir", "mkdir", "brankas_kedai", NULL);
        exit(EXIT_FAILURE);
```       
Pada kode tersebut `fork()` digunakan untuk membuat child process, lalu Child process menjalankan perintah mkdir dan Parent menunggu dengan `wait()` agar proses selesai terlebih dulu.

#### 2). Copy file buku_hutang.csv
Pada program ini kita membuat file menyalin file ke dalam folder

```bash 
child = fork();
if (child < 0) gagal();
if (child == 0) {
    execlp("cp", "cp", "buku_hutang.csv", "brankas_kedai/", NULL);
    exit(EXIT_FAILURE);
}
wait(&status);
```
saat ini Child process berperan menjalankan command cp lalu File dipindahkan ke folder brankas.

#### 3). Mengambil data yang belum lunas
```bash
child = fork();
if (child < 0) gagal();
if (child == 0) {
    execlp("sh", "sh", "-c",
    "grep 'Belum Lunas' brankas_kedai/buku_hutang.csv > brankas_kedai/daftar_penunggak.txt",
    NULL);
    exit(EXIT_FAILURE);
}
wait(&status);
```
kali ini program Menggunakan `grep` untuk mencari data lalu Output diarahkan ke file baru `(>)`

#### 4). Kompres Folder
```bash
child = fork();
if (child < 0) gagal();
if (child == 0) {
    execlp("zip", "zip", "-r", "rahasia_muthu.zip", "brankas_kedai", NULL);
    exit(EXIT_FAILURE);
}
wait(&status);
```
proses pengkompres-an folder Menggunakan command zip,
`-r` disini artinya recursive (ikut semua isi folder)

### OUTPUT SOAL_1

**Output brankas_kedai**
Selanjutnya dilakukan pengecekan isi folder `brankas_kedai` menggunakan perintah `ls brankas_kedai`. Output menunjukkan adanya dua file, yaitu `buku_hutang.csv` dan `daftar_penunggak.txt`.

Keberadaan file `buku_hutang.csv` di dalam folder ini menandakan bahwa proses penyalinan file telah berhasil dilakukan. Sementara itu, file `daftar_penunggak.txt` merupakan hasil dari proses filtering data yang dilakukan oleh program menggunakan perintah grep.


![Output soal 1](soal_1/output_soal1.png)

**Output daftar_penunggak.txt**
Untuk melihat isi file hasil filtering, digunakan perintah `cat brankas_kedai/daftar_penunggak.txt`. Output yang muncul berisi data pelanggan yang memiliki status “Belum Lunas”, seperti:

```bash
Ehsan,Nasi Lemak Ayam Goreng,9.5,Belum Lunas
```

Hal ini menunjukkan bahwa program berhasil menjalankan perintah grep untuk mencari dan mengekstrak baris yang mengandung kata `“Belum Lunas”` dari file CSV. Dengan demikian, hanya data pelanggan yang masih memiliki hutang yang disimpan ke dalam file baru tersebut.

![Output soal 1(2)](soal_1/output_soal1(2).png)


**Output isi file zip**
Untuk memastikan isi file zip, digunakan perintah `unzip -l rahasia_muthu.zip`. Output yang ditampilkan menunjukkan bahwa file zip tersebut berisi folder brankas_kedai beserta dua file di dalamnya, yaitu `buku_hutang.csv` dan `daftar_penunggak.txt`

Hal ini membuktikan bahwa proses kompresi berjalan dengan baik dan seluruh isi folder berhasil dimasukkan ke dalam file zip tanpa ada yang terlewat. Selain itu, struktur folder juga tetap terjaga di dalam file zip.

![Output soal 1(3)](soal_1/output_soal1(3).png)


### Soal 2 [The world never stops]
**penjelasan**
Pada soal kedua ini, diberikan sebuah skenario dimana sistem harus tetap berjalan di belakang layar meskipun tidak ada interaksi langsung dari user. Hal ini merepresentasikan konsep **daemon**, yaitu proses yang berjalan secara terus-menerus di background.

Program yang dibuat bernama `contract_daemon.c` yang memiliki tugas utama untuk:
1. Membuat file `contract.txt` saat pertama kali dijalankan
2. Menulis log secara berkala setiap 5 detik ke dalam file `work.log`
3. Memantau perubahan atau penghapusan file `contract.txt`
4. Mengembalikan file jika dihapus atau diubah
5. Menuliskan pesan khusus saat daemon dihentikan

Permasalahan utama dari soal ini adalah bagaimana membuat sebuah program yang dapat:
- Berjalan secara terus-menerus di background (daemon)
- Melakukan pengecekan kondisi file secara berkala
- Menangani perubahan file secara otomatis tanpa interaksi user

#### Penjelasan File contract.txt

File `contract.txt` merupakan file utama yang menjadi objek pengawasan oleh daemon. File ini dibuat secara otomatis saat program pertama kali dijalankan dan memiliki isi awal berupa:

“A promise to keep going, even when unseen.”
created at: <timestamp>

Baris pertama berisi kalimat tetap yang tidak berubah, sedangkan baris kedua berisi waktu pembuatan file yang diambil dari sistem.
Fungsi utama dari file ini adalah sebagai indikator kondisi yang akan terus dipantau oleh daemon. Program akan melakukan pengecekan secara berkala terhadap file ini untuk memastikan bahwa file tidak akan dihapus, atau dirubah.
Jika file `contract.txt` dihapus, maka daemon akan secara otomatis membuat ulang file tersebut dalam waktu 1–2 detik. Pada saat file dibuat kembali, isi baris kedua akan berubah menjadi:

restored at: <timestamp>

Hal ini menunjukkan bahwa file telah direstore oleh sistem.
Selain itu, jika isi file `contract.txt` diubah oleh user, maka daemon akan mendeteksi perubahan tersebut dan mencatat pelanggaran ke dalam file `work.log` dengan pesan:

```bash
contract violated.
```
Setelah itu, isi file akan dikembalikan ke kondisi semula, sehingga integritas file tetap terjaga.
Dengan demikian, file `contract.txt` berfungsi sebagai objek monitoring yang menggambarkan bagaimana sebuah sistem dapat menjaga konsistensi data secara otomatis tanpa interaksi langsung dari user.

#### Membuat daemon
**Penjelasan kode**
Program pertama-tama akan melakukan `fork()` untuk membuat child process, kemudian parent akan berhenti agar child berjalan sebagai proses daemon di background.
```bash
pid = fork();
if (pid < 0) exit(EXIT_FAILURE);
if (pid > 0) exit(EXIT_SUCCESS);

if (setsid() < 0) exit(EXIT_FAILURE);
```
Pada bagian ini, saya menggunakan `fork()` untuk membuat child process agar program dapat berjalan terpisah dari proses utama. Parent process langsung dihentikan menggunakan `exit()`, sehingga hanya child process yang tetap berjalan. Setelah itu, fungsi `setsid()` digunakan agar proses tersebut menjadi session baru dan benar-benar terlepas dari terminal.

**1). Mengatur pemberhentian**
```bash
signal(SIGTERM, stop_daemon);
signal(SIGINT, stop_daemon);
```
Pada bagian ini, saya menggunakan `signal()` untuk menangani ketika program menerima sinyal penghentian seperti `SIGTERM` atau `SIGINT`. Fungsi ini diarahkan ke `stop_daemon()`, sehingga saat daemon dihentikan, program tidak langsung mati begitu saja, melainkan akan menjalankan fungsi khusus terlebih dahulu, seperti menulis pesan terakhir ke dalam log.

**2). Membuat file contract.txt awal**
```bash
bikin_contract_awal();
```
Pemanggilan fungsi ini bertujuan untuk membuat file `contract.txt` saat daemon pertama kali dijalankan. File ini berisi kalimat tetap serta timestamp waktu pembuatan, sehingga menjadi kondisi awal yang nantinya akan dipantau oleh program.

**3). Loop utama daemon**
```bash
while (jalan) {
    tulis_log_status();
    cek_contract();
    sleep(5);
}
```
Pada bagian ini digunakan perulangan `while` agar daemon terus berjalan selama variabel `jalan` bernilai 1. Di dalam loop tersebut, program akan memanggil fungsi `tulis_log_status()` untuk menulis log, lalu `cek_contract()` untuk memantau kondisi file, kemudian diberi jeda menggunakan `sleep(5)` agar proses berjalan setiap 5 detik dan tidak membebani sistem.

**4). Menulis log status**
```bash
int r = rand() % 3;

if (r == 0) {
    fprintf(log, "still working… [awake]\n");
} else if (r == 1) {
    fprintf(log, "still working… [drifting]\n");
} else {
    fprintf(log, "still working… [numbness]\n");
}
```
Pada bagian ini, saya menggunakan `rand()` untuk menghasilkan angka acak yang kemudian digunakan untuk menentukan status yang akan ditulis ke dalam `work.log`. Dengan cara ini, setiap 5 detik log yang dihasilkan akan bervariasi, sehingga menunjukkan bahwa daemon benar-benar aktif dan berjalan.

**5). Cek apakah file ada**
```bash
if (!file_ada("contract.txt")) {
    sleep(1);
    bikin_contract_restore();
    return;
}
```
Pada bagian ini digunakan fungsi `access()` melalui `file_ada()` untuk mengecek apakah file `contract.txt` masih ada. Jika file tidak ditemukan, maka program akan menunggu sebentar lalu memanggil `bikin_contract_restore()` untuk membuat ulang file tersebut. Hal ini dilakukan agar file selalu tersedia selama daemon berjalan.

**6). Membandingkan isi file**
```bash
if (strcmp(baris1, isi_asli) != 0) {
    fprintf(log, "contract violated.\n");
    bikin_contract_restore();
}
```
Pada bagian ini, program membaca isi file kemudian membandingkannya dengan isi asli menggunakan `strcmp()`. Jika terdapat perbedaan, berarti file telah diubah oleh user. Program kemudian mencatat pelanggaran ke dalam log dan mengembalikan isi file ke kondisi semula menggunakan fungsi restore.

**7). Menangani saat daemon berhenti**
```bash
void stop_daemon(int sig) {
    FILE *log = fopen("work.log", "a");
    fprintf(log, "We really weren’t meant to be together\n");
    fclose(log);
    jalan = 0;
}
```
Fungsi ini digunakan saat daemon dihentikan. Program akan menulis pesan terakhir ke dalam file `work.log`, kemudian mengubah nilai `jalan` menjadi 0 agar loop utama berhenti. Dengan cara ini, daemon berhenti secara rapi dan tidak langsung terputus.

### OUTPUT SOAL_2
1**1). Output proses daemon (work.log)**

Pada saat program `contract_daemon` dijalankan, daemon akan secara otomatis menuliskan aktivitasnya ke dalam file `work.log` setiap 5 detik sekali. Hal ini terlihat dari output berikut:
```bash
still working… [numbness]
still working… [awake]
still working… [drifting]
```
baris-baris tersebut menunjukkan bahwa daemon berjalan secara terus-menerus di background dan secara berkala mencatat status kerjanya. Status yang muncul dipilih secara acak dari tiga kemungkinan, yaitu `[awake]`, `[drifting]`, dan `[numbness]`, yang merepresentasikan kondisi kerja daemon.

![Output soal 2(2)](soal_2/output_soal2(2).png)

Dengan demikian, output ini membuktikan bahwa proses daemon telah berjalan sesuai dengan konsep background process, dimana program tetap aktif tanpa interaksi langsung dari user.

**2). Output saat daemon dihentikan**

Pada saat proses daemon dihentikan (misalnya menggunakan perintah `kill`), muncul output berikut:

![Output soal 2(3)](soal_2/output_soal2(3).png)

Pesan ini dituliskan ke dalam file `work.log` sebagai tanda bahwa daemon telah berhenti bekerja. Hal ini menunjukkan bahwa program berhasil menangkap sinyal penghentian proses (seperti `SIGTERM`) dan menjalankan fungsi khusus sebelum keluar.

**3). Output isi file contract.txt**

Saat dilakukan pengecekan menggunakan:
```bash
cat contract.txt
```
muncul output:

![Output soal 2](soal_2/output_soal2.png)

Isi file ini menunjukkan bahwa program secara otomatis membuat file `contract.txt` saat pertama kali dijalankan. File ini berisi:
- Kalimat tetap (isi kontrak)
- Waktu pembuatan file (created at)
Jika file ini dihapus atau diubah, maka daemon akan:
- Membuat ulang file tersebut
- Mengubah baris kedua menjadi:
```bash
restored at: <timestamp>
```
Hal ini menunjukkan bahwa program memiliki mekanisme self-healing, yaitu kemampuan untuk memperbaiki file yang rusak atau hilang secara otomatis.

### REVISI

1). Pada proses pengerjaan Soal 1, terdapat beberapa revisi yang dilakukan untuk memperbaiki hasil output agar sesuai dengan yang diharapkan.

Revisi pertama dilakukan pada bagian filtering data menggunakan perintah `grep`. Sebelumnya, output `daftar_penunggak.txt` hanya menampilkan satu data saja, yaitu milik Ehsan. Setelah dilakukan perbaikan pada `file buku_hutang.csv` dan proses penyalinan file, program berhasil menampilkan seluruh data pelanggan yang memiliki status "Belum Lunas", yaitu:

![Revisi soal 1](soal_1/output_soal1(revisi).png)

Hal ini menunjukkan bahwa proses filtering sudah berjalan dengan benar dan semua data yang sesuai berhasil diambil.

2). Revisi kedua berkaitan dengan penanganan error. Ketika program dijalankan kembali dalam kondisi folder `brankas_kedai` sudah ada, maka muncul pesan `mkdir: cannot create directory 'brankas_kedai': File exists`
Setelah itu program juga menampilkan pesan:

![Revisi soal 1](soal_1/output_soal1(revisi2).png)

Pesan ini menunjukkan bahwa program sudah mampu mendeteksi kondisi error, baik saat folder sudah ada maupun ketika file yang dibutuhkan tidak ditemukan. Dengan adanya error handling ini, program menjadi lebih aman dan tidak langsung berhenti tanpa informasi.

