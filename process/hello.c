#include "lib/lib.h"

int main()
{
	int i = 0;
	int age = 0;
	
	//3361669120
	//9105015
	
	for (i = 0;i < 10000;i++) 
	{
		age++;
		if (((age % 1000) == 0))
		{
			//printf("stat \n");
			//check_free_mem();
			//printf("end stat \n");
		}
		printf("age is %d \n",age);
		//printf("hello!!! \n");
		//printf("-");
		if(fork() == 0) 
		{
			//printf("hello from child \n");
			//printf("+");
			exit(0);
		}
		else 
		{
			//nothing
		}
	}
	//sleep(5000);
	exit(0);
}
