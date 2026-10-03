// Reconstructed from the GYFEA4 binary (Metrowerks MSL C alloc.c). Only free() and what it needs is part of the
// game, the rest of the library's allocator was not linked in.
#include <stddef.h>
#include <string.h>

typedef struct SubBlock SubBlock;
typedef struct Block Block;
typedef struct FixSubBlock FixSubBlock;
typedef struct FixBlock FixBlock;

struct Block {
    Block* prev_;
    Block* next_;
    size_t max_size_;
    size_t size_;
};

struct SubBlock {
    size_t size_;
    Block* block_;
    SubBlock* prev_;
    SubBlock* next_;
};

struct FixSubBlock {
    FixBlock* block_;
    FixSubBlock* next_;
};

struct FixBlock {
    FixBlock* prev_;
    FixBlock* next_;
    size_t client_size_;
    FixSubBlock* start_;
    size_t n_allocated_;
};

typedef struct FixStart {
    FixBlock* tail_;
    FixBlock* head_;
} FixStart;

typedef struct __mem_pool_obj {
    Block* start_;
    FixStart fix_start[6];
} __mem_pool_obj;

extern void __sys_free(void*);

#define MAX_FIX_SIZE 0x44

static const size_t fix_pool_sizes[6] = {4, 12, 20, 36, 52, 68};

#define SubBlock_size(ths) ((ths)->size_ & 0xFFFFFFF8)
#define SubBlock_is_free(ths) (!((ths)->size_ & 2))
#define SubBlock_set_free(ths) ((ths)->size_ &= ~2)
#define SubBlock_block(ths) ((Block*) ((size_t) (ths)->block_ & ~1))
#define Block_size(ths) ((ths)->size_ & 0xFFFFFFF8)
#define Block_start(ths) (*(SubBlock**) ((char*) (ths) + Block_size(ths) - 4))
#define Block_first(ths) ((SubBlock*) ((char*) (ths) + 0x10))

static void SubBlock_merge_next(SubBlock* ths, SubBlock** start);

static inline SubBlock* SubBlock_merge_prev(SubBlock* ths, SubBlock** start)
{
    size_t prev_sz;
    SubBlock* prev;
    SubBlock* result;

    if (!(ths->size_ & 4)) {
        prev_sz = ((size_t*) ths)[-1];
        if (prev_sz & 2) {
            result = ths;
        } else {
            prev = (SubBlock*) ((char*) ths - prev_sz);
            prev->size_ = prev->size_ & 7;
            prev->size_ |= (prev_sz + SubBlock_size(ths)) & 0xFFFFFFF8;
            if (SubBlock_is_free(prev)) {
                *(size_t*) ((char*) prev + (prev_sz + SubBlock_size(ths)) - 4) = prev_sz + SubBlock_size(ths);
            }
            if (*start == ths) {
                *start = (*start)->next_;
            }
            ths->next_->prev_ = ths->prev_;
            ths->next_->prev_->next_ = ths->next_;
            result = prev;
        }
    } else {
        result = ths;
    }
    return result;
}

static void Block_link(Block* ths, SubBlock* sb)
{
    SubBlock** st;
    SubBlock* np;
    size_t sz;

    sz = SubBlock_size(sb);
    SubBlock_set_free(sb);
    np = (SubBlock*) ((char*) sb + sz);
    np->size_ &= ~4;
    *(size_t*) ((char*) np - 4) = sz;

    st = &Block_start(ths);
    if (*st != 0) {
        sb->prev_ = (*st)->prev_;
        sb->prev_->next_ = sb;
        sb->next_ = *st;
        (*st)->prev_ = sb;
        *st = sb;
        sb = SubBlock_merge_prev(*st, st);
        *st = sb;
        SubBlock_merge_next(*st, st);
    } else {
        *st = sb;
        sb->prev_ = sb;
        sb->next_ = sb;
    }

    if (ths->max_size_ < SubBlock_size(*st)) {
        ths->max_size_ = SubBlock_size(*st);
    }
}

static void SubBlock_merge_next(SubBlock* ths, SubBlock** start)
{
    int new_var3;
    SubBlock* new_var2;
    SubBlock* next_sub_block;
    SubBlock* new_var;
    SubBlock* nn;
    size_t this_cur_size;

    next_sub_block = (SubBlock*) ((char*) ths + SubBlock_size(ths));
    if (!SubBlock_is_free(next_sub_block)) {
        return;
    }

    this_cur_size = SubBlock_size(ths) + SubBlock_size(next_sub_block);
    new_var = (new_var2 = ths);
    ths->size_ = new_var2->size_ & 7;
    new_var3 = 2;
    new_var->size_ |= this_cur_size & 0xFFFFFFF8;
    if (!(new_var->size_ & new_var3)) {
        *(size_t*) ((char*) new_var2 + this_cur_size - 4) = this_cur_size;
    }
    nn = (SubBlock*) ((char*) new_var2 + this_cur_size);
    if (!(new_var2->size_ & new_var3)) {
        nn->size_ &= ~4;
    } else {
        nn->size_ |= 4;
    }

    if (*start == next_sub_block) {
        *start = (*start)->next_;
    }
    if (*start == next_sub_block) {
        *start = 0;
    }
    next_sub_block->next_->prev_ = next_sub_block->prev_;
    next_sub_block->prev_->next_ = next_sub_block->next_;
}

static inline int Block_empty(Block* ths)
{
    SubBlock* first = Block_first(ths);
    int result = 0;

    if (SubBlock_is_free(first) && SubBlock_size(first) == Block_size(ths) - 0x18) {
        result = 1;
    }
    return result;
}

static void deallocate_from_var_pools(__mem_pool_obj* pool_obj, void* ptr)
{
    SubBlock* sb = (SubBlock*) ((char*) ptr - 8);
    Block* bp = SubBlock_block(sb);
    Block* next;

    Block_link(bp, sb);
    if (Block_empty(bp)) {
        next = bp->next_;
        if (next == bp) {
            next = 0;
        }
        if (pool_obj->start_ == bp) {
            pool_obj->start_ = next;
        }
        if (next != 0) {
            next->prev_ = bp->prev_;
            next->prev_->next_ = next;
        }
        bp->prev_ = bp->next_ = 0;
        __sys_free(bp);
    }
}

static void deallocate_from_fixed_pools(__mem_pool_obj* pool_obj, void* ptr, size_t size)
{
    int i;
    FixSubBlock* fsb;
    FixBlock* fb;
    FixStart* fs;

    i = 0;
    while (size > fix_pool_sizes[i]) {
        ++i;
    }
    fs = &pool_obj->fix_start[i];
    fsb = (FixSubBlock*) ((char*) ptr - 4);
    fb = fsb->block_;

    if (fb->start_ == 0 && fs->head_ != fb) {
        if (fs->tail_ == fb) {
            fs->head_ = fs->head_->prev_;
            fs->tail_ = fs->tail_->prev_;
        } else {
            fb->prev_->next_ = fb->next_;
            fb->next_->prev_ = fb->prev_;
            fb->next_ = fs->head_;
            fb->prev_ = fb->next_->prev_;
            fb->prev_->next_ = fb;
            fb->next_->prev_ = fb;
            fs->head_ = fb;
        }
    }

    fsb->next_ = fb->start_;
    fb->start_ = fsb;
    if (--fb->n_allocated_ == 0) {
        if (fs->head_ == fb) {
            fs->head_ = fb->next_;
        }
        if (fs->tail_ == fb) {
            fs->tail_ = fb->prev_;
        }
        fb->prev_->next_ = fb->next_;
        fb->next_->prev_ = fb->prev_;
        if (fs->head_ == fb) {
            fs->head_ = 0;
        }
        if (fs->tail_ == fb) {
            fs->tail_ = 0;
        }
        deallocate_from_var_pools(pool_obj, fb);
    }
}

static __mem_pool_obj* get_malloc_pool(void)
{
    static __mem_pool_obj protopool;
    static unsigned char init = 0;

    if (!init) {
        memset(&protopool, 0, sizeof(__mem_pool_obj));
        init = 1;
    }
    return &protopool;
}

void free(void* ptr)
{
    __mem_pool_obj* pool_obj = get_malloc_pool();
    size_t size;

    if (ptr == 0) {
        return;
    }
    size = !((size_t) ((FixSubBlock*) ((char*) ptr - 4))->block_ & 1)
               ? ((FixSubBlock*) ((char*) ptr - 4))->block_->client_size_
               : (((SubBlock*) ((char*) ptr - 8))->size_ & 0xFFFFFFF8) - 8;
    if (size <= MAX_FIX_SIZE) {
        deallocate_from_fixed_pools(pool_obj, ptr, size);
    } else {
        deallocate_from_var_pools(pool_obj, ptr);
    }
}
