#pragma once

#include <cstdint>
#include <cstddef>
#include <vector>
#include <memory>
#include <mutex>
#include <atomic>
#include <bitset>

namespace snakegame {

/**
 * MemoryPool - High-performance custom memory allocator
 * Reduces allocation overhead for frequently allocated/deallocated objects
 */
template<typename T, size_t BlockSize = 1024>
class MemoryPool {
public:
    MemoryPool();
    ~MemoryPool();

    // Non-copyable
    MemoryPool(const MemoryPool&) = delete;
    MemoryPool& operator=(const MemoryPool&) = delete;

    // Allocation
    T* allocate();
    void deallocate(T* ptr);

    // Statistics
    size_t getTotalAllocated() const { return m_totalAllocated; }
    size_t getActiveAllocations() const { return m_activeAllocations; }
    size_t getPoolSize() const { return m_blocks.size() * BlockSize; }

    // Clear all memory
    void clear();

private:
    struct Block {
        alignas(T) char data[BlockSize * sizeof(T)];
        std::bitset<BlockSize> used;
        size_t freeCount{BlockSize};
    };

    std::vector<std::unique_ptr<Block>> m_blocks;
    std::mutex m_mutex;
    std::atomic<size_t> m_totalAllocated{0};
    std::atomic<size_t> m_activeAllocations{0};

    Block* findOrCreateFreeBlock();
    T* allocateFromBlock(Block* block);
};

template<typename T, size_t BlockSize>
MemoryPool<T, BlockSize>::MemoryPool() {
    // Pre-allocate first block
    m_blocks.push_back(std::make_unique<Block>());
}

template<typename T, size_t BlockSize>
MemoryPool<T, BlockSize>::~MemoryPool() {
    clear();
}

template<typename T, size_t BlockSize>
T* MemoryPool<T, BlockSize>::allocate() {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    Block* block = findOrCreateFreeBlock();
    if (!block) {
        return nullptr;
    }

    T* ptr = allocateFromBlock(block);
    if (ptr) {
        m_totalAllocated++;
        m_activeAllocations++;
    }
    
    return ptr;
}

template<typename T, size_t BlockSize>
void MemoryPool<T, BlockSize>::deallocate(T* ptr) {
    if (!ptr) {
        return;
    }

    std::lock_guard<std::mutex> lock(m_mutex);

    for (auto& block : m_blocks) {
        T* blockStart = reinterpret_cast<T*>(block->data);
        T* blockEnd = blockStart + BlockSize;
        
        if (ptr >= blockStart && ptr < blockEnd) {
            size_t index = ptr - blockStart;
            if (block->used.test(index)) {
                block->used.reset(index);
                block->freeCount++;
                m_activeAllocations--;
                
                // Call destructor
                ptr->~T();
                return;
            }
        }
    }
}

template<typename T, size_t BlockSize>
void MemoryPool<T, BlockSize>::clear() {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    for (auto& block : m_blocks) {
        for (size_t i = 0; i < BlockSize; ++i) {
            if (block->used.test(i)) {
                T* ptr = reinterpret_cast<T*>(block->data) + i;
                ptr->~T();
            }
        }
    }
    
    m_blocks.clear();
    m_blocks.push_back(std::make_unique<Block>());
    m_totalAllocated = 0;
    m_activeAllocations = 0;
}

template<typename T, size_t BlockSize>
typename MemoryPool<T, BlockSize>::Block* MemoryPool<T, BlockSize>::findOrCreateFreeBlock() {
    for (auto& block : m_blocks) {
        if (block->freeCount > 0) {
            return block.get();
        }
    }

    // Create new block
    m_blocks.push_back(std::make_unique<Block>());
    return m_blocks.back().get();
}

template<typename T, size_t BlockSize>
T* MemoryPool<T, BlockSize>::allocateFromBlock(Block* block) {
    for (size_t i = 0; i < BlockSize; ++i) {
        if (!block->used.test(i)) {
            block->used.set(i);
            block->freeCount--;
            T* ptr = reinterpret_cast<T*>(block->data) + i;
            new (ptr) T();
            return ptr;
        }
    }
    return nullptr;
}

} // namespace snakegame

