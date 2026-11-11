#include "MemoryManager.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>

MemoryManager::MemoryManager(uint32_t maxMemory, uint32_t frameSize)
    : maxMemory(maxMemory), frameSize(frameSize) {
  // Pre-implemented constructor: allocate and initialize physical frame table
  totalFrames = (frameSize > 0) ? static_cast<int>(maxMemory / frameSize) : 0;
  frames.resize(totalFrames);
  for (int i = 0; i < totalFrames; i++) {
    frames[i].frameId = i;
    frames[i].pid = -1;
    frames[i].pageNum = -1;
    frames[i].loadedAt = 0;
    frames[i].lastUsed = 0;
    frames[i].isDirty = false;
  }
}

void MemoryManager::resetBackingStore() {
  // Pre-implemented helper: truncate backing store file upon system initialize
  std::lock_guard<std::mutex> lock(mtx);
  std::ofstream out(backingStoreFile, std::ios::trunc);
}

int MemoryManager::getTotalFrames() const {
  return totalFrames;
}

int MemoryManager::getUsedFrames() const {
  std::lock_guard<std::mutex> lock(mtx);
  int count = 0;
  for (const auto &f : frames) {
    if (f.pid != -1)
      count++;
  }
  return count;
}

uint64_t MemoryManager::getPagedIn() const {
  return numPagedIn.load();
}

uint64_t MemoryManager::getPagedOut() const {
  return numPagedOut.load();
}

std::unordered_map<int, uint32_t> MemoryManager::getActiveProcessSizes() const {
  std::lock_guard<std::mutex> lock(mtx);
  return processSizes;
}

void MemoryManager::allocateProcess(int pid, uint32_t memSize) {
  // =========================================================================
  // TODO [Role 4]: Register Process in Memory Manager
  // =========================================================================
  // PARAMETERS:
  //  - pid: Unique process ID
  //  - memSize: Process virtual memory size in bytes (power of 2, >= 64)
  //
  // INSTRUCTIONS:
  //  1. Lock mutex (mtx) for thread-safety.
  //  2. Record process memory size: processSizes[pid] = memSize.
  //  3. Calculate page count: pages = (memSize + frameSize - 1) / frameSize.
  //  4. Initialize page table entries: for page 0 to pages-1:
  //     - frameId = -1 (not resident)
  //     - inBacking = false (not in backing store yet)
  // =========================================================================
  std::lock_guard<std::mutex> lock(mtx);
  processSizes[pid] = memSize;
  // Template stub: initialize pageTables[pid]
}

void MemoryManager::deallocateProcess(int pid) {
  // =========================================================================
  // TODO [Role 4]: Deallocate Process Memory & Free Frames
  // =========================================================================
  // PARAMETERS:
  //  - pid: Unique process ID of finished or crashed process
  //
  // INSTRUCTIONS:
  //  1. Lock mutex (mtx) for thread-safety.
  //  2. Iterate over all physical frames in frames:
  //     - If frames[i].pid == pid, mark frame as free:
  //       frames[i].pid = -1; frames[i].pageNum = -1; frames[i].isDirty = false;
  //  3. Remove process from pageTables and processSizes maps:
  //     pageTables.erase(pid);
  //     processSizes.erase(pid);
  // =========================================================================
  std::lock_guard<std::mutex> lock(mtx);
  processSizes.erase(pid);
  // Template stub: free frames and clean page table
}

int MemoryManager::getFreeFrame(uint64_t currentTick) {
  // =========================================================================
  // TODO [Role 4]: FIFO Frame Allocation / Eviction Policy
  // =========================================================================
  // PARAMETERS:
  //  - currentTick: Current scheduler CPU cycle
  //
  // RETURN VALUE:
  //  - int: Index of an available physical frame [0, totalFrames-1]
  //
  // INSTRUCTIONS:
  //  1. Check if there is an unallocated frame (pid == -1). If found, return its index.
  //  2. If all frames are occupied, pick a victim frame using FIFO:
  //     - Find the frame with the lowest loadedAt timestamp (earliest brought into RAM).
  //  3. Call evictFrame(victimIndex, currentTick) to write page to backing store.
  //  4. Return victimIndex.
  // =========================================================================
  (void)currentTick;
  for (int i = 0; i < totalFrames; i++) {
    if (frames[i].pid == -1)
      return i;
  }
  // Template stub: implement FIFO eviction
  return 0;
}

void MemoryManager::evictFrame(int frameId, uint64_t currentTick) {
  // =========================================================================
  // TODO [Role 4]: Evict Frame to csopesy-backing-store.txt
  // =========================================================================
  // PARAMETERS:
  //  - frameId: Physical frame index being evicted
  //  - currentTick: Current scheduler CPU cycle
  //
  // INSTRUCTIONS:
  //  1. Save frame data to backing store by calling pageOut(frameId).
  //  2. Mark the evicted page in its process page table:
  //     - pageTables[pid][pageNum].frameId = -1
  //     - pageTables[pid][pageNum].inBacking = true
  //  3. Reset frame metadata (pid = -1, pageNum = -1, isDirty = false).
  // =========================================================================
  (void)frameId;
  (void)currentTick;
  // Template stub: implement frame eviction
}

void MemoryManager::pageIn(int pid, int pageNum, int frameId, uint64_t currentTick) {
  // =========================================================================
  // TODO [Role 4]: Page In from Backing Store / RAM Loading
  // =========================================================================
  // PARAMETERS:
  //  - pid: Process ID
  //  - pageNum: Virtual page index
  //  - frameId: Physical frame destination
  //  - currentTick: Current scheduler CPU cycle
  //
  // INSTRUCTIONS:
  //  1. Increment numPagedIn counter: numPagedIn.fetch_add(1).
  //  2. If page was in backing store, read its data from csopesy-backing-store.txt.
  //  3. Set frame metadata:
  //     - frames[frameId].pid = pid
  //     - frames[frameId].pageNum = pageNum
  //     - frames[frameId].loadedAt = currentTick
  //     - frames[frameId].lastUsed = currentTick
  //  4. Update page table:
  //     - pageTables[pid][pageNum].frameId = frameId
  // =========================================================================
  (void)pid;
  (void)pageNum;
  (void)frameId;
  (void)currentTick;
  // Template stub: implement page in
}

void MemoryManager::pageOut(int frameId) {
  // =========================================================================
  // TODO [Role 4]: Write Evicted Page to csopesy-backing-store.txt
  // =========================================================================
  // PARAMETERS:
  //  - frameId: Physical frame index being persisted
  //
  // INSTRUCTIONS:
  //  1. Increment numPagedOut counter: numPagedOut.fetch_add(1).
  //  2. Append/update the evicted page entry in csopesy-backing-store.txt.
  //     Format per line: "<pid> <pageNum> <word0> <word1> ...\n"
  // =========================================================================
  (void)frameId;
  // Template stub: implement writing page to backing store
}

bool MemoryManager::accessPage(int pid, int pageNum, bool isWrite, uint64_t currentTick) {
  // =========================================================================
  // TODO [Role 4]: Demand Paging Page Access Handler
  // =========================================================================
  // PARAMETERS:
  //  - pid: Process ID requesting memory access
  //  - pageNum: Virtual page index to access (e.g. address / frameSize)
  //  - isWrite: True if operation writes to memory (marks frame dirty)
  //  - currentTick: Current scheduler CPU cycle
  //
  // RETURN VALUE:
  //  - bool: true if page is now resident in a physical frame; false on error
  //
  // INSTRUCTIONS:
  //  1. Lock mutex (mtx) for thread-safety.
  //  2. Check if page is already resident in physical memory (frameId != -1):
  //     - If YES:
  //       * Update lastUsed = currentTick.
  //       * If isWrite is true, mark frame isDirty = true.
  //       * Return true (hit, no fault).
  //  3. If NO (Page Fault):
  //     - Find an available or evicted frame: int fId = getFreeFrame(currentTick).
  //     - Bring page from backing store: pageIn(pid, pageNum, fId, currentTick).
  //     - If isWrite is true, mark frame isDirty = true.
  //     - Return true.
  // =========================================================================
  (void)pid;
  (void)pageNum;
  (void)isWrite;
  (void)currentTick;
  // Template stub: return true so simulation continues until implemented by Role 4
  return true;
}
