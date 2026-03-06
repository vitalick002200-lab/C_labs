#include <stdio.h>

void output();

int main(){
	printf("test 1, without function\n");
	output();
	return 0;
}

void output(){
	printf("test 2, using the function\n");
}