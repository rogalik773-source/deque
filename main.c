#include <conio.h>
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* prev;
    struct Node* next;
} Node;

typedef struct {
    Node* front;
    Node* back;
    int size;
} Deque;

void initDeque(Deque* deq) {
    deq->front = NULL; 
    deq->back = NULL;  
    deq->size = 0;     
}

void pushFront(Deque* deq, int val) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = val;
    newNode->prev = NULL;
    newNode->next = NULL;

    if (deq->size == 0) {
        deq->front = newNode;
        deq->back = newNode;
    } else {
        newNode->next = deq->front;
        deq->front->prev = newNode;
        deq->front = newNode;
    }

    deq->size++;
}

void pushBack(Deque* deq, int val) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = val;
    newNode->prev = NULL;
    newNode->next = NULL;

    if (deq->size == 0) {
        deq->front = newNode;
        deq->back = newNode;
    } else {
        newNode->prev = deq->back;
        deq->back->next = newNode;
        deq->back = newNode;
    }

    deq->size++;
}

void popFront(Deque* deq) {
    if (deq->size == 0) {
        printf("Дек пуст!\n");
        return;
    }

    Node* temp = deq->front;

    if (deq->size == 1) {
        deq->front = NULL;
        deq->back = NULL;
    } else {
        deq->front = deq->front->next;
        deq->front->prev = NULL;
    }

    free(temp);
    deq->size--;
}

void popBack(Deque* deq) {
    if (deq->size == 0) {
        printf("Дек пуст!\n");
        return;
    }

    Node* temp = deq->back;

    if (deq->size == 1) {
        deq->front = NULL;
        deq->back = NULL;
    } else {
        deq->back = deq->back->prev;
        deq->back->next = NULL;
    }

    free(temp);
    deq->size--;
}

void printFront(Deque* deq) {
    if (deq->size == 0) {
        printf("Дек пуст!\n");
        return;
    }
    printf("Первый элемент: %d\n", deq->front->data);
}
void printBack(Deque* deq) {
    if (deq->size == 0) {
        printf("Дек пуст!\n");
        return;
    }
    printf("Последний элемент: %d\n", deq->back->data);
}
void printDeque(Deque* deq) {
    if (deq->size == 0) {
        printf("Дек пуст!\n");
        return;
    }
    printf("Дек (%d эл.): ", deq->size);
    Node* curr = deq->front;

    while (curr != NULL) {
        printf("%d ", curr->data);
        curr = curr->next;
    }
    printf("\n");
}

void clearDeque(Deque* deq) {
    while (deq->size > 0) {
        popFront(deq);
    }
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    Deque deq;
    initDeque(&deq);

    const char* menu[] = {
        "1. Добавить в начало (pushFront)",
        "2. Добавить в конец (pushBack)",
        "3. Удалить с начала (popFront)",
        "4. Удалить с конца (popBack)",
        "5. Показать первый элемент (front)",
        "6. Показать последний элемент (back)",
        "7. Вывести весь дек",
        "8. Очистить дек",
        "0. Выход"
    };
    int menuSize = 9;
    int selected = 0;
    int val;

    while (1) {
        system("cls");
        printf("=== УПРАВЛЕНИЕ ДЕКОМ (Стрелки Вверх/Вниз, Enter - выбор) ===\n\n");

        for (int i = 0; i < menuSize; i++) {
            if (i == selected) {
                printf(" -> %s\n", menu[i]);
            } else {
                printf("    %s\n", menu[i]);
            }
        }

        int key = _getch();

        if (key == 224 || key == 0) {
            key = _getch();
            if (key == 72) {
                selected--;
                if (selected < 0) selected = menuSize - 1;
            } else if (key == 80) {
                selected++;
                if (selected >= menuSize) selected = 0;
            }
        } 
        else if (key == 13) {
            system("cls");
            switch (selected) {
                case 0:
                    printf("Введите целое число: ");
                    if (scanf("%d", &val) == 1) {
                        pushFront(&deq, val);
                        printf("Число %d добавлено в начало.\n", val);
                    } else {
                        printf("Ошибка: нужно ввести целое число!\n");
                        while (getchar() != '\n');
                    }
                    break;

                case 1:
                    printf("Введите целое число: ");
                    if (scanf("%d", &val) == 1) {
                        pushBack(&deq, val);
                        printf("Число %d добавлено в конец.\n", val);
                    } else {
                        printf("Ошибка: нужно ввести целое число!\n");
                        while (getchar() != '\n');
                    }
                    break;

                case 2:
                    popFront(&deq);
                    break;

                case 3:
                    popBack(&deq);
                    break;

                case 4:
                    printFront(&deq);
                    break;

                case 5:
                    printBack(&deq);
                    break;

                case 6:
                    printDeque(&deq);
                    break;

                case 7:
                    clearDeque(&deq);
                    printf("Дек полностью очищен.\n");
                    break;

                case 8:
                    clearDeque(&deq);
                    printf("Память очищена. Выход...\n");
                    return 0;
            }

            printf("\nНажмите любую клавишу для возврата в меню...");
            _getch();
        }
    }

    return 0;
}
