/* BFN sector queue/portal routines, transliterated from the retail MIPS
 * bodies.  Guest tables are bound by data_symbols.S to the BFN addresses. */
#include "pc_guestmem.h"

#include <math.h>
#include <stdint.h>
#include <string.h>

#define SECTOR_QUEUE_MAX_SLOTS       64
#define SECTOR_QUEUE_SLOT_MASK       0x7Fu
#define SECTOR_PORTAL_INDEX_MASK     0xFFFFu
#define SECTOR_PORTAL_SECTOR_MASK    0xFFFu
#define SECTOR_PORTAL_FLAG_INVERT    0x40000000u
#define SECTOR_PORTAL_FLAG_NO_OUT    0x10000000u
#define SECTOR_PORTAL_VERT_IDX_MASK  0x7FFF
#define SECTOR_PORTAL_HDR_WORDS      3
#define BFN_WORLD_PORTAL_SCALE_VA    0x40060068u

/* Guest sector portal-build context passed to sector_portal_chain_build (32-bit guest VAs). */
typedef struct SectorPortalBuildCtx {
    /* 0x00 */ uint32_t pad_00[2];
    /* 0x08 */ uint32_t norms_va;
    /* 0x0C */ uint32_t pad_0c[2];
    /* 0x14 */ uint32_t portals_va;
    /* 0x18 */ uint32_t links_va;
    /* 0x1C */ uint32_t depth_va;
} SectorPortalBuildCtx;

extern uint64_t g_world_portal_slot_mask;
extern uint32_t g_world_portal_queue_keys[];
extern float g_world_portal_queue_dist_sq[];
extern uint64_t g_world_portal_mask_a[];
extern uint64_t g_world_portal_mask_b[];
extern uint64_t g_world_portal_out_masks[];
extern float g_world_proj_cot_y;
extern float g_world_proj_aspect_scale;

static uint32_t bfn_u32(const void *p)
{
    uint32_t v;
    memcpy(&v, p, sizeof(v));
    return v;
}

static float bfn_f32_from_bits(uint32_t b)
{
    float f;
    memcpy(&f, &b, sizeof(f));
    return f;
}

static uint32_t bfn_bits_from_f32(float f)
{
    uint32_t b;
    memcpy(&b, &f, sizeof(b));
    return b;
}

int32_t sector_queue_slot_alloc(void)
{
    uint64_t mask = g_world_portal_slot_mask;
    uint64_t bit = 1ULL;
    int32_t slot = 0;
    for (;;) {
        if ((mask & bit) == 0)
            break;
        slot++;
        bit <<= 1;
        if (bit == 0)
            return SECTOR_QUEUE_MAX_SLOTS;
    }
    g_world_portal_slot_mask = mask | bit;
    return slot;
}

int32_t sector_queue_slot_remove(int32_t slot)
{
    uint64_t mask = g_world_portal_slot_mask;
    uint64_t clearBit;
    int32_t k;
    if (slot == SECTOR_QUEUE_MAX_SLOTS)
        return mask == 0;
    clearBit = ~(1ULL << (slot & 63));
    mask &= clearBit;
    if (mask == 0)
        return 1;
    g_world_portal_slot_mask = mask;
    for (k = 0; k < SECTOR_QUEUE_MAX_SLOTS; k++) {
        if (mask & (1ULL << k))
            g_world_portal_mask_a[k] &= clearBit;
        /* The retail body writes the original out_masks value back; it does
         * not clear this second table. */
    }
    return 0;
}

int32_t sector_queue_best_slot_pick(int32_t queueCount)
{
    int32_t bestAnyPop = SECTOR_QUEUE_MAX_SLOTS + 1;
    int32_t bestDisjointPop = SECTOR_QUEUE_MAX_SLOTS + 1;
    int32_t bestAnyIdx = 0;
    int32_t bestDisjointIdx = 0;
    int32_t i;
    for (i = 0; i < queueCount; i++) {
        uint32_t entry = g_world_portal_queue_keys[i];
        uint32_t slotIdx = entry & SECTOR_PORTAL_INDEX_MASK;
        uint64_t depMask = g_world_portal_mask_a[slotIdx];
        uint64_t maskB;
        int32_t pop;
        if (depMask == 0)
            return i;
        maskB = g_world_portal_mask_b[slotIdx];
        pop = __builtin_popcountll(depMask);
        if (pop < bestAnyPop) {
            bestAnyPop = pop;
            bestAnyIdx = i;
        }
        if ((maskB & depMask) == 0 && pop < bestDisjointPop) {
            bestDisjointPop = pop;
            bestDisjointIdx = i;
        }
    }
    return bestDisjointPop != (SECTOR_QUEUE_MAX_SLOTS + 1) ? bestDisjointIdx : bestAnyIdx;
}

void sector_queue_link_propagate(uint32_t srcSec, int32_t queueCount, int32_t slot)
{
    uint64_t maskBSrc = g_world_portal_mask_b[slot];
    uint64_t maskASrc = g_world_portal_mask_a[slot];
    uint64_t bOnly = ~maskASrc & maskBSrc;
    uint64_t bAndA = maskASrc & maskBSrc;
    uint64_t bitSrc = 1ULL << (slot & 63);
    int32_t i;
    for (i = 0; i < queueCount; i++) {
        uint32_t entry = g_world_portal_queue_keys[i];
        uint32_t slotIdx = entry & SECTOR_PORTAL_INDEX_MASK;
        uint64_t bitEntry = 1ULL << (entry & 63);
        uint64_t maskBEntry = g_world_portal_mask_b[slotIdx];
        uint64_t maskAEntry = g_world_portal_mask_a[slotIdx];
        if ((entry >> 16) == srcSec)
            continue;
        if (maskBSrc != 0) {
            if (bOnly & bitEntry) {
                maskBEntry |= bAndA;
                maskAEntry |= bAndA;
            }
            if (bAndA & bitEntry) {
                maskBEntry |= bOnly;
                maskAEntry &= ~bOnly;
            }
            g_world_portal_mask_b[slotIdx] = maskBEntry;
            g_world_portal_mask_a[slotIdx] = maskAEntry;
        }
        if ((maskASrc & bitEntry) && (maskAEntry & bitSrc)) {
            if (!(maskBEntry & bitSrc))
                maskAEntry &= ~bitSrc;
            if (!(maskBSrc & bitEntry))
                maskASrc &= ~bitEntry;
            if ((maskAEntry & bitSrc) && (maskASrc & bitEntry)) {
                maskASrc &= ~bitEntry;
                maskAEntry &= ~bitSrc;
            }
            g_world_portal_mask_a[slotIdx] = maskAEntry;
        }
    }
    g_world_portal_mask_a[slot] = maskASrc;
}

/* BFN's distance relaxation uses the queue keys (0x400604f0), distance table
 * (+0x100), mask_a (+0x200) and mask_b (+0x400).  The loop count is the packed
 * queue count; entries from the source sector are skipped. */
void sector_queue_distance_relax(int32_t targetSec, uint32_t packedKey, int32_t isFront)
{
    uint32_t srcSec = packedKey >> 16;
    uint32_t srcSlot = packedKey & SECTOR_QUEUE_SLOT_MASK;
    int32_t queueCount = (int32_t)((packedKey >> 8) & SECTOR_QUEUE_SLOT_MASK);
    float srcDist = g_world_portal_queue_dist_sq[srcSlot];
    uint64_t maskBSrc = g_world_portal_mask_b[srcSlot];
    uint64_t maskASrc = g_world_portal_mask_a[srcSlot];
    uint64_t bitSrc = 1ULL << srcSlot;
    int32_t i;
    for (i = 0; i < queueCount; i++) {
        uint32_t entry = g_world_portal_queue_keys[i];
        uint32_t entrySec = entry >> 16;
        uint32_t slotIdx = entry & SECTOR_PORTAL_INDEX_MASK;
        uint64_t bitEntry = 1ULL << (entry & 63);
        uint64_t maskBEntry, maskAEntry;
        float entryDist;
        if (entrySec == srcSec)
            continue;
        entryDist = g_world_portal_queue_dist_sq[slotIdx];
        maskBEntry = g_world_portal_mask_b[slotIdx];
        maskAEntry = g_world_portal_mask_a[slotIdx];
        if (entrySec != (uint32_t)targetSec) {
            if (srcDist < entryDist) {
                if (!(maskBEntry & bitSrc))
                    maskAEntry |= bitSrc;
                if (!(maskBSrc & bitEntry))
                    maskASrc &= ~bitEntry;
            } else {
                if (!(maskBSrc & bitEntry))
                    maskASrc |= bitEntry;
                if (!(maskBEntry & bitSrc))
                    maskAEntry &= ~bitSrc;
            }
            g_world_portal_mask_a[slotIdx] = maskAEntry;
        } else if (isFront != 0) {
            uint64_t maskANew = maskAEntry | bitSrc;
            uint64_t maskBSrcNew = maskBSrc | bitEntry;
            uint64_t maskBNew = maskBEntry | bitSrc;
            uint64_t overlap = ~maskANew & maskBNew & ~maskBSrcNew;
            maskASrc = (maskASrc & ~bitEntry) & ~overlap;
            maskBSrc = maskBSrcNew | overlap;
            g_world_portal_mask_a[slotIdx] = maskANew;
            g_world_portal_mask_b[slotIdx] = maskBNew;
        } else {
            uint64_t maskANew = maskAEntry & ~bitSrc;
            uint64_t maskBSrcNew = maskBSrc | bitEntry;
            uint64_t maskBNew = maskBEntry | bitSrc;
            uint64_t overlap = maskANew & maskBNew & ~maskBSrcNew;
            maskASrc = (maskASrc | bitEntry) | overlap;
            maskBSrc = maskBSrcNew | overlap;
            g_world_portal_mask_a[slotIdx] = maskANew;
            g_world_portal_mask_b[slotIdx] = maskBNew;
        }
    }
    g_world_portal_mask_a[srcSlot] = maskASrc;
    g_world_portal_mask_b[srcSlot] = maskBSrc;
}

void sector_portal_chain_build(void *portalCtxPtr, uint16_t portalIdx,
                               int32_t pvsBitsVa, uint32_t packedKey)
{
    const SectorPortalBuildCtx *portalCtx = (const SectorPortalBuildCtx *)portalCtxPtr;
    uint32_t *links = (uint32_t *)pc_guest_ptr(portalCtx->links_va);
    uint16_t *portals = (uint16_t *)pc_guest_ptr(portalCtx->portals_va);
    int16_t *norms = (int16_t *)pc_guest_ptr(portalCtx->norms_va);
    int16_t *depth = (int16_t *)pc_guest_ptr(portalCtx->depth_va);
    const uint8_t *pvs = pvsBitsVa ? (const uint8_t *)pc_guest_cptr((uint32_t)pvsBitsVa) : NULL;
    uint32_t scaleVa = bfn_u32(pc_guest_cptr(BFN_WORLD_PORTAL_SCALE_VA));
    const float *scale = (const float *)pc_guest_cptr(scaleVa);
    uint32_t *linkCur = links + portalIdx;
    uint64_t maskOut = 0;
    uint64_t bit = 1;
    uint32_t link;
    do {
        uint32_t nextSec, normIdx, isFront;
        int16_t cached;
        link = *linkCur++;
        nextSec = (link >> 16) & SECTOR_PORTAL_SECTOR_MASK;
        isFront = 0;
        if (pvs && (pvs[nextSec >> 3] & (uint8_t)(1u << (nextSec & 7))) != 0) {
            uint16_t *portal = portals + (link & SECTOR_PORTAL_INDEX_MASK);
            normIdx = portal[1];
            cached = depth[normIdx];
            if (cached == 0) {
                float x = (float)norms[normIdx * 3 + 0] * scale[0];
                float y = (float)norms[normIdx * 3 + 1] * scale[1];
                float z = (float)norms[normIdx * 3 + 2] * scale[2];
                cached = (int16_t)lrintf((x + y + z) * 0.03125f);
                depth[normIdx] = cached;
            }
            isFront = (uint32_t)((int16_t)portal[2] < cached);
            if (link & SECTOR_PORTAL_FLAG_INVERT)
                isFront ^= 1u;
            if (isFront && !(link & SECTOR_PORTAL_FLAG_NO_OUT))
                maskOut |= bit;
        }
        sector_queue_distance_relax((int32_t)nextSec, packedKey, (int32_t)isFront);
        bit <<= 1;
    } while ((int32_t)link >= 0);
    g_world_portal_out_masks[packedKey & SECTOR_QUEUE_SLOT_MASK] = maskOut;
}


int32_t sector_portal_in_frustum(const int16_t *verts, const float *frustumMtx,
                                 const uint16_t *portal, float *outBounds)
{
    const float *mtx = frustumMtx;
    const float cone = 1.0f;                      /* 0x41022378 */
    volatile float minX = cone;                   /* min projected x */
    volatile float minY = cone;                   /* min projected y */
    volatile float maxX = -cone;                  /* max projected x */
    volatile float maxY = -cone;                  /* max projected y */
    const float vertScale = 0.00390625f;          /* 0x41022370 (1/256) */
    const float nearEps = 9.999999747378752e-06f; /* 0x41022374 */
    const float aspect = g_world_proj_aspect_scale;
    const float focal = g_world_proj_cot_y;
    const int16_t *vertCursor = (const int16_t *)&portal[SECTOR_PORTAL_HDR_WORDS];
    /* Frustum 3x3 rotation + translation rows held in volatile locals for exact MIPS rounding */
    volatile float rot00 = mtx[0], rot01 = mtx[1], rot02 = mtx[2];
    volatile float rot10 = mtx[3], rot11 = mtx[4], rot12 = mtx[5];
    volatile float rot20 = mtx[6], rot21 = mtx[7], rot22 = mtx[8];
    volatile float transX = mtx[9], transY = mtx[10], transZ = mtx[11];

    int32_t vertWord = 0;                         /* current signed vertex index word (bit 15 = end) */
    int32_t clipState = 0;                        /* 0 = first vertex, >0 = walking, <0 = closing edge */
    int32_t curInFront = 0;                       /* 1 if current vertex is in front of near plane */
    int32_t prevInFront = 0;                      /* 1 if previous vertex was in front of near plane */
    int32_t firstInFront = 0;                     /* 1 if first vertex was in front of near plane */
    int32_t isClippedVert = 0;                    /* -1 when projecting an interpolated near-plane vertex */
    uint32_t bitsX = 0, bitsY = 0, bitsZ = 0;
    uint32_t prevX = 0, prevY = 0, prevZ = 0;
    uint32_t firstX = 0, firstY = 0, firstZ = 0;
    volatile float curX = 0, curY = 0, curZ = 0;
    volatile float projZ = 0;                     /* divisor for perspective projection (curZ or nearEps) */

vertex_fetch: /* .L_41022458 */
    vertWord = *vertCursor++;
    {
        const int16_t *v = &verts[(vertWord & SECTOR_PORTAL_VERT_IDX_MASK) * 3];
        volatile float vx = (float)v[0] * vertScale;
        volatile float vy = (float)v[1] * vertScale;
        volatile float vz = (float)v[2] * vertScale;
        volatile float dotAcc = rot00 * vx;
        volatile float dotTerm = rot01 * vy;
        dotAcc += dotTerm;
        dotTerm = rot02 * vz;
        dotAcc += dotTerm;
        curX = dotAcc;
        curX += transX;
        dotAcc = rot10 * vx;
        dotTerm = rot11 * vy;
        dotAcc += dotTerm;
        dotTerm = rot12 * vz;
        dotAcc += dotTerm;
        curY = dotAcc;
        curY += transY;
        dotAcc = rot20 * vx;
        dotTerm = rot21 * vy;
        dotAcc += dotTerm;
        dotTerm = rot22 * vz;
        dotAcc += dotTerm;
        curZ = dotAcc;
        curZ += transZ;
    }
    bitsX = bfn_bits_from_f32(curX);
    bitsY = bfn_bits_from_f32(curY);
    bitsZ = bfn_bits_from_f32(curZ);
    curInFront = 0;
    isClippedVert = 0; /* bc1t delay slot executes on both paths */
    projZ = curZ;
    if (curZ <= nearEps)
        goto near_handling;
    curInFront = 1;

project_update: /* .L_41022514 */
    {
        volatile float invZ = focal / projZ;
        volatile float projX = curX * invZ;
        projX *= aspect;
        volatile float projY = curY * invZ;
        if (projX < minX)
            minX = projX;
        if (projY < minY)
            minY = projY;
        /* bc1fl (branch-likely): the mov.s delay slot executes only
         * when the branch is TAKEN (projX > maxX), so maxX/maxY are MAX
         * trackers. (Phase-4e harness caught the inverted reading.) */
        if (projX > maxX)
            maxX = projX;
        if (projY > maxY)
            maxY = projY;
    }
    if (clipState < 0)
        goto verdict;
    if (isClippedVert != 0)
        goto prev_bookkeeping;

near_handling: /* .L_41022578 */
    if (clipState == 0) {
        clipState = 1;
        firstInFront = curInFront;
        firstX = bitsX;
        firstY = bitsY;
        firstZ = bitsZ;
        goto prev_bookkeeping;
    }
    clipState++;
    if (curInFront == prevInFront)
        goto prev_bookkeeping;
    /* fallthrough to interpolation with prev/current bit patterns */

interpolate: /* .L_41022588 */
    {
        volatile float curZf = bfn_f32_from_bits(bitsZ);
        volatile float curYf = bfn_f32_from_bits(bitsY);
        volatile float curXf = bfn_f32_from_bits(bitsX);
        volatile float prevZf = bfn_f32_from_bits(prevZ);
        volatile float prevYf = bfn_f32_from_bits(prevY);
        volatile float prevXf = bfn_f32_from_bits(prevX);
        volatile float deltaZ = curZf - prevZf;
        volatile float nearDist = prevZf - nearEps;
        nearDist = -nearDist;
        volatile float interpT = nearDist / deltaZ; /* ASM: div.s $f1, $f0, $f1 */
        volatile float interpX = curXf - prevXf;
        volatile float interpY = curYf - prevYf;
        interpX *= interpT;
        interpY *= interpT;
        interpX += prevXf;
        interpY += prevYf;
        curX = interpX;
        curY = interpY;
        projZ = nearEps;
    }
    isClippedVert = -1;
    goto project_update;

prev_bookkeeping: /* .L_410225e4 */
    prevInFront = curInFront;
    prevX = bitsX;
    prevY = bitsY;
    prevZ = bitsZ;
    if (vertWord >= 0)
        goto vertex_fetch;
    if (firstInFront == curInFront)
        goto verdict;
    bitsX = firstX;
    bitsY = firstY;
    bitsZ = firstZ;
    clipState = -1;
    goto interpolate;

verdict: /* .L_41022614 */
    if (maxY <= -cone)
        return 0;
    if (!(minY < cone))
        return 0;
    if (maxX <= -cone)
        return 0;
    if (!(minY < cone))
        return 0;
    outBounds[0] = minX;
    outBounds[1] = maxX;
    outBounds[2] = minY;
    outBounds[3] = maxY;
    return 1;
}

