#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <string.h>
#include <time.h>
#include <signal.h>

int jalan = 1;
char isi_asli[] = "\"A promise to keep going, even when unseen.\"\n";

void stop_daemon(int sig) {
    FILE *log = fopen("work.log", "a");
    if (log != NULL) {
        fprintf(log, "We really weren’t meant to be together\n");
        fclose(log);
    }
    jalan = 0;
}

void ambil_waktu(char *buf, int size) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(buf, size, "%Y-%m-%d %H:%M:%S", tm_info);
}

void bikin_contract_awal() {
    FILE *f = fopen("contract.txt", "w");
    char waktu[100];

    if (f == NULL) return;

    ambil_waktu(waktu, sizeof(waktu));
    fprintf(f, "%s", isi_asli);
    fprintf(f, "created at: %s\n", waktu);
    fclose(f);
}

void bikin_contract_restore() {
    FILE *f = fopen("contract.txt", "w");
    char waktu[100];

    if (f == NULL) return;

    ambil_waktu(waktu, sizeof(waktu));
    fprintf(f, "%s", isi_asli);
    fprintf(f, "restored at: %s\n", waktu);
    fclose(f);
}

void tulis_log_status() {
    FILE *log = fopen("work.log", "a");
    int r = rand() % 3;

    if (log == NULL) return;

    if (r == 0) {
        fprintf(log, "still working... [awake]\n");
    } else if (r == 1) {
        fprintf(log, "still working... [drifting]\n");
    } else {
        fprintf(log, "still working... [numbness]\n");
    }

    fclose(log);
}

int file_ada(const char *nama) {
    return access(nama, F_OK) == 0;
}

void cek_contract() {
    FILE *f;
    FILE *log;
    char baris1[256];
    char baris2[256];

    if (!file_ada("contract.txt")) {
        log = fopen("work.log", "a");
        if (log != NULL) {
            fprintf(log, "contract violated.\n");
            fclose(log);
        }
        sleep(1);
        bikin_contract_restore();
        return;
    }

    f = fopen("contract.txt", "r");
    if (f == NULL) return;

    if (fgets(baris1, sizeof(baris1), f) == NULL) {
        fclose(f);
        log = fopen("work.log", "a");
        if (log != NULL) {
            fprintf(log, "contract violated.\n");
            fclose(log);
        }
        bikin_contract_restore();
        return;
    }

    if (fgets(baris2, sizeof(baris2), f) == NULL) {
        fclose(f);
        log = fopen("work.log", "a");
        if (log != NULL) {
            fprintf(log, "contract violated.\n");
            fclose(log);
        }
        bikin_contract_restore();
        return;
    }

    fclose(f);

    if (strcmp(baris1, isi_asli) != 0) {
        log = fopen("work.log", "a");
        if (log != NULL) {
            fprintf(log, "contract violated.\n");
            fclose(log);
        }
        bikin_contract_restore();
    }
}

int main() {
    pid_t pid;

    pid = fork();
    if (pid < 0) exit(EXIT_FAILURE);
    if (pid > 0) exit(EXIT_SUCCESS);

    umask(0);

    if (setsid() < 0) exit(EXIT_FAILURE);

    signal(SIGTERM, stop_daemon);
    signal(SIGINT, stop_daemon);

    chdir(".");

    fclose(stdin);
    fclose(stdout);
    fclose(stderr);

    srand(time(NULL));
    bikin_contract_awal();

    while (jalan) {
        tulis_log_status();
        cek_contract();
        sleep(5);
    }

    return 0;
}
