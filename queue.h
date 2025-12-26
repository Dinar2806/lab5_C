#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>

typedef int key_type;
typedef int value_type;

typedef struct {
    key_type key;
    value_type value;
} data_type;

typedef struct {
    data_type *data;     // массив элементов
    int front;           // индекс первого элемента
    int rear;            // индекс следующего за последним
    int capacity;        // размер массива
    int size;            // текущее количество элементов
} queue;

// Базовые операции очереди
void queue_create(queue *q);
void queue_destroy(queue *q);
bool queue_is_empty(const queue *q);
bool queue_is_full(const queue *q);
void queue_push_back(queue *q, data_type item);
void queue_pop_front(queue *q);
data_type queue_front(const queue *q);
void queue_print(const queue *q);
int queue_size(const queue *q);

// Специальные операции (для задания)
void queue_move_smaller_to_front(queue *q);  // ПРОЦЕДУРА 6

#endif