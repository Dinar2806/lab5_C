#include <stdio.h>
#include "queue.h"
#include "sort.h"

// Функция для создания тестовой очереди (для тестов 1 и 2)
queue create_test_queue() {
    queue q;
    queue_create(&q);
    
    // Тестовые данные как в примере
    data_type items[] = {
        {5, 100},   // key=5, value=100
        {3, 200},   // key=3, value=200
        {8, 300},   // key=8, value=300
        {2, 400},   // key=2, value=400
        {7, 500},   // key=7, value=500
        {4, 600},   // key=4, value=600
        {6, 700}    // key=6, value=700
    };
    
    int num_items = sizeof(items) / sizeof(items[0]);
    for (int i = 0; i < num_items; i++) {
        queue_push_back(&q, items[i]);
    }
    
    return q;
}

int main() {
    
    printf("ТЕСТ 1: Процедура 6\n");
    queue q1 = create_test_queue();
    printf("Исходная очередь:\n");
    queue_print(&q1);  // (5,100) (3,200) (8,300) (2,400) (7,500) (4,600) (6,700)
    
    queue_move_smaller_to_front(&q1);
    printf("После процедуры 6:\n");
    queue_print(&q1);  // (3,200) (5,100) (8,300) (2,400) (7,500) (4,600) (6,700)
    
    queue_destroy(&q1);
    printf("\n");


    
    printf("ТЕСТ 2: Сортировка вставками\n");
    queue q2 = create_test_queue();
    printf("Исходная очередь для сортировки:\n");
    queue_print(&q2);  // (5,100) (3,200) (8,300) (2,400) (7,500) (4,600) (6,700)
    
    queue_sort_insertion(&q2);
    printf("После сортировки:\n");
    queue_print(&q2);  // (2,400) (3,200) (4,600) (5,100) (6,700) (7,500) (8,300)
    
    queue_destroy(&q2);
    printf("\n");
    
    

    printf("ТЕСТ 3: Процедура 6 + Сортировка (другие данные)\n");
    queue q3;
    queue_create(&q3);


    
    // Данные для теста
    queue_push_back(&q3, (data_type){9, 10});   // key=9, value=10
    queue_push_back(&q3, (data_type){1, 20});   // key=1, value=20  
    queue_push_back(&q3, (data_type){5, 30});   // key=5, value=30
    queue_push_back(&q3, (data_type){3, 40});   // key=3, value=40
    queue_push_back(&q3, (data_type){7, 50});   // key=7, value=50
    
    printf("Исходная очередь:\n");
    queue_print(&q3);  // (9,10) (1,20) (5,30) (3,40) (7,50)
    
    printf("\nПрименяем процедуру 6:\n");
    queue_move_smaller_to_front(&q3);
    queue_print(&q3);  // (1,20) (9,10) (5,30) (3,40) (7,50)
    
    printf("\nСортируем очередь:\n");
    queue_sort_insertion(&q3);
    queue_print(&q3);  // (1,20) (3,40) (5,30) (7,50) (9,10)
    
    printf("\nЕще раз применяем процедуру 6 (на отсортированной очереди):\n");
    queue_move_smaller_to_front(&q3);
    queue_print(&q3);  // (1,20) (3,40) (5,30) (7,50) (9,10) - не изменится!
    
    queue_destroy(&q3);



    printf("ТЕСТ 4: Сортировка\n");

    queue q4 = create_test_queue();
    queue_print(&q4);

    queue_sort_insertion(&q4);

    queue_print(&q4);

    


    

    return 0;
}