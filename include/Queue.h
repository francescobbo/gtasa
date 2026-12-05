#pragma once
// Rockstar's Queue: a ring of int32 values with one writer (AddToQueue) and one reader
// (GetFirstInQueue, RemoveFirstInQueue). Names and layout from gta-reversed source/game_sa/Queue.h;
// the exe agrees: 0x406560 (add) and 0x4065d0 (remove) take the index modulo +0xc, 0x406580 reads
// m_queue[m_head] when head != tail (else -1).
struct Queue {
    int* m_queue; // +0x0 the ring
    int m_head;   // +0x4 read index
    int m_tail;   // +0x8 write index
    int m_size;   // +0xc ring length
};
typedef char Queue_size_check[sizeof(Queue) == 0x10 || sizeof(void*) != 4 ? 1 : -1];
