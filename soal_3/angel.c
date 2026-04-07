#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <signal.h>
#include <sys/stat.h>

char *kalimat[] = {
    "aku akan fokus pada diriku sendiri",
    "aku mencintaimu dari sekarang hingga selamanya",
    "aku akan menjauh darimu, hingga takdir mempertemukan kita di versi kita yang terbaik.",
    "kalau aku dilahirkan kembali, aku tetap akan terus menyayangimu"
};

char lockfile[] = "angel.pid";
char logfile[] = "ethereal.log";
char lovefile[] = "LoveLetter.txt";

void waktu_format(char *buf_date, char *buf_time) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(buf_date, 20, "%d:%m:%Y", tm_info);
    strftime(buf_time, 20, "%H:%M:%S", tm_info);
}

void tulis_log(const char *proses, const char *status) {
    FILE *f = fopen(logfile, "a");
    char d[20], t[20];

    if (f == NULL) return;

    waktu_format(d, t);
    fprintf(f, "[%s]-[%s]_%s_%s\n", d, t, proses, status);
    fclose(f);
}

void tulis_pid() {
    FILE *f = fopen(lockfile, "w");
    if (f == NULL) return;
    fprintf(f, "%d", getpid());
    fclose(f);
}

int ambil_pid() {
    FILE *f = fopen(lockfile, "r");
    int pid;

    if (f == NULL) return -1;
    fscanf(f, "%d", &pid);
    fclose(f);
    return pid;
}

void encode_base64(const char *input, char *output) {
    char cmd[1024];
    snprintf(cmd, sizeof(cmd), "echo '%s' | base64 -w 0", input);

    FILE *fp = popen(cmd, "r");
    if (fp == NULL) {
        output[0] = '\0';
        return;
    }

    fgets(output, 1024, fp);
    output[strcspn(output, "\n")] = 0;
    pclose(fp);
}

void decode_file() {
    FILE *f = fopen(lovefile, "r");
    FILE *temp = fopen("temp.txt", "w");
    char line[2048];
    char cmd[4096];

    if (f == NULL) {
        printf("LoveLetter.txt tidak ada\n");
        tulis_log("decrypt", "ERROR");
        return;
    }

    tulis_log("decrypt", "RUNNING");

    while (fgets(line, sizeof(line), f)) {
        line[strcspn(line, "\n")] = 0;
        snprintf(cmd, sizeof(cmd), "echo '%s' | base64 -d", line);
        FILE *fp = popen(cmd, "r");
        if (fp != NULL) {
            char hasil[2048];
            if (fgets(hasil, sizeof(hasil), fp) != NULL) {
                fprintf(temp, "%s", hasil);
            }
            pclose(fp);
        }
    }

    fclose(f);
    fclose(temp);

    remove(lovefile);
    rename("temp.txt", lovefile);

    tulis_log("decrypt", "SUCCESS");
}

void stop_daemon() {
    int pid = ambil_pid();

    if (pid == -1) {
        printf("daemon belum jalan\n");
        tulis_log("kill", "ERROR");
        return;
    }

    tulis_log("kill", "RUNNING");
    kill(pid, SIGTERM);
    remove(lockfile);
    tulis_log("kill", "SUCCESS");
}

void print_usage() {
    printf("Penggunaan:\n");
    printf("./angel -daemon   : jalankan sebagai daemon (nama proses: maya)\n");
    printf("./angel -decrypt  : decrypt LoveLetter.txt\n");
    printf("./angel -kill     : kill proses\n");
}

int main(int argc, char *argv[]) {
    pid_t pid;
    int i = 0;

    if (argc != 2) {
        print_usage();
        return 0;
    }

    if (strcmp(argv[1], "-decrypt") == 0) {
        decode_file();
        return 0;
    }

    if (strcmp(argv[1], "-kill") == 0) {
        stop_daemon();
        return 0;
    }

    if (strcmp(argv[1], "-daemon") != 0) {
        print_usage();
        return 0;
    }

    tulis_log("daemon", "RUNNING");

    pid = fork();
    if (pid < 0) exit(EXIT_FAILURE);
    if (pid > 0) exit(EXIT_SUCCESS);

    setsid();
    signal(SIGTERM, SIG_DFL);

    FILE *namef = fopen("/proc/self/comm", "w");
    if (namef != NULL) {
        fprintf(namef, "maya\n");
        fclose(namef);
    }

    tulis_pid();

    while (1) {
        FILE *f = fopen(lovefile, "w");
        char hasil[1024];

        if (f == NULL) {
            tulis_log("secret", "ERROR");
            sleep(10);
            continue;
        }

        tulis_log("secret", "RUNNING");
        fprintf(f, "%s\n", kalimat[i % 4]);
        fclose(f);
        tulis_log("secret", "SUCCESS");

        tulis_log("surprise", "RUNNING");
        encode_base64(kalimat[i % 4], hasil);

        f = fopen(lovefile, "w");
        if (f != NULL) {
            fprintf(f, "%s\n", hasil);
            fclose(f);
            tulis_log("surprise", "SUCCESS");
        } else {
            tulis_log("surprise", "ERROR");
        }

        i++;
        sleep(10);
    }

    return 0;
}
