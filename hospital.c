// #include <stdio.h>
// #include <stdlib.h>
// #include <time.h>

// #define MAX_INPUT      10000   /* max des patients */
// #define PRI_CRITICAL       1
// #define PRI_URGENT         2
// #define PRI_NONURGENT      3
// #define DISPLAY_LIMIT     50  
// #define TIME_LIMIT     600.0   

// /* Declaration des types */
// typedef struct { int id, pri; } Patient;                          
// typedef struct PNode {
//     Patient data;
//     struct PNode *next;
// } PNode;                                                          
// typedef struct { PNode *head; int size; int display; } PQ;        

// PQ pq;          
// clock_t bench_start;
// time_t  wall_start;

// /*Priority queue with tie breaking */
// int before(const Patient *a, const Patient *b)
//     {
//         if (a->pri != b->pri) return a->pri < b->pri;
//         return a->id < b->id;
//     }


// void check_time(void)
//     {
//         if ((double)(clock() - bench_start) / CLOCKS_PER_SEC > TIME_LIMIT ||
//             difftime(time(NULL), wall_start) > TIME_LIMIT) {
//             printf("Execution time exceeded 10 minutes. Terminating process.\n");
//             exit(1);
//         }
//     }


// PNode *new_node(int id, int pri)
//     {
//         PNode *n = malloc(sizeof(PNode));
//         if (n == NULL) {
//             printf("Error allocating memory for new node\n");
//             exit(1);  /*sanity check */
//         }
//         n->data.id  = id;
//         n->data.pri = pri;
//         n->next     = NULL;
//         return n;
//     }

// void pq_clear(void)
//     {
//         PNode *tmp;
//         while (pq.head != NULL) {
//             tmp     = pq.head;
//             pq.head = pq.head->next;
//             free(tmp);
//         }
//         pq.size = 0;
//     }

// void pq_init(int display)
//     {
//         pq_clear();                
//         pq.display = display;
//     }

// int pq_peek(Patient *out)
//     {
//         if (pq.head == NULL) return 0;
//         *out = pq.head->data;
//         return 1;
//     }

// void display_pq(void)
//     {
//         PNode *curr;
//         printf("Queue: ");
//         for (curr = pq.head; curr != NULL; curr = curr->next)
//             printf("[id=%d p=%d] ", curr->data.id, curr->data.pri);
//         printf("\n");
//     }


// PNode *insert_rec(PNode *head, PNode *node)
//     {
//         if (head == NULL || before(&node->data, &head->data)) {
//             node->next = head;
//             return node;
//         }
//         head->next = insert_rec(head->next, node);
//         return head;
//     }

// void insert_iter(PNode *node)
//     {
//         PNode *curr;

//         if (pq.head == NULL || before(&node->data, &pq.head->data)) {
//             node->next = pq.head;
//             pq.head    = node;
//             return;
//         }

//         curr = pq.head;
//         while (curr->next != NULL && !before(&node->data, &curr->next->data))
//             curr = curr->next;

//         node->next = curr->next;
//         curr->next = node;
//     }


// void pq_push_rec(int id, int pri)
//     {
//         pq.head = insert_rec(pq.head, new_node(id, pri));
//         pq.size++;
//         if (pq.display) display_pq();
//     }

// void pq_push_iter(int id, int pri)
//     {
//         insert_iter(new_node(id, pri));
//         pq.size++;
//         if (pq.display) display_pq();
//     }


// Patient pq_pop(void)
//     {
//         Patient out = {0, 0};
//         PNode *tmp;

//         if (pq.head == NULL) return out;

//         tmp     = pq.head;
//         out     = tmp->data;
//         pq.head = tmp->next;
//         free(tmp);
//         pq.size--;
//         return out;
//     }


// int main(void)
//     {
//         int display, i, k;
//         int npatients;
//         int prios[MAX_INPUT];
//         int order_rec[MAX_INPUT], order_iter[MAX_INPUT];
//         int sizes[4] = {1000, 2000, 5000, 10000};
//         int count_rec[4]  = {0, 0, 0, 0};
//         int count_iter[4] = {0, 0, 0, 0};
//         int next_arrival;
//         int mismatch;
//         Patient out;
//         clock_t start, end;
//         double  tr, ti;

//         printf("Display queue after each operation? 0/1: ");
//         if (scanf("%d", &display) != 1) display = 0;

//         printf("Number of patients (1..%d): ", MAX_INPUT);
//         if (scanf("%d", &npatients) != 1 ||
//             npatients < 1 || npatients > MAX_INPUT) {
//             printf("Invalid number of patients.\n");
//             return 1;
//         }

//         if (display && npatients > DISPLAY_LIMIT) {
//             printf("Display disabled: too many patients.\n");
//             display = 0;
//         }


//         for (i = 0; i < npatients; i++) {
//             int pri;
//             do {
//                 printf("Priority of patient %d "
//                        "(%d=critical, %d=urgent, %d=non-urgent): ",
//                        i + 1, PRI_CRITICAL, PRI_URGENT, PRI_NONURGENT);
//                 if (scanf("%d", &pri) != 1) {
//                     int c;
//                     while ((c = getchar()) != '\n' && c != EOF);
//                     pri = 0;
//                 }
//             } while (pri < PRI_CRITICAL || pri > PRI_NONURGENT);
//             prios[i] = pri;
//         }


//         printf("\n=== Recursive insertion ===\n");
//         pq_init(display);
//         next_arrival = 1;                     
//         for (i = 0; i < npatients; i++)
//             pq_push_rec(next_arrival++, prios[i]);

//         printf("\nTreatment order (recursive):\n");
//         for (i = 0; i < npatients; i++) {
//             out = pq_pop();
//             order_rec[i] = out.id;
//             count_rec[out.pri]++;
//             printf("Treat patient %d (priority %d)\n", out.id, out.pri);
//             if (display) display_pq();
//         }


//         printf("\n=== Iterative insertion ===\n");
//         pq_init(display);
//         next_arrival = 1;
//         for (i = 0; i < npatients; i++)
//             pq_push_iter(next_arrival++, prios[i]);

//         printf("\nTreatment order (iterative):\n");
//         for (i = 0; i < npatients; i++) {
//             out = pq_pop();
//             order_iter[i] = out.id;
//             count_iter[out.pri]++;
//             printf("Treat patient %d (priority %d)\n", out.id, out.pri);
//             if (display) display_pq();
//         }


//         mismatch = 0;
//         for (i = 0; i < npatients; i++)
//             if (order_rec[i] != order_iter[i]) { mismatch = 1; break; }
//         printf("\nRecursive == Iterative: %s\n", mismatch ? "NO" : "YES");


//         printf("\nSummary (treated by priority):\n");
//         printf("  Priority %d (critical)   : %d\n",
//                PRI_CRITICAL,  count_rec[PRI_CRITICAL]);
//         printf("  Priority %d (urgent)     : %d\n",
//                PRI_URGENT,    count_rec[PRI_URGENT]);
//         printf("  Priority %d (non-urgent) : %d\n",
//                PRI_NONURGENT, count_rec[PRI_NONURGENT]);
//         printf("  Total                    : %d\n", npatients);

//         printf("\nPerformance (nanoseconds, all priority %d to force FIFO ties)\n",
//                PRI_URGENT);
//         printf("Note: clock() resolution ~1 us on POSIX; results are multiples of ~1000 ns.\n");
//         wall_start = time(NULL);

//         for (k = 0; k < 4; k++) {
//             int rep = sizes[k];

//             bench_start = clock();
//             pq_init(0);
//             start = clock();
//             for (i = 0; i < rep; i++) {
//                 pq_push_rec(i, PRI_URGENT);
//                 if (i % 256 == 0) check_time();
//             }
//             while (pq.size > 0) pq_pop();
//             end = clock();
//             tr = (double)(end - start) * 1e9 / CLOCKS_PER_SEC;

//             bench_start = clock();
//             pq_init(0);
//             start = clock();
//             for (i = 0; i < rep; i++) {
//                 pq_push_iter(i, PRI_URGENT);
//                 if (i % 256 == 0) check_time();
//             }
//             while (pq.size > 0) pq_pop();
//             end = clock();
//             ti = (double)(end - start) * 1e9 / CLOCKS_PER_SEC;

//             check_time();
//             printf("n=%6d  rec=%.0f ns  iter=%.0f ns\n", rep, tr, ti);
//         }

//         pq_clear();
//         return 0;
//     }

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_INPUT      10000
#define PRI_CRITICAL       1
#define PRI_URGENT         2
#define PRI_NONURGENT      3
#define DISPLAY_LIMIT     50
#define TIME_LIMIT     600.0

/* Declaration des types */
typedef struct { int id, pri; } Patient;

typedef struct PNode {
    Patient data;
    struct PNode *next;
} PNode;

typedef struct {
    PNode *front;
    PNode *rear;
} Queue;

Queue queues[3];      /* queues[0]=critical, [1]=urgent, [2]=non-urgent */
int pq_size;
int pq_display;
clock_t bench_start;
time_t wall_start;

PNode *new_node(int id, int pri)
    {
        PNode *n = malloc(sizeof(PNode));
        if (n == NULL) {
            printf("Error allocating memory for new node\n");
            exit(1);  /*sanity check */
        }
        n->data.id = id;
        n->data.pri = pri;
        n->next = NULL;
        return n;
    }

void check_time(void)
    {
        if ((double)(clock() - bench_start) / CLOCKS_PER_SEC > TIME_LIMIT ||
            difftime(time(NULL), wall_start) > TIME_LIMIT) {
            printf("Execution time exceeded 10 minutes. Terminating process.\n");
            exit(1);
        }
    }

void pq_clear(void)
    {
        int p;
        PNode *tmp;

        for (p = 0; p < 3; p++) {
            while (queues[p].front != NULL) {
                tmp = queues[p].front;
                queues[p].front = tmp->next;
                free(tmp);
            }
            queues[p].rear = NULL;
        }
        pq_size = 0;
    }

void pq_init(int display)
    {
        pq_clear();
        pq_display = display;
    }

int pq_peek(Patient *out)
    {
        int p;
        for (p = 0; p < 3; p++) {
            if (queues[p].front != NULL) {
                *out = queues[p].front->data;
                return 1;
            }
        }
        return 0;
    }

void display_pq(void)
    {
        int p;
        PNode *curr;
        printf("Queue: ");
        for (p = 0; p < 3; p++)
            for (curr = queues[p].front; curr != NULL; curr = curr->next)
                printf("[id=%d p=%d] ", curr->data.id, curr->data.pri);
        printf("\n");
    }

/* Recursive append: walks from front to end, returns the new rear */
PNode *append_rec(PNode *curr, PNode *n)
    {
        if (curr->next == NULL) {
            curr->next = n;
            return n;
        }
        return append_rec(curr->next, n);
    }

void pq_push_rec(int id, int pri)
    {
        Queue *q = &queues[pri - 1];
        PNode *n = new_node(id, pri);

        if (q->front == NULL) {
            q->front = q->rear = n;
        } else {
            q->rear = append_rec(q->front, n);
        }
        pq_size++;
        if (pq_display) display_pq();
    }

void pq_push_iter(int id, int pri)
    {
        Queue *q = &queues[pri - 1];
        PNode *n = new_node(id, pri);

        if (q->front == NULL) {
            q->front = q->rear = n;
        } else {
            q->rear->next = n;
            q->rear = n;
        }
        pq_size++;
        if (pq_display) display_pq();
    }

Patient pq_pop(void)
    {
        Patient out = {0, 0};
        int p;
        PNode *tmp;

        for (p = 0; p < 3; p++) {
            if (queues[p].front != NULL) {
                tmp = queues[p].front;
                out = tmp->data;
                queues[p].front = tmp->next;
                if (queues[p].front == NULL)
                    queues[p].rear = NULL;
                free(tmp);
                pq_size--;
                return out;
            }
        }
        return out;
    }

int main(void)
    {
        int display, i, k;
        int npatients;
        int prios[MAX_INPUT];
        int order_rec[MAX_INPUT], order_iter[MAX_INPUT];
        int sizes[4] = {1000, 2000, 5000, 10000};
        int count_rec[4] = {0, 0, 0, 0};
        int count_iter[4] = {0, 0, 0, 0};
        int next_arrival;
        int mismatch;
        Patient out;
        clock_t start, end;
        double tr, ti;

        bench_start = clock();
        wall_start = time(NULL);

        printf("Display queue after each operation? 0/1: ");
        if (scanf("%d", &display) != 1) display = 0;

        printf("Number of patients (1..%d): ", MAX_INPUT);
        if (scanf("%d", &npatients) != 1 ||
            npatients < 1 || npatients > MAX_INPUT) {
            printf("Invalid number of patients.\n");
            return 1;
        }

        if (display && npatients > DISPLAY_LIMIT) {
            printf("Display disabled: too many patients.\n");
            display = 0;
        }

        for (i = 0; i < npatients; i++) {
            int pri;
            do {
                printf("Priority of patient %d "
                       "(%d=critical, %d=urgent, %d=non-urgent): ",
                       i + 1, PRI_CRITICAL, PRI_URGENT, PRI_NONURGENT);
                if (scanf("%d", &pri) != 1) {
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);
                    pri = 0;
                }
            } while (pri < PRI_CRITICAL || pri > PRI_NONURGENT);
            prios[i] = pri;
        }

        printf("\n=== Recursive insertion ===\n");
        pq_init(display);
        next_arrival = 1;
        for (i = 0; i < npatients; i++)
            pq_push_rec(next_arrival++, prios[i]);

        printf("\nTreatment order (recursive):\n");
        for (i = 0; i < npatients; i++) {
            out = pq_pop();
            order_rec[i] = out.id;
            count_rec[out.pri]++;
            printf("Treat patient %d (priority %d)\n", out.id, out.pri);
            if (display) display_pq();
        }

        printf("\n=== Iterative insertion ===\n");
        pq_init(display);
        next_arrival = 1;
        for (i = 0; i < npatients; i++)
            pq_push_iter(next_arrival++, prios[i]);

        printf("\nTreatment order (iterative):\n");
        for (i = 0; i < npatients; i++) {
            out = pq_pop();
            order_iter[i] = out.id;
            count_iter[out.pri]++;
            printf("Treat patient %d (priority %d)\n", out.id, out.pri);
            if (display) display_pq();
        }

        mismatch = 0;
        for (i = 0; i < npatients; i++)
            if (order_rec[i] != order_iter[i]) { mismatch = 1; break; }
        printf("\nRecursive == Iterative: %s\n", mismatch ? "NO" : "YES");

        printf("\nSummary (treated by priority):\n");
        printf("  Priority %d (critical)   : %d\n",
               PRI_CRITICAL, count_rec[PRI_CRITICAL]);
        printf("  Priority %d (urgent)     : %d\n",
               PRI_URGENT, count_rec[PRI_URGENT]);
        printf("  Priority %d (non-urgent) : %d\n",
               PRI_NONURGENT, count_rec[PRI_NONURGENT]);
        printf("  Total                    : %d\n", npatients);

        printf("\nPerformance (nanoseconds, all priority %d to force FIFO ties)\n",
               PRI_URGENT);
        printf("Recursive walks the queue from front (O(n)); iterative uses rear (O(1)).\n");
        wall_start = time(NULL);

        for (k = 0; k < 4; k++) {
            int rep = sizes[k];

            bench_start = clock();
            pq_init(0);
            start = clock();
            for (i = 0; i < rep; i++) {
                pq_push_rec(i, PRI_URGENT);
                if (i % 256 == 0) check_time();
            }
            while (pq_size > 0) pq_pop();
            end = clock();
            tr = (double)(end - start) * 1e9 / CLOCKS_PER_SEC;

            bench_start = clock();
            pq_init(0);
            start = clock();
            for (i = 0; i < rep; i++) {
                pq_push_iter(i, PRI_URGENT);
                if (i % 256 == 0) check_time();
            }
            while (pq_size > 0) pq_pop();
            end = clock();
            ti = (double)(end - start) * 1e9 / CLOCKS_PER_SEC;

            check_time();
            printf("n=%6d  rec=%.0f ns  iter=%.0f ns\n", rep, tr, ti);
        }

        pq_clear();
        return 0;
    }