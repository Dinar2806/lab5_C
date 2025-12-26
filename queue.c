#include "queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void queue_create(queue *q) {
    q->capacity = 10;
    q->data = (data_type*)malloc(q->capacity * sizeof(data_type));
    if (!q->data) {
        fprintf(stderr, "Ошибка выделения памяти\n");
        exit(1);
    }
    q->front = 0;
    q->rear = 0;
    q->size = 0;
}

void queue_destroy(queue *q) {
    free(q->data);
    q->data = NULL;
    q->front = q->rear = q->size = q->capacity = 0;
}

bool queue_is_empty(const queue *q) {
    return q->size == 0;
}

bool queue_is_full(const queue *q) {
    return q->size == q->capacity;
}

void queue_push_back(queue *q, data_type item) {
    if (queue_is_full(q)) {
        int new_capacity = q->capacity * 2;
        data_type *new_data = (data_type*)malloc(new_capacity * sizeof(data_type));
        if (!new_data) {
            fprintf(stderr, "Ошибка выделения памяти\n");
            exit(1);
        }
        
        // Копируем элементы с учетом циклического буфера
        for (int i = 0; i < q->size; i++) {
            new_data[i] = q->data[(q->front + i) % q->capacity];
        }
        
        free(q->data);
        q->data = new_data;
        q->front = 0;
        q->rear = q->size;
        q->capacity = new_capacity;
    }
    
    q->data[q->rear] = item;
    q->rear = (q->rear + 1) % q->capacity;
    q->size++;
}

void queue_pop_front(queue *q) {
    if (queue_is_empty(q)) {
        fprintf(stderr, "Ошибка: очередь пуста\n");
        return;
    }
    
    q->front = (q->front + 1) % q->capacity;
    q->size--;
}

data_type queue_front(const queue *q) {
    if (queue_is_empty(q)) {
        fprintf(stderr, "Ошибка: очередь пуста\n");
        data_type empty = {0, 0};
        return empty;
    }
    
    return q->data[q->front];
}

void queue_print(const queue *q) {
    if (queue_is_empty(q)) {
        printf("Очередь пуста\n");
        return;
    }
    
    printf("Очередь [размер=%d]: ", q->size);
    for (int i = 0; i < q->size; i++) 
    {
        int idx = (q->front + i) % q->capacity;
        printf("(%d,%d) ", q->data[idx].key, q->data[idx].value);
    }
    printf("\n");
}

int queue_size(const queue *q) {
    return q->size;
}

// ============= ПРОЦЕДУРА 6 =============
// Поиск первого элемента, который меньше своего предшественника,
// и перемещение его к началу
void queue_move_smaller_to_front(queue *q) {
    if (queue_size(q) < 2) {
        return; // Нужно минимум 2 элемента
    }
    
    // Создаем временную очередь для обработки
    queue temp;
    queue_create(&temp);
    
    // Переносим все элементы во временную очередь,
    // попутно ищем нужный элемент
    data_type prev, current;
    bool found = false;
    data_type smaller_elem;
    int elements_processed = 0;
    
    // Берем первый элемент
    prev = queue_front(q);
    queue_pop_front(q);
    queue_push_back(&temp, prev);
    elements_processed++;
    
    while (!queue_is_empty(q)) {
        current = queue_front(q);
        queue_pop_front(q);
        
        // Если еще не нашли меньший элемент И текущий меньше предыдущего
        if (!found && current.key < prev.key) {
            found = true;
            smaller_elem = current;
            // Пропускаем вставку этого элемента сейчас
        } else {
            queue_push_back(&temp, current);
        }
        
        prev = current;
        elements_processed++;
    }
    
    // Если нашли меньший элемент
    if (found) {
        // Создаем новую очередь с правильным порядком
        queue new_q;
        queue_create(&new_q);
        
        // Вставляем меньший элемент первым
        queue_push_back(&new_q, smaller_elem);
        
        // Переносим все остальные элементы
        while (!queue_is_empty(&temp)) {
            queue_push_back(&new_q, queue_front(&temp));
            queue_pop_front(&temp);
        }
        
        // Заменяем исходную очередь новой
        while (!queue_is_empty(q)) {
            queue_pop_front(q);
        }
        
        while (!queue_is_empty(&new_q)) {
            queue_push_back(q, queue_front(&new_q));
            queue_pop_front(&new_q);
        }
        
        queue_destroy(&new_q);
        printf("Процедура 6: найден и перемещен элемент (%d,%d)\n", 
               smaller_elem.key, smaller_elem.value);
    } else {
        // Возвращаем элементы обратно
        while (!queue_is_empty(&temp)) {
            queue_push_back(q, queue_front(&temp));
            queue_pop_front(&temp);
        }
        printf("Процедура 6: меньший элемент не найден\n");
    }
    
    queue_destroy(&temp);
}