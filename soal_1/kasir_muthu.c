#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void gagal() {
    printf("[ERROR] Aiyaa! Proses gagal, file atau folder tidak ditemukan.\n");
    exit(EXIT_FAILURE);
}

int main() {
    pid_t child;
    int status;

    child = fork();
    if (child < 0) gagal();
    if (child == 0) {
        execlp("mkdir", "mkdir", "brankas_kedai", NULL);
        exit(EXIT_FAILURE);
    }
    wait(&status);

    child = fork();
    if (child < 0) gagal();
    if (child == 0) {
        execlp("cp", "cp", "buku_hutang.csv", "brankas_kedai/", NULL);
        exit(EXIT_FAILURE);
    }
    wait(&status);

    child = fork();
    if (child < 0) gagal();
    if (child == 0) {
        execlp("sh", "sh", "-c",
               "grep 'Belum Lunas' brankas_kedai/buku_hutang.csv > brankas_kedai/daftar_penunggak.txt",
               NULL);
        exit(EXIT_FAILURE);
    }
    wait(&status);

    child = fork();
    if (child < 0) gagal();
    if (child == 0) {
        execlp("zip", "zip", "-r", "rahasia_muthu.zip", "brankas_kedai", NULL);
        exit(EXIT_FAILURE);
    }
    wait(&status);

    printf("[INFO] Fuhh, selamat! Data berhasil diamankan.\n");
    return 0;
}
