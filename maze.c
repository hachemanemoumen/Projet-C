#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAXR 50
#define MAXC 50
#define TIME_LIMIT 600.0   /* 10 minutes */
#define REPEAT 20000       /* benchmark iterations per size */

/* Declaration des types */
typedef struct { int r, c, dir; } MFrame;

typedef struct MNode {
    MFrame data;
    struct MNode *next;
} MNode;

typedef struct { MNode *top; } MStack;

typedef struct {
    char grid[MAXR][MAXC];
    int  visited[MAXR][MAXC];
    int  path[MAXR][MAXC];
    int  rows, cols;
    int  sr, sc, er, ec;
    int  display;
    long long steps;
    MStack mstack;
} Maze;

Maze maze;
clock_t bench_start;
time_t wall_start;

/* simple stack for the iterative solver */
int ms_empty(MStack *s)
    {
        return s->top == NULL;
    }

void ms_push(MStack *s, MFrame f)
    {
        MNode *n = malloc(sizeof(MNode));

        if (n == NULL) {
            printf("Error allocating memory for new node\n");
            exit(1);  /*sanity check */
        }
        n->data = f;
        n->next = s->top;
        s->top = n;
    }

MFrame ms_pop(MStack *s)
    {
        MFrame empty = {0, 0, 0};
        MNode *tmp;
        MFrame f;

        if (ms_empty(s)) {
            printf("Error, the stack is empty you can not POP\n");
            return empty;
        }
        tmp = s->top;
        f = tmp->data;
        s->top = tmp->next;
        free(tmp);
        return f;
    }

MFrame *ms_top(MStack *s)
    {
        if (ms_empty(s)) return NULL;
        return &s->top->data;
    }

void ms_clear(MStack *s)
    {
        while (!ms_empty(s))
            ms_pop(s);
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

void clear_state(void)
    {
        int r, c;

        for (r = 0; r < maze.rows; r++)
            for (c = 0; c < maze.cols; c++) {
                maze.visited[r][c] = 0;
                maze.path[r][c] = 0;
            }
        maze.steps = 0;
        ms_clear(&maze.mstack);
    }

void display_maze(void)
    {
        int r, c;

        for (r = 0; r < maze.rows; r++) {
            for (c = 0; c < maze.cols; c++) {
                if (maze.path[r][c] &&
                    maze.grid[r][c] != 'S' &&
                    maze.grid[r][c] != 'E')
                    printf("* ");
                else
                    printf("%c ", maze.grid[r][c]);
            }
            printf("\n");
        }
        printf("\n");
    }

int maze_free(int r, int c)
    {
        return r >= 0 && r < maze.rows && c >= 0 && c < maze.cols &&
               maze.grid[r][c] != '1' && !maze.visited[r][c];
    }

/* recursive backtracking */
int solve_rec(int r, int c)
    {
        int dr[4] = {-1, 1, 0, 0};
        int dc[4] = {0, 0, -1, 1};
        int i;

        if (!maze_free(r, c)) return 0;

        maze.visited[r][c] = 1;
        maze.path[r][c] = 1;
        maze.steps++;
        if (maze.display) display_maze();

        if (r == maze.er && c == maze.ec) return 1;

        for (i = 0; i < 4; i++)
            if (solve_rec(r + dr[i], c + dc[i])) return 1;

        maze.path[r][c] = 0;
        if (maze.display) display_maze();
        return 0;
    }

/* iterative with explicit linked-list stack */
int solve_iter(void)
    {
        int dr[4] = {-1, 1, 0, 0};
        int dc[4] = {0, 0, -1, 1};

        if (!maze_free(maze.sr, maze.sc)) return 0;

        maze.visited[maze.sr][maze.sc] = 1;
        maze.path[maze.sr][maze.sc] = 1;
        maze.steps++;
        if (maze.display) display_maze();

        ms_clear(&maze.mstack);
        MFrame init = {maze.sr, maze.sc, 0};
        ms_push(&maze.mstack, init);

        while (!ms_empty(&maze.mstack)) {
            MFrame *f = ms_top(&maze.mstack);

            if (f->r == maze.er && f->c == maze.ec) return 1;

            if (f->dir < 4) {
                int dir = f->dir++;
                int nr = f->r + dr[dir];
                int nc = f->c + dc[dir];

                if (maze_free(nr, nc)) {
                    maze.visited[nr][nc] = 1;
                    maze.path[nr][nc] = 1;
                    maze.steps++;
                    if (maze.display) display_maze();
                    MFrame nf = {nr, nc, 0};
                    ms_push(&maze.mstack, nf);
                }
            } else {
                maze.path[f->r][f->c] = 0;
                if (maze.display) display_maze();
                ms_pop(&maze.mstack);
            }
        }
        return 0;
    }

/* maze for the benchmark: k x k, always the same */
void generate_maze(int k)
    {
        unsigned seed = 12345 + k;
        int r, c;

        maze.rows = k;
        maze.cols = k;
        for (r = 0; r < k; r++)
            for (c = 0; c < k; c++) {
                seed = seed * 1103515245u + 12345u;
                maze.grid[r][c] = ((seed >> 16) % 100 < 25) ? '1' : '0';
            }
        maze.grid[0][0] = 'S';
        maze.grid[k-1][k-1] = 'E';
        maze.sr = 0;
        maze.sc = 0;
        maze.er = k - 1;
        maze.ec = k - 1;
    }

int main(void)
    {
        int display, r, c, k, i;
        int sizes[9] = {3, 4, 5, 6, 7, 8, 9, 10, 11};
        char ch;
        int has_s, has_e;
        int found_r, found_i;
        clock_t start, end;
        double tr, ti;

        bench_start = clock();
        wall_start = time(NULL);

        printf("Display maze during solving? 0/1: ");
        if (scanf("%d", &display) != 1) display = 0;

        printf("Number of rows (1..%d): ", MAXR);
        if (scanf("%d", &maze.rows) != 1 ||
            maze.rows < 1 || maze.rows > MAXR) {
            printf("Invalid rows.\n");
            return 1;
        }

        printf("Number of columns (1..%d): ", MAXC);
        if (scanf("%d", &maze.cols) != 1 ||
            maze.cols < 1 || maze.cols > MAXC) {
            printf("Invalid columns.\n");
            return 1;
        }

        printf("Enter maze (%d rows x %d cols).\n", maze.rows, maze.cols);
        printf("Use S=start, E=exit, 0=free cell, 1=wall.\n\n");

        has_s = 0;
        has_e = 0;

        for (r = 0; r < maze.rows; r++) {
            for (c = 0; c < maze.cols; c++) {
                if (scanf(" %c", &ch) != 1) {
                    printf("Input error.\n");
                    return 1;
                }
                maze.grid[r][c] = ch;
                if (ch == 'S') { maze.sr = r; maze.sc = c; has_s = 1; }
                else if (ch == 'E') { maze.er = r; maze.ec = c; has_e = 1; }
            }
        }

        if (!has_s || !has_e) {
            printf("no escape\n");
            return 0;
        }

        maze.display = display;

        clear_state();
        printf("\nRecursive:\n");
        if (solve_rec(maze.sr, maze.sc)) {
            printf("path found (%lld steps)\n", maze.steps);
            if (!display) display_maze();
        } else {
            printf("no escape\n");
        }

        clear_state();
        printf("\nIterative:\n");
        if (solve_iter()) {
            printf("path found (%lld steps)\n", maze.steps);
            if (!display) display_maze();
        } else {
            printf("no escape\n");
        }

        maze.display = 0;
        printf("\nPerformance k=3..11 (average per run, nanoseconds, %d repeats)\n",
               REPEAT);

        for (k = 0; k < 9; k++) {
            int sz = sizes[k];
            generate_maze(sz);

            bench_start = clock();
            start = clock();
            for (i = 0; i < REPEAT; i++) {
                clear_state();
                found_r = solve_rec(maze.sr, maze.sc);
                if (i % 256 == 0) check_time();
            }
            end = clock();
            tr = (double)(end - start) * 1e9 / CLOCKS_PER_SEC / REPEAT;

            bench_start = clock();
            start = clock();
            for (i = 0; i < REPEAT; i++) {
                clear_state();
                found_i = solve_iter();
                if (i % 256 == 0) check_time();
            }
            end = clock();
            ti = (double)(end - start) * 1e9 / CLOCKS_PER_SEC / REPEAT;

            printf("k=%2d  path=%s  rec=%.0f ns  iter=%.0f ns%s\n", sz,
                   found_r ? "yes" : "no ", tr, ti,
                   found_r == found_i ? "" : "  (MISMATCH)");
        }

        ms_clear(&maze.mstack);
        return 0;
    }
