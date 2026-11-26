#ifndef QUEUE_STACK_H
#define QUEUE_STACK_H

#include "common.h"

typedef struct QueueNode {
    PetRecord data;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *front;
    QueueNode *rear;
    int size;
} GroomingQueue;

typedef struct {
    char action_type[24]; /* "ADD", "ENQUEUE", "DEQUEUE" */
    PetRecord snapshot;
} HistoryEvent;

typedef struct StackNode {
    HistoryEvent event;
    struct StackNode *next;
} StackNode;

typedef struct {
    StackNode *top;
    int size;
} ActionStack;

void queue_init(GroomingQueue *q);
int queue_is_empty(const GroomingQueue *q);
int queue_enqueue(GroomingQueue *q, const PetRecord *rec);
int queue_dequeue(GroomingQueue *q, PetRecord *out_rec);
int queue_remove_last_by_id(GroomingQueue *q, int pet_id);
void queue_display(const GroomingQueue *q);
void queue_free(GroomingQueue *q);

void stack_init(ActionStack *s);
int stack_is_empty(const ActionStack *s);
int stack_push(ActionStack *s, const HistoryEvent *ev);
int stack_pop(ActionStack *s, HistoryEvent *out_ev);
void stack_display(const ActionStack *s);
void stack_free(ActionStack *s);

#endif
