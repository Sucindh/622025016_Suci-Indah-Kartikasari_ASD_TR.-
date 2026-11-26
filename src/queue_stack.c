#include "queue_stack.h"

void queue_init(GroomingQueue *q) {
    q->front = NULL;
    q->rear = NULL;
    q->size = 0;
}

int queue_is_empty(const GroomingQueue *q) {
    return (q->front == NULL) ? 1 : 0;
}

/* Enqueue berbasis prioritas layanan (prioritas 2 masuk di depan prioritas 1, FIFO antar sesama prioritas) */
int queue_enqueue(GroomingQueue *q, const PetRecord *rec) {
    QueueNode *node = (QueueNode *)malloc(sizeof(QueueNode));
    if (!node) {
        printf("[!] Gagal mengalokasikan node antrean grooming.\n");
        return 0;
    }
    node->data = *rec;
    node->next = NULL;

    if (queue_is_empty(q)) {
        q->front = node;
        q->rear = node;
    } else if (rec->priority > q->front->data.priority) {
        node->next = q->front;
        q->front = node;
    } else {
        QueueNode *curr = q->front;
        while (curr->next != NULL && curr->next->data.priority >= rec->priority) {
            curr = curr->next;
        }
        node->next = curr->next;
        curr->next = node;
        if (node->next == NULL) {
            q->rear = node;
        }
    }

    q->size++;
    return 1;
}

int queue_dequeue(GroomingQueue *q, PetRecord *out_rec) {
    if (queue_is_empty(q)) {
        return 0;
    }
    QueueNode *temp = q->front;
    if (out_rec) {
        *out_rec = temp->data;
    }
    q->front = q->front->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    free(temp);
    q->size--;
    return 1;
}

/* Menghapus kemunculan terakhir pet_id dari antrean (untuk operasi Undo ENQUEUE) */
int queue_remove_last_by_id(GroomingQueue *q, int pet_id) {
    if (queue_is_empty(q)) {
        return 0;
    }

    QueueNode *curr = q->front;
    QueueNode *prev = NULL;
    QueueNode *target = NULL;
    QueueNode *target_prev = NULL;

    while (curr != NULL) {
        if (curr->data.id == pet_id) {
            target = curr;
            target_prev = prev;
        }
        prev = curr;
        curr = curr->next;
    }

    if (target == NULL) {
        return 0;
    }

    if (target_prev == NULL) {
        q->front = target->next;
    } else {
        target_prev->next = target->next;
    }

    if (target == q->rear) {
        q->rear = target_prev;
    }

    free(target);
    q->size--;
    return 1;
}

void queue_display(const GroomingQueue *q) {
    printf("\n--- ANTREAN GROOMING AKTIF (%d hewan) ---\n", q->size);
    if (queue_is_empty(q)) {
        printf("Antrean grooming sedang kosong.\n");
        return;
    }
    QueueNode *curr = q->front;
    int pos = 1;
    while (curr != NULL) {
        printf("No.%d -> ", pos++);
        print_pet_row(&curr->data);
        curr = curr->next;
    }
}

void queue_free(GroomingQueue *q) {
    PetRecord dummy;
    while (!queue_is_empty(q)) {
        queue_dequeue(q, &dummy);
    }
}

void stack_init(ActionStack *s) {
    s->top = NULL;
    s->size = 0;
}

int stack_is_empty(const ActionStack *s) {
    return (s->top == NULL) ? 1 : 0;
}

int stack_push(ActionStack *s, const HistoryEvent *ev) {
    StackNode *node = (StackNode *)malloc(sizeof(StackNode));
    if (!node) {
        printf("[!] Gagal mengalokasikan node stack riwayat.\n");
        return 0;
    }
    node->event = *ev;
    node->next = s->top;
    s->top = node;
    s->size++;
    return 1;
}

int stack_pop(ActionStack *s, HistoryEvent *out_ev) {
    if (stack_is_empty(s)) {
        return 0;
    }
    StackNode *temp = s->top;
    if (out_ev) {
        *out_ev = temp->event;
    }
    s->top = s->top->next;
    free(temp);
    s->size--;
    return 1;
}

void stack_display(const ActionStack *s) {
    printf("\n--- STACK RIWAYAT AKTIVITAS TERAKHIR (%d aksi) ---\n", s->size);
    if (stack_is_empty(s)) {
        printf("Belum ada riwayat aktivitas.\n");
        return;
    }
    StackNode *curr = s->top;
    int idx = 1;
    while (curr != NULL) {
        printf("%d. [%s] ID:%d - %s (%s)\n",
               idx++, curr->event.action_type, curr->event.snapshot.id,
               curr->event.snapshot.name, curr->event.snapshot.service);
        curr = curr->next;
    }
}

void stack_free(ActionStack *s) {
    HistoryEvent dummy;
    while (!stack_is_empty(s)) {
        stack_pop(s, &dummy);
    }
}
