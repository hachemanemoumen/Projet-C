#include <stdio.h>
#include <stdlib.h>
#include<string.h>
#include<time.h>

#define REPEAT 100000
#define LIMIT 600.0

typedef struct patient
{
    char name[30];
    int priority;
} patient;

typedef struct node
{
    patient data;
    struct node *next;
} node;

typedef struct queue
{
    node *front;
    node *back;
} queue;

void initQueue(queue *q){
    q->front = NULL;
    q->back = NULL;
}

int isEmpty(queue *q){
    return q->front == NULL;
}

patient createPatient(char *name, int priority){

    patient p;
    strcpy(p.name, name);
    p.priority = priority;
    return p;
}

void enqueue(queue *q, patient val){
    node *newNode = malloc(sizeof(node));
    if (newNode == NULL) exit(1);
    newNode->data = val;
    newNode->next = NULL;
    if (isEmpty(q))
    {
        q->front = newNode;
    }else{
        q->back->next = newNode;
    }
    q->back = newNode; 
}

patient dequeue(queue *q){
    if (isEmpty(q))
    {
        return(createPatient("", 0));
    }
    node *tmp = q->front;
    patient p = tmp->data;
    q->front = tmp->next;
    if (q->front == NULL)
    {
        q->back = NULL;
    }
    free(tmp);
    return p;
    
}

void addPatient(queue q[], char *name, int priority){
    enqueue(&q[priority - 1], createPatient(name, priority));
}

void displayQueues(queue q[]){
    for (int i = 0; i < 3; i++){
        printf("priority %d: ", i + 1);
        for (node *c = q[i].front; c != NULL; c = c->next)
        {
            printf("%s ->", c->data.name);
        }
        printf("end\n");
    }
}

int treat(queue q[], int show){
    for (int i = 0; i < 3; i++)
    {
        if (!isEmpty(&q[i]))
        {
            patient p = dequeue(&q[i]);
            if (show)
            {
                printf("Treating %s priority %d\n", p.name, p.priority);
                displayQueues(q);
            }
            return 1;
        }
    }
    return 0;
}

void treatAllRecursive(queue q[], int show){
    if (treat(q, show))
    {
        treatAllRecursive(q, show);
    }
}

void treatAllIterative(queue q[], int show){
    while (treat(q, show))
        ;
    
}

double measure(int n, int recursive, clock_t programStart){
    queue q[3];

    for (int i = 0; i < 3; i++) initQueue(&q[i]);

    clock_t start = clock();
    for (int r = 0; r < REPEAT; r++)
    {
        for (int i = 0; i < n; i++)
        {
            addPatient(q, "Test", i % 3 + 1);
            if (recursive)
            {
                treatAllRecursive(q, 0);
            }else{
                treatAllIterative(q, 0);
            }
            if ((double) (clock() - programStart) / CLOCKS_PER_SEC > LIMIT)
            {
                printf("Execution time exceeded 10 minutes. Terminating process \n");
                exit(0);
            }
        }
    }
    return (double)(clock() - start) / CLOCKS_PER_SEC / REPEAT;
}

int main(){
    clock_t programStart = clock();
    int show = 0;
    queue q[3];
    for (int i = 0; i < 3; i++)
    {
        initQueue(&q[i]);
    }

    printf("Enable display? (1 = yes, 0 = no)");
    if (scanf("%d", &show) != 1) show = 0;

    addPatient(q, "Ali", 3);
    addPatient(q, "Sara", 1);
    addPatient(q, "Omar", 2);
    treat(q, show);
    addPatient(q, "Lina", 1);
    treatAllIterative(q, show);

    printf("\nn    recursive (s)    iterative (s)\n");

    for (int n = 3; n <= 11; n++)
    {
        printf("%-4d %.9f      %.9f\n", n, measure(n, 1, programStart), measure(n, 0, programStart));
    }
    return 0;

}