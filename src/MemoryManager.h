#pragma once

#include <atomic>
#include <cstdint>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

/**
 * @file MemoryManager.h
 * @brief Demand Paging Memory Manager with FIFO Page Replacement and Backing Store.
 * @author Role 4
 */

/**
 * @brief Represents a single physical memory frame in RAM.
 */
struct FrameEntry {
  int frameId = -1;       // Physical frame index [0, totalFrames-1]
  int pid = -1;           // Owning process ID (-1 = unallocated / free frame)
  int pageNum = -1;       // Process virtual page index currently mapped to this frame
  uint64_t loadedAt = 0;  // Scheduler tick when this page was brought into RAM (FIFO key)
  uint64_t lastUsed = 0;  // Scheduler tick of most recent access (LRU key)
  bool isDirty = false;   // True if modified since brought into physical memory
};

/**
 * @brief Per-page metadata stored in each process's page table.
 */
struct PageTableEntry {
  int frameId = -1;       // Physical frame index (-1 = not resident, triggers page fault)
  bool inBacking = false; // True if this page currently has a copy in csopesy-backing-store.txt
};

/**
 * @brief Manages physical frames, virtual-to-physical address translation,
 * page fault handling via FIFO replacement, and backing store persistence.
 */
class MemoryManager {
public:
  /**
   * @brief Constructs the memory manager and allocates the physical frame table.
   * @param maxMemory Total physical memory in bytes (power of 2).
   * @param frameSize Frame/page size in bytes (power of 2).
   */
  MemoryManager(uint32_t maxMemory, uint32_t frameSize);

  /**
   * @brief Registers a newly created process and records its page count.
   * Note: Pages are NOT loaded immediately; they are loaded on-demand.
   * @param pid Unique process identifier.
   * @param memSize Total virtual memory allocated to the process in bytes.
   */
  void allocateProcess(int pid, uint32_t memSize);

  /**
   * @brief Deallocates all resources associated with a finished or crashed process.
   * Frees all physical frames held by this process and clears its page table entries.
   * @param pid Process identifier.
   */
  void deallocateProcess(int pid);

  /**
   * @brief Called before an instruction executes to verify that the required page is resident in RAM.
   * If the page is not in physical memory, a page fault occurs:
   *  - Finds a free frame or evicts a victim frame via FIFO.
   *  - Brings the required page from backing store into physical memory.
   *  - Increments numPagedIn.
   *
   * @param pid Process ID requesting memory access.
   * @param pageNum Virtual page index to access (e.g. address / frameSize).
   * @param isWrite True if this access is a WRITE operation (marks frame dirty).
   * @param currentTick Current scheduler CPU tick.
   * @return true If page is now resident in a physical frame.
   * @return false If process is unregistered or pageNum is out of bounds.
   */
  bool accessPage(int pid, int pageNum, bool isWrite, uint64_t currentTick);

  // ==========================================
  // Statistics and System Monitoring (vmstat / process-smi)
  // ==========================================
  int getTotalFrames() const;
  int getUsedFrames() const;
  uint64_t getPagedIn() const;
  uint64_t getPagedOut() const;

  /**
   * @brief Returns a map of pid -> memorySize for all active (non-deallocated) processes.
   * Used for calculating "Used Memory" in vmstat and process table in process-smi.
   */
  std::unordered_map<int, uint32_t> getActiveProcessSizes() const;

  /**
   * @brief Resets and truncates csopesy-backing-store.txt upon system "initialize".
   */
  void resetBackingStore();

private:
  uint32_t maxMemory;
  uint32_t frameSize;
  int totalFrames;

  std::vector<FrameEntry> frames; // Array of physical frames

  // Nested page tables: pageTables[pid][pageNum] -> PageTableEntry
  std::unordered_map<int, std::unordered_map<int, PageTableEntry>> pageTables;

  // Active process memory allocations: pid -> memorySize
  std::unordered_map<int, uint32_t> processSizes;

  std::atomic<uint64_t> numPagedIn{0};
  std::atomic<uint64_t> numPagedOut{0};

  mutable std::mutex mtx;
  const std::string backingStoreFile = "csopesy-backing-store.txt";

  /**
   * @brief Finds an unallocated frame, or selects and evicts a victim frame via FIFO.
   * @param currentTick Current scheduler tick.
   * @return int Index of an available physical frame.
   */
  int getFreeFrame(uint64_t currentTick);

  /**
   * @brief Evicts the page currently residing in frameId.
   * If dirty or modified, saves its contents to the backing store and updates its page table.
   * Increments numPagedOut.
   * @param frameId Index of the victim frame.
   * @param currentTick Current scheduler tick.
   */
  void evictFrame(int frameId, uint64_t currentTick);

  /**
   * @brief Loads page (pid, pageNum) into frameId from the backing store (or zero-inits if new).
   * @param pid Process ID.
   * @param pageNum Virtual page index.
   * @param frameId Physical frame destination.
   * @param currentTick Current scheduler tick.
   */
  void pageIn(int pid, int pageNum, int frameId, uint64_t currentTick);

  /**
   * @brief Persists the frame contents to csopesy-backing-store.txt.
   * @param frameId Frame to persist.
   */
  void pageOut(int frameId);
};
