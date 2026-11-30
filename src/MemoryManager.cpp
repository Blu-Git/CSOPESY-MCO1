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
  int pages = (frameSize > 0) ? static_cast<int>((memSize + frameSize - 1) / frameSize) : 0;

  auto &processPageTable = pageTables[pid];
  processPageTable.clear();
  for (int p = 0; p < pages; p++) {
    PageTableEntry entry;
    entry.frameId = -1;
    entry.inBacking = false;
    processPageTable[p] = entry;
  } 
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
  for (auto &f : frames) {
    if (f.pid == pid) {
      f.pid = -1;
      f.pageNum = -1;
      f.isDirty = false;
    }
  }

  pageTables.erase(pid);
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

  if (totalFrames <= 0) {
    return -1;
  }

  for (int i = 0; i < totalFrames; i++) {
    if (frames[i].pid == -1)
      return i;
  }

  int victimIndex = 0;
  uint64_t earliestLoadedAt = frames[0].loadedAt;
  for (int i = 1; i < totalFrames; i++) {
    if (frames[i].loadedAt < earliestLoadedAt) {
      earliestLoadedAt = frames[i].loadedAt;
      victimIndex = i;
    }
  }

  evictFrame(victimIndex, currentTick);
  return victimIndex;
  // Template stub: implement FIFO eviction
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

  if (frameId < 0 || frameId >= totalFrames) {
    return;
  }

  int pid = frames[frameId].pid;
  int pageNum = frames[frameId].pageNum;
  if (pid == -1 || pageNum < 0) {
    return;
  }

  pageOut(frameId);

  auto pageTableIterator = pageTables.find(pid);
  if (pageTableIterator != pageTables.end()) {
    auto pageIterator = pageTableIterator->second.find(pageNum);
    if (pageIterator != pageTableIterator->second.end()) {
      pageIterator->second.frameId = -1;
      pageIterator->second.inBacking = true;
    }
  }

  frames[frameId].pid = -1;
  frames[frameId].pageNum = -1;
  frames[frameId].isDirty = false;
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

  if (frameId < 0 || frameId >= totalFrames) {
    return;
  }

  numPagedIn.fetch_add(1);

  bool wasInBacking = false;
  auto ptIt = pageTables.find(pid);
  if (ptIt != pageTables.end()) {
    auto pageIt = ptIt->second.find(pageNum);
    if (pageIt != ptIt->second.end()) {
      wasInBacking = pageIt->second.inBacking;
    }
  }

  if (wasInBacking) {
    std::ifstream in(backingStoreFile);
    std::string line;
    while (std::getline(in, line)) {
      std::istringstream iss(line);
      int filePid = -1;
      int filePage = -1;
      if (iss >> filePid >> filePage && filePid == pid && filePage == pageNum) {
        std::string word;
        while (iss >> word) {
        }
      }
    }
  }

  frames[frameId].pid = pid;
  frames[frameId].pageNum = pageNum;
  frames[frameId].loadedAt = currentTick;
  frames[frameId].lastUsed = currentTick;
  frames[frameId].isDirty = false;

  pageTables[pid][pageNum].frameId = frameId;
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

  if (frameId < 0 || frameId >= totalFrames) {
    return;
  }

  numPagedOut.fetch_add(1);

  int pid = frames[frameId].pid;
  int pageNum = frames[frameId].pageNum;

  std::vector<std::string> existingLines;
  bool updated = false;

  {
    std::ifstream in(backingStoreFile);
    std::string line;
    while (std::getline(in, line)) {
      std::istringstream iss(line);
      int linePid = -1;
      int linePage = -1;
      if ((iss >> linePid >> linePage) && linePid == pid && linePage == pageNum) {
        existingLines.push_back(std::to_string(pid) + " " + std::to_string(pageNum));
        updated = true;
      } else if (!line.empty()) {
        existingLines.push_back(line);
      }
    }
  }

  if (!updated) {
    existingLines.push_back(std::to_string(pid) + " " + std::to_string(pageNum));
  }

  std::ofstream out (backingStoreFile, std::ios::trunc);
  for (const auto &l : existingLines) {
    out << l << "\n";
  }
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

  std::lock_guard<std::mutex> lock(mtx);

  if (totalFrames <= 0 || pageNum < 0) {
    return false;
  }

  auto pageTableIterator = pageTables.find(pid);
  if (pageTableIterator == pageTables.end()) {
    return false;
  }

  auto pageIterator = pageTableIterator->second.find(pageNum);
  if (pageIterator == pageTableIterator->second.end()) {
    return false;
  }

  int fId = pageIterator->second.frameId;
  if (fId != -1) {
    frames[fId].lastUsed = currentTick;
    if (isWrite) {
      frames[fId].isDirty = true;
    }
    return true;
  }

  fId = getFreeFrame(currentTick);
  if (fId < 0 || fId >= totalFrames) {
    return false;
  }

  pageIn(pid, pageNum, fId, currentTick);
  if (isWrite) {
    frames[fId].isDirty = true;
  }
  return true;
  // Template stub: return true so simulation continues until implemented by Role 4
}
