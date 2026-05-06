#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>

#define CAPACITY 50

// ESTRUTURA 
typedef struct {
    float x, y;
} Point;

typedef struct Quad {
    float x_min, x_max, y_min, y_max;

    Point *points;
    int count;

    struct Quad *nw, *ne, *sw, *se;
} Quad;

//  CRIAR NÓS 
Quad* create_quad(float xmin, float xmax, float ymin, float ymax) {
    Quad* q = malloc(sizeof(Quad));
    q->x_min = xmin;
    q->x_max = xmax;
    q->y_min = ymin;
    q->y_max = ymax;

    q->points = malloc(CAPACITY * sizeof(Point));
    q->count = 0;

    q->nw = q->ne = q->sw = q->se = NULL;
    return q;
}

// DIVIDIR 
void subdivide(Quad* q) {
    float midx = (q->x_min + q->x_max) / 2;
    float midy = (q->y_min + q->y_max) / 2;

    q->nw = create_quad(q->x_min, midx, midy, q->y_max);
    q->ne = create_quad(midx, q->x_max, midy, q->y_max);
    q->sw = create_quad(q->x_min, midx, q->y_min, midy);
    q->se = create_quad(midx, q->x_max, q->y_min, midy);
}

// INSERÇÃO 
void insert(Quad* q, Point p) {

    if (q->count < CAPACITY && q->nw == NULL) {
        q->points[q->count++] = p;
        return;
    }

    if (q->nw == NULL)
        subdivide(q);

    float midx = (q->x_min + q->x_max) / 2;
    float midy = (q->y_min + q->y_max) / 2;

    if (p.x < midx && p.y >= midy)
        insert(q->nw, p);
    else if (p.x >= midx && p.y >= midy)
        insert(q->ne, p);
    else if (p.x < midx && p.y < midy)
        insert(q->sw, p);
    else
        insert(q->se, p);
}

// INTERSEÇÃO 
int intersects(Quad* q, float x, float y, float r) {
    float closestX = fmax(q->x_min, fmin(x, q->x_max));
    float closestY = fmax(q->y_min, fmin(y, q->y_max));

    float dx = x - closestX;
    float dy = y - closestY;

    return (dx*dx + dy*dy) <= r*r;
}

// BUSCA
void query(Quad* q, float x, float y, float r, int* total) {

    if (!intersects(q, x, y, r))
        return;

    for (int i = 0; i < q->count; i++) {
        float dx = q->points[i].x - x;
        float dy = q->points[i].y - y;

        if (dx*dx + dy*dy <= r*r)
            (*total)++;
    }

    if (q->nw != NULL) {
        query(q->nw, x, y, r, total);
        query(q->ne, x, y, r, total);
        query(q->sw, x, y, r, total);
        query(q->se, x, y, r, total);
    }
}

//  MAIN 
int main() {

    int N = 100000;

    Quad* root = create_quad(0, 1000, 0, 1000);

    Point* pts = malloc(N * sizeof(Point));

    // gerar pontos aleatórios
    for (int i = 0; i < N; i++) {
        pts[i].x = rand() % 1000;
        pts[i].y = rand() % 1000;
    }

    //INSERÇÃO PARALELA 
    double start = omp_get_wtime();

    #pragma omp parallel for
    for (int i = 0; i < N; i++) {
        #pragma omp critical
        insert(root, pts[i]);
    }

    double end = omp_get_wtime();
    printf("Tempo insercao: %f\n", end - start);

    //  BUSCA PARALELA 
    int total = 0;

    start = omp_get_wtime();

    #pragma omp parallel for reduction(+:total)
    for (int i = 0; i < N; i++) {
        query(root, pts[i].x, pts[i].y, 50, &total);
    }

    end = omp_get_wtime();

    printf("Tempo busca: %f\n", end - start);
    printf("Total encontrados: %d\n", total);

    return 0;
}