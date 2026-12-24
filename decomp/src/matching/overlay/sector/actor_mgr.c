/* Merged Pure-C TU: overlay/sector/actor_mgr (25 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "f5_shared_types.h"
#include "bfn_vec3f.h"

/* Actor object flags (ActorTaskObj.flags / ActorSpawnObj.flags) */
enum {
    ACTOR_FLAG_BUF_128         = 0x0001,
    ACTOR_FLAG_BUF_256         = 0x0002,
    ACTOR_FLAG_BUF_POOL_MASK   = 0x0003,
    ACTOR_FLAG_HEAP_BUF        = 0x0004,
    ACTOR_FLAG_PENDING_DESTROY = 0x0008,
    ACTOR_FLAG_NEW_SPAWN       = 0x0010,
    ACTOR_FLAG_NO_DRAW         = 0x0020
};

/* Actor handle / list node / pool sizing constants */
#define ACTOR_LIST_NODE_COUNT   0x800
#define ACTOR_HANDLE_IDX_MASK   0x7FF
#define ACTOR_HANDLE_GEN_MASK   0x7FFF
#define ACTOR_MAX_HANDLES       0x10
#define ACTOR_POOL_LAST_IDX     0xBF
#define ACTOR_BUF128_LAST_SLOT  0x3F
#define ACTOR_BUF256_LAST_SLOT  0x1F

typedef struct {
    u16 prev_idx;
    u16 next_idx;
    u16 gen;
    u16 pad6;
    F5_PTR_CELL(void) obj;
} ActorListNode;
typedef struct {
    u8 pad0[0x1F];
    u8 num_handles;
    s32 handles[1];
} ActorHandleOwner;
typedef s32 (*ActorMsgHandlerFn)(struct ActorTaskObj *, u16, s32);
typedef struct ActorTaskObj {
    F5_FPTR_CELL(ActorMsgHandlerFn) fn;
    F5_PTR_CELL(void) buf;
    s32 pose;
    u8 padC[0xC];
    u16 flags;
    u8 pad1A[2];
    u8 slot_idx;
    u8 priority;
    u8 lock_cnt;
    u8 num_handles;
    u32 handles[16];
} ActorTaskObj;
typedef struct {
    u16 prev;
    u16 next;
    u16 gen;
    u16 pad6;
    F5_PTR_CELL(ActorTaskObj) obj;
} ActorAddNode;
typedef struct {
    u16 prev;
    u16 next;
    u16 gen;
    u16 pad6;
    F5_PTR_CELL(ActorTaskObj) obj;
} ActorRemNode;
typedef struct {
    u16 prev;
    u16 next;
    u16 gen;
    u16 pad6;
    F5_PTR_CELL(ActorTaskObj) obj;
} ActorMsgNode;
typedef struct ActorBufAllocPage {
    s8 top;
    s8 stack[0x40];
    u8 pad41[3];
    F5_PTR_CELL(struct ActorBufAllocPage) prev;
    F5_PTR_CELL(struct ActorBufAllocPage) next;
    u8 data[0x2000];
} ActorBufAllocPage;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(void) buf;
    u8 pad8[0x10];
    u16 flags;
    u8 pad1A[2];
    u8 slot_idx;
} ActorBufAllocObj;
typedef struct PoolPage {
    s8 top;
    s8 free_stack[0x40];
    u8 pad41[3];
    F5_PTR_CELL(struct PoolPage) prev;
    F5_PTR_CELL(struct PoolPage) next;
} PoolPage;
typedef struct {
    u16 prev;
    u16 next;
    u16 gen;
    u16 pad6;
    F5_PTR_CELL(ActorTaskObj) obj;
} ActorFreeNode;
typedef struct {
    u8 pad0[0xE];
    u16 sector_id;
} ActorHobSector;
typedef struct {
    u8 pad_0[0x8];
    F5_PTR_CELL(F5Vec3fPadded) pose;
    F5_PTR_CELL(ActorHobSector) hob_inst;
} ActorMoveEntry;
typedef struct {
    u16 next;
    u16 prev;
    u16 tag;
    u16 pad6;
    F5_PTR_CELL(void) obj;
} ActorDestroyAllNode;
typedef struct {
    s32 fn;
    s32 buf;
    s32 pose;
    s32 hob_inst;
    s32 ai_sub;
    s32 self_handle;
    u16 flags;
    u8 pad1A[3];
    u8 priority;
    u8 lock_cnt;
    u8 num_handles;
} ActorSpawnObj;
typedef struct {
    u16 prev;
    u16 next;
    u16 gen;
    u16 pad6;
    F5_PTR_CELL(ActorSpawnObj) obj;
} ActorSpawnNode;
typedef struct 
{
    u16 prev;
    u16 next;
    u16 gen;
    u16 pad6;
    F5_PTR_CELL(void) obj;
} ActorLookupNode;
typedef struct 
{
    u8 pad0[0x8];
    s32 pose;
} NodeInner;
typedef struct 
{
    u16 prev_idx;
    u16 next_idx;
    u16 gen;
    u16 pad6;
    F5_PTR_CELL(NodeInner) obj;
} TableEntry;
typedef struct 
{
    u8 pad0[0x8];
    F5_PTR_CELL(Vec3f) pos;
    F5_PTR_CELL(ActorHobSector) hob_inst;
} MoveObj;
typedef struct 
{
    f32 x;
    f32 y;
    f32 z;
    u8 pad[0x34];
} PosBuf;
typedef struct {
    u8 pad_0[0x8];
    F5_PTR_CELL(void) pose;
    F5_PTR_CELL(ActorHobSector) hob_inst;
} ActorTransEntry;
typedef struct {
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
} ActorTransVec3;
typedef struct ActorVelEntry {
    u8 pad_0[0x8];
    F5_PTR_CELL(void) pose;
    F5_PTR_CELL(ActorHobSector) hob_inst;
} ActorVelEntry;
typedef struct ActorVelPose {
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    u8 pad_0[0x18];
    f32 vel_x;
} ActorVelPose;
typedef struct ActorVelVec {
    u8 pad_0[0x4];
    f32 vel_y;
    f32 vel_z;
} ActorVelVec;
typedef struct {
    u8 pad0[0x14];
    s32 self_handle;
} ActorIterObj;
typedef struct {
    u16 prev;
    u16 next;
    u16 gen;
    u16 pad6;
    u32 obj;
} ActorIterNode;
typedef struct {
    F5_PTR_CELL(ActorIterNode) entries;
} ActorIterMgr;
typedef struct {
    u8 pad0[0x8];
    s32 pose;
    u8 padC[0x8];
    s32 self_handle;
} ActorNextIterObj;
typedef struct {
    u16 prev_idx;
    u16 next_idx;
    u16 gen;
    u16 pad6;
    u32 obj;
} ActorNextIterNode;
typedef struct 
{
    u8 pad0[0x8];
    s32 pose;
    u8 padC[0x8];
    s32 self_handle;
} ActorPoseBeginObj;
typedef struct 
{
    u16 prev_idx;
    u16 next_idx;
    u16 gen;
    u16 pad6;
    u32 obj;
} ActorPoseBeginNode;
typedef struct {
    u16 prev_idx;
    u16 next_idx;
    u16 gen;
    u16 pad6;
    u32 obj;
} ActorPoseNextNode;

extern u16 g_actor_pending_unlink_count;
extern u16 g_actor_new_spawn_count;
extern u16 g_actor_node_free_head;
extern u16 g_actor_node_free_tail;
extern s32 g_actor_free_top;
extern u8 g_is_indoor_sector_level;
extern u32 g_actor_table;

extern void pc_hle_idle_forever(void);
extern unsigned int pc_hle_running_thread(void);
void actor_destroy(u32 actor_handle);
void actor_destroy_all_unlocked(void);

extern void *heap_alloc(u32, u16);
extern F5_PTR_CELL(void) g_actor_list_nodes;
extern F5_PTR_CELL(void) g_actor_pending_unlink;
extern F5_PTR_CELL(void) g_actor_new_spawn_queue;
extern F5_PTR_CELL(void) g_actor_buf128_pages;
extern F5_PTR_CELL(void) g_actor_buf256_pages;
extern void heap_free(void *);
extern F5Ptr32 g_actor_free_stack;
extern s32 sector_coll_slide_move(u16, void *, void *, void *, f32, void *, s32);

void actor_list_init(void) {

    s32 i;

    F5_PTR_SET(g_actor_list_nodes, void, heap_alloc(0x6000, 0));
    F5_PTR_SET(g_actor_pending_unlink, void, (void *)(heap_alloc(0x1000, 0)));
    F5_PTR_SET(g_actor_new_spawn_queue, void, (void *)(heap_alloc(0x180, 0)));
    for (i = 0; i < ACTOR_LIST_NODE_COUNT; i++) {
        F5_PTR_SET(F5_PTR_GET(g_actor_list_nodes, ActorListNode)[i].obj, void, NULL);
        F5_PTR_GET(g_actor_list_nodes, ActorListNode)[i].prev_idx = i - 1;
        F5_PTR_GET(g_actor_list_nodes, ActorListNode)[i].next_idx = i + 1;
        F5_PTR_GET(g_actor_list_nodes, ActorListNode)[i].gen = 0;
    }
    F5_PTR_GET(g_actor_list_nodes, ActorListNode)[ACTOR_HANDLE_IDX_MASK].next_idx = INVALID_IDX_U16;
    F5_PTR_GET(g_actor_list_nodes, ActorListNode)[0].next_idx = 1;
    F5_PTR_GET(g_actor_list_nodes, ActorListNode)[0].prev_idx = INVALID_IDX_U16;
    F5_PTR_GET(g_actor_list_nodes, ActorListNode)[1].prev_idx = 0;
    F5_PTR_GET(g_actor_list_nodes, ActorListNode)[1].next_idx = INVALID_IDX_U16;
    F5_PTR_GET(g_actor_list_nodes, ActorListNode)[2].next_idx = INVALID_IDX_U16;
    F5_PTR_GET(g_actor_list_nodes, ActorListNode)[2].prev_idx = INVALID_IDX_U16;
    F5_PTR_GET(g_actor_list_nodes, ActorListNode)[3].prev_idx = INVALID_IDX_U16;
    g_actor_node_free_head = 3;
    g_actor_node_free_tail = ACTOR_HANDLE_IDX_MASK;
    g_actor_pending_unlink_count = 0;
    g_actor_new_spawn_count = 0;
}

s32 actor_list_alloc_node(ActorHandleOwner *handle_owner) {

    s32 handle;
    u16 slot;

    if (handle_owner != NULL && handle_owner->num_handles >= ACTOR_MAX_HANDLES) {
        return INVALID_IDX_U16;
    }
    slot = g_actor_node_free_head;
    handle = (F5_PTR_GET(g_actor_list_nodes, ActorListNode)[slot].gen << 16) | slot;
    g_actor_node_free_head = F5_PTR_GET(g_actor_list_nodes, ActorListNode)[slot].next_idx;
    F5_PTR_GET(g_actor_list_nodes, ActorListNode)[slot].prev_idx = INVALID_IDX_U16;
    do {
        F5_PTR_GET(g_actor_list_nodes, ActorListNode)[slot].next_idx = INVALID_IDX_U16;
        F5_PTR_SET(F5_PTR_GET(g_actor_list_nodes, ActorListNode)[slot].obj, void, NULL);
        if (handle_owner != NULL) {
            handle_owner->handles[handle_owner->num_handles++] = handle;
        }
        return handle;
    } while (0);
}

u32 actor_list_add(u32 list_handle, ActorTaskObj *task_entry) {

    u8 prio;
    u16 idx;
    u16 slot;
    u32 handle;
    u16 cur;

    if ((list_handle >> 16) != F5_PTR_GET(g_actor_list_nodes, ActorAddNode)[list_handle & ACTOR_HANDLE_IDX_MASK].gen) {
        return INVALID_IDX_U16;
    }
    if (task_entry != NULL && task_entry->num_handles >= ACTOR_MAX_HANDLES) {
        return INVALID_IDX_U16;
    }
    prio = (task_entry != NULL) ? task_entry->priority : 0;
    idx = list_handle & ACTOR_HANDLE_IDX_MASK;
    slot = g_actor_node_free_head;
    handle = (F5_PTR_GET(g_actor_list_nodes, ActorAddNode)[slot].gen << 16) | slot;
    g_actor_node_free_head = F5_PTR_GET(g_actor_list_nodes, ActorAddNode)[slot].next;
    F5_PTR_GET(g_actor_list_nodes, ActorAddNode)[g_actor_node_free_head].prev = INVALID_IDX_U16;
    for (cur = idx; cur != INVALID_IDX_U16; cur = F5_PTR_GET(g_actor_list_nodes, ActorAddNode)[cur].next) {
        if (F5_PTR_GET(F5_PTR_GET(g_actor_list_nodes, ActorAddNode)[cur].obj, ActorTaskObj) != NULL) {
            if (prio >= F5_PTR_GET(F5_PTR_GET(g_actor_list_nodes, ActorAddNode)[cur].obj, ActorTaskObj)->priority) {
                break;
            }
            idx = cur;
        }
    }
    F5_PTR_GET(g_actor_list_nodes, ActorAddNode)[slot].next = F5_PTR_GET(g_actor_list_nodes, ActorAddNode)[idx].next;
    if (F5_PTR_GET(g_actor_list_nodes, ActorAddNode)[slot].next != INVALID_IDX_U16) {
        F5_PTR_GET(g_actor_list_nodes, ActorAddNode)[F5_PTR_GET(g_actor_list_nodes, ActorAddNode)[slot].next].prev = slot;
    }
    F5_PTR_GET(g_actor_list_nodes, ActorAddNode)[slot].prev = idx;
    F5_PTR_GET(g_actor_list_nodes, ActorAddNode)[idx].next = slot;
    F5_PTR_SET(F5_PTR_GET(g_actor_list_nodes, ActorAddNode)[slot].obj, ActorTaskObj, task_entry);
    if (task_entry != NULL) {
        task_entry->handles[task_entry->num_handles++] = handle;
    }
    return handle;
}

s32 actor_list_remove(u32 list_handle, ActorTaskObj *task_entry) {

    u16 cur = list_handle & ACTOR_HANDLE_IDX_MASK;
    u32 handle;
    s32 i;

    for (; cur != INVALID_IDX_U16; cur = F5_PTR_GET(g_actor_list_nodes, ActorRemNode)[cur].next) {
        if (F5_PTR_GET(F5_PTR_GET(g_actor_list_nodes, ActorRemNode)[cur].obj, ActorTaskObj) == task_entry) {
            break;
        }
    }
    if (cur == INVALID_IDX_U16) {
        return 0;
    }
    handle = (F5_PTR_GET(g_actor_list_nodes, ActorRemNode)[cur].gen << 16) | cur;
    for (i = task_entry->num_handles - 1; i >= 0; i--) {
        if (task_entry->handles[i] == handle) {
            u32 idx = handle & ACTOR_HANDLE_IDX_MASK;
            task_entry->num_handles--;
            while (i < task_entry->num_handles) {
                task_entry->handles[i] = task_entry->handles[i + 1];
                i++;
            }
            ((u16 *)F5_PTR_GET(g_actor_pending_unlink, void))[g_actor_pending_unlink_count++] = idx;
            F5_PTR_SET(F5_PTR_GET(g_actor_list_nodes, ActorRemNode)[idx].obj, ActorTaskObj, NULL);
            F5_PTR_GET(g_actor_list_nodes, ActorRemNode)[idx].gen = (F5_PTR_GET(g_actor_list_nodes, ActorRemNode)[idx].gen + 1) & ACTOR_HANDLE_GEN_MASK;
            return 1;
        }
    }
    return 0;
}

void actor_list_flush_removed(void) {

    s32 i;

    for (i = g_actor_pending_unlink_count - 1; i >= 0; i--) {
        u16 idx = ((u16 *)F5_PTR_GET(g_actor_pending_unlink, void))[i];
        if (F5_PTR_GET(g_actor_list_nodes, ActorListNode)[idx].next_idx != INVALID_IDX_U16) {
            F5_PTR_GET(g_actor_list_nodes, ActorListNode)[F5_PTR_GET(g_actor_list_nodes, ActorListNode)[idx].next_idx].prev_idx = F5_PTR_GET(g_actor_list_nodes, ActorListNode)[idx].prev_idx;
        }
        if (F5_PTR_GET(g_actor_list_nodes, ActorListNode)[idx].prev_idx != INVALID_IDX_U16) {
            F5_PTR_GET(g_actor_list_nodes, ActorListNode)[F5_PTR_GET(g_actor_list_nodes, ActorListNode)[idx].prev_idx].next_idx = F5_PTR_GET(g_actor_list_nodes, ActorListNode)[idx].next_idx;
        }
        F5_PTR_GET(g_actor_list_nodes, ActorListNode)[idx].prev_idx = g_actor_node_free_tail;
        F5_PTR_GET(g_actor_list_nodes, ActorListNode)[g_actor_node_free_tail].next_idx = idx;
        F5_PTR_GET(g_actor_list_nodes, ActorListNode)[idx].next_idx = INVALID_IDX_U16;
        g_actor_node_free_tail = idx;
    }
    g_actor_pending_unlink_count = 0;
}

s32 actor_send_msg(u32 target_handle, s32 msg_id, s32 msg_data) {

    u16 gen = target_handle >> 16;
    u16 idx = target_handle & ACTOR_HANDLE_IDX_MASK;
    s32 m;
    s32 mask;
    u16 cur;

    if (gen != F5_PTR_GET(g_actor_list_nodes, ActorMsgNode)[idx].gen) {
        return 0;
    }
    m = ACTOR_FLAG_PENDING_DESTROY;
    if (msg_id == ACTOR_MSG_UPDATE) {
        m = ACTOR_FLAG_PENDING_DESTROY | ACTOR_FLAG_NEW_SPAWN;
    }
    mask = m;
    if (msg_id == ACTOR_MSG_DRAW) {
        mask |= ACTOR_FLAG_NO_DRAW;
    }
    cur = idx;
    while (cur != INVALID_IDX_U16) {
        ActorTaskObj *obj = F5_PTR_GET(F5_PTR_GET(g_actor_list_nodes, ActorMsgNode)[cur].obj, ActorTaskObj);
        u16 next = F5_PTR_GET(g_actor_list_nodes, ActorMsgNode)[cur].next;
        if (obj != NULL) {
            obj->lock_cnt++;
            if (!(obj->flags & mask)) {
                if (F5_FPTR_GET(obj->fn, ActorMsgHandlerFn)(obj, msg_id, msg_data) == 0) {
                    next = INVALID_IDX_U16;
                }
            }
            if (--obj->lock_cnt == 0 && (obj->flags & ACTOR_FLAG_PENDING_DESTROY)) {
                actor_destroy((F5_PTR_GET(g_actor_list_nodes, ActorMsgNode)[cur].gen << 16) | cur);
            }
        }
        cur = next;
    }
    return 1;
}

void actor_buf_alloc(ActorBufAllocObj *buffer_alloc) {

    F5_PTR_CELL(void) *head;
    ActorBufAllocPage *page;

    if (buffer_alloc->flags & ACTOR_FLAG_HEAP_BUF) {
        return;
    }
    if (buffer_alloc->flags & ACTOR_FLAG_BUF_128) {
        head = &g_actor_buf128_pages;
    } else {
        head = &g_actor_buf256_pages;
    }
    page = F5_PTR_GET(*head, ActorBufAllocPage);
    if (page == NULL) {
        s32 i;
        s8 *p;
        page = heap_alloc(sizeof(ActorBufAllocPage), 0);
        F5_PTR_SET(page->prev, struct ActorBufAllocPage, NULL);
        F5_PTR_SET(page->next, struct ActorBufAllocPage, NULL);
        i = ACTOR_BUF128_LAST_SLOT;
        p = &page->stack[ACTOR_BUF128_LAST_SLOT];
        do {
            *p-- = i;
            i--;
        } while (i >= 0);
        page->top = (buffer_alloc->flags & ACTOR_FLAG_BUF_128) ? ACTOR_BUF128_LAST_SLOT : ACTOR_BUF256_LAST_SLOT;
        F5_PTR_SET(*head, void, page);
    }
    buffer_alloc->slot_idx = page->stack[page->top];
    F5_PTR_SET(buffer_alloc->buf, void, (buffer_alloc->flags & ACTOR_FLAG_BUF_128) ? &page->data[page->stack[page->top--] << 7] : &page->data[page->stack[page->top--] << 8]);
    if (page->top < 0) {
        if (F5_PTR_GET(page->prev, struct ActorBufAllocPage) != NULL) {
            F5_PTR_SET(F5_PTR_GET(page->prev, struct ActorBufAllocPage)->next, struct ActorBufAllocPage, F5_PTR_GET(page->next, struct ActorBufAllocPage));
        } else {
            F5_PTR_SET(*head, void, F5_PTR_GET(page->next, struct ActorBufAllocPage));
        }
        if (F5_PTR_GET(page->next, struct ActorBufAllocPage) != NULL) {
            F5_PTR_SET(F5_PTR_GET(page->next, struct ActorBufAllocPage)->prev, struct ActorBufAllocPage, F5_PTR_GET(page->prev, struct ActorBufAllocPage));
        }
        F5_PTR_SET(page->prev, struct ActorBufAllocPage, NULL);
        F5_PTR_SET(page->next, struct ActorBufAllocPage, NULL);
    } else if (F5_PTR_GET(page->prev, struct ActorBufAllocPage) != NULL && page->top < F5_PTR_GET(page->prev, struct ActorBufAllocPage)->top) {
        if (F5_PTR_GET(page->next, struct ActorBufAllocPage) != NULL) {
            F5_PTR_SET(F5_PTR_GET(page->next, struct ActorBufAllocPage)->prev, struct ActorBufAllocPage, F5_PTR_GET(page->prev, struct ActorBufAllocPage));
        }
        F5_PTR_SET(F5_PTR_GET(page->prev, struct ActorBufAllocPage)->next, struct ActorBufAllocPage, F5_PTR_GET(page->next, struct ActorBufAllocPage));
        F5_PTR_SET(page->next, struct ActorBufAllocPage, F5_PTR_GET(page->prev, struct ActorBufAllocPage));
        if (F5_PTR_GET(F5_PTR_GET(page->prev, struct ActorBufAllocPage)->prev, struct ActorBufAllocPage) != NULL) {
            F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(page->prev, struct ActorBufAllocPage)->prev, struct ActorBufAllocPage)->next, struct ActorBufAllocPage, page);
        } else {
            F5_PTR_SET(*head, void, page);
        }
        F5_PTR_SET(page->prev, struct ActorBufAllocPage, F5_PTR_GET(F5_PTR_GET(page->prev, struct ActorBufAllocPage)->prev, struct ActorBufAllocPage));
        F5_PTR_SET(F5_PTR_GET(page->next, struct ActorBufAllocPage)->prev, struct ActorBufAllocPage, page);
    }
}

void actor_buf_free(ActorTaskObj *task_entry) {

    if (task_entry->flags & ACTOR_FLAG_HEAP_BUF) {
        if (F5_PTR_GET(task_entry->buf, void) != NULL) {
            heap_free(F5_PTR_GET(task_entry->buf, void));
        }
    } else {
        F5_PTR_CELL(void) *head = (task_entry->flags & ACTOR_FLAG_BUF_128) ? &g_actor_buf128_pages : &g_actor_buf256_pages;
        PoolPage *page;
        u8 *page_base;
        s32 slot_off;
        u8 *buf = F5_PTR_GET(task_entry->buf, void);

        if (task_entry->flags & ACTOR_FLAG_BUF_128) {
            page_base = buf - 0x4C;
            slot_off = task_entry->slot_idx << 7;
        } else {
            page_base = buf - 0x4C;
            slot_off = task_entry->slot_idx << 8;
        }
        page = (PoolPage *)(page_base - slot_off);
        page->free_stack[++page->top] = task_entry->slot_idx;
        if (F5_PTR_GET(page->next, struct PoolPage) == NULL && F5_PTR_GET(page->prev, struct PoolPage) == NULL && page->top == 0) {
            F5_PTR_SET(page->next, struct PoolPage, F5_PTR_GET(*head, PoolPage));
            if (F5_PTR_GET(*head, PoolPage) != NULL) {
                F5_PTR_SET(F5_PTR_GET(*head, PoolPage)->prev, struct PoolPage, page);
            }
            F5_PTR_SET(*head, void, page);
        } else if (F5_PTR_GET(page->next, struct PoolPage) != NULL && F5_PTR_GET(page->next, struct PoolPage)->top < page->top) {
            if (F5_PTR_GET(page->prev, struct PoolPage) != NULL) {
                F5_PTR_SET(F5_PTR_GET(page->prev, struct PoolPage)->next, struct PoolPage, F5_PTR_GET(page->next, struct PoolPage));
            } else {
                F5_PTR_SET(*head, void, F5_PTR_GET(page->next, struct PoolPage));
            }
            F5_PTR_SET(F5_PTR_GET(page->next, struct PoolPage)->prev, struct PoolPage, F5_PTR_GET(page->prev, struct PoolPage));
            if (F5_PTR_GET(F5_PTR_GET(page->next, struct PoolPage)->next, struct PoolPage) != NULL) {
                F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(page->next, struct PoolPage)->next, struct PoolPage)->prev, struct PoolPage, page);
            }
            F5_PTR_SET(page->prev, struct PoolPage, F5_PTR_GET(page->next, struct PoolPage));
            F5_PTR_SET(page->next, struct PoolPage, F5_PTR_GET(F5_PTR_GET(page->next, struct PoolPage)->next, struct PoolPage));
            F5_PTR_SET(F5_PTR_GET(page->prev, struct PoolPage)->next, struct PoolPage, page);
        }
        F5_PTR_SET(task_entry->buf, void, NULL);
        task_entry->flags &= ~ACTOR_FLAG_BUF_POOL_MASK;
    }
}

void actor_evict_oldest_unlocked(void) {

    u16 idx = F5_PTR_GET(g_actor_list_nodes, ActorListNode)[1].prev_idx;

    while (idx != INVALID_IDX_U16) {
        ActorTaskObj *actor = F5_PTR_GET(F5_PTR_GET(g_actor_list_nodes, ActorListNode)[idx].obj, ActorTaskObj);

        if (actor != NULL && actor->lock_cnt == 0 && !(actor->flags & ACTOR_FLAG_NEW_SPAWN)) {
            actor_destroy((F5_PTR_GET(g_actor_list_nodes, ActorListNode)[idx].gen << 16) | idx);
            return;
        }
        idx = F5_PTR_GET(g_actor_list_nodes, ActorListNode)[idx].prev_idx;
    }
}

void actor_destroy(u32 actor_handle) {

    ActorTaskObj *obj = F5_PTR_GET(F5_PTR_GET(g_actor_list_nodes, ActorFreeNode)[actor_handle & ACTOR_HANDLE_IDX_MASK].obj, ActorTaskObj);

    if (obj == NULL) {
        return;
    }
    if (obj->lock_cnt != 0) {
        obj->flags |= ACTOR_FLAG_PENDING_DESTROY;
        return;
    }
    obj->pose = 0;
    obj->lock_cnt++;
    if (F5_FPTR_GET(obj->fn, ActorMsgHandlerFn) != NULL) {
        F5_FPTR_GET(obj->fn, ActorMsgHandlerFn)(obj, ACTOR_MSG_FREE, 0);
    }
    obj->lock_cnt--;
    if (obj->flags & ACTOR_FLAG_NEW_SPAWN) {
        s32 i;
        for (i = 0; i < g_actor_new_spawn_count; i++) {
            if (F5_PTR_GET(F5_PTR_GET(g_actor_list_nodes, ActorFreeNode)[((u16 *)F5_PTR_GET(g_actor_new_spawn_queue, void))[i]].obj, ActorTaskObj) == obj) {
                while (i < g_actor_new_spawn_count - 1) {
                    ((u16 *)F5_PTR_GET(g_actor_new_spawn_queue, void))[i] = ((u16 *)F5_PTR_GET(g_actor_new_spawn_queue, void))[i + 1];
                    i++;
                }
                g_actor_new_spawn_count--;
                break;
            }
        }
    }
    actor_buf_free(obj);
    {
        s32 i;
        for (i = obj->num_handles - 1; i >= 0; i--) {
            u32 idx = obj->handles[i] & ACTOR_HANDLE_IDX_MASK;
            ((u16 *)F5_PTR_GET(g_actor_pending_unlink, void))[g_actor_pending_unlink_count++] = idx;
            F5_PTR_SET(F5_PTR_GET(g_actor_list_nodes, ActorFreeNode)[idx].obj, ActorTaskObj, NULL);
            F5_PTR_GET(g_actor_list_nodes, ActorFreeNode)[idx].gen = (F5_PTR_GET(g_actor_list_nodes, ActorFreeNode)[idx].gen + 1) & ACTOR_HANDLE_GEN_MASK;
        }
    }
    F5_PTR_IDX_STORE(g_actor_free_stack, ++g_actor_free_top, ActorTaskObj, obj);
}

void actor_move_to_pos(ActorMoveEntry *move_entry, F5Vec3fPadded *destination) {

    F5Vec3fPadded delta;
    F5Vec3fPadded p0;
    f32 dy;
    f32 dz;
    F5Vec3fPadded p1;
    F5Vec3fPadded *pos = F5_PTR_GET(move_entry->pose, F5Vec3fPadded);
    F5Vec3fPadded *dp;

    delta.x = destination->x - pos->x;
    delta.y = destination->y - pos->y;
    delta.z = destination->z - pos->z;
    dp = &delta;
    if (g_is_indoor_sector_level == 0) {
        pos->x += delta.x;
        dy = dp->y;
        pos->y = pos->y + dy;
        dz = dp->z;
        pos->z = pos->z + dz;
        return;
    }
    p0.x = pos->x;
    p0.y = pos->y - 1.0f;
    p0.z = pos->z;
    pos->x += delta.x;
    pos->y = pos->y + dp->y;
    dz = dp->z;
    pos->z = pos->z + dz;
    if (F5_PTR_GET(move_entry->hob_inst, ActorHobSector) != NULL) {
        ActorHobSector *hob = F5_PTR_GET(move_entry->hob_inst, ActorHobSector);
        p1.x = pos->x;
        p1.y = pos->y - 1.0f;
        p1.z = pos->z;
        sector_coll_slide_move(hob->sector_id, &p0, &p1, &hob->sector_id, 0, 0, 1);
    }
}

void actor_list_shutdown(void) {

    heap_free(((u32)(unsigned long)F5_PTR_GET(g_actor_new_spawn_queue, void)));
    F5_PTR_SET(g_actor_new_spawn_queue, void, (void *)(0));
    heap_free(((u32)(unsigned long)F5_PTR_GET(g_actor_pending_unlink, void)));
    F5_PTR_SET(g_actor_pending_unlink, void, (void *)(0));
    heap_free(F5_PTR_GET(g_actor_list_nodes, void));
    F5_PTR_SET(g_actor_list_nodes, void, NULL);
}

void actor_update_new_spawns(s32 msg_data) {

    u16 i;
    ActorSpawnObj *actor;

    for (i = 0; i < g_actor_new_spawn_count; i++) {
        actor = F5_PTR_GET(F5_PTR_GET(g_actor_list_nodes, ActorSpawnNode)[((u16 *)F5_PTR_GET(g_actor_new_spawn_queue, void))[i]].obj, ActorSpawnObj);
        if (actor != NULL) {
            actor->flags &= ~ACTOR_FLAG_NEW_SPAWN;
            actor_send_msg(actor->self_handle, ACTOR_MSG_UPDATE, msg_data);
        }
    }
    g_actor_new_spawn_count = 0;
}

void actor_pool_init(void) {

    s32 *stack_slot;
    u32 free_stack;
    u32 actor_table;
    s32 idx;

    g_actor_table = heap_alloc(0x4800, 0);
    free_stack = heap_alloc(0x300, 0);
    idx = ACTOR_POOL_LAST_IDX;
    stack_slot = free_stack + 0x2FC;
    g_actor_free_stack = free_stack;
    actor_table = g_actor_table + 0x47A0;
    do {
        *stack_slot = actor_table;
        stack_slot -= 1;
        idx -= 1;
        actor_table -= 0x60;
    } while (idx >= 0);
    g_actor_free_top = ACTOR_POOL_LAST_IDX;
    F5_PTR_SET(g_actor_buf256_pages, void, (void *)(0));
    F5_PTR_SET(g_actor_buf128_pages, void, (void *)(0));
}

void actor_pool_shutdown(void) {

    PoolPage *page;

    while (g_actor_free_top < ACTOR_POOL_LAST_IDX) {
        actor_destroy_all_unlocked();
    }
    while ((page = F5_PTR_GET(g_actor_buf128_pages, PoolPage)) != NULL) {
        F5_PTR_SET(g_actor_buf128_pages, void, F5_PTR_GET(page->next, PoolPage));
        heap_free(page);
    }
    while ((page = F5_PTR_GET(g_actor_buf256_pages, PoolPage)) != NULL) {
        F5_PTR_SET(g_actor_buf256_pages, void, F5_PTR_GET(page->next, PoolPage));
        heap_free(page);
    }
    heap_free((void *)((u32)g_actor_free_stack));
    heap_free((void *)g_actor_table);
    g_actor_free_stack = 0;
    g_actor_table = 0;
}

void actor_destroy_all_unlocked(void) {

    u16 idx = F5_PTR_GET(g_actor_list_nodes, ActorDestroyAllNode)[1].next;

    while (idx != INVALID_IDX_U16) {
        ActorTaskObj *actor = F5_PTR_GET(F5_PTR_GET(g_actor_list_nodes, ActorDestroyAllNode)[idx].obj, ActorTaskObj);
        if (actor != NULL && actor->lock_cnt == 0) {
            actor_destroy(((u32)F5_PTR_GET(g_actor_list_nodes, ActorDestroyAllNode)[idx].tag << 16) | idx);
        }
        idx = F5_PTR_GET(g_actor_list_nodes, ActorDestroyAllNode)[idx].next;
    }
}

s32 actor_create(s32 callback, s32 init_data, s32 flags, u8 priority) {

    ActorSpawnObj *obj;
    s32 slot_idx;

    if (g_actor_free_top < 0) {
        actor_evict_oldest_unlocked();
    }
    obj = F5_PTR_AT(ActorSpawnObj, g_actor_free_stack, g_actor_free_top--);
    obj->buf = 0;
    obj->pose = 0;
    obj->hob_inst = 0;
    obj->ai_sub = 0;
    obj->fn = callback;
    obj->flags = flags | ACTOR_FLAG_NEW_SPAWN;
    obj->num_handles = 0;
    obj->lock_cnt = 0;
    obj->priority = priority;
    obj->self_handle = actor_list_alloc_node(obj);
    F5_PTR_SET(F5_PTR_GET(g_actor_list_nodes, ActorSpawnNode)[obj->self_handle & ACTOR_HANDLE_IDX_MASK].obj, ActorSpawnObj, obj);
    actor_list_add(0, obj);
    slot_idx = obj->self_handle & ACTOR_HANDLE_IDX_MASK;
    ((u16 *)F5_PTR_GET(g_actor_new_spawn_queue, void))[g_actor_new_spawn_count++] = slot_idx;
    actor_buf_alloc(obj);
    actor_send_msg(obj->self_handle, ACTOR_MSG_INIT, init_data);
    return obj->self_handle;
}


void *actor_get_entry(u32 actor_handle)
{

    short idx_val;
    if ((actor_handle >> 16) == F5_PTR_GET(g_actor_list_nodes, ActorLookupNode)[actor_handle & ACTOR_HANDLE_IDX_MASK].gen)
    {
        idx_val = actor_handle & ACTOR_HANDLE_IDX_MASK;
        return F5_PTR_GET(F5_PTR_GET(g_actor_list_nodes, ActorLookupNode)[idx_val].obj, void);
    }
    return (void *) 0;
}

u32 actor_get_pose(u32 actor_handle)
{

    u32 idx = actor_handle & ACTOR_HANDLE_IDX_MASK;
    if ((actor_handle >> 16) == F5_PTR_GET(g_actor_list_nodes, TableEntry)[idx].gen)
    {
        NodeInner *p = F5_PTR_GET(F5_PTR_GET(g_actor_list_nodes, TableEntry)[(short) ((s32) idx)].obj, NodeInner);
        if (p != ((void *) 0))
        {
            return (u32)p->pose;
        }
    }
    return 0;
}

void actor_translate_scaled(ActorTransEntry *move_entry, f32 *velocity, f32 scale) {

    f32 start_pos[3];
    f32 end_pos[3];
    f32 new_x;
    ActorTransVec3 *pos;
    ActorHobSector *hob;

    pos = F5_PTR_GET(move_entry->pose, ActorTransVec3);
    if (g_is_indoor_sector_level == 0) {
        pos->pos_x += velocity[0] * scale;
        pos->pos_y += velocity[1] * scale;
        pos->pos_z += velocity[2] * scale;
        return;
    }
    start_pos[0] = pos->pos_x;
    start_pos[1] = pos->pos_y - 1.0f;
    start_pos[2] = pos->pos_z;
    new_x = pos->pos_x + (velocity[0] * scale);
    pos->pos_x = new_x;
    pos->pos_y += velocity[1] * scale;
    hob = F5_PTR_GET(move_entry->hob_inst, ActorHobSector);
    pos->pos_z += velocity[2] * scale;
    if (hob != NULL) {
        end_pos[0] = new_x;
        end_pos[1] = pos->pos_y - 1.0f;
        end_pos[2] = pos->pos_z;
        sector_coll_slide_move(hob->sector_id, start_pos, end_pos, &hob->sector_id, 0, 0, 1);
    }
}

void actor_integrate_vel(ActorVelEntry *move_entry, f32 delta_time) {

    f32 start_pos[3];
    f32 end_pos[3];
    f32 new_x;
    ActorVelPose *pose;
    ActorHobSector *hob;
    ActorVelVec *vel;
    pose = F5_PTR_GET(move_entry->pose, ActorVelPose);
    vel = (ActorVelVec *)&pose->vel_x;
    if (g_is_indoor_sector_level == 0) {
        pose->pos_x = (f32) (pose->pos_x + (pose->vel_x * delta_time));
        pose->pos_y = (f32) (pose->pos_y + (vel->vel_y * delta_time));
        pose->pos_z = (f32) (pose->pos_z + (vel->vel_z * delta_time));
        return;
    }
    start_pos[0] = pose->pos_x;
    start_pos[1] = pose->pos_y - 1.0f;
    start_pos[2] = pose->pos_z;
    new_x = pose->pos_x + (pose->vel_x * delta_time);
    pose->pos_x = new_x;
    pose->pos_y = (f32) (pose->pos_y + (vel->vel_y * delta_time));
    hob = F5_PTR_GET(move_entry->hob_inst, ActorHobSector);
    pose->pos_z = (f32) (pose->pos_z + (vel->vel_z * delta_time));
    if (hob != NULL) {
        end_pos[0] = new_x;
        end_pos[1] = pose->pos_y - 1.0f;
        end_pos[2] = pose->pos_z;
        sector_coll_slide_move(hob->sector_id, start_pos, end_pos, &hob->sector_id, 0, 0, 1);
    }
}

static inline s32 find_node(u32 idx, u32 *next_index) {

    ActorIterNode *tbl = F5_PTR_GET(((ActorIterMgr *)&g_actor_list_nodes)->entries, ActorIterNode);
    if (idx != INVALID_IDX_U16) {
        do {
            if (tbl[idx].obj != 0) {
                if (next_index != NULL) {
                    *next_index = tbl[idx].next;
                }
                return ((ActorIterObj *)F5_PTR_GET(((ActorIterMgr *)&g_actor_list_nodes)->entries, ActorIterNode)[idx].obj)->self_handle;
            }
            idx = tbl[idx].next;
        } while (idx != INVALID_IDX_U16);
    }
    return INVALID_IDX_U16;
}

s32 actor_list_iter_begin(u32 list_handle, u32 *next_index) {

    u32 idx = list_handle & ACTOR_HANDLE_IDX_MASK;
    if ((list_handle >> 16) == F5_PTR_GET(((ActorIterMgr *)&g_actor_list_nodes)->entries, ActorIterNode)[idx].gen) {
        return find_node(idx, next_index);
    }
    return INVALID_IDX_U16;
}

s32 actor_list_iter_next(u32 *iterator) {

    u32 idx = F5_U32_LO16(iterator);
    ActorNextIterNode *tbl;

    if (idx != INVALID_IDX_U16) {
        tbl = F5_PTR_GET(g_actor_list_nodes, ActorNextIterNode);
        do {
            if (tbl[idx].obj != 0) {
                *iterator = tbl[idx].next_idx;
                return ((ActorNextIterObj *)tbl[idx].obj)->self_handle;
            }
            idx = tbl[idx].next_idx;
        } while (idx != INVALID_IDX_U16);
    }
    return INVALID_IDX_U16;
}

u32 actor_list_pose_iter_begin(u32 list_handle, u32 *next_index)
{

    u32 idx = list_handle & ACTOR_HANDLE_IDX_MASK;
    ActorPoseBeginNode *tbl = F5_PTR_GET(g_actor_list_nodes, ActorPoseBeginNode);
    if ((list_handle >> 16) == tbl[idx].gen)
    {
        u32 cur = idx;
        if (INVALID_IDX_U16 != cur)
        {
            ActorPoseBeginNode *t = tbl;
            tbl = t;
            do
            {
                ActorPoseBeginObj *p = (ActorPoseBeginObj *) tbl[cur].obj;
                if ((p != ((void *) 0)) && (p->pose != 0))
                {
                    if (next_index != ((void *) 0))
                    {
                        *next_index = t[cur].next_idx;
                    }
                    return p->pose;
                }
                cur = t[cur].next_idx;
            }
            while (cur != INVALID_IDX_U16);
        }
    }
    return 0;
}

u32 actor_list_pose_iter_next(u32 *iterator) {

    u32 idx = F5_U32_LO16(iterator);
    ActorPoseNextNode *tbl;

    if (idx != INVALID_IDX_U16) {
        tbl = F5_PTR_GET(g_actor_list_nodes, ActorPoseNextNode);
        do {
            if (tbl[idx].obj != 0) {
                u32 ret = ((NodeInner *)tbl[idx].obj)->pose;
                if (ret != 0) {
                    *iterator = tbl[idx].next_idx;
                    return ret;
                }
            }
            idx = tbl[idx].next_idx;
        } while (idx != INVALID_IDX_U16);
    }
    return 0;
}
