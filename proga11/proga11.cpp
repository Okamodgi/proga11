#include <stdio.h>
#include <string.h>
#include <locale.h>
#include <stdlib.h>
#include <windows.h>

typedef struct RiverInfo {
    char name[30];
    char flows_into[30];
} RiverInfo;

typedef struct River {
    RiverInfo info;
    double length;
    double depth;
    struct River* next;
} River;

void print_table(River* head) {
    printf("+------------------------------------+----------+----------+\n");
    printf("|             Название               |          |          |\n");
    printf("|          реки    |  Впадает в      | Длина,км | Глубина,м| \n");
    printf("+------------------+-----------------+----------+----------+\n");

    River* current = head;
    while (current != NULL) {
        printf("| %-16s | %-14s  | %8.1f | %8.1f |\n",
            current->info.name,
            current->info.flows_into,
            current->length,
            current->depth);
        printf("+------------------+-----------------+----------+----------+\n");
        current = current->next;
    }
    printf("\n");
}

void add_river(River** head, RiverInfo info, double length, double depth) {
    River* new_river = (River*)malloc(sizeof(River));
    new_river->info = info;
    new_river->length = length;
    new_river->depth = depth;
    new_river->next = NULL;

    if (*head == NULL) {
        *head = new_river;
    }
    else {
        River* current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_river;
    }
}

void free_list(River* head) {
    River* current = head;
    while (current != NULL) {
        River* next = current->next;
        free(current);
        current = next;
    }
}

void swap_first_last(River** head) {
    if (*head == NULL || (*head)->next == NULL) return;

    River* prev = NULL;
    River* last = *head;
    while (last->next != NULL) {
        prev = last;
        last = last->next;
    }

    if (prev == NULL) return;

    prev->next = *head;
    last->next = (*head)->next;
    (*head)->next = NULL;
    *head = last;
}

int main() {
    setlocale(LC_ALL, "Russian");
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    River* head = NULL;
    char input[30];

    printf("Введите данные о реках (для завершения введите 'end' в названии реки):\n");

    while (1) {
        RiverInfo info;
        double length, depth;

        printf("\nНазвание реки: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0;
        if (strcmp(input, "end") == 0) break;
        strcpy_s(info.name, sizeof(info.name), input);

        printf("Впадает в: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0;
        strcpy_s(info.flows_into, sizeof(info.flows_into), input);

        printf("Длина (км): ");
        scanf_s("%lf", &length);
        printf("Глубина (м): ");
        scanf_s("%lf", &depth);
        getchar();
        add_river(&head, info, length, depth);
    }

    printf("\nИсходная таблица:\n");
    print_table(head);

    swap_first_last(&head);
    printf("После перестановки первого и последнего элементов:\n");
    print_table(head);

    free_list(head);
    return 0;
}