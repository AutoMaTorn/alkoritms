#include <stdio.h>   
#include <stdlib.h>  


typedef struct Node {
    int data;            // Поле для хранения значения (данных)
    struct Node* next;   // Указатель на следующий узел списка
} Node;

// добавление элемента в конец списка 
void append(Node** head, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node)); 
    if (!newNode) {                              
        printf("Ошибка выделения памяти.\n");    
        exit(1);                               
    }
    newNode->data = value;   // записываем значение в узел
    newNode->next = NULL;    // новый элемент пока не указывает ни на кого будет последним

    if (*head == NULL) {    
        *head = newNode;    
        return;             
    }

    Node* temp = *head;      
    while (temp->next != NULL)
        temp = temp->next;     // переходим к следующему узлу
    temp->next = newNode;      // присоединяем новый элемент в конец списка
}

// вывод списка
void printList(Node* head) {
    if (head == NULL) {                    
        printf("Список пуст.\n");          
        return;                             
    }
    printf("Список: ");                    
    while (head != NULL) {                
        printf("%d ", head->data);          // выводим значение текущего узла
        head = head->next;                  // переходим к следующему
    }
    printf("\n");                           
}

// проверка, встречалось ли значение ранее
int isDuplicate(Node* head, Node* current) {
    Node* temp = head;                      // начинаем проверку с начала списка
    while (temp != current) {               // пока не дошли до текущего узла
        if (temp->data == current->data)    // если нашли узел с таким же значением
            return 1;                       // значит, дубликат найден
        temp = temp->next;                  // тдем дальше
    }
    return 0;                               
}

// удаление повторяющихся элементов 
void removeDuplicates(Node** head) {
    if (*head == NULL) return;              // если список пуст, ничего не делаем

    Node* current = *head;                  // указатель на текущий узел
    Node* prev = NULL;                      // указатель на предыдущий узел

    while (current != NULL) {               
        if (isDuplicate(*head, current)) {  // проверяем, встречалось ли значение раньше
            prev->next = current->next;     // перешивка связи
            free(current);                  
            current = prev->next;          
        } else {
            prev = current;                 // сохраняем текущий как предыдущий
            current = current->next;        // переходим к следующему узлу
        }
    }
}

// удаление всего списка и освобождение памяти 
void deleteList(Node** head) {
    Node* temp;                             
    while (*head != NULL) {                 
        temp = *head;                       // cохраняем указатель на текущую голову
        *head = (*head)->next;              // cдвигаем голову на следующий элемент
        free(temp);                        
    }
}

// главная функция программы
int main(int argc, char* argv[]) {       
    Node* head = NULL;                      
    int n, value;                           

    printf("Введите количество элементов списка: "); 
    scanf("%d", &n);                                  

    for (int i = 0; i < n; i++) {                     
        printf("Введите элемент %d: ", i + 1);      
        scanf("%d", &value);                         
        append(&head, value);                         

    printf("\nИсходный ");                           
    printList(head);                                  

    removeDuplicates(&head);                          

    printf("Список после удаления повторов: ");       
    printList(head);                                  

    deleteList(&head);                              
    return 0;                                         
    }
}
