/* The thread preemption check for the PC test build (rt64_3ds_preempt.h is ARM only). */
#include <stdint.h>
extern uint32_t ultramodern_preempt_pending;
extern void ultramodern_preempt(uint8_t* rdram);
#define RT64_3DS_PREEMPT_CHECK(rdram) if (__builtin_expect(*(volatile uint32_t*)&ultramodern_preempt_pending, 0)) ultramodern_preempt(rdram);
