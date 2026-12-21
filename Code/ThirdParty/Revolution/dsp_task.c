typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;
typedef s32 __OSInterrupt;
typedef void (*DSPCallback)(void* task);

typedef struct OSContext {
    u8 _pad[0x2C8];
} OSContext;

typedef struct STRUCT_DSP_TASK {
    volatile u32 state;
    volatile u32 priority;
    volatile u32 flags;
    u16* iram_mmem_addr;
    u32 iram_length;
    u32 iram_addr;
    u16* dram_mmem_addr;
    u32 dram_length;
    u32 dram_addr;
    u16 dsp_vector;
    u16 dsp_init_vector;
    DSPCallback init_cb;
    DSPCallback res_cb;
    DSPCallback done_cb;
    DSPCallback req_cb;
    struct STRUCT_DSP_TASK* next;
    struct STRUCT_DSP_TASK* prev;
    u32 t_context[2];
} DSPTaskInfo;

#define NULL 0
#define FALSE 0
#define TRUE 1

#define __DSPRegs ((volatile u16*)0xCC005000)

#define DSP_TASK_STATE_INIT  0
#define DSP_TASK_STATE_RUN   1
#define DSP_TASK_STATE_YIELD 2
#define DSP_TASK_STATE_DONE  3

#define DSP_TASK_FLAG_CLEARALL 0
#define DSP_TASK_FLAG_ATTACHED 1
#define DSP_TASK_FLAG_CANCEL   2

#define DSP_MAIL_INIT       0xDCD10000
#define DSP_MAIL_RESUME     0xDCD10001
#define DSP_MAIL_YIELD      0xDCD10002
#define DSP_MAIL_DONE       0xDCD10003
#define DSP_MAIL_SYNC       0xDCD10004

#define DSP_MAIL_CMD_YIELD  0xCDD10001
#define DSP_MAIL_CMD_DONE   0xCDD10002
#define DSP_MAIL_CMD_CANCEL 0xCDD10003

extern void OSClearContext(OSContext* context);
extern void OSSetCurrentContext(OSContext* context);
extern u32 DSPCheckMailToDSP(void);
extern u32 DSPCheckMailFromDSP(void);
extern u32 DSPReadMailFromDSP(void);
extern void DSPSendMailToDSP(u32 mail);
extern void __DSP_debug_printf(const char* fmt, ...);

DSPTaskInfo* __DSP_curr_task;
DSPTaskInfo* __DSP_first_task;
DSPTaskInfo* __DSP_last_task;
DSPTaskInfo* __DSP_tmp_task;
DSPTaskInfo* __DSP_rude_task;
BOOL __DSP_rude_task_pending;

void __DSP_exec_task(DSPTaskInfo* curr, DSPTaskInfo* next);
void __DSP_remove_task(DSPTaskInfo* task);

void __DSPHandler(__OSInterrupt interrupt, OSContext* context) {
    u8 unused[4];
    OSContext exceptionContext;
    u16 tmp;
    u32 mail;

    tmp = __DSPRegs[5];
    tmp = (u16)((tmp & ~0x0028) | 0x0080);
    __DSPRegs[5] = tmp;

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);

    while (DSPCheckMailFromDSP() == 0) {
    }
    mail = DSPReadMailFromDSP();

    if ((__DSP_curr_task->flags & DSP_TASK_FLAG_CANCEL) && (mail == DSP_MAIL_YIELD)) {
        mail = DSP_MAIL_DONE;
    }

    switch (mail) {
    case DSP_MAIL_INIT:
        __DSP_curr_task->state = DSP_TASK_STATE_RUN;
        if (__DSP_curr_task->init_cb) {
            __DSP_curr_task->init_cb(__DSP_curr_task);
        }
        break;
    case DSP_MAIL_RESUME:
        __DSP_curr_task->state = DSP_TASK_STATE_RUN;
        if (__DSP_curr_task->res_cb) {
            __DSP_curr_task->res_cb(__DSP_curr_task);
        }
        break;
    case DSP_MAIL_YIELD:
        if (__DSP_rude_task_pending) {
            if (__DSP_curr_task == __DSP_rude_task) {
                DSPSendMailToDSP(DSP_MAIL_CMD_CANCEL);
                while (DSPCheckMailToDSP() != 0) {
                }
                __DSP_rude_task = NULL;
                __DSP_rude_task_pending = FALSE;
                if (__DSP_curr_task->res_cb) {
                    __DSP_curr_task->res_cb(__DSP_curr_task);
                }
            } else {
                DSPSendMailToDSP(DSP_MAIL_CMD_YIELD);
                while (DSPCheckMailToDSP() != 0) {
                }
                __DSP_exec_task(__DSP_curr_task, __DSP_rude_task);
                __DSP_curr_task->state = DSP_TASK_STATE_YIELD;
                __DSP_curr_task = __DSP_rude_task;
                __DSP_rude_task = NULL;
                __DSP_rude_task_pending = FALSE;
            }
        } else if (__DSP_curr_task->next == NULL) {
            if (__DSP_curr_task == __DSP_first_task) {
                DSPSendMailToDSP(DSP_MAIL_CMD_CANCEL);
                while (DSPCheckMailToDSP() != 0) {
                }
                if (__DSP_curr_task->res_cb) {
                    __DSP_curr_task->res_cb(__DSP_curr_task);
                }
            } else {
                DSPSendMailToDSP(DSP_MAIL_CMD_YIELD);
                while (DSPCheckMailToDSP() != 0) {
                }
                __DSP_exec_task(__DSP_curr_task, __DSP_first_task);
                __DSP_curr_task->state = DSP_TASK_STATE_YIELD;
                __DSP_curr_task = __DSP_first_task;
            }
        } else {
            DSPSendMailToDSP(DSP_MAIL_CMD_YIELD);
            while (DSPCheckMailToDSP() != 0) {
            }
            __DSP_exec_task(__DSP_curr_task, __DSP_curr_task->next);
            __DSP_curr_task->state = DSP_TASK_STATE_YIELD;
            __DSP_curr_task = __DSP_curr_task->next;
        }
        break;
    case DSP_MAIL_DONE:
        if (__DSP_rude_task_pending) {
            if (__DSP_curr_task != __DSP_rude_task) {
                if (__DSP_curr_task->done_cb) {
                    __DSP_curr_task->done_cb(__DSP_curr_task);
                }
                DSPSendMailToDSP(DSP_MAIL_CMD_YIELD);
                while (DSPCheckMailToDSP() != 0) {
                }
                __DSP_exec_task(NULL, __DSP_rude_task);
                __DSP_remove_task(__DSP_curr_task);
                __DSP_curr_task = __DSP_rude_task;
                __DSP_rude_task = NULL;
                __DSP_rude_task_pending = FALSE;
                break;
            }
            __DSP_rude_task = NULL;
            __DSP_rude_task_pending = FALSE;
        }
        if (__DSP_curr_task->next == NULL) {
            if (__DSP_curr_task == __DSP_first_task) {
                if (__DSP_curr_task->done_cb) {
                    __DSP_curr_task->done_cb(__DSP_curr_task);
                }
                DSPSendMailToDSP(DSP_MAIL_CMD_DONE);
                while (DSPCheckMailToDSP() != 0) {
                }
                __DSP_curr_task->state = DSP_TASK_STATE_DONE;
                __DSP_remove_task(__DSP_curr_task);
            } else {
                if (__DSP_curr_task->done_cb) {
                    __DSP_curr_task->done_cb(__DSP_curr_task);
                }
                DSPSendMailToDSP(DSP_MAIL_CMD_YIELD);
                while (DSPCheckMailToDSP() != 0) {
                }
                __DSP_curr_task->state = DSP_TASK_STATE_DONE;
                __DSP_exec_task(NULL, __DSP_first_task);
                __DSP_curr_task = __DSP_first_task;
                __DSP_remove_task(__DSP_last_task);
            }
        } else {
            if (__DSP_curr_task->done_cb) {
                __DSP_curr_task->done_cb(__DSP_curr_task);
            }
            DSPSendMailToDSP(DSP_MAIL_CMD_YIELD);
            while (DSPCheckMailToDSP() != 0) {
            }
            __DSP_curr_task->state = DSP_TASK_STATE_DONE;
            __DSP_exec_task(NULL, __DSP_curr_task->next);
            __DSP_curr_task = __DSP_curr_task->next;
            __DSP_remove_task(__DSP_curr_task->prev);
        }
        break;
    case DSP_MAIL_SYNC:
        if (__DSP_curr_task->req_cb) {
            __DSP_curr_task->req_cb(__DSP_curr_task);
        }
        break;
    default:
        break;
    }

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}

void __DSP_exec_task(DSPTaskInfo* curr, DSPTaskInfo* next) {
    if (curr) {
        DSPSendMailToDSP((u32)curr->dram_mmem_addr);
        while (DSPCheckMailToDSP() != 0) {
        }
        DSPSendMailToDSP(curr->dram_length);
        while (DSPCheckMailToDSP() != 0) {
        }
        DSPSendMailToDSP(curr->dram_addr);
        while (DSPCheckMailToDSP() != 0) {
        }
    } else {
        DSPSendMailToDSP(0);
        while (DSPCheckMailToDSP() != 0) {
        }
        DSPSendMailToDSP(0);
        while (DSPCheckMailToDSP() != 0) {
        }
        DSPSendMailToDSP(0);
        while (DSPCheckMailToDSP() != 0) {
        }
    }

    DSPSendMailToDSP((u32)next->iram_mmem_addr);
    while (DSPCheckMailToDSP() != 0) {
    }
    DSPSendMailToDSP(next->iram_length);
    while (DSPCheckMailToDSP() != 0) {
    }
    DSPSendMailToDSP(next->iram_addr);
    while (DSPCheckMailToDSP() != 0) {
    }

    if (next->state == DSP_TASK_STATE_INIT) {
        DSPSendMailToDSP((u32)next->dsp_vector);
        while (DSPCheckMailToDSP() != 0) {
        }
        DSPSendMailToDSP(0);
        while (DSPCheckMailToDSP() != 0) {
        }
        DSPSendMailToDSP(0);
        while (DSPCheckMailToDSP() != 0) {
        }
        DSPSendMailToDSP(0);
        while (DSPCheckMailToDSP() != 0) {
        }
    } else {
        DSPSendMailToDSP((u32)next->dsp_init_vector);
        while (DSPCheckMailToDSP() != 0) {
        }
        DSPSendMailToDSP((u32)next->dram_mmem_addr);
        while (DSPCheckMailToDSP() != 0) {
        }
        DSPSendMailToDSP(next->dram_length);
        while (DSPCheckMailToDSP() != 0) {
        }
        DSPSendMailToDSP(next->dram_addr);
        while (DSPCheckMailToDSP() != 0) {
        }
    }
}

void __DSP_boot_task(DSPTaskInfo* task) {
    volatile u32 mail;

    while (DSPCheckMailFromDSP() == 0) {
    }
    mail = DSPReadMailFromDSP();

    DSPSendMailToDSP(0x80F3A001);
    while (DSPCheckMailToDSP() != 0) {
    }
    DSPSendMailToDSP((u32)task->iram_mmem_addr);
    while (DSPCheckMailToDSP() != 0) {
    }

    DSPSendMailToDSP(0x80F3C002);
    while (DSPCheckMailToDSP() != 0) {
    }
    DSPSendMailToDSP(task->iram_addr & 0xFFFF);
    while (DSPCheckMailToDSP() != 0) {
    }

    DSPSendMailToDSP(0x80F3A002);
    while (DSPCheckMailToDSP() != 0) {
    }
    DSPSendMailToDSP(task->iram_length);
    while (DSPCheckMailToDSP() != 0) {
    }

    DSPSendMailToDSP(0x80F3B002);
    while (DSPCheckMailToDSP() != 0) {
    }
    DSPSendMailToDSP(0);
    while (DSPCheckMailToDSP() != 0) {
    }

    DSPSendMailToDSP(0x80F3D001);
    while (DSPCheckMailToDSP() != 0) {
    }
    DSPSendMailToDSP(task->dsp_vector);
    while (DSPCheckMailToDSP() != 0) {
    }

    __DSP_debug_printf("DSP is booting task: 0x%08X\n", task);
    __DSP_debug_printf("__DSP_boot_task()  : IRAM MMEM ADDR: 0x%08X\n", task->iram_mmem_addr);
    __DSP_debug_printf("__DSP_boot_task()  : IRAM DSP ADDR : 0x%08X\n", task->iram_addr);
    __DSP_debug_printf("__DSP_boot_task()  : IRAM LENGTH   : 0x%08X\n", task->iram_length);
    __DSP_debug_printf("__DSP_boot_task()  : DRAM MMEM ADDR: 0x%08X\n", task->dram_length);
    __DSP_debug_printf("__DSP_boot_task()  : Start Vector  : 0x%08X\n", task->dsp_vector);
}

void __DSP_insert_task(DSPTaskInfo* task) {
    DSPTaskInfo* temp;

    if (__DSP_first_task == NULL) {
        __DSP_first_task = __DSP_last_task = __DSP_curr_task = task;
        task->next = task->prev = NULL;
    } else {
        temp = __DSP_first_task;
        while (temp) {
            if (task->priority < temp->priority) {
                task->prev = temp->prev;
                temp->prev = task;
                task->next = temp;
                if (task->prev == NULL) {
                    __DSP_first_task = task;
                } else {
                    task->prev->next = task;
                }
                break;
            }
            temp = temp->next;
        }
        if (temp == NULL) {
            __DSP_last_task->next = task;
            task->next = NULL;
            task->prev = __DSP_last_task;
            __DSP_last_task = task;
        }
    }
}

void __DSP_remove_task(DSPTaskInfo* task) {
    task->flags = DSP_TASK_FLAG_CLEARALL;
    task->state = DSP_TASK_STATE_DONE;

    if (__DSP_first_task == task) {
        if (task->next) {
            __DSP_first_task = task->next;
            task->next->prev = NULL;
        } else {
            __DSP_first_task = __DSP_last_task = __DSP_curr_task = NULL;
        }
        return;
    }

    if (__DSP_last_task == task) {
        __DSP_last_task = task->prev;
        task->prev->next = NULL;
        __DSP_curr_task = __DSP_first_task;
        return;
    }

    __DSP_curr_task = task->next;
    task->prev->next = task->next;
    task->next->prev = task->prev;
}

/* Retail .data retains this string literal from __DSP_add_task (0x806EE510..0x806EE540). */
char __dsp_add_task_msg[] = "__DSP_add_task() : Added task    : 0x%08X\n";
