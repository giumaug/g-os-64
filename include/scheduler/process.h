#ifndef PROCESS_H                
#define PROCESS_H

#include "system.h"
#include "console/console.h"
#include "memory_region/mem_regs.h"
#include "elf_loader/elf_loader.h"
#include "ext2/ext2.h"

#define U_STACK_SIZE 		0x4000;
//#define QUANTUM_DURATION	11931 //10 ms verificare valore piu' appropriato
#define TICK                    10;  //100ms for each process look cesati pag 260
//#define CURRENT_PROCESS_CONTEXT(current_process_context) do {t_llist_node* node;node=system.process_info->current_process;current_process_context=node->val; } while (0);

#define CURRENT_PROCESS_CONTEXT(current_process_context)                                      \
do                                                                                            \
{                                                                                             \
  t_llist_node* node;node=system.process_info->current_process[GET_CPU_INDEX];                \
  current_process_context=node->val;                                                          \
}                                                                                             \
while (0);

#define KERNEL_THREAD        0
#define USERSPACE_PROCESS    1
#define PROCESS_INIT_FILE   10
#define PROCESS_INIT_SOCKET 10

#define SIGINT   2
#define SIGCHLD 17

struct s_mem_reg;

typedef enum s_proc_status
{ 
	RUNNING,
	SLEEPING,
	EXITING
} 
t_proc_status;

struct t_tss 
{
	u64* ss;
	u64* esp;
};

struct t_processor_reg 
{
	unsigned long rax;            
	unsigned long rbx;
	unsigned long rcx;            
	unsigned long rdx;                       
	unsigned long rsi;            
	unsigned long rdi;  
	unsigned long rsp;
	unsigned long r8;
	unsigned long r9;
	unsigned long r10;
	unsigned long r11;
	unsigned long r12;
	unsigned long r13;
	unsigned long r14;
	unsigned long r15;
};

typedef struct s_file
{
	t_inode* inode;
	u32 file_offset;
}
t_file;

struct t_process_context 
{
	struct t_processor_reg processor_reg;
    unsigned int pid;
	unsigned int pgid;
	struct t_process_context* parent;
	unsigned int tick;
	struct s_console_desc* console_desc;
	//0 thread 1 process
	u32 process_type;
	char* page_pml4;
	int sleep_time;
	//when io queue manager implemented create a sleep manager too and move
	//this filed inside it
	int assigned_sleep_time;
	unsigned int static_priority;
	unsigned int curr_sched_queue_index;
	t_proc_status proc_status;
	u32 root_dir_inode_number;
	u32 current_dir_inode_number;
	u32 next_fd;
	t_hashtable* file_desc;
	u64 phy_kernel_stack;
	struct s_mem_reg* process_mem_reg;
	struct s_mem_reg* heap_mem_reg;
	struct s_mem_reg* ustack_mem_reg;
	t_elf_desc* elf_desc;
	t_hashtable* socket_desc;
	u32 next_sd;
	u8 sig_num;
	u32 icmp_pending_req;
	t_llist_node* sleep_wait_queue_ref;
	t_llist_node* pgid_list_ref;
	u8 cpu_id;
};

//current_process, tss, current_processor array/lapic association are determined by protocol. 8-bit lapic is is split in package,
//core and thread. For 4 core 1 thread machine we have:
//core0 -> 0, core1 -> 1, core2 -> 2, core3 -> 3. Dynamic protocol is not implemented. We use static mapping.

typedef struct s_context_switch_data
{
	struct t_process_context current_process_context[NUM_CPU];                                                  	
	struct t_process_context old_process_context[NUM_CPU];                                                      	
	struct t_process_context new_process_context[NUM_CPU];	                                                        
	struct t_processor_reg processor_reg[NUM_CPU];                                                          
	int action[NUM_CPU]; 	
}
t_context_switch_data;

struct t_process_info
{
	//t_llist_node* current_process;
	t_llist_node* current_process[NUM_CPU];
	t_llist_node* process_0[NUM_CPU];
	unsigned int next_pid;
	//struct t_tss tss;
	struct t_tss tss[NUM_CPU];
	t_llist* pause_queue[NUM_CPU];
	t_llist* sleep_wait_queue[NUM_CPU];
	//struct t_processor_reg current_processor_reg;
	//struct t_processor_reg current_processor_reg[NUM_CPU];
	t_hashtable* pid_hash;
	t_hashtable* pgid_hash;
	t_context_switch_data context_switch_data;
};

#endif
