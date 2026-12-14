#include "DS.h"

/*
  Оюутан оруулах
*/
void ht_insert(HashTable *p_hash, const Student x)
{
    int h = ht_hash(x.id);

    Elm *p = l_search(&p_hash->h[h], x.id);

    if (p == NULL) {
        l_push_back(&p_hash->h[h], x);
        p_hash->len++;
    }
}

/*
  Hash функц
*/
int ht_hash(const char s[])
{
    unsigned long long hash = 5381;

    while (*s != '\0') {
        hash = (hash * 33 + (unsigned char)*s)
               % HASH_TABLE_SIZE;
        s++;
    }

    return (int)hash;
}

/*
  Hash хүснэгт эхлүүлэх
*/
void ht_init(HashTable *p_hash)
{
    int i;

    p_hash->h = malloc(sizeof(List) * HASH_TABLE_SIZE);

    if (p_hash->h == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }

    p_hash->len = 0;

    for (i = 0; i < HASH_TABLE_SIZE; i++) {
        p_hash->h[i].head = NULL;
        p_hash->h[i].tail = NULL;
        p_hash->h[i].len = 0;
    }
}

/*
  ID-аар хайх
*/
Student *ht_search(HashTable *p_hash, const char id[])
{
    int h = ht_hash(id);

    Elm *p = l_search(&p_hash->h[h], id);

    if (p == NULL)
        return NULL;

    return &p->x;
}

/*
  Мэдээлэл шинэчлэх
*/
void ht_update(HashTable *p_hash, const Student x)
{
    int h = ht_hash(x.id);

    Elm *p = l_search(&p_hash->h[h], x.id);

    if (p != NULL) {
        strcpy(p->x.ovog, x.ovog);
        strcpy(p->x.ner, x.ner);
    } else {
        l_push_back(&p_hash->h[h], x);
        p_hash->len++;
    }
}

/*
  ID-аар устгах
*/
void ht_del(HashTable *p_hash, const char id[])
{
    int h = ht_hash(id);

    List *list = &p_hash->h[h];

    Elm *p = list->head;
    Elm *prev = NULL;

    while (p != NULL) {
        if (strcmp(p->x.id, id) == 0) {

            if (prev == NULL)
                list->head = p->next;
            else
                prev->next = p->next;

            if (p == list->tail)
                list->tail = prev;

            free(p);

            list->len--;
            p_hash->len--;

            return;
        }

        prev = p;
        p = p->next;
    }
}

/*
  Hash хүснэгтийг чөлөөлөх
*/
void ht_release(HashTable *p_hash)
{
    int i;

    if (p_hash->h == NULL)
        return;

    for (i = 0; i < HASH_TABLE_SIZE; i++) {
        while (p_hash->h[i].head != NULL)
            l_pop_front(&p_hash->h[i]);
    }

    free(p_hash->h);

    p_hash->h = NULL;
    p_hash->len = 0;
}

/*
  Оюутны мэдээлэл хэвлэх
*/
void student_print(FILE *fout, const Student *p)
{
    if (p == NULL)
        fprintf(fout, "xooson\n");
    else
        fprintf(fout, "%s %s %s\n",
                p->ovog, p->ner, p->id);
}