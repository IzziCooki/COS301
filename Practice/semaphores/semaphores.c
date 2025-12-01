typedef struct {
    int value;
    struct process_queue q;
} Semaphore;

void P(Semaphore* s) {
    s->value = s->value - 1;
    if (s->value < 0) {
        push(&s->q, p);
        block();
    }
}

void V(Semaphore* s) {
    s->value = s->value + 1;
    if (s->value <= 0) {
        Process p = pop(&s->q);
        wakeup(p);
    }
}
