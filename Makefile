# ================================
# Global Makefile for OS Exercises
# ================================

CC      = gcc
CXX     = g++
CFLAGS  = -Wall -Wextra -std=c11
CXXFLAGS= -Wall -Wextra -std=c++11
PTHREAD = -pthread

.PHONY: all clean ex1 ex2 ex3 ex4 ex5 ex6 ex7 ex8 ex9 ex10 ex11

all: ex1 ex2 ex3 ex4 ex5 ex6 ex7 ex8 ex9 ex10 ex11

# ================================
# EX1: Menu C + Shell Script
# ================================
ex1:
	$(CC) EX1_Menu_C_Shell/menu.c -o EX1_Menu_C_Shell/menu
	chmod +x EX1_Menu_C_Shell/calculator.sh

# ================================
# EX2: fork() – create 5 processes
# ================================
ex2:
	$(CC) EX2_Fork_Process/fork_process.c -o EX2_Fork_Process/fork_process

# ================================
# EX3: POSIX Shared Memory
# ================================
ex3:
	$(CC) EX3_Shared_Memory/shared_memory.c -o EX3_Shared_Memory/shared_memory -lrt

# ================================
# EX4: Thread Communication
# ================================
ex4:
	$(CXX) $(CXXFLAGS) EX4_Thread_Communication/thread_comm.cpp -o EX4_Thread_Communication/thread_comm $(PTHREAD)

# ================================
# EX5: Priority + Round Robin Scheduling
# ================================
ex5:
	$(CXX) $(CXXFLAGS) EX5_Priority_RR_Scheduling/priority_rr.cpp -o EX5_Priority_RR_Scheduling/priority_rr

# ================================
# EX6: EDF Scheduling
# ================================
ex6:
	$(CXX) $(CXXFLAGS) EX6_EDF_Scheduling/edf.cpp -o EX6_EDF_Scheduling/edf

# ================================
# EX7: Shared Memory + Peterson
# ================================
ex7:
	$(CC) EX7_Peterson_Shared_Memory/shared_memory_peterson.c -o EX7_Peterson_Shared_Memory/shared_memory_peterson

# ================================
# EX8: Thread Synchronization (Condition Variable)
# ================================
ex8:
	$(CXX) $(CXXFLAGS) EX8_Thread_Synchronization/sync_thread.cpp -o EX8_Thread_Synchronization/sync_thread $(PTHREAD)

# ================================
# EX9: Deadlock Detection
# ================================
ex9:
	$(CC) EX9_Deadlock_Detection/deadlock.c -o EX9_Deadlock_Detection/deadlock

# ================================
# EX10: TLB Simulation
# ================================
ex10:
	$(CC) EX10_TLB_Simulation/tlb_simulation.c -o EX10_TLB_Simulation/tlb_simulation

# ================================
# EX11: Page Replacement (Optimal vs LRU)
# ================================
ex11:
	$(CC) EX11_Page_Replacement/page_replacement.c -o EX11_Page_Replacement/page_replacement

# ================================
# Clean all binaries
# ================================
clean:
	rm -f \
	EX1_Menu_C_Shell/menu \
	EX2_Fork_Process/fork_process \
	EX3_Shared_Memory/shared_memory \
	EX4_Thread_Communication/thread_comm \
	EX5_Priority_RR_Scheduling/priority_rr \
	EX6_EDF_Scheduling/edf \
	EX7_Peterson_Shared_Memory/shared_memory_peterson \
	EX8_Thread_Synchronization/sync_thread \
	EX9_Deadlock_Detection/deadlock \
	EX10_TLB_Simulation/tlb_simulation \
	EX11_Page_Replacement/page_replacement
