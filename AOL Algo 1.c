#include<stdio.h>
#include<string.h>

int main(){
	//buat inp
	char inp[100] = {};
	scanf("%s", inp); 
	getchar();w
	int size = strlen(inp);
	
	// untuk reverse string
	char inp2[100] = {};
	for(int i=size -1, j = 0; i != -1; i--, j++){
		inp2[j] = inp[i];
	}
	
	char a[100] = {};
	for (int i=0; i<size; i++){
		// Uppercase
		if(inp2[i] >= 65 && inp2[i] <= 90){
			a[i] = inp2[i] + 32;
		}
		// ini untuk lowercase
		else if(inp2[i] >= 97 && inp2[i] <= 122){
			a[i] = inp2[i] - 32;
		}
	}
	printf("%s", a);
	return 0;
}

