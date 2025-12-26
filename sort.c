#include "sort.h"
#include "queue.h"
#include <stdio.h>

// Простая нерекурсивная сортировка вставками
void queue_sort_insertion(queue *q) 
{
    if (queue_size(q) <= 1) return;
    
    // Создаем временную очередь для результата
    queue temp;
    queue_create(&temp);
    
    // Пока исходная очередь не пуста
    while (!queue_is_empty(q)) 
    {
        // Берем элемент из начала исходной очереди
        data_type current = queue_front(q);
        queue_pop_front(q);
        
        // Находим правильное место для него во временной очереди
        int inserted = 0;
        int temp_size = queue_size(&temp);
        
        // Перебираем элементы временной очереди
        for (int i = 0; i < temp_size; i++) 
        {
            data_type elem = queue_front(&temp);
            queue_pop_front(&temp);
            
            // Если нашли место для вставки и еще не вставили
            if (!inserted && current.key < elem.key) 
            {
                // Вставляем текущий элемент перед elem
                queue_push_back(&temp, current);
                queue_push_back(&temp, elem);
                inserted = 1;
            } 
            else 
            {
                // Возвращаем элемент обратно
                queue_push_back(&temp, elem);
            }
        }
        
        // Если элемент самый большой (не вставили его раньше)
        if (!inserted) 
        {
            queue_push_back(&temp, current);
        }
    }
    
    // Копируем отсортированную очередь обратно
    while (!queue_is_empty(&temp)) 
    {
        queue_push_back(q, queue_front(&temp));
        queue_pop_front(&temp);
    }
    
    queue_destroy(&temp);
}