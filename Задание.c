#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <string.h>
#include <math.h>

#define MAX_LINE 1024
#define MAX_WORDS 256


/* Прототипы для Задания 1 */
int calc_avg_from_file(char fname[], double* out_avg, int* out_count);

/* Прототипы для Задания 2 (Вариант 10) */
int build_output_filename(char src_name[], char suffix[], char dst_name[]);
int transform_file_var10(char in_fname[], char out_fname[]);

/* Прототипы для Задания 3 (Вариант 22) */
int reverse_words_in_line(char src_line[], char dst_line[]);
int process_text_file(char in_fname[], char out_fname[]);


int main() {
    setlocale(LC_CTYPE, "ru_RU.UTF-8");
    /* Переменные для Задания 1 */
    char f1_name[50];
    double avg1 = 0.0;
    int cnt1 = 0;
    int status1;

    /* Переменные для Задания 2 */
    char f2_in[100];
    char f2_out[150];
    int cnt2;

    /* Переменные для Задания 3 */
    char f3_in[30] = "winter.txt";
    char f3_out[100];
    int lines3;

    /* ЗАДАНИЕ 1 */
    printf("--- ЗАДАНИЕ 1 (Среднее арифметическое целых чисел из файла) ---\n");
    printf("Укажите имя файла для чтения (например, temp.txt или number.txt): ");
    scanf("%49s", f1_name);

    status1 = calc_avg_from_file(f1_name, &avg1, &cnt1);

    if (status1 == 0) {
        printf("Ошибка открытия файла %s!\n\n", f1_name);
    }
    else if (status1 == -1) {
        printf("В файле %s не найдено ни одного целого числа.\n\n", f1_name);
    }
    else {
        printf("Количество считанных целых чисел: %d\n", cnt1);
        printf("Среднее арифметическое чисел в файле %s: %.2f\n\n", f1_name, avg1);
    }

    /* ЗАДАНИЕ 2 */
    printf("--- ЗАДАНИЕ 2 (Вариант 10: * 1.66 и округление вверх) ---\n");
    printf("Введите имя исходного файла с рациональными числами (например, input.dat): ");
    scanf("%99s", f2_in);

    build_output_filename(f2_in, "_ceil166", f2_out);
    cnt2 = transform_file_var10(f2_in, f2_out);

    if (cnt2 == -1) {
        printf("Ошибка открытия исходного файла %s!\n\n", f2_in);
    }
    else if (cnt2 == -2) {
        printf("Ошибка создания выходного файла %s!\n\n", f2_out);
    }
    else {
        printf("Преобразование выполнено. Обработано чисел: %d\n", cnt2);
        printf("Результат сохранен в файл: %s\n\n", f2_out);
    }

    /* ЗАДАНИЕ 3 */
    printf("--- ЗАДАНИЕ 3 (Вариант 22: слова в обратном порядке из winter.txt) ---\n");
    printf("Введите имя нового файла для сохранения результата (например, winter_rev.txt): ");
    scanf("%99s", f3_out);

    lines3 = process_text_file(f3_in, f3_out);

    if (lines3 == -1) {
        printf("Ошибка открытия исходного файла %s!\n", f3_in);
    }
    else if (lines3 == -2) {
        printf("Ошибка создания выходного файла %s!\n", f3_out);
    }
    else {
        printf("Преобразование выполнено. Обработано строк: %d\n", lines3);
        printf("Результат сохранен в файл: %s\n", f3_out);
    }

    return 0;
}

/* Задание 1: чтение целых чисел из файла и вычисление среднего арифметического */
int calc_avg_from_file(char fname[], double* out_avg, int* out_count) {
    FILE* in;
    int a;
    long sum = 0;
    int n = 0;

    in = fopen(fname, "rt");
    if (in == NULL) {
        return 0;
    }

    while (!feof(in)) {
        if (fscanf(in, "%d", &a) == 1) {
            sum += a;
            n++;
        }
        else {
            fgetc(in);
        }
    }

    fclose(in);

    if (n == 0) {
        return -1;
    }

    *out_count = n;
    *out_avg = (double)sum / n;

    return 1;
}

/* Задание 2: вставка суффикса преобразования перед расширением файла */
int build_output_filename(char src_name[], char suffix[], char dst_name[]) {
    char* dot_pos = strrchr(src_name, '.');
    int base_len;

    if (dot_pos != NULL) {
        base_len = (int)(dot_pos - src_name);
        strncpy(dst_name, src_name, base_len);
        dst_name[base_len] = '\0';
        strcat(dst_name, suffix);
        strcat(dst_name, dot_pos);
    }
    else {
        strcpy(dst_name, src_name);
        strcat(dst_name, suffix);
    }

    return (int)strlen(dst_name);
}

/* Задание 2 (Вариант 10): умножение на 1.66 и округление в большую сторону */
int transform_file_var10(char in_fname[], char out_fname[]) {
    FILE* in;
    FILE* out;
    double val, res;
    int count = 0;

    in = fopen(in_fname, "rt");
    if (in == NULL) {
        return -1;
    }

    out = fopen(out_fname, "wt");
    if (out == NULL) {
        fclose(in);
        return -2;
    }

    while (!feof(in)) {
        if (fscanf(in, "%lf", &val) == 1) {
            res = ceil(val * 1.66);
            fprintf(out, "%.2f\n", res);
            count++;
        }
        else {
            fgetc(in);
        }
    }

    fclose(in);
    fclose(out);

    return count;
}

/* Задание 3 (Вариант 22): перестановка слов в обратном порядке внутри строки */
int reverse_words_in_line(char src_line[], char dst_line[]) {
    char* words[MAX_WORDS];
    char* token;
    int count = 0;
    int i;

    src_line[strcspn(src_line, "\r\n")] = '\0';

    token = strtok(src_line, " \t");
    while (token != NULL && count < MAX_WORDS) {
        words[count] = token;
        count++;
        token = strtok(NULL, " \t");
    }

    dst_line[0] = '\0';
    for (i = count - 1; i >= 0; i--) {
        strcat(dst_line, words[i]);
        if (i > 0) {
            strcat(dst_line, " ");
        }
    }

    return count;
}

/* Задание 3: построчное чтение winter.txt через fgets() и запись в новый файл */
int process_text_file(char in_fname[], char out_fname[]) {
    FILE* in;
    FILE* out;
    char line_buf[MAX_LINE];
    char rev_buf[MAX_LINE];
    int lines = 0;

    in = fopen(in_fname, "rt");
    if (in == NULL) {
        return -1;
    }

    out = fopen(out_fname, "wt");
    if (out == NULL) {
        fclose(in);
        return -2;
    }

    while (fgets(line_buf, MAX_LINE, in) != NULL) {
        reverse_words_in_line(line_buf, rev_buf);
        fprintf(out, "%s\n", rev_buf);
        lines++;
    }

    fclose(in);
    fclose(out);

    return lines;
}
