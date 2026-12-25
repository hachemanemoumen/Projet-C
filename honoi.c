#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAXN            32
#define TIME_LIMIT      600.0   /* 10 minutes */
#define REPEAT          1000    /* benchmark iterations per n */

/* Declaration des types */
typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct { Node *top; } Stack;

typedef struct { int n, from, to, aux, stage; } Frame;

typedef struct FNode {
    Frame data;
    struct FNode *next;
} FNode;

typedef struct { FNode *top; } FStack;

typedef struct {
    Stack rods[3];
    FStack fstack;
    int numDisks;
    int showDisplay;
    int showMoves;
    long long totalMoves;
    long long checkCounter;
} Hanoi;

Hanoi hanoi;
clock_t bench_start;
time_t wall_start;

/* stack of integers, une pile par rod */
void init_stack(Stack *s)
    {
        s->top = NULL;
    }

int is_empty(Stack *s)
    {
        return s->top == NULL;
    }

void push(Stack *s, int val)
    {
        Node *n = malloc(sizeof(Node));

        if (n == NULL) {
            printf("Error allocating memory for new node\n");
            exit(1);  /*sanity check */
        }
        n->data = val;
        n->next = s->top;
        s->top = n;
    }

int pop(Stack *s)
    {
        Node *tmp;
        int val;

        if (is_empty(s)) {
            printf("Error, the stack is empty you can not POP\n");
            return -1;
        }
        tmp = s->top;
        val = tmp->data;
        s->top = tmp->next;
        free(tmp);
        return val;
    }

int peek(Stack *s)
    {
        if (is_empty(s)) return -1;
        return s->top->data;
    }

void clear_stack(Stack *s)
    {
        while (!is_empty(s))
            pop(s);
    }

int stack_size(Stack *s)
    {
        int count = 0;
        Node *curr = s->top;
        while (curr != NULL) {
            count++;
            curr = curr->next;
        }
        return count;
    }

int stack_at(Stack *s, int level)
    {
        int steps = stack_size(s) - 1 - level;
        Node *curr = s->top;
        int i;
        for (i = 0; i < steps; i++)
            curr = curr->next;
        return curr->data;
    }

/* stack of frames, used by the iterative version */
int is_fstack_empty(FStack *s)
    {
        return s->top == NULL;
    }

void push_frame(FStack *s, Frame f)
    {
        FNode *n = malloc(sizeof(FNode));

        if (n == NULL) {
            printf("Error allocating memory for new frame\n"); /* sanity check */   
            exit(1);
        }
        n->data = f;
        n->next = s->top;
        s->top = n;
    }

Frame pop_frame(FStack *s)
    {
        Frame empty = {0, 0, 0, 0, 0};
        FNode *tmp;
        Frame f;

        if (is_fstack_empty(s)) {
            printf("Error, the frame stack is empty you can not POP\n");
            return empty;
        }
        tmp = s->top;
        f = tmp->data;
        s->top = tmp->next;
        free(tmp);
        return f;
    }

Frame *peek_frame(FStack *s)
    {
        if (is_fstack_empty(s)) return NULL;
        return &s->top->data;
    }

void clear_fstack(FStack *s)
    {
        while (!is_fstack_empty(s))
            pop_frame(s);
    }

/* stop if total execution exceeds 10 minutes */
void check_time(void)
    {
        if ((double)(clock() - bench_start) / CLOCKS_PER_SEC > TIME_LIMIT ||
            difftime(time(NULL), wall_start) > TIME_LIMIT) {
            printf("Execution time exceeded 10 minutes. Terminating process.\n");
            exit(1);
        }
    }

void init_hanoi(int n, int display, int printMoves)
    {
        int r, i;

        hanoi.numDisks = n;
        hanoi.showDisplay = display;
        hanoi.showMoves = printMoves;
        hanoi.totalMoves = 0;

        clear_fstack(&hanoi.fstack);
        for (r = 0; r < 3; r++)
            clear_stack(&hanoi.rods[r]);
        for (i = n; i >= 1; i--)
            push(&hanoi.rods[0], i);
    }

void display_rods(void)
    {
        int width = 2 * hanoi.numDisks + 1;
        int level, r, i;

        for (level = hanoi.numDisks - 1; level >= 0; level--) {
            for (r = 0; r < 3; r++) {
                if (level < stack_size(&hanoi.rods[r])) {
                    int d = stack_at(&hanoi.rods[r], level);
                    int w = 2 * d - 1;
                    int left = (width - w) / 2;
                    int right = width - left - w;

                    for (i = 0; i < left; i++)  printf(" ");
                    for (i = 0; i < w; i++)     printf("=");
                    for (i = 0; i < right; i++) printf(" ");
                } else {
                    for (i = 0; i < width; i++) printf(" ");
                }
                printf(" ");
            }
            printf("\n");
        }
        printf("%*s %*s %*s\n", width / 2 + 1, "A", width, "B", width, "C");
        printf("\n");
    }

int legal_move(Stack *src, Stack *dst)
    {
        if (is_empty(src)) return 0;
        if (is_empty(dst)) return 1;
        return peek(src) < peek(dst);
    }

void move_disk(int from, int to)
    {
        int disk;

        if (!legal_move(&hanoi.rods[from], &hanoi.rods[to])) {
            printf("Illegal move\n");
            return;
        }
        disk = pop(&hanoi.rods[from]);
        push(&hanoi.rods[to], disk);
        hanoi.totalMoves++;

        hanoi.checkCounter++;
        if (hanoi.checkCounter % 1024 == 0) check_time();

        if (hanoi.showMoves)
            printf("Move disk %d from %c -> %c\n", disk, 'A' + from, 'A' + to);
        if (hanoi.showDisplay)
            display_rods();
    }

void hanoi_rec(int n, int from, int to, int aux)
    {
        if (n == 0) return;
        hanoi_rec(n - 1, from, aux, to);
        move_disk(from, to);
        hanoi_rec(n - 1, aux, to, from);
    }

void hanoi_iter(int n, int from, int to, int aux)
    {
        Frame start = {n, from, to, aux, 0};

        clear_fstack(&hanoi.fstack);
        push_frame(&hanoi.fstack, start);

        while (!is_fstack_empty(&hanoi.fstack)) {
            Frame *f = peek_frame(&hanoi.fstack);

            if (f->n == 0) {
                pop_frame(&hanoi.fstack);
            } else if (f->stage == 0) {
                Frame sub = {f->n - 1, f->from, f->aux, f->to, 0};
                f->stage = 1;
                push_frame(&hanoi.fstack, sub);
            } else if (f->stage == 1) {
                Frame sub = {f->n - 1, f->aux, f->to, f->from, 0};
                move_disk(f->from, f->to);
                f->stage = 2;
                push_frame(&hanoi.fstack, sub);
            } else {
                pop_frame(&hanoi.fstack);
            }
        }
    }

int main(void)
    {
        int n, display, k, i;
        int sizes[9] = {3, 4, 5, 6, 7, 8, 9, 10, 11};
        clock_t start, end;
        double tr, ti;

        bench_start = clock();
        wall_start = time(NULL);

        printf("Number of disks: ");
        if (scanf("%d", &n) != 1 || n < 1 || n >= MAXN) {
            printf("Invalid n.\n");
            return 1;
        }
        printf("Display after each move? 0/1: ");
        if (scanf("%d", &display) != 1) display = 0;

        init_hanoi(n, display, 1);
        if (display) display_rods();
        hanoi_rec(n, 0, 2, 1);
        printf("Recursive moves: %lld\n", hanoi.totalMoves);
        display_rods();

        init_hanoi(n, display, 1);
        if (display) display_rods();
        hanoi_iter(n, 0, 2, 1);
        printf("Iterative moves: %lld\n", hanoi.totalMoves);
        display_rods();

        printf("\nPerformance n=3..11 (average per run, nanoseconds, %d repeats)\n",
               REPEAT);

        for (k = 0; k < 9; k++) {
            int sz = sizes[k];

            bench_start = clock();
            start = clock();
            for (i = 0; i < REPEAT; i++) {
                init_hanoi(sz, 0, 0);
                hanoi_rec(sz, 0, 2, 1);
                if (i % 64 == 0) check_time();
            }
            end = clock();
            tr = (double)(end - start) * 1e9 / CLOCKS_PER_SEC / REPEAT;

            bench_start = clock();
            start = clock();
            for (i = 0; i < REPEAT; i++) {
                init_hanoi(sz, 0, 0);
                hanoi_iter(sz, 0, 2, 1);
                if (i % 64 == 0) check_time();
            }
            end = clock();
            ti = (double)(end - start) * 1e9 / CLOCKS_PER_SEC / REPEAT;

            printf("n=%2d  rec=%.0f ns  iter=%.0f ns\n", sz, tr, ti);
        }

        clear_fstack(&hanoi.fstack);
        clear_stack(&hanoi.rods[0]);
        clear_stack(&hanoi.rods[1]);
        clear_stack(&hanoi.rods[2]);

        return 0;
    }