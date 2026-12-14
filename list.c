#include "DS.h"

/* Жагсаалтын төгсгөлд нэмэх */
void l_push_back(List *p, Student x)
{
    Elm *q = malloc(sizeof(Elm));

    if (q == NULL)
        return;

    q->x = x;
    q->next = NULL;

    if (p->head == NULL) {
        p->head = q;
        p->tail = q;
    } else {
        p->tail->next = q;
        p->tail = q;
    }

    p->len++;
}

/* Жагсаалтын эхэнд нэмэх */
void l_push_front(List *p, Student x)
{
    Elm *q = malloc(sizeof(Elm));

    if (q == NULL)
        return;

    q->x = x;
    q->next = p->head;

    p->head = q;

    if (p->tail == NULL)
        p->tail = q;

    p->len++;
}

/* pos байрлалд нэмэх */
void l_insert(List *p, Student x, int pos)
{
    if (pos <= 0) {
        l_push_front(p, x);
        return;
    }

    if (pos >= p->len) {
        l_push_back(p, x);
        return;
    }

    Elm *q = malloc(sizeof(Elm));

    if (q == NULL)
        return;

    Elm *cur = p->head;

    for (int i = 0; i < pos - 1; i++)
        cur = cur->next;

    q->x = x;
    q->next = cur->next;
    cur->next = q;

    p->len++;
}

/* Эхний элементийг устгах */
void l_pop_front(List *p)
{
    if (p->head == NULL)
        return;

    Elm *q = p->head;

    p->head = q->next;

    free(q);

    p->len--;

    if (p->head == NULL)
        p->tail = NULL;
}

/* Сүүлийн элементийг устгах */
void l_pop_back(List *p)
{
    if (p->head == NULL)
        return;

    if (p->head == p->tail) {
        l_pop_front(p);
        return;
    }

    Elm *cur = p->head;

    while (cur->next != p->tail)
        cur = cur->next;

    free(p->tail);

    p->tail = cur;
    cur->next = NULL;

    p->len--;
}

/* pos байрлалын элементийг устгах */
void l_erase(List *p, int pos)
{
    if (pos < 0 || pos >= p->len)
        return;

    if (pos == 0) {
        l_pop_front(p);
        return;
    }

    Elm *cur = p->head;

    for (int i = 0; i < pos - 1; i++)
        cur = cur->next;

    Elm *q = cur->next;

    cur->next = q->next;

    if (q == p->tail)
        p->tail = cur;

    free(q);

    p->len--;
}

/* Жагсаалтыг хэвлэх */
void l_print(List *p)
{
    Elm *cur = p->head;

    while (cur != NULL) {
        printf("%s %s %s\n",
               cur->x.ovog,
               cur->x.ner,
               cur->x.id);

        cur = cur->next;
    }
}

/* ID-аар хайх */
Elm *l_search(List *p, const char id[])
{
    Elm *cur = p->head;

    while (cur != NULL) {
        if (strcmp(cur->x.id, id) == 0)
            return cur;

        cur = cur->next;
    }

    return NULL;
}