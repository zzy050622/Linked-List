#include <stdio.h>
#include <stdlib.h>
#include<iostream>

// 节点结构定义
typedef struct Node {
    int data;               // 节点数据
    struct Node* next;      // 指向下一个节点的指针
} Node;

// 链表结构定义
typedef struct {
    Node* head;             // 指向链表头节点的指针
} LinkedList;

// 初始化链表
void initList(LinkedList* list) {
    list->head = nullptr;
}

// 释放链表内存
void freeList(LinkedList* list) {
    Node* current = list->head;
    while (current != nullptr) {
        Node* temp = current;
        current = current->next;
        free(temp);
    }
    list->head = nullptr;
}

// 向链表头部添加元素
void addToBeginning(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == nullptr) {
        printf("Memory allocation failed\n");
        return;
    }
    newNode->data = value;
    newNode->next = list->head;
    list->head = newNode;
}

// 删除链表中所有指定值的元素
void deleteAllSpecifiedElement(LinkedList* list, int value) {
    Node* current = list->head;
    Node* prev = nullptr;

    while (current != nullptr) {
        if (current->data == value) {
            Node* temp = current;
            if (prev == nullptr) {
                list->head = current->next;
            }
            else {
                prev->next = current->next;
            }
            current = current->next;
            free(temp);
        }
        else {
            prev = current;
            current = current->next;
        }
    }
}

// 删除每个指定元素后面的元素
void deleteEachElementAfterTheElement(LinkedList* list, int value) {
    Node* current = list->head;
    while (current != nullptr) {
        if (current->data == value) {
            if (current->next != nullptr) {
                Node* temp = current->next;
                current->next = temp->next;
                free(temp);
                current = current->next; // 跳过已删除节点的下一个位置
            }
            else {
                current = current->next;
            }
        }
        else {
            current = current->next;
        }
    }
}

// 查找所有指定值的元素，返回包含所有匹配元素的新链表
LinkedList* findElement(LinkedList* list, int value) {
    // 1. 为结果链表分配内存并初始化
    LinkedList* result = (LinkedList*)malloc(sizeof(LinkedList));
    if (result == nullptr) {
        printf("Memory allocation failed for result list\n");
        return nullptr;
    }
    initList(result);

    Node* current = list->head;
    // 2. 遍历整个链表（包含最后一个节点：current != nullptr）
    while (current != nullptr) {
        if (current->data == value) {
            // 3. 找到匹配值就添加到结果链表
            addToBeginning(result, current->data);
        }
        current = current->next;
    }

    // 4. 反转结果链表（因为头插法会导致顺序反转）
    Node* prev = nullptr;
    Node* curr = result->head;
    Node* next = nullptr;
    while (curr != nullptr) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    result->head = prev;

    return result;
}

// 打印链表元素
void printList(LinkedList* list) {
    Node* current = list->head;
    if (current == nullptr) {
        printf("The linked list is empty\n");
        return;
    }
    printf(" ");
    while (current != nullptr) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

// 计算两个链表的差集（list1 - list2）
LinkedList* listDifference(LinkedList* list1, LinkedList* list2) {
    LinkedList* result = (LinkedList*)malloc(sizeof(LinkedList));
    initList(result);

    Node* current = list1->head;
    while (current != nullptr) {
        if (findElement(list2, current->data)->head == nullptr) {
            addToBeginning(result, current->data);
        }
        current = current->next;
    }

    // 反转结果链表
    Node* prev = nullptr;
    Node* curr = result->head;
    Node* next = nullptr;
    while (curr != nullptr) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    result->head = prev;

    return result;
}

int main() {
    // 初始化链表
    LinkedList list1, list2;
    initList(&list1);
    initList(&list2);

    // 向list1添加10个5
    for (int i = 0; i < 10; ++i) {
        addToBeginning(&list1, 5);
    }
    printf("Beginning list：");
    printList(&list1);

    // 删除每个5后面的元素
    deleteEachElementAfterTheElement(&list1, 5);
    printf("after delete each element the linked list are ：");
    printList(&list1);

    // 查找所有值为5的元素
    LinkedList* result = findElement(&list1, 5);
    printf("All element found：");
    printList(result);

    // 释放内存
    freeList(&list1);
    freeList(result);
    free(result); // 释放findElement分配的链表结构体内存


    
    //{
    //    Node* foundNumber = findElement(&list1, 5);
    //    if (foundNumber != nullptr) {
    //        std::cout << "The find element is " << foundNumber << std::endl;
    //    }
    //    else {
    //        std::cout << "Element not found" << std::endl;
    //    }

    //}
    //// Add an element to the beginning of the linked list 在链表开头添加元素
    //printf("Add an element to the first linked list...\n");
    //addToBeginning(&list1, 1);
    //addToBeginning(&list1, 2);
    //addToBeginning(&list1, 3);
    //addToBeginning(&list1, 2);
    //addToBeginning(&list1, 4);
    //printList(&list1); // Expected output: 4 2 3 2 1

    //printf("\nAdding elements to the second linked list...\n");
    //addToBeginning(&list2, 2);
    //addToBeginning(&list2, 5);
    //addToBeginning(&list2, 3);
    //printList(&list2); // Expected output:2 5 3

    //// Finding Elements 查找元素
    //int searchValue = 2;
    //Node* found = findElement(&list1, searchValue);
    //if (found != nullptr) {
    //    printf("\nFind the element in the first linked list %d\n", searchValue);
    //}
    //else {
    //    printf("\nElement not found in first linked list %d\n", searchValue);
    //}

    //// Delete the element after the specified element 删除指定元素后的元素
    //printf("\nDelete every element after %d occurrences in the first linked list...\n", searchValue);
    //deleteEachElementAfterTheElement(&list1, searchValue);
    //printList(&list1); // Expected output:4 2 

    //// Delete all elements with the specified value 删除指定元素
    //int removeValue = 2;
    //printf("\nRemove all occurrences of %d from the first linked list...\n", removeValue);
    //deleteAllSpecifiedElement(&list1, removeValue);
    //printList(&list1); // Expected output: 4 

    //// Compute the difference of linked lists 计算链表的差集
    //printf("\nCompute the difference of linked lists...\n");
    //LinkedList* diff = listDifference(&list1, &list2);
    //printList(diff); // Expected output: 4 

    //// Freeing memory 释放内存
    //freeList(&list1);
    //freeList(&list2);
    //if (diff != nullptr) {
    //    freeList(diff);
    //    free(diff);
    //}

    return 0;
}